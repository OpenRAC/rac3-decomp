#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "structs/shared_gameplay_records.h"
#include "structs/globals_gameplay.h"
#include "structs/weapons_types.h"
#include "structs/mp_match.h"

/* localdecomp:start func_L40_004142A8 */
#include "vu0.h"


typedef struct AmmoPadVarsLocal {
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


extern u8 hero_weapon_bits_decode_table[];
extern u8 hero_weapon_bits_spare_handle[];
extern u32 scramble_key_multiplier;
extern struct WeaponInfoTable weapon_info_table[];
__asm__(".extern D_L40_00241640, 16");
extern struct MpMatchSettings *mp_match_settings_l40;
extern s32 *mp_local_player_count;

extern s32 sphere_in_view_mp(void *, s32, f32);
extern s32 pad_linked_light_enabled(u8 *);
extern void moby_remove(void *);
extern void joint_layer_hook(void *, s32, void *);
extern void moby_set_state(void *, s32, s32);
extern struct MpHero *hero_local_get(s32);
extern s32 hero_weapon_upgraded_mp(struct MpHero *, s32);
extern void moby_play_sound_mp(s32, s32, void *);
extern s32 moby_state_entered(u8 *);
extern void draw_callback2_add(void *, void *);
extern void ammo_pad_draw(struct Moby *);
extern f32 approach_float(f32 *, f32, f32);
extern void quat_from_axis_rotation(void *, s32, f32);
extern f32 angle_sub(f32, f32);

/*
 * ammo_pad_update: Moby update of a pad that refills the weapons of a player standing on it (a
 * guess from the loop over 15 weapons that writes their scrambled count at hero +0x1A52 + weapon).
 * State 0 boots it (removed when the game setting at `mp_match_settings_l40` +0x190 is 0), state 1
 * waits for a local hero that holds it, is alive while the linked light is on, then gives every
 * weapon its full amount (upgraded weapons use the upgrade's row) and goes to state 2; state 2
 * grows the ring (pVar +0x0 to 0.85) and draws it, then back to state 1.
 * @param m the pad moby.
 */
void weapon_refill_pad_update_mp(struct Moby *moby) {
    AmmoPadVars *pvar = moby->pvar;
    vu0_v4 sphere;
    s32 enabled;
    s32 i;
    s32 weapon;
    struct MpHero *ratchet;

    if (moby->state_time < 0x7FFD) {
        moby->state_time++;
    }
    sphere = moby->position;
    sphere.w = 2.0f;
    if (sphere_in_view_mp(&sphere, 0, (f32)moby->update_dist) == -1) {
        pvar->refilled = 0;
        return;
    }
    enabled = pad_linked_light_enabled((u8 *)moby);
    switch (moby->state) {
    case 0:
        if (mp_match_settings_l40->options.base_structures == 0) {
            moby_remove(moby);
            return;
        }
        pvar->ratchet = 0;
        if (pvar->unk_11 == 0) {
            joint_layer_hook(moby, 0, &pvar->layer);
        }
        moby_set_state(moby, 1, -1);
    case 1:
        if (pvar->ratchet != 0) {
            if ((struct Moby *)((struct MpHero *)pvar->ratchet)->unk_2CC != moby) {
                pvar->ratchet = 0;
            }
        } else {
            for (i = 0; i < *mp_local_player_count; i++) {
                ratchet = hero_local_get(i);
                if (ratchet != 0 && (struct Moby *)ratchet->unk_2CC == moby && ratchet->air_frames == 0 && enabled != 0) {
                    if (pvar->refilled == 0) {
                        pvar->refilled = 1;
                        for (weapon = 1; weapon < 16; weapon++) {
                            struct WeaponInfoTable *weapon_row;
                            u8 *ammo_field;
                            u8 *ammo_address;
                            s16 full_ammo;
                            AmmoPadCipher cipher;
                            u32 key;
                            s32 phase;
                            s32 base;
                            s32 x;
                            s32 byte_index;
                            u8 *out;

                            if (hero_weapon_upgraded_mp(ratchet, weapon)) {
                                weapon_row = &weapon_info_table[weapon_info_table[weapon].weapon_info_index];
                            } else {
                                weapon_row = &weapon_info_table[weapon];
                    }
                    ammo_field = (u8 *)(weapon + (u32)ratchet);
                    ammo_field += 0x1A52;
                    ammo_address = ammo_field;
                    full_ammo = weapon_row->full_ammo;
                    if (*ammo_field == 0) {
                        *ammo_field = ++hero_weapon_bits_decode_table[0];
                    } else {
                        x = *ammo_field;
                        *ammo_field = hero_weapon_bits_spare_handle[0];
                        hero_weapon_bits_spare_handle[0] = x;
                    }
                    key = ((u32 *)hero_weapon_bits_decode_table)[((u32)ammo_address * scramble_key_multiplier) % 418];
                    phase = ((u32)ammo_field - *ammo_field) & 7;
                    cipher.h[2] = full_ammo;
                    cipher.w[0] = (u32)ammo_field ^ key;
                    cipher.w[1] = ((cipher.w[1] & 0xFFFF) | (cipher.w[1] << 16)) ^ key;
                    base = *ammo_field + 1;
                    out = cipher.b;
                    for (byte_index = 0; byte_index < 24; byte_index += 3) {
                        s32 table_offset = ((phase + byte_index) & 7) * 209 + base;
                        hero_weapon_bits_decode_table[table_offset] = *out++;
                    }
                }
                moby_play_sound_mp(0, 0, moby);
                moby_set_state(moby, 2, -1);
                pvar->ratchet = ratchet;
                break;
                    }
                } else {
                    pvar->refilled = 0;
                }
            }
        }
        break;
    case 2:
        if (moby_state_entered((u8 *)moby)) {
            pvar->ring_size = 0.0f;
        }
        if (pvar->ring_size < 0.85f) {
            draw_callback2_add(ammo_pad_draw, moby);
            approach_float(&pvar->ring_size, 0.85f, 0.040000003f);
        } else {
            moby_set_state(moby, 1, -1);
        }
        break;
    }
    pvar->unk_30 = enabled ? 1.0f : 0.0f;
    quat_from_axis_rotation(pvar->unk_20, 2, pvar->angle);
    pvar->angle = angle_sub(pvar->angle, 0.06981318f);
}
/* localdecomp:end func_L40_004142A8 */

/* localdecomp:start func_L40_004146C8 */

typedef struct {
    f32 u, v;
} AmmoPadUv;

typedef struct {
    vu0_v4 pos[4];
    u32 col[4];
    AmmoPadUv uv[4];
    unsigned long unk_70;
    unsigned long tex0;
    unsigned long unk_80;
    unsigned long unk_88;
} AmmoPadQuad;

extern void mat4_from_mat3(void *, void *);
extern void mat3_from_euler_vu0(void *, void *);
extern s32 colour_lerp(s32, s32, f32);
extern unsigned long texture_tex0_get(s32);
extern void fx_quad_ring_draw(void *, s32, void *, s32, void *);

__asm__(".extern D_L40_002474C0, 4");
__asm__(".extern D_L40_002474C4, 4");
__asm__(".extern D_L40_002474C8, 4");
__asm__(".extern D_L40_002474CC, 4");
__asm__(".extern D_L40_002474D0, 4");
__asm__(".extern D_L40_00247500, 4");
__asm__(".extern D_L40_00247508, 4");
extern s32 ammo_pad_blend_a;
extern s32 ammo_pad_blend_b;
extern s32 ammo_pad_blend_c;
extern s32 ammo_pad_blend_d;
extern s32 ammo_pad_ring_texture;
__asm__(".extern D_L40_002474D8, 8");
__asm__(".extern D_L40_002474E0, 8");
extern u32 ammo_pad_ring_colours[] __attribute__((section(".sdata")));
extern AmmoPadUv ammo_pad_ring_uvs[] __attribute__((section(".sdata")));
extern f32 ammo_pad_ring_height;
extern f32 ammo_pad_ring_half_height;
extern f32 pad_ring_start_fade;

/* Returns x, raised to lo when it is below it. */
static __inline__ f32 max_004146C8(f32 x, f32 minimum) {
    if (x < minimum) {
        x = minimum;
    }
    return x;
}

/* from `recharge_station_draw` (L40_00434DA8.c): the same code with this function's data */
/*
 * Draw callback of the pad: builds four textured quads around the pad's position (a ring that
 * grows and fades with pVar +0x0) and sends them with `fx_quad_ring_draw`.
 * @param a0 the pad moby.
 */
void ammo_pad_draw(struct Moby *moby) {
    AmmoPadQuad quads[4];
    vu0_v4 matrix[4];
    vu0_v4 ring_matrix[3];
    vu0_v4 rotation;
    struct AmmoPadVars *ring = moby->pvar;
    f32 fade, flare, overshoot, start_fraction;
    s32 quad;

    mat4_from_mat3(matrix, moby->matrix);
    matrix[3] = *(vu0_v4 *)&moby->position;
    for (quad = 0; quad < 4; quad++) {
        quads[quad].tex0 = texture_tex0_get(ammo_pad_ring_texture);
        quads[quad].unk_80 = 0xFF9000000260UL;
        quads[quad].unk_70 = 0;
        quads[quad].unk_88 = (long)ammo_pad_blend_a | ((long)ammo_pad_blend_b << 2) | ((long)ammo_pad_blend_c << 4) |
                    ((long)ammo_pad_blend_d << 6) | 0x8000000000UL;
    }

    fade = (0.85f - ring->unk_00) * 2.0f;
    flare = 0.15f;
    if (fade > 1.0f) {
        fade = 1.0f;
    } else if (fade < 0.0f) {
        fade = 0.0f;
    }
    if (ring->unk_00 < 1.15f) {
        overshoot = max_004146C8(1.15f - ring->unk_00, 0.0f);
        start_fraction = max_004146C8((0.2f - ring->unk_00) / 0.2f, 0.0f);
        pad_ring_start_fade = start_fraction;
        flare = overshoot + 0.15f;
    }

    {
        s32 i, j;
        f32 x;

        for (i = 0; i < 4; i++) {
            for (j = 0; j < 4; j++) {
                quads[i].uv[j].u = ammo_pad_ring_uvs[j].u;
                quads[i].uv[j].v = ammo_pad_ring_uvs[j].v;
                quads[i].col[j] = ammo_pad_ring_colours[i != 0];
                quads[i].col[j] = colour_lerp(quads[i].col[j] & 0xFFFFFF, quads[i].col[j], fade);
                __asm__("sqc2 $vf0, %0" : "=m"(*(vu0_q *)&quads[i].pos[j]));
                quads[i].pos[j].x = x = ring->unk_00 + (i != 0 ? 0.01f : 0.0f);
                if (j & 1) {
                    switch (i) {
                    case 0:
                        quads[i].pos[j].z += ammo_pad_ring_height + flare;
                        break;
                    case 1:
                        quads[i].pos[j].z += ammo_pad_ring_height + ammo_pad_ring_half_height;
                        break;
                    case 2:
                        quads[i].pos[j].z += ammo_pad_ring_height - flare * 0.8f + ammo_pad_ring_half_height;
                        break;
                    case 3:
                        quads[i].pos[j].z += ammo_pad_ring_height + flare * 0.8f + ammo_pad_ring_half_height;
                        break;
                    }
                } else {
                    switch (i) {
                    case 0:
                        quads[i].pos[j].z += ammo_pad_ring_height - flare;
                        break;
                    case 1:
                        quads[i].pos[j].z += ammo_pad_ring_height - ammo_pad_ring_half_height;
                        break;
                    case 2:
                        quads[i].pos[j].z += ammo_pad_ring_height - flare * 0.8f - ammo_pad_ring_half_height;
                        break;
                    case 3:
                        quads[i].pos[j].z += ammo_pad_ring_height + flare * 0.8f - ammo_pad_ring_half_height;
                        break;
                    }
                }
            }
        }
    }

    *(vu0_q *)&rotation = 0;
    rotation.z = 0.19634954f;
    mat3_from_euler_vu0(ring_matrix, &rotation);
    fx_quad_ring_draw(quads, 4, ring_matrix, 0x20, matrix);
}
/* localdecomp:end func_L40_004146C8 */
