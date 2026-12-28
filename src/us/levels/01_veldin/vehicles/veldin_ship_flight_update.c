#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"
#include "structs/vehicles_types.h"

/*
 * NTSC-U version of `veldin_ship_flight_update`. Constants changed from PAL to NTSC-U: 0.72 ->
 * 0.6; 0.02 -> 0.0166667; 0.00502655 -> 0.00349066; 0.251327 -> 0.20944.
 */
/* localdecomp:start func_L01_0032A998 */
#include "vu0.h"
extern u8 veldin_ship_flight_running_us;
__asm__(".extern D_L01_001DCE60, 1");
extern struct { f32 x, y; } D_L01_001E0EF0;
__asm__(".extern D_L01_001E0EF0, 16");
extern f32 D_L01_001E0EF8[1];
extern s32 D_L01_001D6694_0032A998;
extern f32 screen_fade_level_us;
extern u8 *D_L01_001EA9D4[];
extern VeldinShipFlightUpdateView *D_0016C580;
extern struct MapPathTable *map_path_table_veldin_us[];
extern void moby_remove_us(void *);
extern void *moby_spawn_us(s32, s32);
extern void moby_follow_parent(void *, void *);
extern void create_ship_parts_us(void *);
extern f32 fast_atan2_us(f32, f32);
extern void mat3_from_euler_vu0_us(void *, void *);
extern void init_particle_pool_us(void *);
extern s32 moby_state_entered(void *);
extern void music_Pause(s32);
extern void moby_play_sound_us(s32, s32, void *);
extern void camera_flythrough_start(void *);
extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern f32 angle_add_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern void draw_callback2_add(void *, void *);
extern void ship_sequence_ship_draw(void);
extern f32 vec_distance_xy_us(void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern void angle_approach(void *, void *, f32, f32, f32, f32, s32);
extern f32 vec_length_xy_us(void *);
extern void moby_update_bounds_us(void *);
extern void ship_parts_follow(u8 *);
extern s32 camera_flythrough_finished(void *);
extern void class_sounds_stop(s32, void *);
extern void ship_parts_remove_us(void);
extern void game_mode_push_us(s32, s32, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);

/* Steps the moby's state machine: spawns a child moby that follows a stored point path, starts a
 * camera flythrough and sounds, then removes the child and the moby when the flythrough ends. */
void veldin_ship_flight_update_us(struct Moby *m) {
    ShipFlightVars *p = m->pvar;
    switch (m->state) {
    case 0:
    case 1: {
        struct MapPathTable *b;
        m->update_dist = 0xFF;
        if (veldin_ship_flight_running_us != 0) {
            moby_remove_us(m);
            return;
        }
        veldin_ship_flight_running_us = 1;
        p->child = moby_spawn_us(0xD54, 0x80);
        moby_follow_parent(p->child, m);
        create_ship_parts_us(p->child);
        p->child->draw_dist = 0x28F;
        b = map_path_table_veldin_us[p->map_path_index];
        p->child->position = b->pts[0];
        p->child->rotation.z = fast_atan2_us(b->x.x - m->position.x, b->x.y - m->position.y);
        mat3_from_euler_vu0_us(p->child->matrix, &p->child->rotation.x);
        p->counter = 1;
        init_particle_pool_us(D_L01_001EA9D4[0] + 0xF0000);
        moby_set_state(m, 2, -1);
        break;
    }
    case 2: {
        struct MapPathTable *b;
        f32 a, y, cy;
        vu0_v4 d;
        if (D_L01_001D6694_0032A998 != 0) break;
        if (moby_state_entered(m)) {
            music_Pause(0);
            moby_play_sound_us(0, 0x35, m);
            moby_play_sound_us(1, 4, m);
            camera_flythrough_start(p->unk_00);
            screen_fade_level_us = 1.5f;
        }
        message_slot_show(0, 5, 0, 1, 0, 0, 0);
        if (D_0016C580 != 0) D_0016C580->unk_34 |= 1;
        a = angle_add_us(p->child->rotation.z, 3.1415927f);
        y = p->child->rotation.y;
        cy = fast_cos_us(y);
        D_L01_001E0EF0.x = fast_cos_us(a) * cy * 0.600000024f;
        D_L01_001E0EF0.y = fast_sin_us(a) * cy * 0.600000024f;
        D_L01_001E0EF8[0] = fast_sin_us(y) * 0.600000024f;
        p->child->behavior = 0xFF;
        draw_callback2_add(ship_sequence_ship_draw, p->child);
        b = map_path_table_veldin_us[p->map_path_index];
        if (vec_distance_xy_us(&p->child->position, &b->pts[p->counter]) < 0.75f) p->counter++;
        if (b->count - 1 < p->counter) p->counter = b->count - 1;
        vec_sub_ba(&d, &b->pts[p->counter], &p->child->position);
        vec_set_length_us(&d, &d, p->unk_0C * NTSC_FRAME_TIME);
        vec_add_ba(&p->child->position, &p->child->position, &d);
        {
            f32 *r = &p->child->rotation.z;
            f32 t = fast_atan2_us(d.x, d.y);
            angle_approach(r, &p->unk_14, t, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME, 0);
        }
        {
            f32 *r = &p->child->rotation.y;
            f32 t = -fast_atan2_us(vec_length_xy_us(&d), d.z);
            angle_approach(r, &p->unk_18, t, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME, 0);
        }
        moby_update_bounds_us(p->child);
        ship_parts_follow((u8 *)p->child);
        if (++m->state_time >= 0xB && camera_flythrough_finished(p->unk_00)) {
            class_sounds_stop(0, m);
            class_sounds_stop(1, m);
            moby_remove_us(p->child);
            p->child = 0;
            ship_parts_remove_us();
            moby_set_state(m, 3, -1);
        }
        break;
    }
    case 3:
        message_slot_show(0, 5, 0, 1, 0, 0, 0);
        if (D_0016C580 != 0) D_0016C580->unk_34 &= ~1;
        screen_fade_level_us = 1.5f;
        game_mode_push_us(6, 1, 3, 0, 0);
        moby_set_state(m, 4, -1);
        break;
    case 4:
        moby_remove_us(m);
        break;
    }
    if (p->child != 0) m->position = p->child->position;
}
/* localdecomp:end func_L01_0032A998 */
