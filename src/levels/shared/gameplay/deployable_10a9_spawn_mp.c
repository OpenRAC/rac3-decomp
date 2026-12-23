#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/deployable_10a9_spawn_mp.h"
#include "vu0.h"

/* localdecomp:start func_L39_00552750 */
typedef int u128_t __attribute__((mode(TI)));
extern u8 *moby_spawn(s32, s32);
extern f32 rand_angle_mp(void);
extern void vec_set_length(void *, void *, f32);
extern void gravity_up_mp(u8 *, u8 *, u8 *);

/* Spawns a deployable (class 0x10A9) for a hero at a position with a velocity, oriented like the
   hero's body and starting almost flat; a nonzero flag starts it already landed (state 1).
   Records the local up direction used as gravity. Returns the moby or 0. */
u8 *deployable_10a9_spawn_mp(s32 source_moby, u8 *ratchet, u8 *start, u8 *velocity, s32 landed, f32 a5) {
    u8 *moby = moby_spawn(0x10A9, 0x80);
    u8 *pvars;
    u8 stamp;
    u8 *pos;
    u8 *up_row;
    if (moby != 0) {
        pvars = *(u8 **)(moby + 0x68);
        stamp = 0xFF;
        *(u16 *)(moby + 0x32) = stamp;
        moby[0x30] = stamp;
        if (landed != 0) {
            moby[0x20] = 1;
        } else {
            moby[0x20] = 0;
        }
        up_row = moby + 0xE0;
        pos = moby + 0x10;
        *(u128_t *)pos = *(u128_t *)start;
        *(u128_t *)pvars = *(u128_t *)velocity;
        *(f32 *)(pvars + 0x10) = rand_angle_mp();
        *(f32 *)(pvars + 0x18) = 0.005f;
        *(f32 *)(pvars + 0x1C) = 0.01f;
        *(s32 *)(pvars + 0x24) = -1;
        *(f32 *)(pvars + 0x28) = a5;
        *(s32 *)(pvars + 0x30) = 0x19;
        *(s32 *)(pvars + 0x14) = 0;
        *(u8 **)(pvars + 0x2C) = ratchet;
        *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 3.25f;
        moby[0x23] = 0x14;
        *(u16 *)(moby + 0x34) |= 0x100;
        *(s32 *)(moby + 0xB8) = source_moby;
        *(u128_t *)(moby + 0xC0) = *(u128_t *)(*(u8 **)(ratchet + 0x2524) + 0xC0);
        *(u128_t *)(moby + 0xD0) = *(u128_t *)(*(u8 **)(ratchet + 0x2524) + 0xD0);
        *(u128_t *)(moby + 0xE0) = *(u128_t *)(*(u8 **)(ratchet + 0x2524) + 0xE0);
        vec_set_length(moby + 0xD0, moby + 0xD0, *(f32 *)(pvars + 0x18));
        vec_set_length(up_row, up_row, *(f32 *)(pvars + 0x1C));
        *(u16 *)(moby + 0x34) |= 4;
        *(s32 *)(moby + 0x98) = 0;
        pvars[0x70] = ratchet != 0 && *(s16 *)(ratchet + 0x2D8) != 0;
        gravity_up_mp(ratchet, pos, pvars + 0x60);
        vec_set_length(pvars + 0x60, pvars + 0x60, 0.0048f);
    }
    return moby;
}
/* localdecomp:end func_L39_00552750 */

/* localdecomp:start func_L39_00552920 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00552920;
typedef struct { u8 b[0x30]; } __attribute__((aligned(16))) B_00552920;

extern u8 mp_sound_state[];
extern u8 coll_hit_point_mp[];
extern void vec_set_length(void *, void *, f32);
extern void vec_scale(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern s32 timer_tick(void *);
extern u8 gravity_step_magnetic(void *, void *, void *, s32, f32);
extern f32 hero_up_component_mp(void *, void *);
extern s32 coll_line(void *, void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern s32 ball_damage(void *, s32, f32, void *, void *);
extern s32 sphere_in_view_mp(void *, s32, f32);
extern void draw_callback_add(void *, void *);
extern void deployable_10a9_draw_flying_mp(u8 *);
extern void deployable_10a9_draw_mp(u8 *);
extern void deployable_10a9_draw_state4_mp(u8 *);
extern void deployable_10a9_draw_dying_mp(u8 *);
extern void deployable_10a9_trail_mp(void *, void *, void *);
extern s32 player_moby_list_full(s32);
extern void player_moby_list_add(void *, s32);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern s32 sound_slot_is_playing_mp(void *, s32);
extern void light_remove(s32);
extern void sound_stop_mp(s32);
extern void player_moby_list_remove(void *, s32);
extern void moby_update_bounds(void *);
extern void moby_remove(void *);

/* Update of the class 0x10A9 deployable. It flies under gravity until it hits something (state
   0), joins its owner's list (1), grows to full size (2), then stays for a limited time (3 and
   4) before fading out and being removed (5); leaving the world removes it at once. Finally
   updates the moby's bounds at its current size. */
