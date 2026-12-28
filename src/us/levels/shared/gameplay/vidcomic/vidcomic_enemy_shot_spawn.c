#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_30.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"

/*
 * NTSC-U version of `vidcomic_enemy_shot_spawn`. Constants changed from PAL to NTSC-U: 0.02 ->
 * 0.0166667; 333 -> 400.
 */

/* localdecomp:start func_L30_003420C0 */
extern struct Moby *moby_spawn_us(s32, s32);
extern void moby_follow_parent(void *, void *);
extern f32 vec3_scale_in_place_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 vec_length_xy_us(f32 *);
extern void func_0038CE20(void *, f32 *, f32);
extern void func_003C7C38(void *);
extern f32 vidcomic_enemy_shot_speed_us;
__asm__(".extern D_L30_001DCE88, 4");
__asm__(".extern D_L30_001DCE8C, 4");
extern f32 vidcomic_enemy_shot_scale_us;

/* Spawns a moby of class 0x15AD, makes it follow the parent (moby_follow_parent), sets its
 * direction and speed from vector v and its position from b, links it to the parent, sets a 400
 * timer and flags, and returns it. */
struct Moby *vidcomic_enemy_shot_spawn_us(struct Moby *a, vu0_q *b, f32 *v) {
    struct Moby *o = moby_spawn_us(0x15AD, 0x80);
    struct VidcomicEnemyShotVars *st;
    f32 f, g;
    if (o != 0) {
        st = o->pvar;
        moby_follow_parent(o, a);
        st->unk_18 = -1;
        o->rotation.z = angle_add_us(vec3_scale_in_place_us(v[0], v[1]), DEG_TO_RAD(90.0f));
        f = vec3_scale_in_place_us(vec_length_xy_us(v), v[2]);
        g = vidcomic_enemy_shot_speed_us * NTSC_FRAME_TIME;
        o->rotation.x = -f;
        func_0038CE20(st, v, g);
        *(vu0_q *)&o->position = *b;
        st->owner = a;
        *(vu0_q *)&o->rotation = *(vu0_q *)&a->rotation;
        o->scale = o->scale * vidcomic_enemy_shot_scale_us;
        st->unk_14 = 0x190;
        o->class_byte = 0;
        o->mode_flags |= 0x41;
        func_003C7C38(o);
    }
    return o;
}
/* localdecomp:end func_L30_003420C0 */
