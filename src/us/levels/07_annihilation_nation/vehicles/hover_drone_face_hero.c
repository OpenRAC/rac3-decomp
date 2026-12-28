#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/hero.h"
#include "structs/moby.h"

/* NTSC-U-only function (flags of its neighbours: @ps2as) */
/* localdecomp:start func_L07_003E1158 */

extern struct Hero hero_us;
__asm__(".extern D_001A4BE0, 16");
extern void walker_step(f32);
extern f32 angle_add_us(f32, f32);
extern f32 fast_sin_us(f32);
extern f32 fast_atan2_us(f32, f32);
extern void angle_approach(void *, void *, s32, f32, f32, f32, f32);
extern f32 vec_distance_xy_us(void *, void *);

/* Per-step hover and aim update of a moby: bobs its height with a sine of a spinning angle, then
 * turns toward the hero by atan2 (angle_approach) and stores the pitch to the hero in vars at
 * 0x184. */
void hover_drone_face_hero_us(struct Moby *obj) {
    struct HoverDroneVars *sub = obj->pvar;
    u8 *ang = &obj->rotation.z;
    f32 r;

    obj->position.z = obj->position.z - sub->unk_274;
    walker_step(obj->rotation.z);
    r = angle_add_us(sub->phase, sub->angle);
    sub->phase = r;
    sub->unk_274 = fast_sin_us(r) * sub->unk_27C;
    obj->position.z = obj->position.z + sub->unk_274;
    r = fast_atan2_us(hero_us.pos.x - obj->position.x, hero_us.pos.y - obj->position.y);
    angle_approach(ang, &sub->walker.turn_speed, 0, r, DEG_TO_RAD(180.0f) / 1800.0f, DEG_TO_RAD(180.0f) / 1800.0f, DEG_TO_RAD(180.0f) * 0.033333335f);
    r = vec_distance_xy_us(&obj->position, &hero_us.pos.x);
    sub->layer_120.target.y = -fast_atan2_us(r, hero_us.pos.z - obj->position.z);
}
/* localdecomp:end func_L07_003E1158 */
