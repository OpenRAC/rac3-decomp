#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_weapons.h"
#include "structs/hero_types.h"
#include "structs/weapons_types.h"

extern u8 hero_value_decode_table_us[];
extern void moby_anim_layer_update_mp(void *, void *);

/* localdecomp:start func_L39_00629EC8 */
#include "vu0.h"


typedef struct {
    u8 pad0[0x10];
    vu0_q unk_10;
    u8 pad20[0xC0 - 0x20];
    vu0_q unk_C0;
    vu0_q unk_D0;
    vu0_q unk_E0;
    u8 padF0[0x380 - 0xF0];
    vu0_q unk_380;
    vu0_q unk_390;
    vu0_q unk_3A0;
} Src;

typedef struct {
    u8 pad0[0xB0];
    vu0_q unk_B0;
    u8 padC0[0x380 - 0xC0];
    vu0_q unk_380;
    vu0_q unk_390;
    vu0_q unk_3A0;
    union {
        vu0_q q;
        f32 f[4];
    } unk_3B0;
    union {
        vu0_q q;
        f32 f[4];
    } unk_3C0;
    u8 pad3D0[0x3E4 - 0x3D0];
    s16 unk_3E4;
    u8 pad3E6[0x474 - 0x3E6];
    s32 unk_474;
    s32 unk_478;
    u8 pad47C[0x748 - 0x47C];
    HeroWeaponLayersUpdateView *objs[2];
    u8 pad750[0x754 - 0x750];
    s32 unk_754;
    u8 pad758[0x858 - 0x758];
    f32 unk_858;
    u8 pad85C[0x908 - 0x85C];
    f32 unk_908;
    u8 pad90C[0x1310 - 0x90C];
    s32 unk_1310;
    u8 pad1314[0x19E4 - 0x1314];
    u8 unk_19E4;
    u8 pad19E5;
    u8 unk_19E6;
    u8 pad19E7[0x1A05 - 0x19E7];
    u8 unk_1A05;
    u8 unk_1A06;
    u8 unk_1A07;
    u8 pad1A08[0x1A14 - 0x1A08];
    u8 unk_1A14;
    u8 pad1A15[0x23B0 - 0x1A15];
    vu0_q unk_23B0;
    vu0_q unk_23C0;
    vu0_q unk_23D0;
    vu0_q unk_23E0;
    u8 pad23F0[0x2448 - 0x23F0];
    s32 unk_2448;
    s32 unk_244C;
    u8 pad2450[0x2524 - 0x2450];
    Src *unk_2524;
    u8 pad2528[0x2530 - 0x2528];
    Src *unk_2530;
    s32 unk_2534;
} G_0062C6A0;

extern struct MpWeaponTable mp_weapon_table_us[];
extern s32 hero_ammo_mp(u8 *, s32);
extern void hero_fire_anim_stop_mp(void *);
extern s32 hero_weapon_upgraded_mp_us(u8 *, s32);
extern void moby_anim_layer_blend_from_pose(u8 *, u8 *, s32, s32, s32, s32);
extern f32 approach_float_us(f32 *, f32, f32);
extern void moby_anim_layer_free(void *, void *);
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern s32 hero_held_item_mp(void *);
extern f32 angle_add_us(f32, f32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);

/* Updates the camera-style vectors of a player-state object (g): follows a target's matrix vectors
 * or the held object's vectors, and adds a yaw angle to its rotation when no lock is held. */
