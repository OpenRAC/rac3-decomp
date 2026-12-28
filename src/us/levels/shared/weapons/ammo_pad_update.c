#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"
#include "structs/mp_match.h"
#include "structs/mp_hero.h"
#include "structs/moby.h"
#include "structs/shared_vehicles_records.h"
#include "structs/hero.h"
#include "structs/weapons_types.h"

/*
 * NTSC-U version of `weapon_refill_pad_update_mp`. Constants changed from PAL to NTSC-U: 0.04 ->
 * 0.0333333; 0.0698132 -> 0.0581776.
 */
/* localdecomp:start func_L40_00413A70 */
#include "vu0.h"


typedef struct AmmoPadWeaponRow {
    u8 pad0[0x1E];
    s16 full_ammo;
    u8 pad20;
    s8 unk_21;
    u8 pad22[0x80 - 0x22];
} AmmoPadWeaponRow;

typedef struct AmmoPadVars {
    f32 ring_size;
    f32 angle;
    s32 refilled;
    u8 *ratchet;
    u8 layer;
    u8 unk_11;
    u8 pad12[0x20 - 0x12];
    u8 unk_20[0x10];
    f32 unk_30;
} AmmoPadVars;


extern u8 hero_weapon_bits_decode_table_l40_us[];
extern u8 hero_weapon_bits_spare_handle_l40_us[];
extern u32 scramble_key_multiplier_us;
extern AmmoPadWeaponRow D_L40_003C3010[];
__asm__(".extern D_L40_002417C0, 16");
extern struct MpMatchSettings *D_L40_002417C0;
extern s32 *D_L40_002412A0;

extern s32 sphere_in_view_mp(void *, s32, f32);
extern s32 pad_linked_light_enabled(u8 *);
extern void moby_remove_us(void *);
extern void joint_layer_hook(void *, s32, void *);
extern void moby_set_state(void *, s32, s32);
extern struct MpHero *hero_local_get_us(s32);
extern s32 hero_weapon_upgraded_mp_us(struct MpHero *, s32);
extern void moby_play_sound_mp(s32, s32, void *);
extern s32 moby_state_entered(u8 *);
extern void draw_callback2_add(void *, void *);
extern void ammo_pad_draw(u8 *);
extern f32 approach_float_us(f32 *, f32, f32);
extern void quat_from_axis_rotation_us(void *, s32, f32);
extern f32 angle_sub_us(f32, f32);

typedef struct {
    /* 0x000 */ u8 pad_00[0x2CC];
    /* 0x2CC */ struct Moby *unk_2CC;
} AmmoPadVarsUnk0C;


/* Steps a moby that waits for a player to claim it: removes itself if a level flag is clear,
 * otherwise tracks the player linked to it, records an encoded value for 15 slots, plays a sound,
 * and animates a glow with draw_callback2_add. */
void weapon_refill_pad_update_mp_us(struct Moby *m) {
    AmmoPadVars *v = m->pvar;
    vu0_v4 sph;
    s32 r;
    s32 i;
    s32 j;
    struct MpHero *e;

    if (m->state_time < 0x7FFD) {
        m->state_time++;
    }
    sph = m->position;
    sph.w = 2.0f;
    if (sphere_in_view_mp(&sph, 0, (f32)m->update_dist) == -1) {
        v->refilled = 0;
        return;
    }
    r = pad_linked_light_enabled((u8 *)m);
    switch (m->state) {
    case 0:
        if (D_L40_002417C0->options.base_structures == 0) {
            moby_remove_us(m);
            return;
        }
        v->ratchet = 0;
        if (v->unk_11 == 0) {
            joint_layer_hook(m, 0, &v->layer);
        }
        moby_set_state(m, 1, -1);
    case 1:
        if (v->ratchet != 0) {
            if (((AmmoPadVarsUnk0C *)v->ratchet)->unk_2CC != m) {
                v->ratchet = 0;
            }
        } else {
            for (i = 0; i < *D_L40_002412A0; i++) {
                e = hero_local_get_us(i);
                if (e != 0 && (struct Moby *)e->unk_2CC == m && e->air_frames == 0 && r != 0) {
                    if (v->refilled == 0) {
                        v->refilled = 1;
                        for (j = 1; j < 16; j++) {
                            AmmoPadWeaponRow *t;
                            u8 *q;
                            u8 *hk;
                            s16 h;
                            AmmoPadCipher buf;
                            u32 key;
                            s32 k;
                            s32 n;
                            s32 x;
                            s32 ii;
                            u8 *d;

                            if (hero_weapon_upgraded_mp_us(e, j)) {
                                t = &D_L40_003C3010[D_L40_003C3010[j].unk_21];
                            } else {
                                t = &D_L40_003C3010[j];
                    }
                    q = (u8 *)(j + (u32)e);
                    q += 0x1A52;
                    hk = q;
                    h = t->full_ammo;
                    if (*q == 0) {
                        *q = ++hero_weapon_bits_decode_table_l40_us[0];
                    } else {
                        x = *q;
                        *q = hero_weapon_bits_spare_handle_l40_us[0];
                        hero_weapon_bits_spare_handle_l40_us[0] = x;
                    }
                    key = ((u32 *)hero_weapon_bits_decode_table_l40_us)[((u32)hk * scramble_key_multiplier_us) % 418];
                    k = ((u32)q - *q) & 7;
                    buf.h[2] = h;
                    buf.w[0] = (u32)q ^ key;
                    buf.w[1] = ((buf.w[1] & 0xFFFF) | (buf.w[1] << 16)) ^ key;
                    n = *q + 1;
                    d = buf.b;
                    for (ii = 0; ii < 24; ii += 3) {
                        s32 o = ((k + ii) & 7) * 209 + n;
                        hero_weapon_bits_decode_table_l40_us[o] = *d++;
                    }
                }
                moby_play_sound_mp(0, 0, m);
                moby_set_state(m, 2, -1);
                v->ratchet = e;
                break;
                    }
                } else {
                    v->refilled = 0;
                }
            }
        }
        break;
    case 2:
        if (moby_state_entered((u8 *)m)) {
            v->ring_size = 0.0f;
        }
        if (v->ring_size < 0.85f) {
            draw_callback2_add(ammo_pad_draw, m);
            approach_float_us(&v->ring_size, 0.85f, 0.0333333351f);
        } else {
            moby_set_state(m, 1, -1);
        }
        break;
    }
    v->unk_30 = r ? 1.0f : 0.0f;
    quat_from_axis_rotation_us(v->unk_20, 2, v->angle);
    v->angle = angle_sub_us(v->angle, DEG_TO_RAD(200.0f) * NTSC_FRAME_TIME);
}
/* localdecomp:end func_L40_00413A70 */
