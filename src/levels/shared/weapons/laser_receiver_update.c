#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/weapons/laser_receiver_update.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "structs/shared_audio_records.h"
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
extern void laser_receiver_init(struct Moby *, struct LaserReceiver2Vars *);
extern s32 sphere_frustum_classify(void *, f32);
extern s32 moby_is_triggered(void *);
extern void draw_callback_add(void *, void *);
extern void laser_receiver_draw_lit(struct Moby *);
extern void laser_receiver_draw_unlit(struct Moby *);
extern s32 level_current;

/* Update for a laser receiver: initializes it, then each frame, while on screen, queues its lit
   glow if triggered, or its unlit glow unless its mount kind (+4) is 6. */
void laser_receiver_update(struct Moby *moby) {
    struct LaserReceiver2Vars *pvars = moby->pvar;
    vu0_v4 bounds;
    f32 radius;
    if (moby->mode_flags & 0x80) {
        return;
    }
    switch (moby->state) {
    case 0:
        laser_receiver_init(moby, pvars);
        break;
    case 1:
        bounds = moby->position;
        bounds.w = 4.0f;
        radius = 40.0f;
        if (level_current == 11) {
            radius = 255.0f;
        }
        if (sphere_frustum_classify(&bounds, radius) != -1) {
            if (moby_is_triggered(moby) != 0) {
                draw_callback_add(laser_receiver_draw_lit, moby);
            } else if (pvars->mount_a != 6) {
                draw_callback_add(laser_receiver_draw_unlit, moby);
            }
        }
        break;
    }
}
/* localdecomp:end func_L04_00379A38 */

/* localdecomp:start func_L04_00379B28 */
extern struct OrbitBossRecord *laser_receiver_mount_spawn(struct Moby *);
extern struct OrbitBossRecord *laser_receiver_second_mount_spawn(struct Moby *);
extern struct OrbitBossRecord *laser_receiver_body_spawn(struct Moby *);
extern void moby_sounds_stop(void *, s32);

/* Initializes a laser receiver: sets its draw distance and spawns the matching body piece (one
   of two kinds of mount, or a plain one). Mount kind 6 hides both and turns off collision; kind
   5 hides the body. */
