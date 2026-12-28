#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_collision.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/shared_collision_records.h"
#include "structs/globals_system.h"
#include "structs/collision_types.h"

/* NTSC-U version of `loose_object_update`: 60 Hz constants (1/3600, 0.7/60). */
/* localdecomp:start func_L01_003BCD58 */
extern f32 loose_object_gravity_scale_us;
extern f32 loose_object_fade_frames_us;
__asm__(".extern D_L01_001DEBC0, 4");
__asm__(".extern D_L01_001DEBC4, 4");
extern s32 hero_moby[];
extern struct CollResolvedPosition coll_resolved_position_us;
extern vu0_v4 coll_hit_point_us_l01;
extern f32 angle_add_us(f32, f32);
extern void offset_down_gravity_us(void *, void *, void *, f32);
extern s32 coll_sphere_push(void *, s32, s32, f32);
extern f32 vec3_dot_us(void *, void *);
extern void vec_reflect(void *, void *, void *);
extern void vec_scale_us(void *, void *, f32);
extern s32 coll_line_us(void *, void *, s32, struct Moby *, s32);
extern f32 vec_length_us(void *);
extern s32 timer_tick_us(void *);
extern s32 moby_state_entered(struct Moby *);
extern void moby_carry_pose(struct Moby *, struct Moby *, void *, void *, void *, void *);
extern void moby_set_state(struct Moby *, s32, s32);
extern s32 func_L01_00444F38_003BCD58(s32, s32, f32);
extern void moby_remove_us(struct Moby *);
/* Update of a loose object thrown into the world. State 0 flies it under gravity, spinning and
   bouncing, until it is slow enough to rest (state 1) or its timer runs out or it leaves the
   level; state 1 keeps it on the ground or moving platform below; state 2 also fades it out and
   then removes it. */
void loose_object_update_us(struct Moby *m) {
    AgentProbeVector a, b;
    struct LooseObjectVars *p = m->pvar;
    f32 *velocity;
    u8 *pos;
    u8 *ground_pos;
    u8 *normal;
    f32 fade;
    s32 one = 1;
    struct LooseObjectHit *hit;
    struct Moby *object;
    switch (m->state) {
    case 0:
        pos = &m->position;
        a.q = *(vu0_q *)pos;
        velocity = (f32 *)(p->unk_20);
        m->rotation.z = angle_add_us(m->rotation.z, p->angle);
        vec_add_ab(pos, pos, velocity);
        offset_down_gravity_us(pos, velocity, velocity, loose_object_gravity_scale_us * 0.00027777778f);
        if (coll_sphere_push(pos, 4, hero_moby[0], 0.07f)) {
            *(vu0_q *)pos = coll_resolved_position_us.position;
            normal = (u8 *)&coll_resolved_position_us.normal;
            if (vec3_dot_us(velocity, normal) < 0.0f) {
                vec_reflect(velocity, velocity, normal);
                vec_scale_us(velocity, velocity, 0.15f);
            }
            goto speed_check;
        } else if (coll_line_us(&a, pos, 2, 0, 0)) {
            *(vu0_q *)pos = *(vu0_q *)&coll_hit_point_us_l01;
            vec_reflect(velocity, velocity, (u8 *)&coll_hit_point_us_l01 + 0x20);
            vec_scale_us(velocity, velocity, 0.15f);
speed_check:
            if (vec_length_us(velocity) < 0.011666667f) {
                m->state = one;
                break;
            }
        }
        if (timer_tick_us(p) || m->position.x < 2.0f || m->position.x > 1021.0f ||
            m->position.y < 2.0f || m->position.y > 1021.0f ||
            m->position.z < 2.0f) goto destroy;
        if (m->position.z > 1021.0f) {
        } else {
            break;
        }
        goto destroy;
    case 1:
        if (moby_state_entered(m)) {
            a.q = *(vu0_q *)&m->position;
            a.f[2] += 1.0f;
            b.q = a.q;
            b.f[2] = 0.0f;
            if (coll_line_us(&a, &b, 0, m, 0)) m->position.z = coll_hit_point_us_l01.z + 0.057f;
        } else {
            ground_pos = &m->position;
            a.q = *(vu0_q *)ground_pos;
            a.f[2] += 1.0f;
            b.q = a.q;
            b.f[2] = 0.0f;
            if (coll_line_us(&a, &b, 0, m, 0)) {
                /* The collision record starts 0x20 bytes before its position vector. */
                hit = (u8 *)&coll_hit_point_us_l01 - 0x20;
                object = hit->platform;
                if (object != 0) moby_carry_pose(m, object, ground_pos, &m->rotation, ground_pos, &m->rotation);
                else m->position.z = hit->unk_28 + 0.057f;
            }
        }
        if (m->behavior == 1) moby_set_state(m, 2, -1);
        break;
    case 2:
        if (moby_state_entered(m)) m->mode_flags |= 0x2800;
        ground_pos = &m->position;
        a.q = *(vu0_q *)ground_pos;
        a.f[2] += 1.0f;
        b.q = a.q;
        b.f[2] = 0.0f;
        if (coll_line_us(&a, &b, 0, m, 0)) {
            hit = (u8 *)&coll_hit_point_us_l01 - 0x20;
            object = hit->platform;
            if (object != 0) moby_carry_pose(m, object, ground_pos, &m->rotation, ground_pos, &m->rotation);
            else m->position.z = hit->unk_28 + 0.057f;
        }
        fade = (f32)m->state_time / loose_object_fade_frames_us;
        fade = 1.0f < fade ? 1.0f : fade;
        m->opacity = func_L01_00444F38_003BCD58(128, 0, fade);
        if (m->opacity < 2) {
destroy:
            moby_remove_us(m);
            return;
        }
        break;
    }
    (m->state_time)++;
}
/* localdecomp:end func_L01_003BCD58 */
