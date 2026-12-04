// SPDX-License-Identifier: Apache-2.0

#include <cstddef>
#include <dlfcn.h>
#include <hardware_legacy/wifi_hal.h>
#include <log/log.h>

namespace {

constexpr char kVendorHalPath[] = "/vendor/lib64/hw/libwifi-hal-unisoc.so";

struct Android13WifiHal {
#define WIFI_HAL_FIELD(name) decltype(wifi_hal_fn::name) name;
#include "android13_wifi_hal_fields.inc"
#undef WIFI_HAL_FIELD
};

static_assert(sizeof(Android13WifiHal) == 0x3d8);
static_assert(offsetof(Android13WifiHal, wifi_rtt_range_cancel) == 0xd8);
static_assert(offsetof(Android13WifiHal, wifi_get_driver_version) == 0x190);
static_assert(offsetof(Android13WifiHal, wifi_virtual_interface_delete) == 0x310);
static_assert(offsetof(Android13WifiHal, wifi_twt_register_handler) == 0x358);

using InitVendorHal = wifi_error (*)(Android13WifiHal*);

InitVendorHal loadVendorHal() {
    void* handle = dlopen(kVendorHalPath, RTLD_NOW | RTLD_LOCAL);
    if (handle == nullptr) {
        ALOGE("Failed to load %s: %s", kVendorHalPath, dlerror());
        return nullptr;
    }

    auto init = reinterpret_cast<InitVendorHal>(
            dlsym(handle, "init_wifi_vendor_hal_func_table"));
    if (init == nullptr) {
        ALOGE("Failed to resolve Unisoc Wi-Fi HAL entry point: %s", dlerror());
        dlclose(handle);
    }
    // Successful loads stay open for the lifetime of the exported function pointers.
    return init;
}

}  // namespace

extern "C" __attribute__((visibility("default"))) wifi_error
init_wifi_vendor_hal_func_table(wifi_hal_fn* platform) {
    if (platform == nullptr) {
        return WIFI_ERROR_INVALID_ARGS;
    }

    static const auto init = loadVendorHal();
    if (init == nullptr) {
        return WIFI_ERROR_UNINITIALIZED;
    }

    Android13WifiHal legacy{};
    const wifi_error status = init(&legacy);
    if (status != WIFI_SUCCESS) {
        return status;
    }

    // The platform seeds its table with stubs before calling this entry point.
#define WIFI_HAL_FIELD(name)                     \
    if (legacy.name != nullptr) {                \
        platform->name = legacy.name;             \
    }
#include "android13_wifi_hal_fields.inc"
#undef WIFI_HAL_FIELD

    return WIFI_SUCCESS;
}
