#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_build_scaled_copy */
extern s32 mp_video_mode_flag;
typedef struct {
    u8 p0[0x150];
    s16 width, height, pixelFormat, framePage, storageWidth, storageHeight;
} CopyEnvironment;
extern unsigned long mp_aspect_copy_packet[];
extern CopyEnvironment *mp_video_environment_002834D0;
extern u8 mp_default_full_height[];
/* mp_build_scaled_copy: Prepare a sixteen-strip copy of the draw buffer. Use the supplied
   fullHeight setting when override is set, otherwise read the widescreen option. */
void mp_build_scaled_copy(s32 override, s32 fullHeight) {
    unsigned long *packet = mp_aspect_copy_packet;
    s32 height;
    s32 word;
    s32 strip;
    packet[0] = (0xC22DUL << 46) | 1;
    packet[1] = 0xEEE;
    packet[2] = 0x30000;
    packet[3] = 0x47;
    packet[4] = (0x8000UL << 17) | 0x261;
    packet[5] = 0x14;
    packet[6] = ((long)mp_video_environment_002834D0->framePage << 5) | ((long)(((u16)mp_video_environment_002834D0->width >> 6) & 0x3F) << 14) | ((long)mp_video_environment_002834D0->pixelFormat << 20) | (0xEA80UL << 20);
    packet[7] = 6;
    packet[8] = (0x8800UL << 47) | 0x8010;
    packet[9] = 0x5353;
    if (override == 0) fullHeight = mp_default_full_height[0] != 0;
    if (fullHeight) height = mp_video_environment_002834D0->storageHeight;
    else height = mp_video_environment_002834D0->storageHeight * 0x73 / 0xA0;
    word = 10;
    for (strip = 0; strip < 16; strip++) {
        if (mp_video_mode_flag != 0) {
            packet[word++] = strip * mp_video_environment_002834D0->width;
            packet[word++] = (strip * 0x280 + 0x6BF8) | ((long)(0x7FF8 - height * 8) << 16);
            packet[word++] = ((strip + 1) * mp_video_environment_002834D0->width) | (0x1A0L << 20);
            packet[word++] = ((strip + 1) * 0x280 + 0x6BF8) | ((long)(height * 8 + 0x7FF8) << 16);
        } else {
            packet[word++] = strip * mp_video_environment_002834D0->width;
            packet[word++] = (strip * 0x200 + 0x6FF8) | ((long)(0x7FF8 - height * 8) << 16);
            packet[word++] = ((strip + 1) * mp_video_environment_002834D0->width) | (0x1A0L << 20);
            packet[word++] = ((strip + 1) * 0x200 + 0x6FF8) | ((long)(height * 8 + 0x7FF8) << 16);
        }
    }
}
/* localdecomp:end mp_build_scaled_copy */
