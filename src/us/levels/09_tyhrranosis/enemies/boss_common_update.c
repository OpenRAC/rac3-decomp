#include "common.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L09_003BBF10 (src/levels/09_tyhrranosis/L09_003B8580.c) */
#include "vu0.h"
#include "vu0.h"
extern u8 *moby_array_base_tyhrranosis_us;
extern u8 camera_transform_tyhrranosis_us[];
extern u16 *moby_groups_tyhrranosis_us[];
extern s32 func_0037E1D8(s32);
extern s32 func_003883C8(void *);
extern s32 func_0039FE80(s32, s32, void *);
extern void item_machine_request_item(u8 *a0, s32 a1);
extern s32 boss_common_update(u8 *);
extern u8 *moby_array_base_tyhrranosis_us;

/* localdecomp:start func_L09_003BA698 */
extern u8 *moby_array_base_tyhrranosis_us;
__asm__(".extern D_L09_001E011C, 16");
extern u8 camera_transform_tyhrranosis_us[];
__asm__(".extern D_L09_001E2C00, 16");
extern u16 *moby_groups_tyhrranosis_us[];
extern s32 moby_group_last_index_tyhrranosis_us;
extern s32 boss_init(u8 *);
extern void camera_set_distance(s32, s32, f32, f32);
extern void camera_set_tilt(s32, f32);
extern void hud_l01_health_gauge_show(s32, s32, f32);
extern s32 damage_queue_get(void *, s32, s32);
extern s32 func_0037E1D8(s32);
extern s32 func_0039FE80(s32, s32, void *);
extern s32 func_L01_0044FCD0(void *, void *, s32, s32, s32);
extern void boss_attach_weapon(u8 *);
extern s32 func_003883C8(void *);
extern void item_machine_request_item(u8 *a0, s32 a1);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern void joint_layer_drive(void *, void *, s32, f32, f32);

s32 boss_common_update(u8 *a0) {
    u8 *p;
    u8 *e;
    u16 *q;
    u8 *t;
    u8 saved;
    if (boss_init(a0) != 0) {
        return 1;
    }
    p = *(u8 **)(a0 + 0x68);
    e = moby_array_base_tyhrranosis_us + (*(s32 *)(p + 0xCD0) << 8);
    {
        u8 *g = camera_transform_tyhrranosis_us;
        if (*(s32 *)(g + 0x144) != 0) {
            camera_set_distance(0, 0, 7.7f, 0.003f);
            camera_set_tilt(0, 0.0755727515f);
        }
    }
    if ((a0[0x34] ^ 1) & 1) {
        hud_l01_health_gauge_show(9, 0, *(f32 *)(p + 0x30) / (f32)*(s16 *)(p + 0x34));
        if ((a0[0x34] ^ 1) & 1) {
            u8 *m;
            saved = a0[0x94];
            m = (u8 *)damage_queue_get(a0, -1, 0);
            if (m != 0) {
                f32 v = *(f32 *)(p + 0x30);
                f32 d = v - *(f32 *)(m + 0x2C);
                f32 lim = (f32)*(s16 *)(p + 0x34) * *(f32 *)(p + 0xD4C);
                if (d < lim) {
                    *(f32 *)(m + 0x2C) = v - lim + 1.0f;
                }
                if (func_0037E1D8(5) == 0) {
                    func_0039FE80(7, 0, a0);
                }
            }
            func_L01_0044FCD0(a0, p + 0xD0, 0, 0, 0);
            if ((u8)(a0[0x94] - 0x16) < 2) {
                a0[0x94] = saved;
            }
        }
    }
    if (e != 0) {
        if (p[0xD2C] != 0) {
            boss_attach_weapon(a0);
        }
        *(long *)(e + 0x38) = *(long *)(a0 + 0x38);
    }
    if (*(f32 *)(p + 0x30) > 0.0f) {
        if (func_003883C8(p + 0xD32) != 0 || *(f32 *)(p + 0x30) / 250.0f < (f32)p[0xD43]) {
            for (q = moby_groups_tyhrranosis_us[*(s32 *)(p + 0xD28)];
                 (*(s32 *)(p + 0xD28) & 0xFF) != 0xFF && *(s32 *)(p + 0xD28) <= moby_group_last_index_tyhrranosis_us && q != 0 &&
                 ((s16)q[-1] >= 0 || q == moby_groups_tyhrranosis_us[*(s32 *)(p + 0xD28)]);
                 q++) {
                t = moby_array_base_tyhrranosis_us + ((*q & 0x7FFF) << 8);
                if (t == 0) {
                    break;
                }
                item_machine_request_item(t, 0);
            }
            *(s16 *)(p + 0xD32) = 7200;
            if (*(f32 *)(p + 0x30) / 250.0f < (f32)p[0xD43]) {
                p[0xD43]--;
            }
        }
    }
    if (a0[0x31] != 0) {
        if (vec_distance_squared(camera_transform_tyhrranosis_us, a0 + 0x10) < 4096.0f) {
            moby_ground_probe(a0);
            a0[0x6F] = 0x3C;
        }
    }
    joint_layer_drive(a0, p + 0xB80, 1, 0.03f, 0.3f);
    return 0;
}
/* localdecomp:end func_L09_003BA698 */
