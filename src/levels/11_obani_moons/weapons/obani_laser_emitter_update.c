#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_11.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_11.h"
#include "names/levels/shared.h"
#include "pvars/obani_moons.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/pad.h"
#include "structs/globals_gameplay.h"
#include "structs/cuboid.h"
#include "structs/particle.h"

/* localdecomp:start func_L11_00350EE0 */
#include "vu0.h"
extern struct Moby *moby_array;
extern Cuboid *cuboids;
extern struct Pad *hero_pad;
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 fast_atan2(f32, f32);
extern void moby_set_state(void *, s32, s32);
extern void draw_callback2_add(void *, void *);
extern void obani_laser_beam_draw(struct Moby *);
extern void refractor_glow_draw(void);
extern s32 moby_is_triggered(void *);
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern void moby_set_triggered(void *, s32);

/* Update of a laser emitter. On the first frame it stores the beam's target (a cuboid, a moby,
   or 100 units straight ahead). Once triggered, or when two pad buttons (probably L2 and R2)
   were both pressed within 50 frames, it draws its beam every frame and sets off its linked
   moby. */
void obani_laser_emitter_update(struct Moby *moby)
{
    struct ObaniLaserEmitterVars *pvars = moby->pvar;
    s32 i, j;

    if (moby->state == 0) {
        i = pvars->cuboid_index;
        if (i == -1) {
            j = pvars->moby_index;
            if (j == -1) {
                pvars->unk_100.x = fast_cos(moby->rotation.z) * 100.0f;
                pvars->unk_100.y = fast_sin(moby->rotation.z) * 100.0f;
                *(s32 *)&pvars->unk_100.z = 0;
                vec_add_ab(&pvars->unk_100, &pvars->unk_100, &moby->position);
            } else {
                moby->rotation.z = fast_atan2(moby_array[j].position.x - moby->position.x, moby_array[j].position.y - moby->position.y);
                *(vu0_v4 *)&pvars->unk_100 = moby_array[pvars->moby_index].position;
            }
        } else {
            moby->rotation.z = fast_atan2(cuboids[i].position.x - moby->position.x, cuboids[i].position.y - moby->position.y);
            *(vu0_v4 *)&pvars->unk_100 = cuboids[pvars->cuboid_index].position;
        }
        moby_set_state(moby, 1, -1);
        return;
    }
    if (pvars->unk_114 != 0) {
        draw_callback2_add(obani_laser_beam_draw, moby);
        if (hero_pad->raw_held & 0x20) {
            draw_callback2_add(refractor_glow_draw, moby);
        }
        return;
    }
    if (moby_is_triggered(moby) != 0 || (pad_pressed_within(1, 0x32, 0, 0) != 0 && pad_pressed_within(2, 0x32, 0, 0) != 0)) {
        pvars->unk_114 = 1;
        if (pvars->moby_index2 != -1) {
            moby_set_triggered(&moby_array[pvars->moby_index2], 1);
        }
    }
}
/* localdecomp:end func_L11_00350EE0 */

