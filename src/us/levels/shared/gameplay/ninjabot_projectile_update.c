#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_06.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"
#include "common.h"
#include "pvars/shared_gameplay.h"
#include "structs/shared_effects_records.h"
#include "structs/shared_gameplay_records.h"
#include "structs/sound.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"
#include "structs/particle.h"

/*
 * NTSC-U version of `ninjabot_projectile_update` in
 * src/levels/shared/gameplay/megabot_walk_update.c: with regional motion and particle timing.
 */

/* localdecomp:start func_L06_00357398 */
extern void ball_damage_pushed(f32, f32, f32, struct Moby *, u8 *, s32, s32, s32, s32);
extern void moby_set_state(struct Moby *, s32, s32);
extern void vec_set_length_us(void *, void *, f32);
extern struct Particle *particle_spawn_sprite_us(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern f32 angle_add_us(f32, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void moby_list_coll_on(void);
extern void moby_list_coll_off(void);
extern s32 coll_line_us(void *, void *, s32, void *, void *);
extern void vec_scale_us(void *, void *, f32);
extern s32 ball_damage_us(void *, f32, s32, void *, void *);
extern void sound_stop_us(s32);
extern void moby_remove_us(void *);
extern struct CollOutputMegabot coll_output_megabot_us;
extern u8 *D_L06_0021E63C[];
extern u8 sound_slots_base_us[];

/* Update of the Ninjabot's thrown projectile (class 0x169E): smoke trail, movement and hit test,
   damaging what it hits; it expires after 240 frames, then stops its sound and is removed. */
void ninjabot_projectile_update_us(struct Moby *a0) {
    struct NinjabotProjectileVars *v = a0->pvar;
    vu0_v4 d;
    vu0_v4 e;
    vu0_v4 np;
    MegabotShotDamage dd;
    vu0_v4 q;
    MegabotShotDamage ee;
    struct Particle *p;
    struct Moby *m;
    struct LaserRecord *owner;
    s32 hit;
    s32 slot;
    struct CollOutputMegabot *g;

    if (++v->counter > 0xF0) {
        ball_damage_pushed(0.6f, v->damage, 0.0f, a0, &a0->position, v->push_strength, *(s32 *)&v->unk_34, 1, 0);
        moby_set_state(a0, 1, -1);
    }
    switch (a0->state) {
    case 0:
        vec_set_length_us(&d, v, NTSC_FRAME_TIME);
        p = particle_spawn_sprite_us(&a0->position, &d, 0x14, 0x406080, 0, 0x30, 0, 105000.0f, 5250.0f, 0.0f, 0);
        if (p != 0) {
            p->texture = *D_L06_0021E63C[0];
            p->blend = 0x48;
        }
        vec_set_length_us(&d, &d, -1.0f);
        vec_set_length_us(&d, &d, 0.25f);
        vec_add_ab(&e, &d, &a0->position);
        vec_set_length_us(&d, v, NTSC_FRAME_TIME);
        p = particle_spawn_sprite_us(&e, &d, 0x14, 0x406080, 0, 0x30, 0, 105000.0f, 5250.0f, 0.0f, 0);
        if (p != 0) {
            p->texture = *D_L06_0021E63C[0];
            p->blend = 0x48;
        }
        a0->rotation.z = angle_add_us(a0->rotation.z, DEG_TO_RAD(3200.0f) * NTSC_FRAME_TIME);
        vec_add_ba(&np, &a0->position, v);
        damage_info_fill(&dd, a0, v->push_strength, v->damage, v);
        dd.unk_18 = v->unk_34;
        dd.oclass = a0->oclass;
        owner = (struct LaserRecord *)a0->parent;
        moby_list_coll_on();
        hit = coll_line_us(&a0->position, &np, 0, owner, &dd);
        if (hit) {
            m = coll_output_megabot_us.moby;
            if (m != 0 && m->oclass == 0x186D && m->state != 2 && m->state != 5) {
                m->state = 4;
            }
        }
        moby_list_coll_off();
        if (hit) {
            g = &coll_output_megabot_us;
            if (g->moby != 0) {
                if (g->moby != v->unk_10) {
                    q = *(vu0_v4 *)&v->knockback;
                    vec_scale_us(&q, &q, 2.0f);
                    q.w = 5627.925f;
                    damage_info_fill(&ee, a0, v->push_strength, v->damage, &q);
                    ee.unk_18 = v->unk_34;
                    ee.unk_19 = 1;
                    ee.oclass = a0->oclass;
                    ball_damage_us(&g->pos, 0.3f, 0, a0->parent, &ee);
                    moby_set_state(a0, 1, -1);
                    return;
                }
            } else {
                q = *(vu0_v4 *)&v->knockback;
                vec_scale_us(&q, &q, 3.0f);
                q.w = 5627.925f;
                damage_info_fill(&ee, a0, v->push_strength, v->damage, &q);
                ee.unk_18 = v->unk_34;
                ee.unk_19 = 1;
                ee.oclass = a0->oclass;
                ball_damage_us(&g->pos, 0.6f, 0, a0->parent, &ee);
                moby_set_state(a0, 1, -1);
                return;
            }
        }
        *(vu0_v4 *)&a0->position = np;
        return;
    case 1:
        slot = v->slot;
        if (slot != -1) {
            struct SoundSlot *entry = sound_slots_base_us + slot * 0x80;
            if (entry->owner == a0 && entry->state != 0) {
                sound_stop_us(slot);
            }
        }
        v->slot = -1;
        moby_remove_us(a0);
        return;
    }
}
/* localdecomp:end func_L06_00357398 */
