#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"
#include "structs/mp_match.h"

/* localdecomp:start func_L40_00434DA8 */


typedef struct RechargeStationVarsLocal {
    f32 unk_00;
    f32 unk_04;
    s32 unk_08;
    u8 *unk_0C;
    u8 pad10[1];
    u8 unk_11;
    u8 pad12[0x30 - 0x12];
    f32 unk_30;
} RechargeStationVars;


__asm__(".extern D_L40_00241640, 16");
extern struct MpMatchSettings *mp_match_settings_l40;
extern s32 *mp_local_player_count;
extern u8 scramble_table[];
extern u8 scramble_spare_key[];
__asm__(".extern D_L40_00247EC8, 16");
extern u32 scramble_key_multiplier;

extern s32 sphere_in_view_mp(void *, s32, f32);
extern s32 trigger_linked_light_enabled(void *);
extern void moby_remove(void *);
extern void joint_layer_hook(void *, s32, void *);
extern void moby_set_state(void *, s32, s32);
extern struct MpHero *hero_local_get(s32);
extern void moby_play_sound_mp(s32, s32, void *);
extern s32 moby_state_entered(void *);
extern void draw_callback2_add(void *, void *);
extern f32 approach_float(void *, f32, f32);
extern void quat_from_axis_rotation(void *, s32, f32);
extern f32 angle_sub(f32, f32);
extern void recharge_station_draw(struct Moby *);

/* Returns 1 when a is greater than b. */
static inline u8 Gt(f32 a, f32 b) {
    return (u8)(a > b);
}

/* Returns 1 when a and b differ. */
static inline u8 Ne(f32 a, f32 b) {
    return (u8)(a != b);
}

/* Reads a float kept scrambled behind a byte: the byte selects eight entries of `scramble_table`,
   XORed with the byte's address; the second word is the value. A zero byte means 0. */
static inline f32 SfGet(u8 *scrambled) {
    RechargeStationUpdateView buf;
    s32 n, k, m, i;
    u8 *d;
    if (*scrambled == 0) {
        return 0.0f;
    }
    n = *scrambled;
    k = ((u32)scrambled - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = scramble_table[m + ((k + i) & 7) * 255];
    }
    buf.w[0] ^= (u32)scrambled;
    buf.w[1] ^= buf.w[0];
    return buf.f[1];
}

/* Stores a float scrambled behind a byte: gives the byte a new table position, XORs the value
   and the byte's address with a key from the table and scatters the bytes back into it. */
static inline void SfSet(u8 *scrambled, f32 value) {
    u8 *hk = scrambled;
    RechargeStationUpdateView buf;
    u32 key;
    s32 k, m, j, tt;
    u8 *d;
    if (*scrambled == 0) {
        *scrambled = ++scramble_table[0];
    } else {
        tt = *scrambled;
        *scrambled = scramble_spare_key[0];
        scramble_spare_key[0] = tt;
    }
    key = ((u32 *)scramble_table)[((u32)hk * scramble_key_multiplier) % 510];
    k = ((u32)scrambled - *scrambled) & 7;
    buf.w[0] = (u32)scrambled ^ key;
    buf.f[1] = value;
    buf.w[1] ^= key;
    m = *scrambled + 1;
    d = buf.b;
    for (j = 0; j < 40; j += 5) {
        scramble_table[m + ((k + j) & 7) * 255] = *d++;
    }
}

/*
 * Update of a recharge pad: removed when the match setting +0x190 is off; state 1 watches the
 * local players standing on it (player +0x2CC is the pad), and for one whose current value (a
 * scrambled float) is under the maximum it sets the current to the maximum, starts its refill
 * delay (+0x2514 = 300), plays a sound and goes to state 2 (a flash drawn by recharge_station_draw
 * until +0.85). Spins its ring.
 * @param moby the pad.
 */
