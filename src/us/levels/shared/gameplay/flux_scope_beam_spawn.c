#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/gameplay_types.h"
/* localdecomp:start func_L01_0037C818 */
#include "vu0.h"
extern FluxBeamRingSettings D_L01_002B3B40;
extern s32 D_L01_001DFBC0_0037C818;
extern s32 flux_scope_shot_state_frame_us;
extern s32 D_L01_001E1E10_0037C818;
extern u8 flux_rifle_weapon_row_us[];
extern u8 weapon_table_l01_us[];
extern f32 flux_scope_muzzle_offset_up_us __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DDBA0, 4");
extern f32 flux_scope_muzzle_offset_forward_us __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DDBA4, 4");
extern vu0_v4 camera_up_axis_us[];
extern u8 flux_scope_beam_start_us[8];
extern u8 flux_scope_beam_end_us[8];
extern s32 flux_scope_ring_timer_us;
extern f32 flux_scope_ring_scale_x_us;
extern f32 flux_scope_ring_scale_y_us;
/* Spawns a Flux Rifle beam (class 0x186F) at pos and returns it, or 0 if no moby is free. Both
   direction vectors are scaled in place; a scoped shot flies along alt_direction and starts its
   beam line from the camera instead of pos. */
struct Moby *flux_scope_beam_spawn_us(struct FluxOwner *owner, vu0_q *pos, vu0_q *dir, vu0_q *other, s32 a4, s32 a5, s32 alt, f32 scale)
{
    extern struct Moby *moby_spawn_us(s32, s32);
    extern void vec_scale_us(void *, void *, f32);
    extern void vec_set_length_us(void *, void *, f32);
    extern f32 rand_angle_us(void);
    extern void moby_sounds_stop(void *, s32);
    vu0_v4 v0, v1, from, to, delta;
    struct Moby *obj = moby_spawn_us(0x186F, 0x80);
    struct FluxScopeBeamVars *s;
    u8 *second;
    FluxBeamRingSettings *settings;
    s32 color;
    s32 count;
    f32 sc;
    vu0_v4 *camera;
    if (obj != 0) {
        obj->draw_dist = 255; obj->state = 0; obj->update_dist = 255;
        settings = &D_L01_002B3B40;
        s = obj->pvar;
        *(vu0_q *)&obj->position = *pos;
        *(vu0_q *)&s->unk_20 = *pos;
        second = &s->alt_velocity;
        vec_scale_us(dir, dir, 0.1f);
        vec_scale_us(other, other, 0.1f);
        *(vu0_q *)&s->unk_00 = *dir;
        *(vu0_q *)&s->alt_velocity = *other;
        s->damage_flags = a4;
        s->owner = owner;
        obj->parent = owner;
        s->spin_phase = rand_angle_us();
        s->damage = scale;
        s->age = 0;
        s->unk_44 = a5;
        s->scoped = alt;
        s->unk_4C = 0;
        D_L01_001E1E10_0037C818 = 1;
        flux_scope_shot_state_frame_us = D_L01_001DFBC0_0037C818;
        settings->color0 = 0xBFB0B0B0;
        {
            u8 *weapons = weapon_table_l01_us;
            u8 type = *(flux_rifle_weapon_row_us[0] * 240 + weapons + 1);
            color = 0xBFA0FFA0;
            if (type == 1) {
                color = 0xBFFFA0A0;
            }
            if (type == 2) {
                color = 0xBFFF8040;
            }
            if (type == 3) {
                color = 0xBFA0A0FF;
            }
            if (type >= 4) {
                color = 0xBFA0A0FF;
            }
        }
        settings->color1 = color;
        vec_set_length_us(s, s, 30.0f);
        vec_set_length_us(second, second, 30.0f);
        if (alt) {
            camera = camera_up_axis_us;
            vec_scale_us(&v0, camera, flux_scope_muzzle_offset_up_us);
            vec_scale_us(&v1, camera - 2, flux_scope_muzzle_offset_forward_us);
            vec_add_ba(&from, camera - 58, &v1);
            vec_add_ba(&from, &from, &v0);
            vec_set_length_us(&delta, second, 100.0f);
            count = 5;
            sc = 0.25f;
            vec_add_ab(&to, &from, &delta);
            D_L01_002B3B40.mode = 2;
            *(vu0_q *)flux_scope_beam_start_us = *(vu0_q *)&from;
            settings->count = count;
            settings->scale = sc;
        } else {
            vec_set_length_us(&delta, s, 100.0f);
            vec_add_ab(&to, pos, &delta);
            *(vu0_q *)flux_scope_beam_start_us = *pos;
            count = 10;
            sc = 0.75f;
            D_L01_002B3B40.mode = 4;
            settings->count = count;
            settings->scale = sc;
        }
        *(vu0_q *)flux_scope_beam_end_us = *(vu0_q *)&to;
        flux_scope_ring_timer_us = 20;
        flux_scope_ring_scale_y_us = 0.2f;
        flux_scope_ring_scale_x_us = 0.2f;
        obj->mode_flags = (obj->mode_flags | 0x41) & 0xEFFF;
        obj->collision = 0;
        moby_sounds_stop(obj, 1);
    }
    return obj;
}
/* localdecomp:end func_L01_0037C818 */
