#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L03_003C8AC0 (src/levels/shared/L03_003C81D0.c). */
#include "common.h"
#include "vu0.h"
extern u8 *hero_pad_us;
extern s32 func_00388398(void *);
extern void func_0039BEC0_003C6C28(s32, s32, s32, s32, s32);
extern u8 hero_us[];
extern f32 func_0037E250(f32, f32);
extern s32 func_0037E208(s32, s32);


/* localdecomp:start func_L03_003C6C28 */
extern u8 hero_us[];
extern u8 *hero_pad_us;
extern s32 D_L03_00242940[];
extern f32 D_L03_001DEF10;
extern f32 D_L03_001DEF14;
extern f32 D_L03_001DEF18;
extern void moby_point_local(void *, void *, f32, f32, f32);
extern f32 dist2_xy(void *, void *);
extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void func_0039BEC0_003C6C28(s32, s32, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered(void *);
extern s32 func_00388398(void *);
extern void vec_random_direction_length(void *, f32, f32);
extern f32 func_003887A0(void *);
extern s32 func_0037E1D8(s32);
extern f32 func_0037E250(f32, f32);
extern s32 func_003894A0(s32, s32, f32);
extern s32 func_0037E208(s32, s32);
extern u8 *particle_spawn_spin(void *, void *, f32, s32, s32, s32);
extern void moby_colour_pulse(void *, void *, s32, s32, f32);
extern void phoenix_station_glints_update_us(u8 *o);

void phoenix_spray_station_update_us(u8 *a0) {
    u8 *m;
    vu0_v4 p;
    vu0_v4 r;
    vu0_v4 pos;
    s32 n;
    s32 i;
    f32 len;
    f32 x;
    f32 y;
    f32 f;
    s32 col;
    s32 c1;
    s32 c2;
    s32 k;
    f32 sz;

    m = *(u8 **)(a0 + 0x68);
    switch (a0[0x20]) {
    case 0:
        moby_set_state(a0, 1, -1);
        break;
    case 1:
        moby_point_local(a0, &pos, D_L03_001DEF10, D_L03_001DEF14, D_L03_001DEF18);
        if (hero_us[0x25E4] == 0 && *(s16 *)(hero_us + 0x288C) == 0 &&
            dist2_xy(&pos, hero_us + 0x80) < 1.44f && *(s32 *)(hero_us + 0x360) != 0) {
            f = *(f32 *)(hero_us + 0x98);
            if (-3.1415927f < f && f < 0.0f) {
                message_slot_show(0, 1, 0x8BC, 1, 0, 0, 0);
                if (*(s32 *)(hero_pad_us + 0x1A4) & 0x10) {
                    func_0039BEC0_003C6C28(5, 1, 2, 0, 0);
                }
            }
        }
        if (D_L03_00242940[0x76C / 4] != 0) {
            D_L03_00242940[0x76C / 4] = 0;
            moby_set_state(a0, 2, -1);
        }
        break;
    case 2:
        if (moby_state_entered(a0)) {
            n = 30;
            *(s32 *)m = 120;
        } else {
            n = 5;
            if (func_00388398(m)) {
                moby_set_state(a0, 1, -1);
            }
        }
        for (i = 0; i < n; i++) {
            vec_random_direction_length(&r, 0.0166666675f, 0.0333333351f);
            len = func_003887A0(&r);
            if (func_0037E1D8(2)) {
                p.x = func_0037E250(-3.0f, 3.0f) + func_0037E250(0.3f, 1.0f) * r.x / len + 2.4f;
                p.y = func_0037E250(0.3f, 1.0f) * r.y / len + -1.4f;
            } else {
                p.x = func_0037E250(0.3f, 1.0f) * r.x / len + 2.4f;
                x = func_0037E250(-0.5f, 3.0f);
                y = func_0037E250(-0.5f, 4.0f);
                p.y = x + y + func_0037E250(0.3f, 1.0f) * r.y / len;
            }
            p.z = func_0037E250(0.5f, 3.0f);
            vec_add_ba(&p, &p, a0 + 0x10);
            c1 = func_0037E1D8(0x7F);
            c2 = func_0037E1D8(0x7F);
            col = func_003894A0(0x7F000000 | (c1 << 16) | (c2 << 8) | func_0037E1D8(0x7F), 0x7FB0B0B0, 0.8f);
            sz = func_0037E250(1.2f, 2.4f);
            k = (func_0037E208(30, 80));
            particle_spawn_spin(&p, &r, sz, k, func_0037E208(-4, 4), col);
        }
        break;
    }
    if (a0[0x31] != 0) {
        moby_colour_pulse(a0, m + 4, 0x7FA0A0A0, 0x7F505050, 0.139626354f);
    }
    phoenix_station_glints_update_us(a0);
}
/* localdecomp:end func_L03_003C6C28 */
