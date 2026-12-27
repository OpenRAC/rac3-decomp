#include "common.h"
#include "structs/enemy.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/hud_sprite_draw.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/globals_render.h"
#include "structs/render_types.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void colour_lerp(s32, s32, f32);
/* --- end of declarations from other files --- */

/* declarations of 382780.c's earlier functions (tools/port_from_us.py) */
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
void copy_qwords(void *, void *, s32);
extern struct CameraViews camera_views[];
extern void angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
s32 func_00381C88(void *, s32, s32, s32);
extern void vec_set_length(s32 a, s32 b, f32 x);
extern f32 camera_track_damping, camera_track_stiffness, camera_track_state32_stiffness;
extern f32 approach_float(f32 *, f32, f32);
extern void copy_qwords();
extern s32 screen_center_x, screen_center_y, screen_offset_x_00385400, screen_offset_y_00385400;
extern f32 vec_distance(void *, void *);
extern void world_to_screen(f32 *, void *);
extern long fx_tex0(s32);

/* localdecomp:start func_00385778 */
extern void hud_sprite(f32, f32, f32, f32, f32, s32, s32, long, s32, s32, s32, s32, f32, f32);
/*
 * Draws one queued HUD sprite record at screen position (x, y). Its mode selects several copies
 * stepped in rotation (0), four mirrored quadrants around the point (1), or one sprite anchored at
 * its middle (2).
 */
void reticle_marker_draw(HudSprite *sprite, f32 x, f32 y) {
    long tex;
    f32 w, h, angle;
    f32 down_step[4], across_step[4];
    s32 i;
    if (sprite == 0) return;
    w = sprite->unk_38;
    h = sprite->unk_3C;
    tex = fx_tex0(sprite->texture_id);
    angle = sprite->angle;
    switch (sprite->state) {
    case 0:
        for (i = 0; i < sprite->unk_26; i++) {
            hud_sprite(x, y, w * sprite->unk_10, h * sprite->unk_10, angle, 0x3F, 0x3F, tex, 0xFFFFF3, sprite->color, 0, 0, 0.0f, 0.0f);
            angle = ((f32 (*)(f32, f32))angle_add)(angle, sprite->unk_28);
        }
        break;
    case 1:
        down_step[0] = h * fast_sin(angle) * sprite->unk_10;
        down_step[1] = h * fast_cos(angle) * sprite->unk_10;
        across_step[0] = w * fast_cos(angle) * sprite->unk_10;
        across_step[1] = -w * fast_sin(angle) * sprite->unk_10;
        hud_sprite(x, y, w * sprite->unk_10, h * sprite->unk_10, angle, 0x3F, 0x3F, tex, 0xFFFFF3, sprite->color, 0, 0, 0.0f, 0.0f);
        hud_sprite(x + across_step[0], y + across_step[1], w * sprite->unk_10, h * sprite->unk_10, angle, 0x3F, 0x3F, tex, 0xFFFFF3, sprite->color, 1, 0, 0.0f, 0.0f);
        hud_sprite(x - down_step[0], y - down_step[1], w * sprite->unk_10, h * sprite->unk_10, angle, 0x3F, 0x3F, tex, 0xFFFFF3, sprite->color, 0, 1, 0.0f, 0.0f);
        hud_sprite(x + across_step[0] - down_step[0], y + across_step[1] - down_step[1], w * sprite->unk_10, h * sprite->unk_10, angle, 0x3F, 0x3F, tex, 0xFFFFF3, sprite->color, 1, 1, 0.0f, 0.0f);
        break;
    case 2:
        hud_sprite(x, y, w * sprite->unk_10, h * sprite->unk_10, angle, 0x3F, 0x3F, tex, 0xFFFFF3, sprite->color, 0, 0, 0.5f, 0.5f);
        break;
    }
}
/* localdecomp:end func_00385778 */

