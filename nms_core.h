// Los dos límites del mapa y cómo se quitan. Sin llamadas al juego, para poder probarlo aparte (tests/nms_test.cpp).
//
// 1. La caja: en cada fotograma el juego mira si has salido de su mapa, pero solo si un interruptor vale 1. Nada más lo lee.
// 2. La zona de juego: un objeto guarda si estás dentro (0) o pasada la primera (1) o la segunda raya (2). Con 2 le vacía la vida a tu
//    vehículo y a los 60 segundos te mata. Al ponerla a 0 con la función del propio juego, borra la cuenta y le quita el daño al vehículo,
//    igual que si hubieras vuelto.
//
// Direcciones de la versión 1.0.2.1. Antes de tocar nada se comprueba la versión y el código que hay en ellas.
#pragma once
#include <cstdint>
#include <cstring>

namespace nms {

const uint32_t kBuild = 1794606036u;

const uint32_t kBoxRva = 0x0097D0D0, kBoxFlag = 0x0A9ADB08;
const uint8_t kBoxCode[16] = {0x56, 0x48, 0x83, 0xEC, 0x40, 0x80, 0x3D, 0x2C, 0x0A, 0x03, 0x0A, 0x01, 0x75, 0x46, 0xC5, 0xF8};

const uint32_t kZoneRva = 0x05BB0550, kZoneHolder = 0x078B0B50, kZoneState = 0x40;
const uint8_t kZoneCode[16] = {0x56, 0x57, 0x48, 0x83, 0xEC, 0x28, 0x48, 0x8B, 0x35, 0xF3, 0x05, 0xD0, 0x01, 0x48, 0x85, 0xF6};

// A qué dirección apunta una instrucción relativa que empieza en `at` y mide `size`, con el salto en sus bytes 3 a 6 (mov) o 2 a 5 (cmp con
// un valor de un byte detrás).
inline uint32_t ripTarget(const uint8_t* code, int at, int size, uint32_t rva) {
    int32_t jump = 0;
    memcpy(&jump, code + at + (code[at] == 0x80 ? 2 : 3), 4);
    return rva + at + size + jump;
}

// Lo que hace falta del juego. Ninguna puede fallar con una excepción: false si no se ha podido.
struct Hands {
    bool (*read)(uint64_t at, void* out, size_t size);
    bool (*write)(uint64_t at, uint8_t value);
    bool (*setState)(uint64_t function, int state);
};

// ¿Es el juego que conocemos? Si no, no se toca nada.
inline bool known(const Hands& hands, uint64_t base, uint32_t build) {
    uint8_t box[16], zone[16];
    return base && build == kBuild && hands.read(base + kBoxRva, box, 16) && !memcmp(box, kBoxCode, 16) &&
           hands.read(base + kZoneRva, zone, 16) && !memcmp(zone, kZoneCode, 16);
}

enum class Done { Nothing, Removed, Failed };
struct Turn { Done box = Done::Nothing, zone = Done::Nothing; int line = 0; };

// En cada vuelta: el juego enciende la caja con sus ajustes, que pueden llegar tarde, y cambia la zona al cruzar cada raya.
inline Turn turn(const Hands& hands, uint64_t base) {
    Turn t;
    uint8_t flag = 0;
    if (!hands.read(base + kBoxFlag, &flag, 1)) t.box = Done::Failed;
    else if (flag) t.box = hands.write(base + kBoxFlag, 0) ? Done::Removed : Done::Failed;

    uint64_t object = 0;
    int state = 0;
    if (!hands.read(base + kZoneHolder, &object, 8)) t.zone = Done::Failed;
    else if (!object) return t;  // el juego todavía está cargando
    else if (!hands.read(object + kZoneState, &state, 4) || state < 0 || state > 2) t.zone = Done::Failed;
    else if (state) {
        t.line = state;
        t.zone = hands.setState(base + kZoneRva, 0) ? Done::Removed : Done::Failed;
    }
    return t;
}

}  // namespace nms