void deployable_10a9_update_mp(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *ratchet = *(u8 **)(pvars + 0x2C);
    V_00552920 prev;
    V_00552920 step;
    V_00552920 point;
    V_00552920 other;
    B_00552920 damage;
    f32 base_scale;
    s32 landed_on;
    s32 cnt;
    s32 sound_slot;
    u8 *sound;
    u8 *o2;

    switch (moby[0x20]) {
    case 0:
        prev = *(V_00552920 *)(moby + 0x10);
        vec_set_length(&step, pvars + 0x60, 0.2f);
        vec_add_ab(&step, &step, moby + 0x10);
        pvars[0x70] = gravity_step_magnetic(pvars + 0x60, &step, pvars, pvars[0x70], 0.0048f);
        vec_add_ab(moby + 0x10, pvars, moby + 0x10);
        if (*(f32 *)(moby + 0x10) < 2.0f || *(f32 *)(moby + 0x10) > 1021.0f ||
            *(f32 *)(moby + 0x14) < 2.0f || *(f32 *)(moby + 0x14) > 1021.0f ||
            *(f32 *)(moby + 0x18) < 2.0f || *(f32 *)(moby + 0x18) > 1021.0f) {
            goto cleanup;
        }
        landed_on = 0;
        if (++*(s32 *)(pvars + 0x14) >= 0x1A) {
            vec_sub_ab(&point, moby + 0x10, ratchet + 0xA0);
            if (hero_up_component_mp(ratchet, &point) < 0.5f) {
                vec_set_length(&point, ratchet + 0x40, -3.0f);
                vec_add_ab(&point, &point, &prev);
                if (coll_line(&prev, &point, 2, 0, 0) == 0) {
                    landed_on = -1;
                }
            }
        }
        if (landed_on == 0) {
            *(s32 *)(*(u8 **)(ratchet + 0x2524) + 0x98) = 0;
            landed_on = coll_line(&prev, moby + 0x10, 0x10, *(s32 *)(moby + 0xB8), 0);
            o2 = *(u8 **)(ratchet + 0x2524);
            *(s32 *)(o2 + 0x98) = *(s32 *)(*(u8 **)(o2 + 0x24) + 0x10);
            if (landed_on == 0) {
                goto state0_check;
            }
        }
        if (landed_on != -1) {
            *(vu0_v4 *)(moby + 0x10) = *(vu0_v4 *)coll_hit_point_mp;
            *(vu0_v4 *)(pvars + 0x50) = *(vu0_v4 *)coll_hit_point_mp;
        } else {
            *(V_00552920 *)(moby + 0x10) = prev;
            *(V_00552920 *)(pvars + 0x50) = prev;
        }
        vec_set_length(&point, pvars + 0x60, 0.1f);
        vec_add_ab(moby + 0x10, moby + 0x10, &point);
        *(s32 *)(pvars + 0x14) = 0;
        moby_set_state(moby, 1, -1);
        vec_set_length(moby + 0xE0, pvars + 0x60, 1.0f);
        *(V_00552920 *)(moby + 0xC0) = *(V_00552920 *)(*(u8 **)(ratchet + 0x2524) + 0xC0);
        vec3_cross(moby + 0xD0, moby + 0xC0, moby + 0xE0);
        vec3_cross(moby + 0xC0, moby + 0xE0, moby + 0xD0);
        vec_set_length(moby + 0xD0, moby + 0xD0, *(f32 *)(pvars + 0x18));
        vec_set_length(moby + 0xE0, moby + 0xE0, *(f32 *)(pvars + 0x1C));
        other = *(V_00552920 *)pvars;
        vec_scale(&other, &other, 3.0f);
        other.w = 5627.925f;
        damage_info_fill(&damage, moby, 0x10000, 5.0f, &other);
        damage.b[0x19] = 1;
        *(u16 *)(damage.b + 0x1A) = *(u16 *)(moby + 0xAA);
        damage.b[0x18] = 0;
        ball_damage(moby + 0x10, 0, 1.0f, moby, &damage);
    state0_check:
        point = *(V_00552920 *)(moby + 0x10);
        point.w = 2.0f;
        if (sphere_in_view_mp(&point, 0, 96.0f) < 0) {
            goto draw;
        }
        draw_callback_add(deployable_10a9_draw_flying_mp, moby);
        other = *(V_00552920 *)(moby + 0x10);
        deployable_10a9_trail_mp(moby, &other, &prev);
        goto draw;
    case 1:
        if (player_moby_list_full(*(s32 *)(ratchet + 0x2544)) == 0) {
            player_moby_list_add(moby, *(s32 *)(ratchet + 0x2544));
        }
        *(s32 *)(pvars + 0x44) = 0;
        *(s32 *)(pvars + 0x48) = 0;
        *(s32 *)(pvars + 0x4C) = 0;
        *(s32 *)(pvars + 0x34) = 0;
        *(s32 *)(pvars + 0x38) = 0;
        *(s32 *)(pvars + 0x3C) = 0;
        *(s32 *)(pvars + 0x40) = 0;
        moby_play_sound_mp(1, 0, moby);
        moby_set_state(moby, 2, -1);
        goto draw;
    case 2:
        if (*(f32 *)(moby + 0x10) < 2.0f || *(f32 *)(moby + 0x10) > 1021.0f ||
            *(f32 *)(moby + 0x14) < 2.0f || *(f32 *)(moby + 0x14) > 1021.0f ||
            *(f32 *)(moby + 0x18) < 2.0f || *(f32 *)(moby + 0x18) > 1021.0f) {
            goto cleanup;
        }
        if (*(f32 *)(pvars + 0x18) < 2.2f) {
            *(f32 *)(pvars + 0x18) = *(f32 *)(pvars + 0x18) + 0.02f;
        }
        if (*(f32 *)(pvars + 0x1C) < 1.2f) {
            *(f32 *)(pvars + 0x1C) = *(f32 *)(pvars + 0x1C) + 0.02f;
        }
        if (2.2f <= *(f32 *)(pvars + 0x18)) {
            if (1.2f <= *(f32 *)(pvars + 0x1C)) {
                moby_set_state(moby, 3, -1);
            }
        }
        vec_set_length(moby + 0xD0, moby + 0xD0, *(f32 *)(pvars + 0x18));
        vec_set_length(moby + 0xE0, moby + 0xE0, *(f32 *)(pvars + 0x1C));
        vec_set_length(&step, pvars + 0x60, 0.01f);
        vec_add_ab(moby + 0x10, moby + 0x10, &step);
        point = *(V_00552920 *)(moby + 0x10);
        point.w = 2.0f;
        if (sphere_in_view_mp(&point, 0, 96.0f) < 0) {
            goto draw;
        }
        draw_callback_add(deployable_10a9_draw_mp, moby);
        other = *(V_00552920 *)(moby + 0x10);
        deployable_10a9_trail_mp(moby, &other, &prev);
        goto draw;
    case 3:
        if (++*(s32 *)(pvars + 0x14) >= 0x5DD) {
            *(s32 *)(pvars + 0x14) = 0;
            moby_set_state(moby, 5, -1);
        }
        if (sound_slot_is_playing_mp(moby, *(s32 *)(pvars + 0x20)) == 0) {
            *(s32 *)(pvars + 0x20) = moby_play_sound_mp(0, 4, moby);
        }
        step = *(V_00552920 *)(moby + 0x10);
        step.w = 2.0f;
        if (sphere_in_view_mp(&step, 0, 96.0f) < 0) {
            goto draw;
        }
        draw_callback_add(deployable_10a9_draw_mp, moby);
        goto draw;
    case 4:
        if (++*(s32 *)(pvars + 0x14) >= 0x342) {
            *(s32 *)(pvars + 0x14) = 0;
            moby_set_state(moby, 5, -1);
        }
        if (timer_tick(pvars + 0x30) != 0) {
            moby_set_state(moby, 2, -1);
            *(s32 *)(pvars + 0x40) = 0;
            *(s32 *)(pvars + 0x30) = 0x19;
        }
        step = *(V_00552920 *)(moby + 0x10);
        step.w = 2.0f;
        if (sphere_in_view_mp(&step, 0, 96.0f) < 0) {
            goto draw;
        }
        draw_callback_add(deployable_10a9_draw_state4_mp, moby);
        goto draw;
    case 5:
        if (++*(s32 *)(pvars + 0x14) >= 0x12) {
        cleanup:
            if (*(s32 *)(pvars + 0x24) != -1) {
                light_remove(*(s32 *)(pvars + 0x24));
            }
            *(s32 *)(pvars + 0x24) = -1;
            sound_slot = *(s32 *)(pvars + 0x20);
            if (sound_slot != -1) {
                sound = mp_sound_state + (sound_slot << 7);
                if (*(u8 **)(sound + 0xDC) == moby && sound[0xD0] != 0) {
                    sound_stop_mp(sound_slot);
                }
            }
            *(s32 *)(pvars + 0x20) = -1;
            player_moby_list_remove(moby, *(s32 *)(ratchet + 0x2544));
            moby_remove(moby);
            return;
        }
        draw_callback_add(deployable_10a9_draw_dying_mp, moby);
        goto draw;
    default:
        goto draw;
    }
draw:
    base_scale = *(f32 *)(moby + 0x2C);
    *(f32 *)(moby + 0x2C) = *(f32 *)(pvars + 0x18) * base_scale;
    moby[0xA8] = 0xFF;
    *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
    moby_update_bounds(moby);
    *(f32 *)(moby + 0x2C) = base_scale;
    *(s32 *)(moby + 0x98) = 0;
}
/* localdecomp:end func_L39_00552920 */