extern struct Hero hero;
extern f32 reticle_size_scale, reticle_size_max, reticle_size_min, reticle_fade_speed, reticle_outer_ring_angle, reticle_spin_speed, reticle_gauge_ref_health, reticle_gauge_arc_scale;
extern s32 reticle_ring_colours, reticle_ring_faded_colours;
extern f32 reticle_ring_start_scales;
extern s32 reticle_gauge_texture, reticle_gauge_outer_colour_0, reticle_gauge_outer_colour_1, reticle_gauge_outer_colour_2, reticle_gauge_outer_colour_3, reticle_gauge_inner_scale, reticle_gauge_outer_scale, reticle_gauge_back_colour, reticle_gauge_fill_colour;
extern s32 screen_offset_x_00385A98, screen_offset_y_00385A98;
extern struct DamageRecord *moby_damage_record(u8 *);
extern f32 fast_atan2(f32, f32);
extern void hud_arc(s32, s32, s32, s32, s32 *, s32 *, s32, s32, f32, f32);
/* localdecomp:start func_00385A98 */
__asm__(".extern D_001D57C8, 4");
__asm__(".extern D_001D57CC, 4");
__asm__(".extern D_001D57D0, 4");
__asm__(".extern D_001D57D4, 4");
__asm__(".extern D_001D57D8, 4");
__asm__(".extern D_001D57E8, 4");
__asm__(".extern D_001D57F8, 4");
__asm__(".extern D_001D5804, 4");
__asm__(".extern D_001D5808, 4");
__asm__(".extern D_001D580C, 4");
__asm__(".extern D_001D5810, 4");
__asm__(".extern D_001D5814, 4");
__asm__(".extern D_001D5818, 4");
__asm__(".extern D_001D581C, 4");
__asm__(".extern D_001D5820, 4");
__asm__(".extern D_001D5824, 4");
__asm__(".extern D_001D5828, 4");
__asm__(".extern D_001D582C, 4");
__asm__(".extern D_001D5830, 4");
__asm__(".extern D_001D5834, 4");
/* Draws the targeting reticle on the hero's current target: three spinning, four-part rings that
   fade in and out as the target changes, sized by camera distance. If the target has a health
   record, also draws an arc gauge showing how much of its maximum remains, probably. */
