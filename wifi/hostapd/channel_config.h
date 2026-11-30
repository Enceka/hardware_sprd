#pragma once

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

struct sprd_ap_channel {
    int channel;
    int width;
    int secondary;
    int center;
    int op_class;
};

bool sprd_hostapd_configure_channel(struct sprd_ap_channel *config);

#ifdef __cplusplus
}
#endif
