#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"
#include "pvars/holostar_studios_clank.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/hero.h"
#include "structs/math_types.h"


/* localdecomp:start func_L23_003A5890 */
extern u16 **shrub_groups_holostar_us;
__asm__(".extern D_L23_001D676C, 16");
extern u8 *shrub_instances_holostar_us;
__asm__(".extern D_L23_001DFF88, 16");
extern u8 *shrub_matrices_holostar_us;
__asm__(".extern D_L23_001DFF90, 16");
extern struct Moby *holostar_boss_moby;
extern s32 frame_counter_holostar;
extern struct Hero hero_us;
extern void breakable_shrubs_draw(u8 *);
extern f32 dist2_xy(void *, void *);
extern f32 fast_atan2_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 angle_add_us(f32, f32);
extern f32 rand_range_us(f32, f32);
extern s32 rand_int_us(s32, s32);
extern s32 colour_lerp_us(s32, s32, f32);
extern s32 level_l01_sound_play(s32, s32, void *, s32);
extern s32 particle_spawn_three_phase_us(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern void draw_callback2_add(void (*)(u8 *), struct Moby *);
extern void explosion_at_point(u8 *, f32);
extern void breakable_shrubs_init(struct Moby *);
extern u8 *shrub_debris_spawn_us(u8 *, u8 *, vu0_q *);

/* Update of a pair of destructible shrub groups. Every third frame it checks one group against
   the hero and the moby in `holostar_boss_moby`: shrubs of the first that are touched explode and
   are rewritten with a new rotation and size; shrubs of the second are marked and replaced by a
   thrown moby with a burst of particles. */
void breakable_shrubs_update_us(struct Moby *self)
{
    struct BreakableShrubsVars *v = self->pvar;
    ShrubInstance *e;
    ShrubMatrix *m;
    f32 scale;
    s32 i;

    if (self->state == 0) {
        breakable_shrubs_init(self);
    } else if (self->state == 2) {
        return;
    }
    if (v->group_db6 >= 0 && frame_counter_holostar % 3 == 1) {
        u16 *p =  shrub_groups_holostar_us[v->group_db6];
        while (p != 0 && ((s16)p[-1] >= 0 || p == shrub_groups_holostar_us[v->group_db6])) {
            e = (ShrubInstance *)(shrub_instances_holostar_us + ((*p & 0x7FFF) << 5));
            if (e == 0)
                break;
            if (!(e->unk_16 & 1)) {
                m = (ShrubMatrix *)(shrub_matrices_holostar_us + ((*p & 0x7FFF) << 6));
                if ((fabs_asm(m->pos.z - hero_us.pos.z) < 0.5f &&
                     dist2_xy(&m->pos, &hero_us.pos) < 4.0f) ||
                    (fabs_asm(m->pos.z - holostar_boss_moby->position.z) < 0.5f &&
                     dist2_xy(&m->pos, &holostar_boss_moby->position) < 4.0f)) {
                    f32 ang;

                    explosion_at_point((u8 *)&m->pos, e->unk_0C * 0.75f);
                    scale = e->unk_0C * 2.0f * rand_range_us(0.9f, 1.1f);
                    ang = rand_range_us(-DEG_TO_RAD(180.0f), DEG_TO_RAD(180.0f));
                    m->a.x = fast_cos_us(ang) * scale;
                    m->a.y = fast_sin_us(ang) * scale;
                    m->a.z = 0.0f;
                    m->b.x = fast_cos_us(angle_add_us(ang, DEG_TO_RAD(90.0f))) * scale;
                    m->b.y = fast_sin_us(angle_add_us(ang, DEG_TO_RAD(90.0f))) * scale;
                    qzero(&m->c);
                    m->b.z = 0.0f;
                    m->c.z = scale;
                    m->pos.z += 0.2f / scale;
                    m->pos.w = 1.0f;
                    e->unk_16 |= 1;
                }
            }
            p++;
        }
    }
    if (v->group_d9d >= 0 && frame_counter_holostar % 3 == 2) {
        u16 *p;
        s32 id;
        p =  shrub_groups_holostar_us[v->group_d9d];
        while (p != 0 && ((s16)p[-1] >= 0 || p == shrub_groups_holostar_us[v->group_d9d])) {
            id = *p & 0x7FFF;
            e = (ShrubInstance *)(shrub_instances_holostar_us + (id << 5));
            if (e == 0)
                break;
            if (!(e->unk_16 & 1)) {
                vu0_v4 vel;
                vu0_v4 c1;
                vu0_v4 c2;
                s32 hit = 0;

                m = (ShrubMatrix *)(shrub_matrices_holostar_us + (id << 6));
                if (fabs_asm(m->pos.z - hero_us.pos.z) < 0.5f &&
                    dist2_xy(&m->pos, &hero_us.pos) < 4.0f) {
                    f32 ang;

                    hit = 1;
                    ang = fast_atan2_us(m->pos.x - hero_us.pos.x, m->pos.y - hero_us.pos.y);
                    angle_add_us(ang, rand_range_us(-DEG_TO_RAD(30.0f), DEG_TO_RAD(30.0f)));
                    vel.x = fast_cos_us(ang) * rand_range_us(0.06666667f, 0.13333334f);
                    vel.y = fast_sin_us(ang) * rand_range_us(0.06666667f, 0.13333334f);
                    vel.z = 0.0f;
                    vec_add_ba(&vel, &vel, &hero_us.vel);
                    vel.z = 0.06666667f;
                } else if (fabs_asm(m->pos.z - holostar_boss_moby->position.z) < 0.5f &&
                           dist2_xy(&m->pos, &holostar_boss_moby->position) < 4.0f) {
                    f32 ang;

                    hit = 1;
                    ang = fast_atan2_us(m->pos.x - holostar_boss_moby->position.x,
                                        m->pos.y - holostar_boss_moby->position.y);
                    angle_add_us(ang, rand_range_us(-DEG_TO_RAD(30.0f), DEG_TO_RAD(30.0f)));
                    vel.x = fast_cos_us(ang) * rand_range_us(0.06666667f, 0.13333334f);
                    vel.y = fast_sin_us(ang) * rand_range_us(0.06666667f, 0.13333334f);
                    vel.z = 0.0f;
                    vec_add_ab(&vel, &vel, holostar_boss_moby->pvar + 0x110);
                    vel.z = 0.06666667f;
                }
                if (hit) {
                    e->unk_16 |= 1;
                    shrub_debris_spawn_us((u8 *)e, (u8 *)m, (vu0_q *)&vel);
                    level_l01_sound_play(0x10, 0, 0, 0);
                    qzero(&c1);
                    qzero(&c2);
                    for (i = 0; i < 12; i++) {
                        c1.x = rand_range_us(-0.083333336f, 0.16666667f);
                        c1.y = rand_range_us(-0.083333336f, 0.16666667f);
                        c1.z = rand_range_us(0.083333336f, 0.16666667f);
                        c2.w = c1.w = rand_range_us(0.1f, 0.4f);
                        c2.z = 0.0f;
                        particle_spawn_three_phase_us(&m->pos, &c1, &c2,
                                          colour_lerp_us(0x80004080, 0x80408080, rand_range_us(0.0f, 1.0f)),
                                          colour_lerp_us(0x4080, 0x408080, rand_range_us(0.0f, 1.0f)),
                                          rand_int_us(1, 10), rand_int_us(10, 20),
                                          rand_int_us(15, 30), 0x1003C);
                    }
                }
            }
            p++;
        }
    }
    draw_callback2_add(breakable_shrubs_draw, self);
}
/* localdecomp:end func_L23_003A5890 */
