#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L30_0034D088 (src/levels/shared/L30_0034CF28.c): the call takes 16 (60 Hz frames) against 13 */
/* localdecomp:start func_L30_0034C1A8 */
typedef struct {
    u8 pad00[0x238];
    s32 w238;
    u8 pad23C[0x1B38 - 0x23C];
    s32 w1B38;
    u8 pad1B3C[0x25F2 - 0x1B3C];
    u8 b25F2;
} VidcomicFinishHero;

typedef struct {
    u8 pad00[0x60];
    s32 w60[4];
    s16 h70;
    s16 h72;
    u8 b74;
    u8 b75;
    u8 b76;
    u8 b77;
} VidcomicFinishProgress;

extern s32 level_current_us;
__asm__(".extern D_001D545C, 16");
extern u8 story_flags_us[];
extern u8 vidcomic_token_totals_us[] __attribute__((section(".sdata")));
extern u16 vidcomic_best_times[] __attribute__((section(".sdata")));
extern VidcomicFinishHero hero_us;
extern VidcomicFinishProgress player_bolts_us;
extern void func_0038E5B8(s32, s32);
extern void func_00385B60(s32);

void vidcomic_level_finish(s32 flag, s32 amount, s32 time) {
    s32 slot = level_current_us + 0x2C;
    s32 idx = level_current_us - 0x1E;
    u8 *p;
    u8 *q;
    u16 *t;
    s32 i;
    if ((u32)idx < 6) {
        p = &story_flags_us[slot];
        if (*p < amount) {
            *p = amount;
        }
    }
    if (flag != 0) {
        q = &vidcomic_token_totals_us[idx];
        amount += *q;
        if (amount >= 0xFF) {
            *q = 0xFF;
        } else {
            *q = amount;
        }
        t = &vidcomic_best_times[idx];
        if (*t < 10) {
            *t = 35999;
        }
        if (time < *t) {
            *t = time;
        }
    }
    story_flags_us[0x52] = 0;
    player_bolts_us.h72 = 0;
    player_bolts_us.h70 = 0;
    player_bolts_us.b74 = 0;
    player_bolts_us.b76 = 0;
    player_bolts_us.b75 = 0;
    player_bolts_us.b77 = 0;
    hero_us.w1B38 = 0;
    hero_us.w238 = 0;
    for (i = 3; i >= 0; i--) {
        player_bolts_us.w60[i] = 0;
    }
    if (story_flags_us[0x50] != 0) {
        if (story_flags_us[0x50] != 0xFF) {
            func_0038E5B8(story_flags_us[0x50], 1);
        } else {
            func_0038E5B8(-1, 1);
        }
    } else {
        func_00385B60(0x10);
        hero_us.b25F2 = 1;
    }
}
/* localdecomp:end func_L30_0034C1A8 */
