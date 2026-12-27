#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/moby.h"
/* localdecomp:start func_L01_00308F20 */
#include "vu0.h"
extern struct Hero hero_us;
extern vu0_q coll_hit_point_us_l01[];
/* A shot's tick: move by its velocity (state+0x00); on a hit (a ray against the hero's moby, or
   `coll_sphere_push`'s test) throw blast pieces and damage, outside the 2..1021 box just die, and
   when its life (state+0x14) runs out without the stay flag (state+0x34) throw pieces and die. */
void blast_shot_update_us(struct Moby *obj) {
    extern void dir_from_angles_us(vu0_v4 *, f32, f32, f32);
    extern s32 coll_line_us(void *, void *, s32, void *, s32);
    extern s32 coll_sphere_push(void *, s32, void *, f32);
    extern void vec_reflect(void *, void *, void *);
    extern void vec_set_length_us(f32 *, f32 *, f32);
    extern void blast_pieces_spawn_us(void *, void *, void *, f32, f32, s32, s32, s32, f32, f32, s32, f32, f32, f32, s32, s32, s32, s32, s32);
    extern void shot_blast_damage(struct Moby *, struct BlastShotVars *, void *);
    extern s32 timer_tick_short_us(void *);
    extern void moby_remove_us(void *);
    extern void blob_shadow_add(void *, f32);
    struct { vu0_q old, direction, hit; } stack;
    struct Hero *hero;
    vu0_q *old;
    vu0_q *dir;
    struct BlastShotVars *state;
    u8 *pos;
    state = obj->pvar;
    pos = &obj->position;
    old = &stack.old;
    *old = *(vu0_q *)&obj->position;
    stack.direction = 0;
    ((vu0_v4 *) &stack.direction)->z = 0.13333334f; /* 0x3E23D70B, one ulp above 0.13333334f */
    dir_from_angles_us((vu0_v4 *)state, state->length, obj->rotation.z, -obj->rotation.y);
    vec_add_ab(&obj->position, &obj->position, state);
    hero = (struct Hero *)(&hero_us);
    if (coll_line_us(old, pos, 0, hero->body_moby, 0) ||
        coll_sphere_push(pos, 1, hero->body_moby, 0.3f)) {
        dir = &stack.direction;
        stack.hit = coll_hit_point_us_l01[0];
        vec_reflect(dir, state, coll_hit_point_us_l01 + 2);
        vec_set_length_us((f32 *)dir, (f32 *)dir, 0.0333333351f); /* 0x3D23D70B */
        blast_pieces_spawn_us(obj, dir, &stack.hit, 0.0f, 0.0f, 0, 0, 4, 0.0f, 0.0f, -1, 9.0f, 0.4f, 0.0f, 0, 0, -1, 0, 0x1010001);
        shot_blast_damage(obj, state, &stack.hit);
        moby_remove_us(obj);
        return;
    }
    if (obj->position.x < 2.0f || obj->position.x > 1021.0f ||
        obj->position.y < 2.0f || obj->position.y > 1021.0f ||
        obj->position.z < 2.0f || obj->position.z > 1021.0f) {
        moby_remove_us(obj);
        return;
    }
    if (state->unk_34 == 0 &&
        (timer_tick_short_us(state->unk_26) || state->unk_14 < 0.0f)) {
        blast_pieces_spawn_us(obj, &stack.direction, 0, 0.0f, 0.0f, 0, 0, 4, 0.0f, 0.0f, -1, 9.0f, 0.4f, 0.0f, 0, 0, -1, 0, 0x1010001);
        moby_remove_us(obj);
        return;
    }
    state->unk_14 -= state->length;
    blob_shadow_add(obj, 0.2f);
}
/* localdecomp:end func_L01_00308F20 */
