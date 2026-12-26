// Lo justo de la interfaz de plugins de VISE (ABI 1.2), sacado de su sdk/include/vise.h.
// The bare minimum of VISE's plugin interface (ABI 1.2), taken from its sdk/include/vise.h.
// https://github.com/letilav0/VISE - MIT, Copyright (c) 2026 letilav0. LICENSE, aquí al lado / next to this file.
//
// Se pide la 1.2, y no la última, para valer también en anfitriones que no llegan a ella. Los campos van en su orden y no se quita ninguno;
// los que no se usan son solo un puntero.
#pragma once
#include <cstddef>
#include <cstdint>

const uint16_t kViseMajor = 1, kViseMinor = 2;
const int32_t VISE_OK = 0, VISE_ERR_INVALID_ARG = 1, VISE_ERR_ABI_MISMATCH = 2;
enum { VISE_LOG_INFO = 2, VISE_LOG_WARN = 3 };

struct vise_str_view_t { const char* data; size_t len; };
struct vise_handle_t { uint32_t id, generation; };
typedef void (__cdecl* vise_tick_fn)(void* user, double seconds);

struct vise_target_image_info_v1 {
    uint32_t size;
    uint32_t coff_timestamp;
    uint64_t base_address;
    uint64_t image_size;
    vise_str_view_t build;
};

struct vise_host_api_v1 {
    uint32_t size;
    uint16_t abi_major, abi_minor;
    void* ctx;
    void (__cdecl* log)(void* ctx, int32_t level, vise_str_view_t message);
    int32_t (__cdecl* register_tick)(void* ctx, vise_tick_fn fn, void* user, vise_handle_t* out);
    int32_t (__cdecl* unregister_tick)(void* ctx, vise_handle_t handle);
    void *query_capability, *register_ui, *unregister_ui;                 // 1.0
    void *invoke_native, *invoke_interface, *resolve_native_name;         // 1.1
    void* is_menu_open;                                                   // 1.2
    int32_t (__cdecl* target_image)(void* ctx, vise_target_image_info_v1* out);
};

struct vise_plugin_info_v1 {
    uint32_t size;
    uint16_t abi_major, abi_minor;
    vise_str_view_t name, version, author;
};
static_assert(sizeof(vise_target_image_info_v1) == 40 && sizeof(vise_host_api_v1) == 104 && sizeof(vise_plugin_info_v1) == 56, "layout");