void recharge_station_update(struct Moby *moby) {
    struct TriggerLinkedLightEnabledVars *vars;
    vu0_v4 view_sphere;
    s32 enabled;
    s32 i;

    vars = moby->pvar;
    if (moby->state_time < 0x7FFD) {
        moby->state_time += 1;
    }
    view_sphere = *(vu0_v4 *)&moby->position;
    view_sphere.w = 2.0f;
    if (sphere_in_view_mp(&view_sphere, 0, (f32)moby->update_dist) == -1) {
        vars->unk_08 = 0;
        return;
    }
    enabled = trigger_linked_light_enabled(moby);
    switch (moby->state) {
    case 0:
        if (mp_match_settings_l40->options.base_structures == 0) {
            moby_remove(moby);
            return;
        }
        vars->player = 0;
        if (vars->layer.active == 0) {
            joint_layer_hook(moby, 0, &vars->layer);
        }
        moby_set_state(moby, 1, -1);
    case 1:
        if (vars->player != 0) {
            if (((struct MpHero *)vars->player)->unk_2CC != moby) {
                vars->player = 0;
            }
        } else {
            for (i = 0; i < *mp_local_player_count; i++) {
                struct MpHero *player = hero_local_get(i);
                s32 ok;
                s32 refill_value;
                f32 zero;
                if (player != 0 && player->unk_2CC == moby && player->air_frames == 0) {
                    f32 maximum = SfGet(player->scrambled);
                    f32 current = SfGet(player->health);
                    ok = current < maximum;
                    if ((u8)ok && enabled != 0) {
                        if (vars->unk_08 == 0) {
                            s32 sound_index = 0;
                            vars->unk_08 = 1;
                            refill_value = (s32)SfGet(player->scrambled);
                            zero = 0.0f;
                            ok = SfGet(player->health) != zero;
                            if ((u8)ok) {
                                SfSet(player->health, (f32)refill_value);
                                player->unk_2514 = 300;
                            }
                            vars->player = player;
                            moby_play_sound_mp(sound_index, 0, moby);
                            moby_set_state(moby, 2, -1);
                            break;
                        }
                    } else {
                        vars->unk_08 = 0;
                    }
                } else {
                    vars->unk_08 = 0;
                }
            }
        }
        break;
    case 2:
        if (moby_state_entered(moby) != 0) {
            vars->unk_00 = 0.0f;
        }
        if (vars->unk_00 < 0.85f) {
            draw_callback2_add(recharge_station_draw, moby);
            approach_float(vars, 0.85f, 0.040000003f);
        } else {
            moby_set_state(moby, 1, -1);
        }
        break;
    }
    if (enabled != 0) {
        vars->layer.scale.x = 1.0f;
    } else {
        vars->layer.scale.x = 0.0f;
    }
    quat_from_axis_rotation(&vars->layer.transform, 2, vars->angle);
    vars->angle = angle_sub(vars->angle, 0.069813177f);
}
/* localdecomp:end func_L40_00434DA8 */

/* localdecomp:start func_L40_00435388 */

typedef struct {
    f32 u, v;
} RechargeStationUv;

typedef struct {
    vu0_v4 pos[4];
    u32 col[4];
    RechargeStationUv uv[4];
    unsigned long unk_70;
    unsigned long tex0;
    unsigned long unk_80;
    unsigned long unk_88;
} RechargeStationQuad;

extern void mat4_from_mat3(void *, void *);
extern void mat3_from_euler_vu0(void *, void *);
extern s32 colour_lerp(s32, s32, f32);
extern unsigned long texture_tex0_get(s32);
extern void fx_quad_ring_draw(void *, s32, void *, s32, void *);

__asm__(".extern D_L40_00247B60, 4");
__asm__(".extern D_L40_00247B64, 4");
__asm__(".extern D_L40_00247B68, 4");
__asm__(".extern D_L40_00247B6C, 4");
__asm__(".extern D_L40_00247B70, 4");
__asm__(".extern D_L40_00247BA0, 4");
__asm__(".extern D_L40_00247BA8, 4");
extern s32 recharge_station_blend_a;
extern s32 recharge_station_blend_b;
extern s32 recharge_station_blend_c;
extern s32 recharge_station_blend_d;
extern s32 recharge_station_ring_texture;
__asm__(".extern D_L40_00247B78, 8");
__asm__(".extern D_L40_00247B80, 8");
extern u32 recharge_station_ring_colours[] __attribute__((section(".sdata")));
extern RechargeStationUv recharge_station_ring_uvs[] __attribute__((section(".sdata")));
extern f32 recharge_station_ring_height;
extern f32 recharge_station_ring_half_height;
extern f32 pad_ring_start_fade;

