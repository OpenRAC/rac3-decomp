#include "common.h"
#include "names/us/levels/level_08.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L08_0039C480 (src/levels/08_aquatos/L08_0039B088.c) */
#include "vu0.h"

/* localdecomp:start func_L08_0039AA50 */
typedef int s128_0039AA50 __attribute__((mode(TI)));
extern s32 level_current_us;
extern f32 challenge_stat_scale_alt_us;
extern u8 story_flags_us[];
extern f32 challenge_stat_scale_by_level_us[];
extern s32 func_0039FE80(s32, s32, void *);
extern u8 *func_003BCFB0(s32, s32);
extern void moby_follow_parent(void *, void *);
extern void moby_lights_from_hero(void *);
extern s32 challenge_mode_active(void);
extern void splitter_medium_init_us(void *);
extern void moby_set_state(void *, s32, s32);
extern void func_003BE418(void *, s32, s32);
extern void func_00388830(void *, void *, f32);
extern void moby_killed_us(void *, s32, s32);

/* Splits off two child mobys (class 0x1968) from the given moby, each copying its transform and
 * stats (scaled by the challenge-mode table when challenge_mode_active), set 0.57 to the side, with
 * 600 life; then calls `moby_killed_us`. */
void splitter_large_split_us(u8 *self) {
    vu0_v4 vec;
    u8 *s3;
    u8 *s0;
    u8 *obj;
    f32 f;
    f32 g;
    s32 i;

    s3 = *(u8 **)(self + 0x68);
    func_0039FE80(0, 0, self);
    func_0039FE80(1, 0, self);
    for (i = 0; i < 2; i++) {
        obj = func_003BCFB0(0x1968, 0x260);
        if (obj != 0) {
            *(s128_0039AA50 *)(obj + 0xF0) = *(s128_0039AA50 *)(self + 0xF0);
            moby_follow_parent(obj, self);
            *(u16 *)(obj + 0x34) = *(u16 *)(obj + 0x34) | 0x20;
            moby_lights_from_hero(obj);
            obj[0xB0] = self[0xB0];
            s0 = *(u8 **)(obj + 0x68);
            *(s32 *)(s0 + 0x180) = *(s32 *)(s3 + 0x2C0);
            *(s32 *)(s0 + 0x188) = *(s32 *)(s3 + 0x2C8);
            *(f32 *)(s0 + 0x18C) = *(f32 *)(s3 + 0x2CC);
            *(f32 *)(s0 + 0x184) = *(f32 *)(s3 + 0x2C4);
            *(u8 **)(s0 + 0x1C) = s0 + 0x70;
            *(u8 **)(s0 + 0xC) = s0 + 0x160;
            *(u8 **)(s0 + 0x0) = s0 + 0x30;
            *(s16 *)(s0 + 0x36) = 0x1E;
            f = (f32)s0[0x44];
            if (challenge_mode_active() != 0) {
                if (level_current_us != 7 || story_flags_us[0x7B] == 0) {
                    g = f * challenge_stat_scale_by_level_us[level_current_us];
                } else {
                    g = f * challenge_stat_scale_alt_us;
                }
            } else {
                g = f;
            }
            s0[0x44] = (s32)g;
            f = (f32)s0[0x45];
            if (challenge_mode_active() != 0) {
                if (level_current_us != 7 || story_flags_us[0x7B] == 0) {
                    g = f * challenge_stat_scale_by_level_us[level_current_us];
                } else {
                    g = f * challenge_stat_scale_alt_us;
                }
            } else {
                g = f;
            }
            s0[0x45] = (s32)g;
            splitter_medium_init_us(obj);
            *(f32 *)(obj + 0x18) = *(f32 *)(obj + 0x18) + 0.5f;
            moby_set_state(obj, 2, 1);
            *(s128_0039AA50 *)(s0 + 0x1E0) = *(s128_0039AA50 *)(s3 + 0x330);
            func_003BE418(obj, 6, 0);
            *(s32 *)(s0 + 0x1DC) = i;
            *(s32 *)(s0 + 0x190) = 600;
            if (i == 0) {
                if (level_current_us == 0x1C) {
                    func_00388830(&vec, self + 0xD0, 1.0f);
                } else {
                    func_00388830(&vec, self + 0xD0, 0.57f);
                }
            } else {
                if (level_current_us == 0x1C) {
                    func_00388830(&vec, self + 0xD0, -1.0f);
                } else {
                    func_00388830(&vec, self + 0xD0, -0.57f);
                }
            }
            vec_add_ab(obj + 0x10, &vec, self + 0x10);
            *(s16 *)(obj + 0xB6) = 0x14;
        }
    }
    moby_killed_us(self, 0, 3);
}
/* localdecomp:end func_L08_0039AA50 */