void hero_weapon_layers_update_mp_us(G_0062C6A0 *g) {
    MineLauncherUpdateView buf;
    s32 i;
    s32 id;
    f32 f;

    if (g->unk_1A07 != 0 && g->unk_1A05 != 0 && hero_ammo_mp((u8 *)g, -1) == 0) {
        hero_fire_anim_stop_mp(g);
    }
    for (i = 0; i < 2; i++) {
        if (g->objs[i] == 0) {
            continue;
        }
        id = (g->unk_474 == 2) ? g->unk_478 : -1;
        if (id == g->unk_244C) {
            struct MpWeaponTable *e;
            s32 v;
            u8 *q;
            u32 dec;

            if (hero_weapon_upgraded_mp_us((u8 *)g, id) != 0) {
                e = &mp_weapon_table_us[mp_weapon_table_us[id].mp_weapon_index2];
            } else {
                e = &mp_weapon_table_us[id];
            }
            v = e->animation;
            q = &g->unk_19E6;
            if (*q == 0) {
                dec = 0;
            } else {
                u32 a;
                u32 b;
                s32 n;
                s32 k;
                s32 m;
                s32 j;
                u8 *d;

                n = *q;
                k = ((u32)q - n) & 7;
                m = n + 1;
                d = buf.b;
                for (j = 0; j < 40; j += 5) {
                    *d++ = hero_value_decode_table_us[m + ((k + j) & 7) * 255];
                }
                a = buf.w[0] ^ (u32)q;
                b = buf.w[1] ^ a;
                buf.w[0] = a;
                buf.w[1] = b;
                dec = b;
            }
            if ((dec ^ 0xC) == 0) {
                struct MpWeaponTable *e2;
                if (hero_weapon_upgraded_mp_us((u8 *)g, id) != 0) {
                    e2 = &mp_weapon_table_us[mp_weapon_table_us[id].mp_weapon_index2];
                } else {
                    e2 = &mp_weapon_table_us[id];
                }
                v = e2->unk_10;
            }
            if (v != -1 && g->objs[i]->unk_23 != v) {
                g->unk_2448 = v;
                moby_anim_layer_blend_from_pose((u8 *)g->unk_2524, (u8 *)g->objs[i], v, 0, 8, 0);
            }
        }
        moby_anim_layer_update_mp(g->unk_2524, g->objs[i]);
        if (g->unk_754 != 0) {
            if (g->unk_754 == 2) {
                approach_float_us(&g->objs[i]->unk_08, 0.0f, 0.25f);
            } else {
                approach_float_us(&g->objs[i]->unk_08, 0.0f, 0.07f);
            }
            if (g->objs[i]->unk_08 == 0.0f) {
                moby_anim_layer_free(g->unk_2524, &g->objs[i]);
                return;
            }
        } else {
            approach_float_us(&g->objs[i]->unk_08, 1.0f, 0.2f);
            if ((g->objs[i]->unk_05 & 2) != 0 && g->unk_1A05 == 0) {
                s32 id2;
                s32 c;
                g->unk_754 = 1;
                id2 = (g->unk_474 == 2) ? g->unk_478 : -1;
                switch (id2) {
                case 6:
                case 12:
                    c = 1;
                    break;
                default:
                    c = 0;
                    break;
                }
                if (c) {
                    g->unk_754 = 2;
                }
                g->objs[i]->unk_28 = 0;
                g->unk_1A07 = 0;
                return;
            }
        }
    }
    f = 0.0f;
    if (g->unk_3E4 != 0 || (g->unk_1310 == 1 && pad_pressed_within(0x28, 2, 0, g->unk_2534) != 0 && hero_held_item_mp(g) != 10)) {
        u8 *q = &g->unk_19E4;
        u32 dec;

        if (*q == 0) {
            dec = 0;
        } else {
            u32 a;
            u32 b;
            s32 n;
            s32 k;
            s32 m;
            s32 j;
            u8 *d;

            n = *q;
            k = ((u32)q - n) & 7;
            m = n + 1;
            d = buf.b;
            for (j = 0; j < 40; j += 5) {
                *d++ = hero_value_decode_table_us[m + ((k + j) & 7) * 255];
            }
            a = buf.w[0] ^ (u32)q;
            b = buf.w[1] ^ a;
            buf.w[0] = a;
            buf.w[1] = b;
            dec = b;
        }
        if ((dec ^ 0x10) != 0) {
            goto skip;
        }
    }
    f = angle_add_us(g->unk_908, g->unk_858);
skip:
    if (g->unk_1310 < 3) {
        if (g->unk_1310 > 0) {
            if (g->unk_1A14 != 0) {
                Src *s = g->unk_2530;
                g->unk_380 = s->unk_380;
                g->unk_390 = s->unk_390;
                g->unk_3A0 = s->unk_3A0;
                g->unk_3B0.q = s->unk_380;
                g->unk_3C0.q = s->unk_10;
            } else {
                g->unk_380 = g->unk_23C0;
                g->unk_390 = g->unk_23D0;
                g->unk_3A0 = g->unk_23E0;
                g->unk_3B0.q = g->unk_23C0;
                g->unk_3C0.q = g->unk_23B0;
            }
            return;
        }
    }
    {
        Src *s = g->unk_2524;
        g->unk_380 = s->unk_C0;
        g->unk_390 = s->unk_D0;
        g->unk_3A0 = s->unk_E0;
        qzero(&g->unk_3B0);
        g->unk_3B0.f[0] = 1.0f;
        vec_rotate_by_matrix_us(&g->unk_3B0, &g->unk_3B0, &g->unk_380);
        g->unk_3C0.q = g->unk_B0;
        if (g->unk_1A06 == 0) {
            g->unk_3C0.f[2] = angle_add_us(g->unk_3C0.f[2], f);
        }
    }
}
/* localdecomp:end func_L39_00629EC8 */