/* Returns the larger of x and lo. */
static __inline__ f32 max_00435388(f32 value, f32 minimum) {
    if (value < minimum) {
        value = minimum;
    }
    return value;
}

/*
 * Draw callback of the recharge pad's flash: four rings of textured quads at height
 * `recharge_station_ring_height` whose distance grows with the pad's progress (pVar +0x00), faded
 * with it, drawn in one batch (`fx_quad_ring_draw`).
 * @param moby the pad.
 */
void recharge_station_draw(struct Moby *moby) {
    RechargeStationQuad quads[4];
    vu0_v4 matrix[4];
    vu0_v4 basis[3];
    vu0_v4 rotation;
    struct RechargeStationVars *progress = moby->pvar;
    f32 fade, spread, c, d;
    s32 k;

    mat4_from_mat3(matrix, moby->matrix);
    matrix[3] = *(vu0_v4 *)&moby->position;
    for (k = 0; k < 4; k++) {
        quads[k].tex0 = texture_tex0_get(recharge_station_ring_texture);
        quads[k].unk_80 = 0xFF9000000260UL;
        quads[k].unk_70 = 0;
        quads[k].unk_88 = recharge_station_blend_a | ((long)recharge_station_blend_b << 2) | ((long)recharge_station_blend_c << 4) |
                    ((long)recharge_station_blend_d << 6) | 0x8000000000UL;
    }

    fade = (0.85f - progress->unk_00) * 2.0f;
    spread = 0.15f;
    if (fade > 1.0f) {
        fade = 1.0f;
    } else if (fade < 0.0f) {
        fade = 0.0f;
    }
    if (progress->unk_00 < 1.15f) {
        c = max_00435388(1.15f - progress->unk_00, 0.0f);
        d = max_00435388((0.2f - progress->unk_00) / 0.2f, 0.0f);
        pad_ring_start_fade = d;
        spread = c + 0.15f;
    }

    {
        s32 i, j;
        f32 x;

        for (i = 0; i < 4; i++) {
            for (j = 0; j < 4; j++) {
                quads[i].uv[j].u = recharge_station_ring_uvs[j].u;
                quads[i].uv[j].v = recharge_station_ring_uvs[j].v;
                quads[i].col[j] = recharge_station_ring_colours[i != 0];
                quads[i].col[j] = colour_lerp(quads[i].col[j] & 0xFFFFFF, quads[i].col[j], fade);
                __asm__("sqc2 $vf0, %0" : "=m"(*(vu0_q *)&quads[i].pos[j]));
                quads[i].pos[j].x = x = progress->unk_00 + (i != 0 ? 0.01f : 0.0f);
                if (j & 1) {
                    switch (i) {
                    case 0:
                        quads[i].pos[j].z += recharge_station_ring_height + spread;
                        break;
                    case 1:
                        quads[i].pos[j].z += recharge_station_ring_height + recharge_station_ring_half_height;
                        break;
                    case 2:
                        quads[i].pos[j].z += recharge_station_ring_height - spread * 0.8f + recharge_station_ring_half_height;
                        break;
                    case 3:
                        quads[i].pos[j].z += recharge_station_ring_height + spread * 0.8f + recharge_station_ring_half_height;
                        break;
                    }
                } else {
                    switch (i) {
                    case 0:
                        quads[i].pos[j].z += recharge_station_ring_height - spread;
                        break;
                    case 1:
                        quads[i].pos[j].z += recharge_station_ring_height - recharge_station_ring_half_height;
                        break;
                    case 2:
                        quads[i].pos[j].z += recharge_station_ring_height - spread * 0.8f - recharge_station_ring_half_height;
                        break;
                    case 3:
                        quads[i].pos[j].z += recharge_station_ring_height + spread * 0.8f - recharge_station_ring_half_height;
                        break;
                    }
                }
            }
        }
    }

    *(vu0_q *)&rotation = 0;
    rotation.z = 0.19634954f;
    mat3_from_euler_vu0(basis, &rotation);
    fx_quad_ring_draw(quads, 4, basis, 0x20, matrix);
}
/* localdecomp:end func_L40_00435388 */
