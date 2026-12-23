#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* localdecomp:start func_L01_00308F20 */
#include "vu0.h"
extern u8 hero_us[];
extern vu0_q coll_hit_point_us_l01[];
typedef struct { u8 pad[0x25C0]; void *moby; } BlastShotHeroView;
/* A shot's tick: move by its velocity (state+0x00); on a hit (a ray against the hero's moby, or
   `coll_sphere_push`'s test) throw blast pieces and damage, outside the 2..1021 box just die, and
   when its life (state+0x14) runs out without the stay flag (state+0x34) throw pieces and die. */
void blast_shot_update_us(u8 *obj) {
    extern void func_0037E4B8(vu0_v4 *, f32, f32, f32);
    extern s32 func_003CE740(void *, void *, s32, void *, s32);
    extern s32 coll_sphere_push(void *, s32, void *, f32);
    extern void vec_reflect(void *, void *, void *);
    extern void func_00388830(f32 *, f32 *, f32);
    extern void blast_pieces_spawn_us(void *, void *, void *, f32, f32, s32, s32, s32, f32, f32, s32, f32, f32, f32, s32, s32, s32, s32, s32);
    extern void shot_blast_damage(u8 *, u8 *, void *);
    extern s32 func_003883C8(void *);
    extern void func_003BD360(void *);
    extern void blob_shadow_add(void *, f32);
    struct { vu0_q old, direction, hit; } stack;
    BlastShotHeroView *hero;
    vu0_q *old;
    vu0_q *dir;
    u8 *state;
    u8 *pos;
    state = *(u8 **)(obj + 0x68);
    pos = obj + 0x10;
    old = &stack.old;
    *old = *(vu0_q *)(obj + 0x10);
    stack.direction = 0;
    ((f32 *)&stack.direction)[2] = 0.13333334f; /* 0x3E23D70B, one ulp above 0.13333334f */
    func_0037E4B8((vu0_v4 *)state, *(f32 *)(state + 0x18), *(f32 *)(obj + 0xF8), -*(f32 *)(obj + 0xF4));
    vec_add_ab(obj + 0x10, obj + 0x10, state);
    hero = (BlastShotHeroView *)hero_us;
    if (func_003CE740(old, pos, 0, hero->moby, 0) ||
        coll_sphere_push(pos, 1, hero->moby, 0.3f)) {
        dir = &stack.direction;
        stack.hit = coll_hit_point_us_l01[0];
        vec_reflect(dir, state, coll_hit_point_us_l01 + 2);
        func_00388830((f32 *)dir, (f32 *)dir, 0.0333333351f); /* 0x3D23D70B */
        blast_pieces_spawn_us(obj, dir, &stack.hit, 0.0f, 0.0f, 0, 0, 4, 0.0f, 0.0f, -1, 9.0f, 0.4f, 0.0f, 0, 0, -1, 0, 0x1010001);
        shot_blast_damage(obj, state, &stack.hit);
        func_003BD360(obj);
        return;
    }
    if (*(f32 *)(obj + 0x10) < 2.0f || *(f32 *)(obj + 0x10) > 1021.0f ||
        *(f32 *)(obj + 0x14) < 2.0f || *(f32 *)(obj + 0x14) > 1021.0f ||
        *(f32 *)(obj + 0x18) < 2.0f || *(f32 *)(obj + 0x18) > 1021.0f) {
        func_003BD360(obj);
        return;
    }
    if (*(s32 *)(state + 0x34) == 0 &&
        (func_003883C8(state + 0x26) || *(f32 *)(state + 0x14) < 0.0f)) {
        blast_pieces_spawn_us(obj, &stack.direction, 0, 0.0f, 0.0f, 0, 0, 4, 0.0f, 0.0f, -1, 9.0f, 0.4f, 0.0f, 0, 0, -1, 0, 0x1010001);
        func_003BD360(obj);
        return;
    }
    *(f32 *)(state + 0x14) -= *(f32 *)(state + 0x18);
    blob_shadow_add(obj, 0.2f);
}
/* localdecomp:end func_L01_00308F20 */
