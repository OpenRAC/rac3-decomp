#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"
#include "structs/globals_vehicles.h"

/* localdecomp:start func_L02_00307298 */
#include "vu0.h"
extern struct Hero hero_us;
extern struct MapPathTable *map_path_table_florana_us[];
extern f32 water_ambusher_grab_offset_us;
__asm__(".extern D_L02_001DC534, 4");
extern struct CameraView camera_view_florana_us;
extern u8 camera_setting_us[];
extern s32 level_current_us;
__asm__(".extern D_001D545C, 16");
extern void moby_remove_us(void *);
extern s32 rand_below_us(s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern void vec_set_length_us(void *, void *, f32);
extern f32 vec_distance_us(void *, void *);
extern s32 timer_tick_us(void *);
extern s32 point_in_cuboid_us(void *, s32, s32);
extern f32 angle_add_us(f32, f32);
extern void mat3_from_euler_vu0_us(void *, void *);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void water_ambusher_splash_spawn_us(void *, void *);
extern void hero_teleport(void *, void *, s32, s32);
extern void camera_scripted_set(s32, void *, void *, s32, s32, s32);
extern s32 point_in_polygon_xy(void *, void *, s32);
extern s32 moby_state_entered(void *);
extern void hero_death_done_us(void);

/* Update of a creature that probably lurks in water: it wanders under its path points, leaps up
   when the hero is at its height, takes hold of him, and drags him under, ending in his death. */
void water_ambusher_update_us(struct Moby *m) {
    Vec4f v0, v1, v2;
    WaterAmbusherVars *p = m->pvar;
    switch (m->state) {
    case 0:
        if (p->instant) {
            p->damage.look_distance = 15;
            p->damage.look_height = 12;
            m->state = 2;
            m->update_dist = 255;
            m->mode_flags |= 1;
            p->base_z = m->position.z;
            p->wait = 30;
        } else {
            if (p->path == -1) { moby_remove_us(m); break; }
            p->index = rand_below_us(map_path_table_florana_us[p->path]->count);
            p->timer = 600;
            if (m->cur_seq != 1) moby_anim_blend_us(m, 1, 0, 10);
            m->position.z = map_path_table_florana_us[p->path]->pts[0].z - water_ambusher_grab_offset_us;
            p->start_z = m->position.z;
            m->state = 1;
        }
        break;
    case 1:
        *(vu0_q *)&v0 = *(vu0_q *)&((struct Vec4f *)&map_path_table_florana_us[p->path]->pts)[p->index];
        angle_approach(&m->rotation.z, fast_atan2_us(v0.x - m->position.x, v0.y - m->position.y), &p->rate, DEG_TO_RAD(3.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(3.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(180.0f) * NTSC_FRAME_TIME, 0);
        vec_set_length_us(&v1, &m->matrix[0], 0.050000004f);
        vec_add_ab(&m->position, &m->position, &v1);
        if (vec_distance_us(&m->position, &v0) < 3.0f || timer_tick_us(&p->timer)) {
            s32 k = rand_below_us(map_path_table_florana_us[p->path]->count);
            p->index = (p->index + k) % map_path_table_florana_us[p->path]->count;
            p->timer = 600;
        }
        break;
    case 2:
        timer_tick_us(&p->wait);
        if (fabs_asm(hero_us.water_height - p->base_z) < 0.8f && hero_us.state_type == 18 && !point_in_cuboid_us(&hero_us.pos, (s32)p->area, 0)) {
            if (p->wait) break;
            m->rotation.y = -DEG_TO_RAD(89.0f);
            m->rotation.z = angle_add_us(camera_view_florana_us.pos150.z, DEG_TO_RAD(90.0f));
            mat3_from_euler_vu0_us(&m->matrix[0], &m->rotation);
            *(vu0_q *)&m->position = *(vu0_q *)&hero_us.pos;
            vec_set_length_us(&v0, &m->matrix[2], water_ambusher_grab_offset_us);
            vec_sub_ab(&m->position, &m->position, &v0);
            p->speed = 0.13333334f;
            m->mode_flags &= 0xfffe;
            moby_play_sound_us(1, 0, m);
            if (m->cur_seq != 2) moby_anim_blend_us(m, 2, 10, 5);
            m->state = 3;
            *(vu0_q *)&v1 = *(vu0_q *)&hero_us.pos;
            v1.z = hero_us.water_height;
            water_ambusher_splash_spawn_us(m, &v1);
            hero_teleport(&hero_us.pos, &hero_us.rot, 49, 0);
            hero_us.look_cam_ready = 1;
            if (!camera_setting_us[0]) camera_scripted_set(0, &*(Vec4f *)&camera_view_florana_us.x, &camera_view_florana_us.pos150, 0, 0, 0);
        } else if (hero_us.state != 18 && hero_us.ground_frames) {
            if (p->path != -1 && point_in_polygon_xy(&hero_us.pos, &map_path_table_florana_us[p->path]->pts[0], map_path_table_florana_us[p->path]->count)) p->wait = p->long_wait;
            else p->wait = p->short_wait;
        }
        break;
    case 3:
        if (moby_state_entered(m)) moby_play_sound_us(1, 0, m);
        qzero(&hero_us.intended_vel);
        qzero(&hero_us.vel);
        qzero(&hero_us.resolved_velocity);
        qzero(&hero_us.vertical_velocity);
        hero_us.no_cap_timer = 3;
        hero_us.look_cam_ready = 1;
        m->position.z += p->speed;
        if (level_current_us != 9) p->speed -= 0.0027777778f;
        else p->speed -= 0.0055555557f;
        if (p->speed < 0.033333335f) {
            vec_set_length_us(&v0, &m->matrix[2], water_ambusher_grab_offset_us);
            angle_approach(&m->rotation.y, DEG_TO_RAD(89.0f), &p->rate, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(1440.0f) * NTSC_FRAME_TIME, 0);
            mat3_from_euler_vu0_us(&m->matrix[0], &m->rotation);
            vec_set_length_us(&v1, &m->matrix[2], water_ambusher_grab_offset_us);
            vec_sub_ba(&v2, &v1, &v0);
            vec_sub_ab(&m->position, &m->position, &v2);
        }
        if (p->speed < 0 && m->position.z < hero_us.water_height) {
            *(vu0_q *)&v0 = *(vu0_q *)&hero_us.pos;
            v0.z = hero_us.water_height;
            water_ambusher_splash_spawn_us(m, &v0);
        }
        if (p->speed < 0 && m->position.z < p->base_z) hero_death_done_us();
        if ((m->anim_flags & 2) && m->cur_seq != 1) moby_anim_blend_us(m, 1, 0, 10);
        break;
    }
}
/* localdecomp:end func_L02_00307298 */
