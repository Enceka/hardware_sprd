#include "channel_config.h"

bool sprd_hostapd_configure_channel(struct sprd_ap_channel *config)
{
    static const int blocks[] = {36, 52, 100, 116, 132, 149};
    int first = 0;
    unsigned int block;

    if (config->width != 20 && config->width != 40 && config->width != 80)
        return false;

    for (block = 0; block < sizeof(blocks) / sizeof(blocks[0]); block++) {
        int offset = config->channel - blocks[block];

        if (offset >= 0 && offset <= 12 && offset % 4 == 0) {
            first = blocks[block];
            break;
        }
    }
    if (!first && config->channel != 165)
        return false;

    if (config->channel == 165)
        config->width = 20;

    config->secondary = config->width == 20 ? 0
            : ((config->channel - first) / 4 % 2 == 0 ? 1 : -1);
    config->center = config->width == 80 ? first + 6 : 0;

    if (config->width == 80) {
        config->op_class = 128;
    } else if (config->channel <= 48) {
        config->op_class = config->width == 20 ? 115
                : (config->secondary > 0 ? 116 : 117);
    } else if (config->channel <= 64) {
        config->op_class = config->width == 20 ? 118
                : (config->secondary > 0 ? 119 : 120);
    } else if (config->channel <= 144) {
        config->op_class = config->width == 20 ? 121
                : (config->secondary > 0 ? 122 : 123);
    } else if (config->channel <= 161) {
        config->op_class = config->width == 20 ? 124
                : (config->secondary > 0 ? 126 : 127);
    } else {
        config->op_class = 125;
    }
    return true;
}