/* localdecomp:start func_L39_00553148 */
extern f32 rand_range_mp(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 dist2_xy(void *, void *);
extern void fx_billboard(void *, s32, u32, s32, f32, f32, f32);
extern void holo_quad(void *, void *, s32, u32, f32, f32, f32, s32);
extern void holo_masked_strip(void *, void *, s32, s32, u32, f32, f32, f32, f32, f32, f32, s32);
extern u8 view_camera_mp[];
extern u32 deployable_10a9_billboard_colors[] __attribute__((section(".sdata")));
extern u32 deployable_10a9_core_quad_colors[] __attribute__((section(".sdata")));
extern u32 deployable_10a9_outer_quad_colors[] __attribute__((section(".sdata")));
extern u32 deployable_10a9_ring_quad_colors[] __attribute__((section(".sdata")));
extern u32 deployable_10a9_flat_strip_colors[] __attribute__((section(".sdata")));
extern u32 deployable_10a9_slow_strip_colors[] __attribute__((section(".sdata")));
extern u32 deployable_10a9_fast_strip_colors[] __attribute__((section(".sdata")));
extern s32 deployable_10a9_billboard_on;
__asm__(".extern D_L39_0024B158, 4");
extern s32 deployable_10a9_core_quad_on;
__asm__(".extern D_L39_0024B15C, 4");
extern s32 deployable_10a9_outer_quad_on;
__asm__(".extern D_L39_0024B160, 4");
extern s32 deployable_10a9_ring_quad_on;
__asm__(".extern D_L39_0024B164, 4");
extern s32 deployable_10a9_flat_strip_on;
__asm__(".extern D_L39_0024B168, 4");
extern s32 deployable_10a9_slow_strips_on;
__asm__(".extern D_L39_0024B16C, 4");
extern s32 deployable_10a9_fast_strips_on;
__asm__(".extern D_L39_0024B170, 4");
extern f32 deployable_10a9_near_fade_start;
__asm__(".extern D_L39_0024B174, 4");
extern f32 deployable_10a9_near_fade_end;
__asm__(".extern D_L39_0024B178, 4");
extern f32 deployable_10a9_far_fade_start;
__asm__(".extern D_L39_0024B17C, 4");
extern f32 deployable_10a9_far_fade_end;
__asm__(".extern D_L39_0024B180, 4");

/* Draw callback of the grown deployable: spins its layers at random rates and draws them in the
   owner team's colors, fading some in or out with the flat distance to the point at
   `view_camera_mp`. Each layer has its own on/off switch. */
void deployable_10a9_draw_mp(u8 *moby) {
    u8 state;
    u8 *pvars;
    f32 *q;
    f32 *p;
    s32 team;
    f32 distance;
    f32 r;
    f32 near_fade;
    f32 far_fade;

    if (moby != 0) {
        state = moby[0x20];
        if (state != 0xFE) {
            if (state == 0xFD) {
                return;
            }
            pvars = *(u8 **)(moby + 0x68);
            if (pvars != 0) {
                
                team = *(s32 *)(*(u8 **)(pvars + 0x2C) + 0x2548);
                *(f32 *)(pvars + 0x44) = angle_add(*(f32 *)(pvars + 0x44), rand_range_mp(-0.5f, -1.0f) * 0.017453292f);
                *(f32 *)(pvars + 0x34) = angle_add(*(f32 *)(pvars + 0x34), rand_range_mp(-1.0f, -2.0f) * 0.017453292f);
                *(f32 *)(pvars + 0x48) = angle_add(*(f32 *)(pvars + 0x48), rand_range_mp(-1.0f, -1.5f) * 0.017453292f);
                *(f32 *)(pvars + 0x38) = angle_add(*(f32 *)(pvars + 0x38), rand_range_mp(-1.5f, -2.5f) * 0.017453292f);
                *(f32 *)(pvars + 0x4C) = angle_add(*(f32 *)(pvars + 0x4C), rand_range_mp(-0.5f, -1.5f) * 0.017453292f);
                *(f32 *)(pvars + 0x3C) = angle_add(*(f32 *)(pvars + 0x3C), rand_range_mp(-0.5f, -1.5f) * 0.017453292f);
                distance = dist2_xy(moby + 0x10, view_camera_mp);
                r = distance < deployable_10a9_near_fade_end ? (distance - deployable_10a9_near_fade_start) / (deployable_10a9_near_fade_end - deployable_10a9_near_fade_start) : 1.0f;
                near_fade = r < 0.0f ? 0.0f : r;
                r = distance < deployable_10a9_far_fade_end ? (distance - deployable_10a9_far_fade_start) / (deployable_10a9_far_fade_end - deployable_10a9_far_fade_start) : 1.0f;
                far_fade = r < 0.0f ? 0.0f : r;
                if (deployable_10a9_billboard_on) {
                    fx_billboard(moby + 0x10, 0x39, deployable_10a9_billboard_colors[team], 1, 0.1875f, 0.0f, *(f32 *)(pvars + 0x34));
                    fx_billboard(moby + 0x10, 0x39, deployable_10a9_billboard_colors[team], 1, 0.1875f, 0.0f, -*(f32 *)(pvars + 0x3C));
                }
                if (deployable_10a9_core_quad_on) {
                    holo_quad(moby, moby + 0x10, 0xB, deployable_10a9_core_quad_colors[team], 0.22500001f, 0.01f, *(f32 *)(pvars + 0x38), 1);
                }
                if (far_fade > 0.25f && deployable_10a9_outer_quad_on) {
                    u32 color = deployable_10a9_outer_quad_colors[team];
                    if (far_fade != 1.0f) {
                        u8 alpha = (s32)((f32)(s32)(color >> 24) * far_fade);
                        alpha = alpha > 0x7F ? 0x7F : alpha;
                        color = (alpha << 24) | (color & 0xFFFFFF);
                    }
                    holo_quad(moby, moby + 0x10, 0xB, color, 1.0f, 0.01f, *(f32 *)(pvars + 0x38), 1);
                }
                if (far_fade > 0.0f && deployable_10a9_ring_quad_on) {
                    u32 color = deployable_10a9_ring_quad_colors[team];
                    if (far_fade != 1.0f) {
                        u8 alpha = (s32)((f32)(s32)(color >> 24) * far_fade);
                        alpha = alpha > 0x7F ? 0x7F : alpha;
                        color = (alpha << 24) | (color & 0xFFFFFF);
                    }
                    holo_quad(moby, moby + 0x10, 8, color, 1.1f, 0.01f, *(f32 *)(pvars + 0x38), 1);
                }
                if (deployable_10a9_flat_strip_on) {
                    f32 s = 1.0f - near_fade;
                    u32 color = deployable_10a9_flat_strip_colors[team];
                    if (s * 3.0f + 1.0f != 1.0f) {
                        u8 alpha = (s32)((f32)(s32)(color >> 24) * s * 3.0f + 1.0f);
                        alpha = alpha > 0x7F ? 0x7F : alpha;
                        color = (alpha << 24) | (color & 0xFFFFFF);
                    }
                    holo_masked_strip(moby, moby + 0x10, 0x43, 0x43, color, 1.0f, 1.0f, 1.0f, *(f32 *)(pvars + 0x44), *(f32 *)(pvars + 0x34), 0.0f, 0);
                }
                if (near_fade > 0.2f && deployable_10a9_slow_strips_on) {
                    u32 color = deployable_10a9_slow_strip_colors[team];
                    if (near_fade != 1.0f) {
                        u8 alpha = (s32)((f32)(s32)(color >> 24) * near_fade);
                        alpha = alpha > 0x7F ? 0x7F : alpha;
                        color = (alpha << 24) | (color & 0xFFFFFF);
                    }
                    holo_masked_strip(moby, moby + 0x10, 0x43, 0x43, color, 1.0f, 1.0f, 1.0f, *(f32 *)(pvars + 0x48), *(f32 *)(pvars + 0x38), 0.02f, 0);
                    holo_masked_strip(moby, moby + 0x10, 0x43, 0x43, color, 1.0f, 1.0f, 1.0f, *(f32 *)(pvars + 0x48), *(f32 *)(pvars + 0x38), -0.02f, 0);
                }
                if (deployable_10a9_fast_strips_on) {
                    holo_masked_strip(moby, moby + 0x10, 0x43, 0x43, deployable_10a9_fast_strip_colors[team], 1.0f, 1.0f, 1.0f, *(f32 *)(pvars + 0x4C), *(f32 *)(pvars + 0x3C), 0.04f, 0);
                    holo_masked_strip(moby, moby + 0x10, 0x43, 0x43, deployable_10a9_fast_strip_colors[team], 1.0f, 1.0f, 1.0f, *(f32 *)(pvars + 0x4C), *(f32 *)(pvars + 0x3C), -0.04f, 0);
                }
            }
        }
    }
}
/* localdecomp:end func_L39_00553148 */

/* localdecomp:start func_L39_005537B8 */
extern u32 deployable_10a9_core_quad_colors_005537B8[] __attribute__((section(".sdata")));
typedef struct Deployable10A9Pvars {
    u8 pad00[0x2C];
    u8 *p2C;
    u8 pad30[4];
    f32 f34;
    f32 f38;
    f32 f3C;
    f32 f40;
    f32 f44;
    f32 f48;
    f32 f4C;
} Deployable10A9Pvars;

__asm__(".extern D_L39_0024B158, 4");
__asm__(".extern D_L39_0024B15C, 4");
__asm__(".extern D_L39_0024B160, 4");
__asm__(".extern D_L39_0024B164, 4");
__asm__(".extern D_L39_0024B168, 4");
__asm__(".extern D_L39_0024B16C, 4");
__asm__(".extern D_L39_0024B170, 4");
/* Draw callback of the deployable in state 4: the same spinning team-colored layers with fixed
   colors for some, plus a ring that keeps growing up to 1.1. */
void deployable_10a9_draw_state4_mp(u8 *moby) {
    u8 state;
    Deployable10A9Pvars *pvars;
    s32 team;
    f32 ring_size;
    if (moby != 0) {
        state = moby[0x20];
        if (state != 0xFE) {
            if (state == 0xFD) {
                return;
            }
            pvars = *(Deployable10A9Pvars **)(moby + 0x68);
            if (pvars != 0) {
                team = *(s32 *)(pvars->p2C + 0x2548);
                pvars->f44 = angle_add(pvars->f44, rand_range_mp(-0.5f, -1.0f) * 0.017453292f);
                pvars->f34 = angle_add(pvars->f34, rand_range_mp(-1.0f, -2.0f) * 0.017453292f);
                pvars->f48 = angle_add(pvars->f48, rand_range_mp(-1.0f, -1.5f) * 0.017453292f);
                pvars->f38 = angle_add(pvars->f38, rand_range_mp(-1.5f, -2.5f) * 0.017453292f);
                pvars->f4C = angle_add(pvars->f4C, rand_range_mp(-0.5f, -1.5f) * 0.017453292f);
                pvars->f3C = angle_add(pvars->f3C, rand_range_mp(-0.5f, -1.5f) * 0.017453292f);
                if (deployable_10a9_billboard_on != 0) {
                    fx_billboard(moby + 0x10, 0x39, deployable_10a9_billboard_colors[team], 1, 0.2f, 0.0f, pvars->f34);
                    fx_billboard(moby + 0x10, 0x39, deployable_10a9_billboard_colors[team], 1, 0.2f, 0.0f, -pvars->f3C);
                }
                if (deployable_10a9_core_quad_on != 0) {
                    holo_quad(moby, moby + 0x10, 0xB, deployable_10a9_core_quad_colors_005537B8[team], 0.22500001f, 0.01f, pvars->f38, 1);
                }
                if (deployable_10a9_outer_quad_on != 0) {
                    holo_quad(moby, moby + 0x10, 0xB, 0x1510107F, 1.0f, 0.01f, pvars->f38, 1);
                }
                ring_size = pvars->f40;
                if (ring_size < 1.1f) {
                    u8 *p = moby + 0x10;
                    ring_size = ring_size + 0.05f;
                    pvars->f40 = ring_size;
                    if (deployable_10a9_ring_quad_on != 0) {
                        holo_quad(moby, p, 8, 0x25204080, ring_size, 0.01f, pvars->f38, 1);
                    }
                    holo_quad(moby, p, 8, 0xF204080, 1.1f, 0.01f, pvars->f38, 1);
                }
                if (deployable_10a9_flat_strip_on != 0) {
                    holo_masked_strip(moby, moby + 0x10, 0x43, 0x43, deployable_10a9_flat_strip_colors[team], 1.0f, 1.0f, 1.0f, pvars->f44, pvars->f34, 0.0f, 0);
                }
                if (deployable_10a9_slow_strips_on != 0) {
                    holo_masked_strip(moby, moby + 0x10, 0x43, 0x43, 0x2F204080, 1.0f, 1.0f, 1.0f, pvars->f48, pvars->f38, 0.02f, 0);
                    holo_masked_strip(moby, moby + 0x10, 0x43, 0x43, 0x2F204080, 1.0f, 1.0f, 1.0f, pvars->f48, pvars->f38, -0.02f, 0);
                }
                if (deployable_10a9_fast_strips_on != 0) {
                    holo_masked_strip(moby, moby + 0x10, 0x43, 0x43, deployable_10a9_fast_strip_colors[team], 1.0f, 1.0f, 1.0f, pvars->f4C, pvars->f3C, 0.04f, 0);
                    holo_masked_strip(moby, moby + 0x10, 0x43, 0x43, deployable_10a9_fast_strip_colors[team], 1.0f, 1.0f, 1.0f, pvars->f4C, pvars->f3C, -0.04f, 0);
                }
            }
        }
    }
}
/* localdecomp:end func_L39_005537B8 */

/* localdecomp:start func_L39_00553C30 */
__asm__(".extern D_L39_0024B158, 4");
__asm__(".extern D_L39_0024B15C, 4");
__asm__(".extern D_L39_0024B160, 4");
__asm__(".extern D_L39_0024B164, 4");
__asm__(".extern D_L39_0024B168, 4");
__asm__(".extern D_L39_0024B16C, 4");
__asm__(".extern D_L39_0024B170, 4");
__asm__(".extern D_L39_0024B174, 4");
__asm__(".extern D_L39_0024B178, 4");
__asm__(".extern D_L39_0024B17C, 4");
__asm__(".extern D_L39_0024B180, 4");
/* Draw callback of the dying deployable: the same layers with alpha falling as its death timer
   runs, and the moby's own alpha fading too. */
void deployable_10a9_draw_dying_mp(u8 *moby) {
    u8 state;
    u8 *pvars;
    s32 team;
    f32 distance;
    f32 r;
    f32 near_fade;
    f32 far_fade;

    if (moby != 0) {
        state = moby[0x20];
        if (state != 0xFE) {
            if (state == 0xFD) {
                return;
            }
            pvars = *(u8 **)(moby + 0x68);
            if (pvars != 0) {
                team = *(s32 *)(*(u8 **)(pvars + 0x2C) + 0x2548);
                *(f32 *)(pvars + 0x44) = angle_add(*(f32 *)(pvars + 0x44), rand_range_mp(-0.5f, -1.0f) * 0.017453292f);
                *(f32 *)(pvars + 0x34) = angle_add(*(f32 *)(pvars + 0x34), rand_range_mp(-1.0f, -2.0f) * 0.017453292f);
                *(f32 *)(pvars + 0x48) = angle_add(*(f32 *)(pvars + 0x48), rand_range_mp(-1.0f, -1.5f) * 0.017453292f);
                *(f32 *)(pvars + 0x38) = angle_add(*(f32 *)(pvars + 0x38), rand_range_mp(-1.5f, -2.5f) * 0.017453292f);
                *(f32 *)(pvars + 0x4C) = angle_add(*(f32 *)(pvars + 0x4C), rand_range_mp(-0.5f, -1.5f) * 0.017453292f);
                *(f32 *)(pvars + 0x3C) = angle_add(*(f32 *)(pvars + 0x3C), rand_range_mp(-0.5f, -1.5f) * 0.017453292f);
                distance = dist2_xy(moby + 0x10, view_camera_mp);
                r = distance < deployable_10a9_near_fade_end ? (distance - deployable_10a9_near_fade_start) / (deployable_10a9_near_fade_end - deployable_10a9_near_fade_start) : 1.0f;
                near_fade = r < 0.0f ? 0.0f : r;
                r = distance < deployable_10a9_far_fade_end ? (distance - deployable_10a9_far_fade_start) / (deployable_10a9_far_fade_end - deployable_10a9_far_fade_start) : 1.0f;
                far_fade = r < 0.0f ? 0.0f : r;
                if (deployable_10a9_billboard_on) {
                    u32 color = deployable_10a9_billboard_colors[team];
                    fx_billboard(moby + 0x10, 0x39, ((0x4F - *(s32 *)(pvars + 0x14) * 2) << 24) | (color & 0xFFFFFF), 1, 0.1875f, 0.0f, *(f32 *)(pvars + 0x34));
                    fx_billboard(moby + 0x10, 0x39, ((0x4F - *(s32 *)(pvars + 0x14) * 2) << 24) | (color & 0xFFFFFF), 1, 0.1875f, 0.0f, -*(f32 *)(pvars + 0x3C));
                }
                if (deployable_10a9_core_quad_on) {
                    holo_quad(moby, moby + 0x10, 0xB, ((0x3F - *(s32 *)(pvars + 0x14) * 2) << 24) | (deployable_10a9_core_quad_colors[team] & 0xFFFFFF), 0.22500001f, 0.01f, *(f32 *)(pvars + 0x38), 1);
                }
                if (far_fade > 0.25f && deployable_10a9_outer_quad_on) {
                    u32 color = deployable_10a9_outer_quad_colors[team];
                    if (far_fade != 1.0f) {
                        u8 alpha = (s32)((f32)(s32)(color >> 24) * far_fade);
                        alpha = alpha < 0x80 ? alpha : 0x7F;
                        color = (alpha << 24) | (color & 0xFFFFFF);
                    }
                    holo_quad(moby, moby + 0x10, 0xB, ((0x3F - *(s32 *)(pvars + 0x14) * 2) << 24) | (color & 0xFFFFFF), 1.0f, 0.01f, *(f32 *)(pvars + 0x38), 1);
                }
                if (far_fade > 0.0f && deployable_10a9_ring_quad_on) {
                    u32 color = deployable_10a9_ring_quad_colors[team];
                    if (far_fade != 1.0f) {
                        u8 alpha = (s32)((f32)(s32)(color >> 24) * far_fade);
                        alpha = alpha < 0x80 ? alpha : 0x7F;
                        color = (alpha << 24) | (color & 0xFFFFFF);
                    }
                    holo_quad(moby, moby + 0x10, 8, ((0x3F - *(s32 *)(pvars + 0x14) * 2) << 24) | (color & 0xFFFFFF), 1.1f, 0.01f, *(f32 *)(pvars + 0x38), 1);
                }
                if (deployable_10a9_flat_strip_on) {
                    holo_masked_strip(moby, moby + 0x10, 0x43, 0x43, ((0x3F - *(s32 *)(pvars + 0x14) * 2) << 24) | (deployable_10a9_flat_strip_colors[team] & 0xFFFFFF), 1.0f, 1.0f, 1.0f, *(f32 *)(pvars + 0x44), *(f32 *)(pvars + 0x34), 0.0f, 0);
                }
                if (near_fade > 0.2f && deployable_10a9_slow_strips_on) {
                    u32 color = deployable_10a9_slow_strip_colors[team];
                    if (near_fade != 1.0f) {
                        u8 alpha = (s32)((f32)(s32)(color >> 24) * near_fade);
                        alpha = alpha < 0x80 ? alpha : 0x7F;
                        color = (alpha << 24) | (color & 0xFFFFFF);
                    }
                    holo_masked_strip(moby, moby + 0x10, 0x43, 0x43, ((0x3F - *(s32 *)(pvars + 0x14) * 2) << 24) | (color & 0xFFFFFF), 1.0f, 1.0f, 1.0f, *(f32 *)(pvars + 0x48), *(f32 *)(pvars + 0x38), 0.02f, 0);
                    holo_masked_strip(moby, moby + 0x10, 0x43, 0x43, ((0x3F - *(s32 *)(pvars + 0x14) * 2) << 24) | (color & 0xFFFFFF), 1.0f, 1.0f, 1.0f, *(f32 *)(pvars + 0x48), *(f32 *)(pvars + 0x38), -0.02f, 0);
                }
                if (deployable_10a9_fast_strips_on) {
                    u32 color = deployable_10a9_fast_strip_colors[team];
                    holo_masked_strip(moby, moby + 0x10, 0x43, 0x43, ((0x3F - *(s32 *)(pvars + 0x14) * 2) << 24) | (color & 0xFFFFFF), 1.0f, 1.0f, 1.0f, *(f32 *)(pvars + 0x4C), *(f32 *)(pvars + 0x3C), 0.04f, 0);
                    holo_masked_strip(moby, moby + 0x10, 0x43, 0x43, ((0x3F - *(s32 *)(pvars + 0x14) * 2) << 24) | (color & 0xFFFFFF), 1.0f, 1.0f, 1.0f, *(f32 *)(pvars + 0x4C), *(f32 *)(pvars + 0x3C), -0.04f, 0);
                }
                moby[0x23] = 0x15 - *(s32 *)(pvars + 0x14);
            }
        }
    }
}
/* localdecomp:end func_L39_00553C30 */
