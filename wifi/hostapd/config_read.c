#include "includes.h"
#include "common.h"
#include "ap/ap_config.h"
#include "channel_config.h"

struct hostapd_config *__real_hostapd_config_read(const char *fname);

struct hostapd_config *__wrap_hostapd_config_read(const char *fname)
{
    struct hostapd_config *config = __real_hostapd_config_read(fname);
    struct sprd_ap_channel channel;
    int width;

    if (!config || config->acs || !config->channel
            || config->hw_mode != HOSTAPD_MODE_IEEE80211A || config->op_class >= 131)
        return config;

    width = hostapd_get_oper_chwidth(config);
    if (width == CHANWIDTH_USE_HT)
        channel.width = config->secondary_channel ? 40 : 20;
    else if (width == CHANWIDTH_80MHZ)
        channel.width = 80;
    else
        return config;

    channel.channel = config->channel;
    if (!sprd_hostapd_configure_channel(&channel))
        return config;

    config->secondary_channel = channel.secondary;
    config->no_pri_sec_switch = 1;
    config->op_class = channel.op_class;
    if (channel.width == 20)
        config->ht_capab &= ~HT_CAP_INFO_SUPP_CHANNEL_WIDTH_SET;
    else
        config->ht_capab |= HT_CAP_INFO_SUPP_CHANNEL_WIDTH_SET;
    hostapd_set_oper_chwidth(config,
            channel.width == 80 ? CHANWIDTH_80MHZ : CHANWIDTH_USE_HT);
    hostapd_set_oper_centr_freq_seg0_idx(config, channel.center);
    hostapd_set_oper_centr_freq_seg1_idx(config, 0);
    wpa_printf(MSG_INFO, "SPRD: fixed channel=%d width=%d secondary=%d center=%d",
            channel.channel, channel.width, channel.secondary, channel.center);
    return config;
}
