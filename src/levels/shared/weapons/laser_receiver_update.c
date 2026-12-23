#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/weapons/laser_receiver_update.h"
#include "vu0.h"

__asm__(".extern D_001D545C, 16");
__asm__(".extern D_L04_001DD988, 8");

/* localdecomp:start func_L04_00379A18 */
extern s32 D_L04_001DD988[2];

/* For query kind 0, sets the count to 8 and returns the table at D_L04_001DD988; returns 0 for
   other kinds. */
s32 *func_L04_00379A18(s32 a0, s32 kind, s32 *out_count) {
    if (kind == 0) {
        *out_count = 8;
        return D_L04_001DD988;
    }
    return 0;
}
/* localdecomp:end func_L04_00379A18 */

/* localdecomp:start func_L04_00379A38 */
extern void laser_receiver_init(u8 *, u8 *);
extern s32 sphere_frustum_classify(void *, f32);
extern s32 moby_is_triggered(void *);
extern void draw_callback_add(void *, void *);
extern void laser_receiver_draw_lit(u8 *);
extern void laser_receiver_draw_unlit(u8 *);
extern s32 level_current;

/* Update for a laser receiver: initializes it, then each frame, while on screen, queues its lit
   glow if triggered, or its unlit glow unless its mount kind (+4) is 6. */
void laser_receiver_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 bounds;
    f32 radius;
    if (*(u16 *)(moby + 0x34) & 0x80) {
        return;
    }
    switch (moby[0x20]) {
    case 0:
        laser_receiver_init(moby, pvars);
        break;
    case 1:
        *(vu0_q *)&bounds = *(vu0_q *)(moby + 0x10);
        bounds.w = 4.0f;
        radius = 40.0f;
        if (level_current == 11) {
            radius = 255.0f;
        }
        if (sphere_frustum_classify(&bounds, radius) != -1) {
            if (moby_is_triggered(moby) != 0) {
                draw_callback_add(laser_receiver_draw_lit, moby);
            } else if (*(s32 *)(pvars + 4) != 6) {
                draw_callback_add(laser_receiver_draw_unlit, moby);
            }
        }
        break;
    }
}
/* localdecomp:end func_L04_00379A38 */

/* localdecomp:start func_L04_00379B28 */
extern u8 *laser_receiver_mount_spawn(u8 *);
extern u8 *laser_receiver_second_mount_spawn(u8 *);
extern u8 *laser_receiver_body_spawn(u8 *);
extern void moby_sounds_stop(void *, s32);

/* Initializes a laser receiver: sets its draw distance and spawns the matching body piece (one
   of two kinds of mount, or a plain one). Mount kind 6 hides both and turns off collision; kind
   5 hides the body. */
void laser_receiver_init(u8 *moby, u8 *pvars) {
    u8 *body;
    s32 t;
    if (level_current == 11) {
        moby[0x30] = 0xFF;
        *(s16 *)(moby + 0x32) = 0xFF;
    } else {
        moby[0x30] = 0x28;
        *(s16 *)(moby + 0x32) = 0x28;
    }
    *(s32 *)pvars = 0;
    moby[0x20] = 1;
    body = 0;
    t = *(s32 *)(pvars + 4);
    if (t != -1 || *(s32 *)(pvars + 8) != t) {
        if (t != 0) {
            body = laser_receiver_mount_spawn(moby);
        } else if (*(s32 *)(pvars + 8) != 0) {
            body = laser_receiver_second_mount_spawn(moby);
        } else {
            body = laser_receiver_body_spawn(moby);
        }
    }
    if (*(s32 *)(pvars + 4) == 6) {
        *(s32 *)(body + 0x98) = 0;
        *(u16 *)(body + 0x34) = (*(u16 *)(body + 0x34) | 0x41) & 0xEFFF;
        moby_sounds_stop(body, 1);
        *(s32 *)(moby + 0x98) = 0;
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        moby_sounds_stop(moby, 1);
    }
    if (*(s32 *)(pvars + 4) == 5) {
        *(u16 *)(body + 0x34) |= 0x41;
    }
    *(u16 *)(moby + 0x34) |= 0x41;
}
/* localdecomp:end func_L04_00379B28 */

/* localdecomp:start func_L04_00379C68 */
/* Returns how far in front of the receiver its beam point lies: 0.5 for a mounted receiver, 0.25
   otherwise. */
