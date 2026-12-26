// Prueba de nms_core.h con memoria inventada, sin juego.
// Uso: nms_test.exe [ejecutable del juego]. Con él, comprueba además que ese ejecutable lleva el código esperado.
#include <windows.h>
#include <cstdio>
#include <map>
#include "../nms_core.h"

static int failures = 0;
static void expect(bool ok, const char* what) { printf("%s  %s\n", ok ? "ok   " : "FALLO", what); if (!ok) failures++; }

// Memoria inventada: byte a byte, y lo que no está no se puede leer.
static std::map<uint64_t, uint8_t> memory;
static int leaves = 0, writes = 0;
static bool canWrite = true, canLeave = true;
static const uint64_t kBase = 0x140000000, kObject = 0x9000000;

static bool readMem(uint64_t at, void* out, size_t size) {
    for (size_t i = 0; i < size; i++) {
        auto it = memory.find(at + i);
        if (it == memory.end()) return false;
        static_cast<uint8_t*>(out)[i] = it->second;
    }
    return true;
}
static void put(uint64_t at, const void* v, size_t size) { for (size_t i = 0; i < size; i++) memory[at + i] = static_cast<const uint8_t*>(v)[i]; }
template <typename T> static void put(uint64_t at, T v) { put(at, &v, sizeof v); }
static bool writeByte(uint64_t at, uint8_t v) { if (!canWrite || !memory.count(at)) return false; memory[at] = v; writes++; return true; }
static bool callState(uint64_t fn, int state) {
    if (!canLeave || fn != kBase + nms::kZoneRva) return false;
    leaves++;
    put<int>(kObject + nms::kZoneState, state);
    return true;
}
static const nms::Hands kHands = {readMem, writeByte, callState};

static void fresh() {
    memory.clear(); leaves = writes = 0; canWrite = canLeave = true;
    put(kBase + nms::kBoxRva, nms::kBoxCode, 16);
    put(kBase + nms::kZoneRva, nms::kZoneCode, 16);
    put<uint8_t>(kBase + nms::kBoxFlag, 1);
    put<uint64_t>(kBase + nms::kZoneHolder, kObject);
    put<int>(kObject + nms::kZoneState, 0);
}

static bool codeAt(const char* exe, uint32_t rva, uint8_t* out, size_t size) {
    FILE* f = fopen(exe, "rb");
    if (!f) return false;
    uint8_t head[4096] = {};
    bool found = false;
    if (fread(head, 1, sizeof head, f) > 1024) {
        const uint8_t* pe = head + *reinterpret_cast<uint32_t*>(head + 0x3C);
        const uint8_t* section = pe + 24 + *reinterpret_cast<const uint16_t*>(pe + 20);
        for (int i = *reinterpret_cast<const uint16_t*>(pe + 6); i > 0 && !found; i--, section += 40) {
            const uint32_t* s = reinterpret_cast<const uint32_t*>(section + 8);
            if (rva >= s[1] && rva + size <= s[1] + s[2]) found = _fseeki64(f, static_cast<long long>(s[3]) + rva - s[1], SEEK_SET) == 0 && fread(out, 1, size, f) == size;
        }
    }
    fclose(f);
    return found;
}

int main(int argc, char** argv) {
    SetConsoleOutputCP(CP_UTF8);
    using namespace nms;

    expect(ripTarget(kBoxCode, 5, 7, kBoxRva) == kBoxFlag, "el código de la caja mira el interruptor que se apaga");
    expect(ripTarget(kZoneCode, 6, 7, kZoneRva) == kZoneHolder, "el código de la zona usa el objeto que se lee");

    fresh();
    expect(known(kHands, kBase, kBuild), "con el juego esperado, adelante");
    expect(!known(kHands, kBase, kBuild + 1), "con otra versión, no");
    expect(!known(kHands, 0, kBuild), "sin saber dónde está el juego, no");
    memory[kBase + kBoxRva + 3] ^= 1;
    expect(!known(kHands, kBase, kBuild), "con otro código en la caja, no");
    fresh();
    memory[kBase + kZoneRva + 3] ^= 1;
    expect(!known(kHands, kBase, kBuild), "con otro código en la zona, tampoco");

    fresh();
    Turn t = turn(kHands, kBase);
    expect(t.box == Done::Removed && memory[kBase + kBoxFlag] == 0, "apaga la caja del mapa");
    expect(t.zone == Done::Nothing && leaves == 0, "dentro del mapa no toca la zona");
    t = turn(kHands, kBase);
    expect(t.box == Done::Nothing && writes == 1, "una vez apagada, no vuelve a escribir");
    put<uint8_t>(kBase + kBoxFlag, 1);
    expect(turn(kHands, kBase).box == Done::Removed, "si el juego la enciende otra vez, la apaga otra vez");

    for (int line = 1; line <= 2; line++) {
        put<int>(kObject + kZoneState, line);
        t = turn(kHands, kBase);
        int now = -1;
        readMem(kObject + kZoneState, &now, 4);
        expect(t.zone == Done::Removed && t.line == line && now == 0, line == 1 ? "pasada la primera raya, la quita" : "pasada la segunda, la que mata, también");
    }

    put<int>(kObject + kZoneState, 77);
    leaves = 0;
    expect(turn(kHands, kBase).zone == Done::Failed && leaves == 0, "si no parece ese objeto, no llama al juego");
    put<uint64_t>(kBase + kZoneHolder, 0x5);
    expect(turn(kHands, kBase).zone == Done::Failed && leaves == 0, "si no se puede leer, tampoco");
    put<uint64_t>(kBase + kZoneHolder, 0);
    expect(turn(kHands, kBase).zone == Done::Nothing && leaves == 0, "mientras carga y no hay objeto, espera");

    fresh();
    put<int>(kObject + kZoneState, 2);
    canWrite = canLeave = false;
    t = turn(kHands, kBase);
    expect(t.box == Done::Failed && t.zone == Done::Failed, "si no se puede, lo dice");

    if (argc > 1) {
        uint8_t real[16] = {};
        expect(codeAt(argv[1], kBoxRva, real, 16) && !memcmp(real, kBoxCode, 16), "en el ejecutable del juego está el código de la caja");
        expect(codeAt(argv[1], kZoneRva, real, 16) && !memcmp(real, kZoneCode, 16), "y el de la zona");
    } else printf("--     sin el ejecutable del juego: no se comprueba su código\n");
    printf("\n%s (%d fallos)\n", failures ? "HAY FALLOS" : "TODO OK", failures);
    return failures ? 1 : 0;
}