void laser_receiver_init(struct Moby *moby, struct LaserReceiver2Vars *pvars) {
    struct OrbitBossRecord *body;
    s32 t;
    if (level_current == 11) {
        moby->update_dist = 0xFF;
        moby->draw_dist = 0xFF;
    } else {
        moby->update_dist = 0x28;
        moby->draw_dist = 0x28;
    }
    pvars->unk_00 = 0;
    moby->state = 1;
    body = 0;
    t = pvars->mount_a;
    if (t != -1 || pvars->unk_08 != t) {
        if (t != 0) {
            body = laser_receiver_mount_spawn(moby);
        } else if (pvars->unk_08 != 0) {
            body = laser_receiver_second_mount_spawn(moby);
        } else {
            body = laser_receiver_body_spawn(moby);
        }
    }
    if (pvars->mount_a == 6) {
        body->collision = 0;
        body->mode_flags = (body->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(body, 1);
        moby->collision = 0;
        moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(moby, 1);
    }
    if (pvars->mount_a == 5) {
        body->mode_flags |= 0x41;
    }
    moby->mode_flags |= 0x41;
}
/* localdecomp:end func_L04_00379B28 */

/* localdecomp:start func_L04_00379C68 */
/* Returns how far in front of the receiver its beam point lies: 0.5 for a mounted receiver, 0.25
   otherwise. */
f32 laser_receiver_point_offset(struct Moby *moby) {
    s32 mount_a;
    struct LaserReceiver2Vars *pvars;

    pvars = moby->pvar;
    mount_a = pvars->mount_a;
    if (((mount_a != -1) || ((pvars->unk_08) != mount_a)) && ((mount_a != 0) || ((pvars->unk_08) != 0))) {
        return 0.5f;
    }
    return 0.25f;
}
/* localdecomp:end func_L04_00379C68 */

/* localdecomp:start func_L04_00379CC0 */
extern f32 laser_receiver_point_offset(struct Moby *arg0);
extern void vec_scale(void *, void *, f32);

/* Writes the point on the receiver that a beam should hit: its position moved forward by the
   point offset. */
void laser_receiver_get_point(struct Moby *moby, void *point) {
    f32 offset = laser_receiver_point_offset(moby);
    vec_scale(point, moby->matrix, offset);
    vec_add_ba(point, point, &moby->position);
}
/* localdecomp:end func_L04_00379CC0 */

/* localdecomp:start func_L04_00379D10 */
extern u8 camera_transform_marcadia[];
extern f32 vec_distance_squared(void *, void *);
extern s32 colour_lerp(s32, s32, f32);
extern void packet_set_gs_register(s32, unsigned long);
extern f32 rand_angle(void);
extern f32 rand_range_signed(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 rand_range(f32, f32);
extern void fx_beam(void *, void *, s32, s32, f32, f32, f32, u32, u32, u32, u32);
extern void fx_billboard(void *, s32, u32, s32, f32, f32, f32);

/* Draw callback for a lit receiver: five short random sparks and a glow at its beam point, faded
   out with distance from the camera. Mount kind 6 gets a much larger glow. */
void laser_receiver_draw_lit(struct Moby *moby) {
    vu0_v4 start;
    vu0_v4 end;
    vu0_v4 scaled_axis;
    struct LaserReceiver2Vars *pvars = moby->pvar;
    f32 offset, camera_dist_sq, fade, angle, radius, size;
    s32 glow_color, color;
    s32 i;

    offset = laser_receiver_point_offset(moby);
    camera_dist_sq = vec_distance_squared(camera_transform_marcadia, &moby->position);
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
        vec_scale(&scaled_axis, moby->matrix, offset);
        vec_add_ab(&start, &scaled_axis, &moby->position);
        vec_scale(&scaled_axis, &moby->matrix[1], fast_cos(angle) * radius * 0.25f);
        vec_add_ab(&start, &scaled_axis, &start);
        vec_scale(&scaled_axis, &moby->matrix[2], fast_sin(angle) * radius * 0.25f);
        vec_add_ab(&start, &scaled_axis, &start);
        vec_scale(&scaled_axis, moby->matrix, rand_range(2.0f, 3.5f));
        vec_add_ab(&end, &scaled_axis, &start);
        vec_scale(&scaled_axis, &moby->matrix[1], fast_cos(angle) * radius);
        vec_add_ab(&end, &scaled_axis, &end);
        vec_scale(&scaled_axis, &moby->matrix[2], fast_sin(angle) * radius);
        vec_add_ab(&end, &scaled_axis, &end);
        fx_beam(&start, &end, 0x2B, 1, rand_range(0.1f, 0.2f), 3.5f, 0.0f, color, color, glow_color, glow_color);
    }
    vec_scale(&start, moby->matrix, offset);
    vec_add_ba(&start, &start, &moby->position);
    color = colour_lerp(0xF0FF6070, 0xF0000000, fade);
    if (pvars->mount_a == 6) {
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
void laser_receiver_draw_unlit(struct Moby *moby) {
    vu0_v4 start;
    vu0_v4 end;
    vu0_v4 scaled_axis;
    f32 offset, camera_dist_sq, fade, angle, radius, size;
    s32 glow_color, color;
    s32 i;

    offset = laser_receiver_point_offset(moby);
    camera_dist_sq = vec_distance_squared(camera_transform_marcadia, &moby->position);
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
        vec_scale(&scaled_axis, moby->matrix, offset);
        vec_add_ab(&start, &scaled_axis, &moby->position);
        vec_scale(&scaled_axis, &moby->matrix[1], fast_cos(angle) * radius * 0.25f);
        vec_add_ab(&start, &scaled_axis, &start);
        vec_scale(&scaled_axis, &moby->matrix[2], fast_sin(angle) * radius * 0.25f);
        vec_add_ab(&start, &scaled_axis, &start);
        vec_scale(&scaled_axis, moby->matrix, rand_range(1.0f, 1.5f));
        vec_add_ab(&end, &scaled_axis, &start);
        vec_scale(&scaled_axis, &moby->matrix[1], fast_cos(angle) * radius);
        vec_add_ab(&end, &scaled_axis, &end);
        vec_scale(&scaled_axis, &moby->matrix[2], fast_sin(angle) * radius);
        vec_add_ab(&end, &scaled_axis, &end);
        fx_beam(&start, &end, 0x2B, 1, rand_range(0.1f, 0.2f), 3.5f, 0.0f, color, color, glow_color, glow_color);
    }
    vec_scale(&start, moby->matrix, offset);
    vec_add_ab(&start, &start, &moby->position);
    color = colour_lerp(colour_lerp(0x7FFF2020, 0x50FF2020, rand_range(0.0f, 1.0f)), 0x50000000, fade);
    size = rand_range(0.5f, 0.8f);
    fx_billboard(&start, 0x31, color, 1, size, 0.3f, rand_angle());
}
/* localdecomp:end func_L04_0037A190 */

/* localdecomp:start func_L04_0037A5B8 */

extern void moby_set_triggered(struct Moby *, s32);

/* Lights or unlights a receiver on behalf of a source: stores the source in its pvars and sets
   its triggered bit to `on`. Turning off is ignored unless the same source lit it. */
void laser_receiver_set_lit(struct Moby *receiver, s32 source, s32 on) {
    struct LaserReceiverVars *pvars = receiver->pvar;
    if (pvars == 0) return;
    if (on == 0 && *(s32 *)pvars != source) return;
    *(s32 *)pvars = source;
    moby_set_triggered(receiver, on);
}
/* localdecomp:end func_L04_0037A5B8 */
