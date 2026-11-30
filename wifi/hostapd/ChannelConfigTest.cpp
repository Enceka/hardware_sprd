#include <gtest/gtest.h>

#include "channel_config.h"

TEST(SprdHostapdChannel, FixedChannelsAtEachWidth) {
    const int channels[] = {36, 40, 44, 48, 149, 153, 157, 161};
    for (int channel : channels) {
        for (int width : {20, 40, 80}) {
            sprd_ap_channel config = {channel, width, 0, 0, 0};
            ASSERT_TRUE(sprd_hostapd_configure_channel(&config));
            EXPECT_EQ(channel, config.channel);
            EXPECT_EQ(width, config.width);
            int first = channel < 149 ? 36 : 149;
            int secondary = width == 20 ? 0 : ((channel - first) / 4 % 2 ? -1 : 1);
            EXPECT_EQ(secondary, config.secondary);
            EXPECT_EQ(width == 80 ? first + 6 : 0, config.center);
            int opClass = width == 80 ? 128 : (width == 20 ? (first == 36 ? 115 : 124)
                    : (first == 36 ? (secondary > 0 ? 116 : 117)
                                  : (secondary > 0 ? 126 : 127)));
            EXPECT_EQ(opClass, config.op_class);
        }
    }
}

TEST(SprdHostapdChannel, Channel165Uses20Mhz) {
    for (int width : {20, 40, 80}) {
        sprd_ap_channel config = {165, width, 1, 155, 0};
        ASSERT_TRUE(sprd_hostapd_configure_channel(&config));
        EXPECT_EQ(165, config.channel);
        EXPECT_EQ(20, config.width);
        EXPECT_EQ(0, config.secondary);
        EXPECT_EQ(0, config.center);
        EXPECT_EQ(125, config.op_class);
    }
}

TEST(SprdHostapdChannel, OtherConfigurationsAreUnchanged) {
    for (int channel : {0, 1, 35, 37, 166}) {
        sprd_ap_channel config = {channel, 80, 1, 42, 128};
        EXPECT_FALSE(sprd_hostapd_configure_channel(&config));
        EXPECT_EQ(channel, config.channel);
        EXPECT_EQ(80, config.width);
        EXPECT_EQ(1, config.secondary);
        EXPECT_EQ(42, config.center);
        EXPECT_EQ(128, config.op_class);
    }
    sprd_ap_channel config = {36, 160, 1, 50, 129};
    EXPECT_FALSE(sprd_hostapd_configure_channel(&config));
    EXPECT_EQ(160, config.width);
}
