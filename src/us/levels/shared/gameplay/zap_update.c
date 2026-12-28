#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"
#include "structs/shared_gameplay_records.h"
#include "common.h"
#include "structs/particle.h"

typedef struct {
    /* 0x00 */ s16 h[4];
} ZapStrandTimers;
extern ZapStrandTimers zap_path_rebuild_timers_us[];
#include "vu0.h"
#include "structs/moby.h"

/* localdecomp:start func_L05_003BB658 */

extern void moby_point_position_us(void *, s32, void *);
extern void gravity_direction_us(void *, void *, s32);
extern void vec_set_length_us(void *, void *, f32);
extern f32 fast_atan2_us(f32, f32);
extern f32 rand_range_us(f32, f32);
extern void vec_rotate_axis_us(void *, void *, void *, f32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern void vec_scale_us(void *, void *, f32);
extern u8 *moby_damage_record_us(void *);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern s32 ball_damage_us(void *, s32, void *, void *, f32);
/* called with three arguments here; its definition below takes one */
extern void zap_impact_smoke_us();
extern s32 timer_tick_us(void *);
extern void moby_remove_us(void *);
extern struct Particle *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern void draw_callback_add(void *, void *);
extern void zap_draw_us();

extern struct Moby *hero_moby[];
extern void zap_paths_update_us(u8 *);
extern s32 zap_lifetime_frames_daxx_us;
__asm__(".extern D_L05_001DEB20, 4");
extern f32 zap_curve_start_handle_drop_daxx_us;
__asm__(".extern D_L05_001DEB24, 4");
extern vu0_v4 collision_hit_point_us[];
extern u8 particle_texture_lists_l05_us[];
extern u8 D_L05_001D66B0[8];
__asm__(".extern D_L05_001D66B0, 16");

/* Update for a zap: keeps its start on the owner's joint, on its first frame traces to the target
   and damages what it hits, then sparks and draws until its time runs out or it leaves the world.
   */
void zap_update_us(struct Moby *m) {
    vu0_v4 p0, p10, p20, p30, hit, dir;
    struct { u8 pad[0x18]; u8 a18; u8 a19; u16 type; u8 pad1C[0x14]; } damage;
    struct ZapVars *v = m->pvar;
    f32 angle;
    s32 i;
    struct Particle *part;
    struct ZapTbl *tbl;

    moby_point_position_us(m->parent, v->joint, &p0);
    m->position = p0;
    gravity_direction_us(&m->position, &p10, 1);
    p20 = m->position;
    vec_sub_ba(&p30, &v->unk_30, &m->position);
    vec_set_length_us(&p30, &p30, 1.0f);
    angle = fast_atan2_us(v->unk_30.x - (*hero_moby)->position.x, v->unk_30.y - (*hero_moby)->position.y);
    if (angle < DEG_TO_RAD(90.0f)) {
        angle = rand_range_us(0.0f, -DEG_TO_RAD(45.0f));
    } else {
        angle = rand_range_us(0.0f, DEG_TO_RAD(45.0f));
    }
    *(vu0_q *)&v->unk_40 = *(vu0_q *)&m->position;
    v->unk_40.z -= zap_curve_start_handle_drop_daxx_us;
    vec_sub_ba(&v->unk_40, &v->unk_40, &m->position);
    vec_rotate_axis_us(&v->unk_40, &v->unk_40, &p30, angle);
    vec_add_ab(&v->unk_40, &m->position, &v->unk_40);
    switch (m->state) {
    case 0:
        if (m->parent->oclass != 0x1BF6) {
            if (coll_line_us(&m->position, &v->unk_30, 2, m->parent, 0)) {
                *(vu0_q *)&v->unk_30 = *(vu0_q *)collision_hit_point_us;
            }
            if (coll_line_us(&m->position, &v->unk_30, 0, m->parent, 0)) {
                f32 scale;
                struct ZapOther *other;
                *(vu0_q *)&hit = *(vu0_q *)collision_hit_point_us;
                vec_sub_ba(&dir, &v->unk_30, &m->position);
                vec_set_length_us(&dir, &dir, 1.0f);
                vec_scale_us(&dir, &dir, 1.0f);
                dir.w = 5627.9248046875f;
                scale = 1.0f;
                other = moby_damage_record_us(m->parent);
                if (other) {
                    scale = (f32)other->scale;
                }
                damage_info_fill(&damage, m, 1, scale, &dir);
                damage.a18 = 1;
                damage.a19 = 1;
                damage.type = m->oclass;
                ball_damage_us(&hit, 0, m, &damage, 0.25f);
                other = *(u8 **)((u8 *)collision_hit_point_us - 8);
                if (!other) {
                    zap_impact_smoke_us(&hit, 15, m);
                } else if (other->unk_98) {
                    zap_impact_smoke_us(&hit, 10, m);
                }
                m->state = 1;
                v->timer = zap_lifetime_frames_daxx_us;
                if (m->parent->oclass == 0x1BF6) {
                    v->timer <<= 3;
                }
            } else {
                m->state = 1;
                v->timer = zap_lifetime_frames_daxx_us;
                if (m->parent->oclass == 0x1BF6) {
                    v->timer <<= 3;
                }
            }
        } else {
            m->state = 1;
            v->timer = zap_lifetime_frames_daxx_us;
            if (m->parent->oclass == 0x1BF6) {
                v->timer <<= 3;
            }
        }
        break;
    case 1:
        if (timer_tick_us(&v->timer)) {
            v->unk_0C = 0;
            zap_path_rebuild_timers_us[v->unk_60].h[0] = 0;
            moby_remove_us(m);
            return;
        }
        tbl = particle_texture_lists_l05_us;
        for (i = 9; i >= 0; i--) {
            f32 size = rand_range_us(0.15f, 0.25f) * 210000.0f;
            /* both outcomes are the same colour (the sibling `zap_draw_us` picks two); the test leaves no
             * code, but the two-way set keeps the constant in $s0 across both spawner calls */
            u32 col = 0x1010FF;
            if (m->parent->oclass == 0x1BF6) {
                col = 0x1010FF;
            }
            part = particle_spawn_flame(&m->position, D_L05_001D66B0, 2, col, 2, 127, 16, size, size, 0.0f, 0);
            if (part) {
                part->texture = *(u8 *)tbl->unk_64;
            }
            part = particle_spawn_flame(&m->position, D_L05_001D66B0, 2, col, -1, 127, 16, size, size, 0.0f, 0);
            if (part) {
                part->texture = *(u8 *)tbl->unk_1A0;
            }
        }
        if (v->timer >= 6) {
            zap_paths_update_us((u8 *)m);
        }
        draw_callback_add(zap_draw_us, m);
        break;
    }
    if (m->position.x < 2.0f || m->position.x > 1021.0f || m->position.y < 2.0f || m->position.y > 1021.0f || m->position.z < 2.0f || m->position.z > 1021.0f) {
        zap_path_rebuild_timers_us[v->unk_60].h[0] = 0;
        moby_remove_us(m);
    }
}
/* localdecomp:end func_L05_003BB658 */