void lock_reticle(void) {
    f32 scr[4];
    f32 pos[2];
    vu0_v4 v;
    s32 rgb4[4];
    s32 clr2[4];
    struct Moby *target;
    struct DamageRecord *target_info;
    f32 max_health, health, radius, size;
    s32 i;
    if (hero.lockon_target == 0 && hero.reticle_fade == 0.0f) return;
    if (hero.lockon_target != hero.reticle_target) {
        approach_float(&hero.reticle_fade, 0.0f, reticle_fade_speed * 0.020000001f);
        if (hero.reticle_fade <= 0.0f) hero.reticle_target = hero.lockon_target;
    } else if (hero.lockon_target != 0 && hero.reticle_fade < 1.0f) {
        approach_float(&hero.reticle_fade, 1.0f, reticle_fade_speed * 0.020000001f);
        hero.reticle_spin = ((f32 (*)(f32, f32))angle_add)(hero.reticle_spin, reticle_spin_speed * 0.017453292f * 0.020000001f);
    }
    hero.reticle_spin = ((f32 (*)(f32, f32))angle_add)(hero.reticle_spin, reticle_spin_speed * 0.017453292f * 0.020000001f);
    target = hero.reticle_target;
    if (target == 0) return;
    if (hero.reticle_fade == 0.0f) return;
    health = 0.0f;
    target_info = moby_damage_record(target);
    max_health = health;
    if (target_info != 0) {
        vu0_q qa, qb;
        vec_set_length((s32)&v, (s32)(&target->matrix[2]), target_info->aim_height);
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(v));
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(target->position));
        __asm__("vadd.xyz %0, %0, %1" : "+j"(qa) : "j"(qb));
        __asm__("sqc2 %1, %0" : "=m"(v) : "j"(qa));
        max_health = (f32)target_info->max_health;
        health = target_info->health;
    } else {
        v = target->position;
    }
    radius = 0.75f;
    world_to_screen(scr, &v);
    pos[0] = (scr[0] - (f32)screen_offset_x_00385A98) * 0.0625f;
    pos[1] = (scr[1] - (f32)screen_offset_y_00385A98) * 0.0625f;
    if (target_info != 0) radius = target_info->aim_height;
    if (radius > 2.0f) radius = 2.0f;
    size = fast_atan2(vec_distance(camera_views, &target->position), radius) * reticle_size_scale;
    if (size > reticle_size_max) size = reticle_size_max;
    else if (size < reticle_size_min) size = reticle_size_min;
    for (i = 0; i < 3; i++) {
        f32 ring_angle, ring_size;
        long tex;
        s32 rgba;
        switch (i) {
        case 0: ring_angle = hero.reticle_spin; break;
        case 1: ring_angle = -hero.reticle_spin; break;
        case 2: default: ring_angle = reticle_outer_ring_angle * 0.017453292f; break;
        }
        tex = fx_tex0(i + 0x33);
        rgba = ((s32 (*)(s32, s32, f32))colour_lerp)((&reticle_ring_faded_colours)[i], (&reticle_ring_colours)[i], hero.reticle_fade);
        ring_size = (((&reticle_ring_start_scales)[i] - 1.0f) * (1.0f - hero.reticle_fade) + 1.0f) * size;
        hud_sprite(pos[0], pos[1], ring_size, ring_size, ring_angle, 0x40, 0x40, tex, 0xFFFFF3, rgba, 0, 0, 0.0f, 0.0f);
        hud_sprite(pos[0], pos[1], ring_size, ring_size, ((f32 (*)(f32, f32))angle_add)(ring_angle, 1.5707964f), 0x40, 0x40, tex, 0xFFFFF3, rgba, 0, 0, 0.0f, 0.0f);
        hud_sprite(pos[0], pos[1], ring_size, ring_size, ((f32 (*)(f32, f32))angle_add)(ring_angle, 3.1415927f), 0x40, 0x40, tex, 0xFFFFF3, rgba, 0, 0, 0.0f, 0.0f);
        hud_sprite(pos[0], pos[1], ring_size, ring_size, angle_sub(ring_angle, 1.5707964f), 0x40, 0x40, tex, 0xFFFFF3, rgba, 0, 0, 0.0f, 0.0f);
    }
    if (max_health != 0.0f) {
        long x, y;
        f32 arc_half;
        f32 health_end;
        s32 rgba;
        clr2[0] = reticle_gauge_outer_colour_0;
        clr2[1] = reticle_gauge_outer_colour_1;
        clr2[2] = reticle_gauge_outer_colour_2;
        clr2[3] = reticle_gauge_outer_colour_3;
        rgba = ((s32 (*)(s32, s32, f32))colour_lerp)(reticle_gauge_back_colour & 0xFFFFFF, reticle_gauge_back_colour, hero.reticle_fade);
        rgb4[3] = rgba;
        rgb4[2] = rgba;
        rgb4[1] = rgba;
        rgb4[0] = rgba;
        x = (s32)scr[0];
        y = (s32)scr[1];
        arc_half = reticle_gauge_arc_scale * fast_atan2(reticle_gauge_ref_health, max_health);
        hud_arc(x, y, (s32)(size * (f32)reticle_gauge_inner_scale), (s32)(size * (f32)reticle_gauge_outer_scale), rgb4, clr2, reticle_gauge_texture, 0x10, arc_half, -arc_half);
        rgba = ((s32 (*)(s32, s32, f32))colour_lerp)(reticle_gauge_fill_colour & 0xFFFFFF, reticle_gauge_fill_colour, hero.reticle_fade);
        rgb4[3] = rgba;
        rgb4[2] = rgba;
        rgb4[1] = rgba;
        rgb4[0] = rgba;
        health_end = arc_half - (arc_half + arc_half) * (health / max_health);
        hud_arc(x, y, (s32)(size * (f32)reticle_gauge_inner_scale), (s32)(size * (f32)reticle_gauge_outer_scale), rgb4, clr2, reticle_gauge_texture, 0x10, arc_half, health_end);
    }
}
/* localdecomp:end func_00385A98 */
