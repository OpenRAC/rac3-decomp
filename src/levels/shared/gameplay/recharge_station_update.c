#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L40_00434DA8 */
typedef struct RechargeViewSphere {
    f32 x, y, z, w;
} __attribute__((aligned(16))) RechargeViewSphere;

typedef union Buf {
    u8 b[8];
    u32 w[2];
    f32 f[4];
} Buf;

typedef struct RechargeStationVars {
    f32 f0;
    f32 f4;
    s32 w8;
    u8 *p0C;
    u8 pad10[1];
    u8 b11;
    u8 pad12[0x30 - 0x12];
    f32 f30;
} RechargeStationVars;

typedef struct RechargeMatchSettings {
    u8 pad[0x190];
    s8 b190;
} RechargeMatchSettings;

__asm__(".extern D_L40_00241640, 16");
extern RechargeMatchSettings *mp_match_settings_l40;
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
extern u8 *hero_local_get(s32);
extern void moby_play_sound_mp(s32, s32, void *);
extern s32 moby_state_entered(void *);
extern void draw_callback2_add(void *, void *);
extern f32 approach_float(void *, f32, f32);
extern void quat_from_axis_rotation(void *, s32, f32);
extern f32 angle_sub(f32, f32);
extern void recharge_station_draw(u8 *);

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
    Buf buf;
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
    Buf buf;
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

/* recharge_station_update: update of a recharge pad: removed when the match setting +0x190 is off; state 1 watches the local players standing on it (player +0x2CC is the pad), and for one whose current value (a scrambled float at +0x2476)
 * is under the maximum (+0x2554) it sets the current to the maximum, starts its refill delay (+0x2514 = 300), plays a sound and goes to state 2 (a flash drawn by recharge_station_draw until +0.85). Spins its ring.
 * @param moby the pad */
void recharge_station_update(u8 *moby) {
    RechargeStationVars *vars;
    RechargeViewSphere view_sphere;
    s32 enabled;
    s32 i;

    vars = *(RechargeStationVars **)(moby + 0x68);
    if (*(u16 *)(moby + 0x96) < 0x7FFD) {
        *(u16 *)(moby + 0x96) += 1;
    }
    view_sphere = *(RechargeViewSphere *)(moby + 0x10);
    view_sphere.w = 2.0f;
    if (sphere_in_view_mp(&view_sphere, 0, (f32)moby[0x30]) == -1) {
        vars->w8 = 0;
        return;
    }
    enabled = trigger_linked_light_enabled(moby);
    switch (moby[0x20]) {
    case 0:
        if (mp_match_settings_l40->b190 == 0) {
            moby_remove(moby);
            return;
        }
        vars->p0C = 0;
        if (vars->b11 == 0) {
            joint_layer_hook(moby, 0, (u8 *)vars + 0x10);
        }
        moby_set_state(moby, 1, -1);
    case 1:
        if (vars->p0C != 0) {
            if (*(u8 **)(vars->p0C + 0x2CC) != moby) {
                vars->p0C = 0;
            }
        } else {
            for (i = 0; i < *mp_local_player_count; i++) {
                u8 *player = hero_local_get(i);
                s32 ok;
                s32 refill_value;
                f32 zero;
                if (player != 0 && *(u8 **)(player + 0x2CC) == moby && *(s16 *)(player + 0x2DE) == 0) {
                    f32 maximum = SfGet(player + 0x2554);
                    f32 current = SfGet(player + 0x2476);
                    ok = current < maximum;
                    if ((u8)ok && enabled != 0) {
                        if (vars->w8 == 0) {
                            s32 sound_index = 0;
                            vars->w8 = 1;
                            refill_value = (s32)SfGet(player + 0x2554);
                            zero = 0.0f;
                            ok = SfGet(player + 0x2476) != zero;
                            if ((u8)ok) {
                                SfSet(player + 0x2476, (f32)refill_value);
                                *(s32 *)(player + 0x2514) = 300;
                            }
                            vars->p0C = player;
                            moby_play_sound_mp(sound_index, 0, moby);
                            moby_set_state(moby, 2, -1);
                            break;
                        }
                    } else {
                        vars->w8 = 0;
                    }
                } else {
                    vars->w8 = 0;
                }
            }
        }
        break;
    case 2:
        if (moby_state_entered(moby) != 0) {
            vars->f0 = 0.0f;
        }
        if (vars->f0 < 0.85f) {
            draw_callback2_add(recharge_station_draw, moby);
            approach_float(vars, 0.85f, 0.040000003f);
        } else {
            moby_set_state(moby, 1, -1);
        }
        break;
    }
    if (enabled != 0) {
        vars->f30 = 1.0f;
    } else {
        vars->f30 = 0.0f;
    }
    quat_from_axis_rotation((u8 *)vars + 0x20, 2, vars->f4);
    vars->f4 = angle_sub(vars->f4, 0.069813177f);
}
/* localdecomp:end func_L40_00434DA8 */

/* localdecomp:start func_L40_00435388 */
typedef struct {
    f32 x, y, z, w;
} V4_00435388 __attribute__((aligned(16)));

typedef struct {
    f32 u, v;
} RechargeStationUv;

typedef struct {
    V4_00435388 pos[4];
    u32 col[4];
    RechargeStationUv uv[4];
    unsigned long a70;
    unsigned long a78;
    unsigned long a80;
    unsigned long a88;
} RechargeStationQuad;

typedef int U128_00435388 __attribute__((mode(TI)));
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

/* recharge_station_draw: draw callback of the recharge pad's flash: four rings of textured quads at height `recharge_station_ring_height` whose distance grows with the pad's progress (pVar +0x00), faded with it, drawn in one batch (`fx_quad_ring_draw`).
 * @param moby the pad */
void recharge_station_draw(u8 *moby) {
    RechargeStationQuad quads[4];
    V4_00435388 matrix[4];
    V4_00435388 basis[3];
    V4_00435388 rotation;
    f32 *progress = *(f32 **)(moby + 0x68);
    f32 fade, spread, c, d;
    s32 k;

    mat4_from_mat3(matrix, moby + 0xC0);
    matrix[3] = *(V4_00435388 *)(moby + 0x10);
    for (k = 0; k < 4; k++) {
        quads[k].a78 = texture_tex0_get(recharge_station_ring_texture);
        quads[k].a80 = 0xFF9000000260UL;
        quads[k].a70 = 0;
        quads[k].a88 = (long)recharge_station_blend_a | ((long)recharge_station_blend_b << 2) | ((long)recharge_station_blend_c << 4) |
                    ((long)recharge_station_blend_d << 6) | 0x8000000000UL;
    }

    fade = (0.85f - *progress) * 2.0f;
    spread = 0.15f;
    if (fade > 1.0f) {
        fade = 1.0f;
    } else if (fade < 0.0f) {
        fade = 0.0f;
    }
    if (*progress < 1.15f) {
        c = max_00435388(1.15f - *progress, 0.0f);
        d = max_00435388((0.2f - *progress) / 0.2f, 0.0f);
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
                __asm__("sqc2 $vf0, %0" : "=m"(*(U128_00435388 *)&quads[i].pos[j]));
                quads[i].pos[j].x = x = *progress + (i != 0 ? 0.01f : 0.0f);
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

    *(U128_00435388 *)&rotation = 0;
    rotation.z = 0.19634954f;
    mat3_from_euler_vu0(basis, &rotation);
    fx_quad_ring_draw(quads, 4, basis, 0x20, matrix);
}
/* localdecomp:end func_L40_00435388 */
