// No Man's Sea: quita el límite del mapa. Qué toca y por qué, en nms_core.h.
// No Man's Sea: removes the map limit. What it touches and why is in nms_core.h.
//
// Es un plugin de VISE (vise_plugin_init), que también arrancan ViceHook y lo que funciona sobre él. No depende de ninguno: para añadir otro
// cargador basta con darle su entrada y llamar a start, turn y stop.
#include <windows.h>
#include <cstdarg>
#include <cstdio>
#include "nms_core.h"
#include "third_party/vise/vise_min.h"
#include "version.h"  // lo escribe build.cmd con la versión de vicemod.json

namespace {

// ---- el registro: NoMansSea.log, junto al mod, y el del cargador ----
wchar_t g_log[MAX_PATH];
void (*g_hostSay)(const char* text) = nullptr;

// En español si Windows está en español; si no, en inglés.
bool spanish() {
    static const bool es = PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_SPANISH;
    return es;
}
void say(const char* es, const char* en, ...) {
    char text[512];
    va_list args;
    va_start(args, en);
    vsnprintf(text, sizeof text, spanish() ? es : en, args);
    va_end(args);
    if (g_hostSay) g_hostSay(text);
    FILE* f = _wfopen(g_log, L"ab");
    if (!f) return;
    SYSTEMTIME t;
    GetLocalTime(&t);
    fprintf(f, "[%02d:%02d:%02d] %s\r\n", t.wHour, t.wMinute, t.wSecond, text);
    fclose(f);
}

// ---- la memoria del juego ----
bool readMem(uint64_t at, void* out, size_t size) {
    SIZE_T got = 0;
    return at >= 0x10000 && ReadProcessMemory(GetCurrentProcess(), reinterpret_cast<LPCVOID>(at), out, size, &got) && got == size;
}
bool writeByte(uint64_t at, uint8_t value) {
    __try { *reinterpret_cast<volatile uint8_t*>(at) = value; return true; } __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}
bool setState(uint64_t function, int state) {
    __try { reinterpret_cast<void (*)(int)>(function)(state); return true; } __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}
const nms::Hands kHands = {readMem, writeByte, setState};

// ---- el mod ----
enum class Phase { Waiting, Running, Off } g_phase = Phase::Waiting;
uint64_t g_base = 0;
int g_boxes = 0, g_crossed = 0;
bool g_boxFailed = false, g_zoneFailed = false;

void start(HMODULE self) {
    g_phase = Phase::Waiting;
    g_boxes = g_crossed = 0;
    g_boxFailed = g_zoneFailed = false;
    GetModuleFileNameW(self, g_log, MAX_PATH);
    wchar_t* dot = wcsrchr(g_log, L'.');
    if (dot) *dot = 0;
    wcscat_s(g_log, L".log");
    DeleteFileW(g_log);
    say("No Man's Sea %s", "No Man's Sea %s", NMS_VERSION);
}

// El juego ya está en memoria: solo se sigue si es la versión conocida.
void found(uint64_t base, uint32_t build) {
    g_base = base;
    g_phase = nms::known(kHands, base, build) ? Phase::Running : Phase::Off;
    if (g_phase == Phase::Running) say("Listo: sin límite del mapa.", "Ready: no map limit.");
    else say("Esta versión del juego (%u) no es la que conoce este mod: no se toca nada y el límite sigue puesto.",
             "This mod doesn't know this version of the game (%u): nothing is changed and the limit stays on.", build);
}

// Una vuelta, en el hilo de los guiones del juego.
void turn() {
    const nms::Turn t = nms::turn(kHands, g_base);
    if (t.box == nms::Done::Removed && g_boxes++ < 5) say("Caja del mapa apagada.", "Map box off.");
    if (t.box == nms::Done::Failed && !g_boxFailed) { g_boxFailed = true; say("No se puede apagar la caja del mapa.", "The map box can't be turned off."); }
    if (t.zone == nms::Done::Removed && (++g_crossed <= 20 || g_crossed % 1000 == 0))
        say("Fuera del mapa (raya %d): límite quitado, %d veces.", "Outside the map (line %d): limit removed, %d times.", t.line, g_crossed);
    if (t.zone == nms::Done::Failed && !g_zoneFailed) { g_zoneFailed = true; say("La zona de juego no se puede leer o cambiar.", "The play area can't be read or changed."); }
    // Si la llamada al juego falla, no se insiste: mejor con límite que con un cierre.
    if (t.zone == nms::Done::Failed && t.line) { g_phase = Phase::Off; say("El mod se para.", "The mod stops here."); }
}

// ---- VISE y ViceHook ----
const vise_host_api_v1* g_host = nullptr;
vise_handle_t g_tick = {};
HMODULE g_self = nullptr;

void hostSay(const char* text) { g_host->log(g_host->ctx, VISE_LOG_INFO, {text, strlen(text)}); }

void __cdecl onTick(void*, double) {
    if (g_phase == Phase::Waiting) {
        vise_target_image_info_v1 image = {};
        image.size = sizeof image;
        if (g_host->target_image(g_host->ctx, &image) == VISE_OK && image.base_address) found(image.base_address, image.coff_timestamp);
    }
    if (g_phase == Phase::Running) turn();
}

}  // namespace

extern "C" __declspec(dllexport) int32_t __cdecl vise_plugin_init(const vise_host_api_v1* host, vise_plugin_info_v1* info) {
    if (!host || !info) return VISE_ERR_INVALID_ARG;
    if (host->abi_major != kViseMajor || host->abi_minor < kViseMinor || host->size < sizeof(vise_host_api_v1)) return VISE_ERR_ABI_MISMATCH;
    static const char name[] = "No Man's Sea", version[] = NMS_VERSION, author[] = "Victorcin";
    *info = {sizeof *info, kViseMajor, kViseMinor, {name, sizeof name - 1}, {version, sizeof version - 1}, {author, sizeof author - 1}};
    g_host = host;
    g_hostSay = hostSay;
    start(g_self);
    return host->register_tick(host->ctx, onTick, nullptr, &g_tick);
}

extern "C" __declspec(dllexport) void __cdecl vise_plugin_shutdown(const vise_host_api_v1* host) {
    if (host && g_host) host->unregister_tick(host->ctx, g_tick);
    g_phase = Phase::Off;
    g_hostSay = nullptr;
}

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        g_self = module;
        DisableThreadLibraryCalls(module);
    }
    return TRUE;
}