f32 laser_receiver_point_offset(void *moby) {
    s32 mount_a;
    void *pvars;

    pvars = *(void **)((u8 *)moby + 0x68);
    mount_a = *(s32 *)((u8 *)pvars + 4);
    if (((mount_a != -1) || ((*(s32 *)((u8 *)pvars + 8)) != mount_a)) && ((mount_a != 0) || ((*(s32 *)((u8 *)pvars + 8)) != 0))) {
        return 0.5f;
    }
    return 0.25f;
}
/* localdecomp:end func_L04_00379C68 */

/* localdecomp:start func_L04_00379CC0 */
extern f32 laser_receiver_point_offset(void *arg0);
extern void vec_scale(void *, void *, f32);

/* Writes the point on the receiver that a beam should hit: its position moved forward by the
   point offset. */
void laser_receiver_get_point(u8 *moby, void *point) {
    f32 offset = laser_receiver_point_offset(moby);
    vec_scale(point, moby + 0xC0, offset);
    vec_add_ba(point, point, moby + 0x10);
}
/* localdecomp:end func_L04_00379CC0 */

/* localdecomp:start func_L04_00379D10 */
extern s32 level_current;
extern u8 camera_transform_marcadia[];
extern f32 laser_receiver_point_offset(void *arg0);
extern f32 vec_distance_squared(void *, void *);
extern s32 colour_lerp(s32, s32, f32);
extern void packet_set_gs_register(s32, unsigned long);
extern f32 rand_angle(void);
extern f32 rand_range_signed(f32, f32);
extern void vec_scale(void *, void *, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 rand_range(f32, f32);
extern void fx_beam(void *, void *, s32, s32, f32, f32, f32, u32, u32, u32, u32);
extern void fx_billboard(void *, s32, u32, s32, f32, f32, f32);

/* Draw callback for a lit receiver: five short random sparks and a glow at its beam point, faded
   out with distance from the camera. Mount kind 6 gets a much larger glow. */
void laser_receiver_draw_lit(u8 *moby) {
    vu0_v4 start;
    vu0_v4 end;
    vu0_v4 scaled_axis;
    s32 *pvars = *(s32 **)(moby + 0x68);
    f32 offset, camera_dist_sq, fade, angle, radius, size;
    s32 glow_color, color;
    s32 i;

    offset = laser_receiver_point_offset(moby);
    camera_dist_sq = vec_distance_squared(camera_transform_marcadia, moby + 0x10);
    if (level_current == 11) {
        if (camera_dist_sq > 65025.0f) {
            return;
        }
        if (camera_dist_sq > 46225.0f) {
            fade = (sqrt_asm(camera_dist_sq) - 215.0f) * 0.025f;
            color = colour_lerp(0x7FD00250, 0x7F000000, fade);
            glow_color = colour_lerp(0xD03050, 0, fade);
        } else {
            fade = 0.0f;
            color = 0x7FD00250;
            glow_color = 0xD03050;
        }
    } else {
        if (camera_dist_sq > 1600.0f) {
            return;
        }
        if (camera_dist_sq > 1024.0f) {
            fade = (sqrt_asm(camera_dist_sq) - 32.0f) * 0.125f;
            color = colour_lerp(0x7FD00250, 0x7F000000, fade);
            glow_color = colour_lerp(0xD03050, 0, fade);
        } else {
            fade = 0.0f;
            color = 0x7FD00250;
            glow_color = 0xD03050;
        }
    }
    packet_set_gs_register(0x47, 0x53001);
    for (i = 0; i < 5; i++) {
        angle = rand_angle();
        radius = rand_range_signed(0.35f, 0.5f);
        vec_scale(&scaled_axis, moby + 0xC0, offset);
        vec_add_ab(&start, &scaled_axis, moby + 0x10);
        vec_scale(&scaled_axis, moby + 0xD0, fast_cos(angle) * radius * 0.25f);
        vec_add_ab(&start, &scaled_axis, &start);
        vec_scale(&scaled_axis, moby + 0xE0, fast_sin(angle) * radius * 0.25f);
        vec_add_ab(&start, &scaled_axis, &start);
        vec_scale(&scaled_axis, moby + 0xC0, rand_range(2.0f, 3.5f));
        vec_add_ab(&end, &scaled_axis, &start);
        vec_scale(&scaled_axis, moby + 0xD0, fast_cos(angle) * radius);
        vec_add_ab(&end, &scaled_axis, &end);
        vec_scale(&scaled_axis, moby + 0xE0, fast_sin(angle) * radius);
        vec_add_ab(&end, &scaled_axis, &end);
        fx_beam(&start, &end, 0x2B, 1, rand_range(0.1f, 0.2f), 3.5f, 0.0f, color, color, glow_color, glow_color);
    }
    vec_scale(&start, moby + 0xC0, offset);
    vec_add_ba(&start, &start, moby + 0x10);
    color = colour_lerp(0xF0FF6070, 0xF0000000, fade);
    if (pvars[1] == 6) {
        size = rand_range(3.9f, 4.3f);
        fx_billboard(&start, 0x31, color, 1, size, 1.5f, rand_angle());
    } else {
        size = rand_range(0.6f, 0.9f);
        fx_billboard(&start, 0x31, color, 1, size, 0.5f, rand_angle());
    }
}
/* localdecomp:end func_L04_00379D10 */

/* localdecomp:start func_L04_0037A190 */
/* Draw callback for an unlit receiver: three shorter random sparks and a small flickering glow
   at its beam point, faded out with distance from the camera. */
void laser_receiver_draw_unlit(u8 *moby) {
    vu0_v4 start;
    vu0_v4 end;
    vu0_v4 scaled_axis;
    f32 offset, camera_dist_sq, fade, angle, radius, size;
    s32 glow_color, color;
    s32 i;

    offset = laser_receiver_point_offset(moby);
    camera_dist_sq = vec_distance_squared(camera_transform_marcadia, moby + 0x10);
    if (level_current == 11) {
        if (camera_dist_sq > 10200.0f) {
            return;
        }
        if (camera_dist_sq > 46225.0f) {
            fade = (sqrt_asm(camera_dist_sq) - 215.0f) * 0.025f;
            color = colour_lerp(0x7FC00000, 0x7F000000, fade);
            glow_color = colour_lerp(0xD00000, 0, fade);
        } else {
            fade = 0.0f;
            color = 0x7FC00000;
            glow_color = 0xD00000;
        }
    } else {
        if (camera_dist_sq > 1600.0f) {
            return;
        }
        if (camera_dist_sq > 1024.0f) {
            fade = (sqrt_asm(camera_dist_sq) - 32.0f) * 0.125f;
            color = colour_lerp(0x7FC00000, 0x7F000000, fade);
            glow_color = colour_lerp(0xD00000, 0, fade);
        } else {
            fade = 0.0f;
            color = 0x7FC00000;
            glow_color = 0xD00000;
        }
    }
    packet_set_gs_register(0x47, 0x53001);
    for (i = 0; i < 3; i++) {
        angle = rand_angle();
        radius = rand_range_signed(0.35f, 0.5f);
        vec_scale(&scaled_axis, moby + 0xC0, offset);
        vec_add_ab(&start, &scaled_axis, moby + 0x10);
        vec_scale(&scaled_axis, moby + 0xD0, fast_cos(angle) * radius * 0.25f);
        vec_add_ab(&start, &scaled_axis, &start);
        vec_scale(&scaled_axis, moby + 0xE0, fast_sin(angle) * radius * 0.25f);
        vec_add_ab(&start, &scaled_axis, &start);
        vec_scale(&scaled_axis, moby + 0xC0, rand_range(1.0f, 1.5f));
        vec_add_ab(&end, &scaled_axis, &start);
        vec_scale(&scaled_axis, moby + 0xD0, fast_cos(angle) * radius);
        vec_add_ab(&end, &scaled_axis, &end);
        vec_scale(&scaled_axis, moby + 0xE0, fast_sin(angle) * radius);
        vec_add_ab(&end, &scaled_axis, &end);
        fx_beam(&start, &end, 0x2B, 1, rand_range(0.1f, 0.2f), 3.5f, 0.0f, color, color, glow_color, glow_color);
    }
    vec_scale(&start, moby + 0xC0, offset);
    vec_add_ab(&start, &start, moby + 0x10);
    color = colour_lerp(colour_lerp(0x7FFF2020, 0x50FF2020, rand_range(0.0f, 1.0f)), 0x50000000, fade);
    size = rand_range(0.5f, 0.8f);
    fx_billboard(&start, 0x31, color, 1, size, 0.3f, rand_angle());
}
/* localdecomp:end func_L04_0037A190 */

/* localdecomp:start func_L04_0037A5B8 */
typedef struct {
    u8 pad[0x68];
    s32 *w68;
} LaserReceiverMoby;

extern void moby_set_triggered(LaserReceiverMoby *, s32);

/* Lights or unlights a receiver on behalf of a source: stores the source in its pvars and sets
   its triggered bit to `on`. Turning off is ignored unless the same source lit it. */
void laser_receiver_set_lit(LaserReceiverMoby *receiver, s32 source, s32 on) {
    s32 *pvars = receiver->w68;
    if (pvars == 0) return;
    if (on == 0 && *pvars != source) return;
    *pvars = source;
    moby_set_triggered(receiver, on);
}
/* localdecomp:end func_L04_0037A5B8 */
