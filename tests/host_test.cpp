// Carga NoMansSea.asi de verdad, con un anfitrión de mentira y un trozo de memoria que hace de juego. Sin juego.
// Loads the real NoMansSea.asi with a stand-in host and a block of memory that plays the game. No game needed.
// Uso / usage: host_test.exe NoMansSea.asi
#include <windows.h>
#include <cstdio>
#include <cstring>
#include <string>
#include "../nms_core.h"
#include "../third_party/vise/vise_min.h"

static int failures = 0;
static void expect(bool ok, const char* what) { printf("%s  %s\n", ok ? "ok   " : "FALLO", what); if (!ok) failures++; }

static uint8_t* game = nullptr;
static uint32_t build = nms::kBuild;
static bool imageReady = false;
static vise_tick_fn tick = nullptr;
static void* tickUser = nullptr;
static std::string logged;

static void __cdecl hLog(void*, int32_t, vise_str_view_t m) { logged.append(m.data, m.len) += '\n'; }
static int32_t __cdecl hRegister(void*, vise_tick_fn fn, void* user, vise_handle_t* out) { tick = fn; tickUser = user; *out = {7, 1}; return VISE_OK; }
static int32_t __cdecl hUnregister(void*, vise_handle_t h) { if (h.id == 7) tick = nullptr; return VISE_OK; }
static int32_t __cdecl hImage(void*, vise_target_image_info_v1* out) {
    if (out->size != sizeof *out) return VISE_ERR_INVALID_ARG;  // como los dos anfitriones de verdad
    if (!imageReady) return 7;
    out->coff_timestamp = build; out->base_address = reinterpret_cast<uint64_t>(game); out->image_size = 0x0B000000;
    return VISE_OK;
}
static uint8_t* page(uint32_t rva) { return static_cast<uint8_t*>(VirtualAlloc(game + rva, 256, MEM_COMMIT, PAGE_EXECUTE_READWRITE)) ? game + rva : nullptr; }

typedef int32_t (__cdecl* Init)(const vise_host_api_v1*, vise_plugin_info_v1*);
typedef void (__cdecl* Shutdown)(const vise_host_api_v1*);

int main(int argc, char** argv) {
    SetConsoleOutputCP(CP_UTF8);
    using namespace nms;
    if (argc < 2) return 2;
    game = static_cast<uint8_t*>(VirtualAlloc(nullptr, 0x0B000000, MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    uint8_t *box = page(kBoxRva), *zone = page(kZoneRva), *holder = page(kZoneHolder), *flag = page(kBoxFlag);
    if (!box || !zone || !holder || !flag) return 2;
    memcpy(box, kBoxCode, 16);
    // El principio es el del juego, que lee el objeto; detrás, guardar el estado en +0x40 y volver.
    const uint8_t rest[] = {0x89, 0x4E, 0x40, 0x48, 0x83, 0xC4, 0x28, 0x5F, 0x5E, 0xC3};
    memcpy(zone, kZoneCode, 16);
    memcpy(zone + 16, rest, sizeof rest);
    static uint8_t object[0x58] = {};
    void* objectAt = object;
    memcpy(holder, &objectAt, 8);
    int& state = *reinterpret_cast<int*>(object + kZoneState);
    *flag = 1;

    HMODULE mod = LoadLibraryA(argv[1]);
    expect(mod != nullptr, "el mod se carga sin ViceHook ni VISE delante");
    if (!mod) return 1;
    expect(!GetModuleHandleW(L"ViceHook.dll"), "y no pide ViceHook.dll");
    Init init = reinterpret_cast<Init>(GetProcAddress(mod, "vise_plugin_init"));
    Shutdown shutdown = reinterpret_cast<Shutdown>(GetProcAddress(mod, "vise_plugin_shutdown"));
    expect(init && shutdown, "tiene las dos entradas que buscan los anfitriones");
    if (!init || !shutdown) return 1;

    vise_host_api_v1 host = {};
    host.size = sizeof host; host.abi_major = 1; host.abi_minor = 8;
    host.log = hLog; host.register_tick = hRegister; host.unregister_tick = hUnregister; host.target_image = hImage;
    vise_plugin_info_v1 info = {};
    expect(init(nullptr, &info) != VISE_OK, "sin anfitrión, no arranca");
    host.abi_minor = 1;
    expect(init(&host, &info) == VISE_ERR_ABI_MISMATCH && !tick, "con uno demasiado antiguo, lo dice y no arranca");
    host.abi_major = 2; host.abi_minor = 8;
    expect(init(&host, &info) == VISE_ERR_ABI_MISMATCH && !tick, "con otra interfaz, tampoco");
    host.abi_major = 1;
    expect(init(&host, &info) == VISE_OK && tick, "con ViceHook (1.8) arranca");
    expect(info.size == sizeof info && info.abi_major == 1 && info.abi_minor == 2 && std::string(info.name.data, info.name.len) == "No Man's Sea" && info.version.len >= 5, "y dice quién es");

    state = 2;
    tick(tickUser, 0.016);
    expect(*flag == 1 && state == 2, "mientras el juego no está, no toca nada");
    imageReady = true;
    tick(tickUser, 0.016);
    expect(*flag == 0, "con el juego delante, apaga la caja del mapa");
    tick(tickUser, 0.016);
    expect(state == 0, "y pasada la raya que mata, la quita con la función del juego");
    for (int i = 0; i < 300; i++) { state = 1 + i % 2; *flag = 1; tick(tickUser, 0.016); if (state || *flag) { expect(false, "la quita siempre"); break; } }
    expect(state == 0 && *flag == 0, "300 veces seguidas");
    expect(logged.size() > 40 && logged.size() < 4000, "lo cuenta en el registro del anfitrión, sin llenarlo");

    shutdown(&host);
    expect(!tick, "al apagarse, se da de baja");
    host.abi_minor = 10; build = kBuild + 1; logged.clear(); state = 2; *flag = 1;
    expect(init(&host, &info) == VISE_OK && tick, "con VISE (1.10) también arranca, y se puede recargar");
    for (int i = 0; i < 5; i++) tick(tickUser, 0.016);
    expect(*flag == 1 && state == 2, "con otra versión del juego no toca nada");
    expect(logged.find(std::to_string(kBuild + 1)) != std::string::npos, "y dice cuál es");
    shutdown(&host);
    printf("\n%s (%d fallos)\n", failures ? "HAY FALLOS" : "TODO OK", failures);
    return failures ? 1 : 0;
}