/* localdecomp:start func_L11_003510D0 */
#include "vu0.h"
extern struct CollResult coll_hit_result;
extern u8 zero_vector[8];
extern u8 *particle_texture_lists_obani[];
extern struct Hero hero;
extern vu0_v4 hero_position;
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void fx_beam(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void moby_joint_matrix(void *, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern void hero_teleport(void *, void *, s32, s32);
extern struct Moby *redirected_beam_spawn();
extern struct Particle *particle_spawn_darkening_smoke(void *, void *, s32, f32);
extern struct Particle *particle_spawn_ranged_ember_smoke(void *, void *, s32, s32, f32);
extern void particle_spawn_ash_flake(void *, void *, s32);

typedef struct {
    /* 0x000 */ u8 pad_00[0x100];
    /* 0x100 */ vu0_v4 unk_100;
} ObaniLaserBeamDrawVarsView;


/* Draws and traces the laser from the emitter towards its target, up to 16 segments. Mirrors
   redirect it, a redirected segment moby continues it, a receiver is triggered, and a wall makes
   sparks. When it hits the hero while the button with pad bit 0x20 is down and he has a gadget
   out, the gadget sends it on in the direction it points. */
void obani_laser_beam_draw(struct Moby *emitter)
{
    vu0_v4 from;
    vu0_v4 to;
    vu0_v4 hit;
    vu0_v4 mtx[4];
    vu0_v4 p;
    s32 color = 0x3F2020FF;
    s32 segment_count = 0;
    struct Moby *hit_moby;
    struct Particle *particle;
    vu0_v4 *pp;
    s16 class_id;

    from = emitter->position;
    to = ((ObaniLaserBeamDrawVarsView *)emitter->pvar)->unk_100;
    do {
        if (coll_line(&from, &to, 0, emitter, 0) == 0) {
            goto miss;
        }
        pp = &coll_hit_result.pos;
        hit = *pp;
        fx_beam(&from, &hit, 0xE, 1, color, color, color, color, 0.1f, 1.0f, 0.5f);
        hit_moby = ((u8 **)pp)[-2];
        if (hit_moby == 0) {
            goto sparks;
        }
        if (hit_moby == hero.body_moby && color != 0x3FFF2020) {
            if ((hero_pad->released & 0x20) || (hero_pad->raw_held & 0x20)) {
                if (hero.item_slots[0].moby != 0) {
                    moby_joint_matrix(hero.item_slots[0].moby, 0, mtx);
                    from = mtx[3];
                    vec_set_length(&hit, &mtx[1], -100.0f);
                    vec_add_ab(&to, &hit, &from);
                    if (hero_pad->released & 0x20) {
                        p = hero.pos;
                        p.z += 2.0f;
                        hero_teleport(&p, &hero.rot, 0, 1);
                        redirected_beam_spawn(mtx, &from, &to);
                    }
                    goto next;
                }
            }
            vec_sub_ab(&hit, &hero_position, &coll_hit_result.pos);
            vec_set_length(&hit, &hit, 1.0f);
            return;
        }
        hit_moby = coll_hit_result.moby;
        class_id = hit_moby->oclass;
        if (class_id == 0x168D) {
            from = coll_hit_result.pos;
            vec_set_length(&hit, hit_moby->matrix, 100.0f);
            color = 0x3F2020FF;
        } else if (class_id == 0x1695) {
            struct ObaniLaserBeamVars *q = hit_moby->pvar;
            color = 0x3FFF2020;
            from = q->from;
            to = q->unk_50;
            goto next;
        } else if (class_id == 0x1682) {
            if (hero_pad->raw_held & 0x20) {
                goto next;
            }
            moby_set_triggered(hit_moby, 1);
            return;
        } else {
            from = coll_hit_result.pos;
            vec_set_length(&hit, hit_moby->matrix, 100.0f);
        }
        vec_add_ab(&to, &hit, &from);
        goto next;
sparks:
            hit = *(vu0_v4 *)zero_vector;
            hit.z = 0.015000001f;
            particle = particle_spawn_darkening_smoke(pp, &hit, 0x44, 0.1f);
            if (particle != 0) {
                particle->texture = *particle_texture_lists_obani[0x170 / 4];
            }
            particle = particle_spawn_ranged_ember_smoke(pp, zero_vector, 0x44, 0x2A, 0.3f);
            if (particle != 0) {
                particle->texture = *particle_texture_lists_obani[0x170 / 4];
            }
            hit = *(vu0_v4 *)zero_vector;
            hit.z = -0.030000001f;
            particle_spawn_ash_flake(pp, &hit, 0x19);
            return;
miss:
    fx_beam(&from, &to, 0xE, 1, color, color, color, color, 0.1f, 1.0f, 0.5f);
    return;
next:
        segment_count++;
    } while (segment_count < 16);
}
/* localdecomp:end func_L11_003510D0 */

/* localdecomp:start func_L11_003514D8 */
extern char hero_pickup_point[];
extern void fx_billboard(void *, int, int, int, float, float, float);

/* Draws a blue glow billboard at the point `hero_pickup_point`, on the hero. */
void refractor_glow_draw(void) {
    fx_billboard(hero_pickup_point, 5, 0x3FFF2020, 1, 1.2f, 0.08f, 0.0f);
}
/* localdecomp:end func_L11_003514D8 */

/* localdecomp:start func_L11_00351528 */
extern struct Moby *moby_spawn(s32, s32);
__asm__(".extern D_L11_001DD3A0, 4");
extern s32 redirected_beam_spawn_count_obani;

/* Spawns the moby (class 0x1695) that carries a redirected laser segment: its pvars get the
   first row of the matrix and the segment's two end points. Returns it, or 0. */
struct Moby *redirected_beam_spawn(vu0_q *matrix, vu0_q *from, vu0_q *to)
{
    vu0_q data[6];
    struct Moby *moby;
    struct RedirectedBeamVars *pvars;

    data[0] = matrix[0];
    data[1] = matrix[1];
    data[2] = matrix[2];
    data[3] = matrix[3];
    data[4] = *from;
    data[5] = *to;
    moby = moby_spawn(0x1695, 0x80);
    if (moby != 0) {
        moby->update_dist = 0xFF;
        moby->draw_dist = 0x40;
        moby->mode_flags &= 0xFFBE;
        *(vu0_q *)&moby->position = *(vu0_q *)hero_pickup_point;
        pvars = moby->pvar;
        *(vu0_q *)&pvars->unk_00 = data[0];
        *(vu0_q *)&pvars->unk_40 = data[4];
        *(vu0_q *)&pvars->unk_50 = data[5];
        redirected_beam_spawn_count_obani++;
    }
    return moby;
}
/* localdecomp:end func_L11_00351528 */

/* localdecomp:start func_L11_003515E0 */
extern s32 damage_queue_get(void *, s32, s32);
extern void blast_effect_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, s32, s32, s32);
extern void moby_remove(void *);

/* When the moby takes damage, spawns a blue blast effect at it and removes it. */
void blast_on_damage_update_obani(struct Moby *moby) {
    if (damage_queue_get(moby, 0x10000, 0) != 0) {
        blast_effect_spawn(&moby->position, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, 2.0f, 1, 1, 0x3FFF2020);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L11_003515E0 */
