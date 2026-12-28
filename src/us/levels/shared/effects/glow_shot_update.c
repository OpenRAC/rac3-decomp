#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_weapons.h"
#include "structs/effects_types.h"
#include "structs/particle.h"

/* NTSC-U version of `glow_shot_update`: 60 Hz spin step (0.11635529f) and particle count 0x14. */
/* localdecomp:start func_L07_003E22E0 */

typedef struct {
    f32 unk_00;
    f32 unk_04;
    f32 unk_08;
    u8 pad0C[8];
    s32 age;
    s32 light_slot;
    s32 owner;
    u8 pad20[4];
    f32 damage;
    s32 flags;
    s32 lifetime;
    s32 unk_30;
    f32 gravity;
    s32 coll_mask;
    u8 pad3C[4];
    vu0_v4 hist[4];
} GlowShotPvars;


extern u8 zero_vector_l07_us[8];
__asm__(".extern D_L07_001D66B0, 16");
extern struct CollLineResult coll_line_result_us;
extern struct LightSlots light_slots_l07_us[];
extern struct ParticleTextureLists particle_texture_lists_l07_us;
extern void glow_shot_draw(u8 *);
extern void light_remove(s32);
extern void moby_remove_us(void *);
extern void moby_list_coll_on(void);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern void moby_list_coll_off(void);
extern void vec_scale_us(void *, void *, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern s32 ball_damage_us(void *, s32, s32, void *, f32);
extern s32 light_add_floats(void *, f32, f32, f32, f32, f32);
extern void glow_shot_explode(void *, void *);
extern f32 vec_length_xy_us(void *);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern void moby_point_position_us(void *, s32, void *);
extern s32 rand_below_us(s32);
extern f32 rand_range_us(f32, f32);
extern struct Particle *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern void func_L01_004026A0_003E22E0(void *, void *);

/* Update of the shot: falls under its gravity, damages what it hits, keeps a light on itself,
   faces its velocity, leaves embers and a short position history, and explodes on a hit, after
   its lifetime or on request. */
void glow_shot_update_us(struct Moby *obj) {
    vu0_v4 v0;
    vu0_v4 v10;
    GlowShotUpdateView ev;
    GlowShotPvars *p;
    struct Particle *o;
    struct Moby *e;
    struct LightSlots *rec;
    s32 hit;
    vu0_v4 *hp;
    s32 r;
    s32 i;
    f32 f;
    f32 g;

    p = obj->pvar;
    switch (obj->state) {
    case 0:
        v0 = obj->position;
        p->unk_08 = p->unk_08 + p->gravity;
        vec_add_ab(&obj->position, p, &obj->position);
        if (obj->position.x < 2.0f || obj->position.x > 1021.0f || obj->position.y < 2.0f || obj->position.y > 1021.0f || obj->position.z < 2.0f || obj->position.z > 1021.0f) {
            if (p->light_slot != -1) {
                light_remove(p->light_slot);
            }
            p->light_slot = -1;
            moby_remove_us(obj);
            return;
        }
        p->age = p->age + 1;
        r = p->coll_mask;
        moby_list_coll_on();
        hit = coll_line_us(&v0, &obj->position, r, obj, 0);
        if (hit != 0) {
            e = coll_line_result_us.moby;
            if (e != 0 && e->oclass == 0x186D && e->state != 2 && e->state != 5) {
                e->state = 4;
            }
        }
        moby_list_coll_off();
        if (hit != 0) {
            if (!(coll_line_result_us.moby != 0 && (coll_line_result_us.moby == p->owner || coll_line_result_us.moby->oclass == 0x199B || coll_line_result_us.moby->oclass == 0x199C || ((struct Moby *)coll_line_result_us.moby)->oclass == 0x199A) && (u8 *)coll_line_result_us.moby != 0)) {
                *(vu0_q *)&obj->position = *(vu0_q *)&coll_line_result_us.position;
                obj->state = 1;
                *(vu0_q *)&v10 = *(vu0_q *)p;
                vec_scale_us(&v10, &v10, 2.0f);
                v10.w = 5627.925f;
                damage_info_fill(&ev, obj, p->flags, p->damage, &v10);
                ev.unk_18 = 0;
                ev.unk_19 = 1;
                ev.oclass = (u16)obj->oclass;
                if ((u8 *)coll_line_result_us.moby != 0) {
                    if ((s32)(u8 *)coll_line_result_us.moby != p->owner) {
                        ball_damage_us(&coll_line_result_us.position, 0, p->owner, &ev, obj->scale / obj->pclass->scale * 1.25f);
                    }
                } else {
                    ball_damage_us(&coll_line_result_us.position, 0, p->owner, &ev, obj->scale / obj->pclass->scale * 1.25f);
                }
            }
        }
        if (p->light_slot == -1) {
            p->light_slot = light_add_floats(&obj->position, 5.0f, 0.0f, 0.45f, 0.2f, 1.0f);
        } else {
            rec = &light_slots_l07_us[p->light_slot];
            *(vu0_v4 *)&rec->pos = obj->position;
            rec->z = rec->z + 1.0f;
            rec->w = 5.0f;
            rec->red = 0.45f;
            rec->green = 0.2f;
            rec->blue = 1.0f;
            rec->x = 0;
        }
        if (p->age > p->lifetime) {
            glow_shot_explode(obj, p);
        }
        break;
    case 1:
        glow_shot_explode(obj, p);
        break;
    }
    obj->rotation.y = -fast_atan2_us(vec_length_xy_us(p), p->unk_08);
    obj->rotation.z = fast_atan2_us(p->unk_00, p->unk_04);
    obj->rotation.x = angle_add_us(obj->rotation.x, DEG_TO_RAD(400.0f) * NTSC_FRAME_TIME);
    moby_point_position_us(obj, 0, &v10);
    r = rand_below_us(0x28);
    f = obj->scale / obj->pclass->scale * 0.6f * 210000.0f;
    g = rand_range_us(500.0f, 1500.0f);
    o = particle_spawn_ember_us(&v10, zero_vector_l07_us, 0x14, 0x60, 0x101010, r, f, g, 1.0f, 0.0f, 0.0f);
    if (o != 0) {
        o->texture = *particle_texture_lists_l07_us.unk_5C;
        o->blend = 0x44;
    }
    *(vu0_q *)&ev = *(vu0_q *)&v10;
    i = 3;
    hp = &p->hist[2];
    for (; i > 0; i--) {
        hp[1] = hp[0];
        hp--;
    }
    p->hist[0] = *(vu0_v4 *)&ev;
    p->unk_30 = p->unk_30 + 1;
    if (p->unk_30 >= 4) {
        func_L01_004026A0_003E22E0(glow_shot_draw, obj);
    }
}
/* localdecomp:end func_L07_003E22E0 */
