#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"
#include "structs/globals_weapons.h"

/* localdecomp:start func_L07_003C9280 */
#include "vu0.h"

typedef struct {
    u8 pad[0x18];
    u8 kind;
    u8 flags;
    u16 oclass;
    u8 rest[0x14];
} LaserBotBeamDamage;


extern struct CollLineResult coll_line_result;
extern u8 *hero_moby[];

/* Traces the current beam from its joint toward the aim point, damaging what it hits and
   shortening the beam to the hit. It also notes when the hero is hit. */
void laser_bot_beam_trace(void *moby_ptr) {
    extern void moby_point_position(struct Moby *, s32, f32 *);
    extern void vec_scale(void *, void *, f32);
    extern void vec_set_length(void *, void *, f32);
    extern void damage_info_fill(void *, void *, s32, f32, void *);
    extern void moby_list_coll_on(void);
    extern s32 coll_line(void *, void *, s32, void *, void *);
    extern void moby_list_coll_off(void);
    extern f32 vec_distance(void *, void *);
    vu0_v4 muzzle, tip, direction;
    LaserBotBeamDamage damage;
    struct Moby *moby = moby_ptr;
    struct LaserBotVars *vars = moby->pvar;
    s32 blocked;
    f32 hit_distance, full_distance;

    moby_point_position(moby, vars->joint, &muzzle.x);
    if (vars->hit_distance == 1.0f) {
        tip = vars->unk_470;
    } else {
        vec_sub_ba(&tip, &vars->unk_470, &muzzle);
        vec_scale(&tip, &tip, vars->hit_distance);
        vec_add_ab(&tip, &muzzle, &tip);
    }
    vec_sub_ab(&direction, &tip, &muzzle);
    direction.z = 0.0f;
    vec_set_length(&direction, &direction, 1.0f);
    direction.z = 1.0f;
    direction.w = 5627.9248046875f;
    damage_info_fill(&damage, moby, 0x10001, (f32)vars->damage, &direction);
    damage.kind = 5;
    damage.oclass = moby->oclass;
    damage.flags = 2;
    moby_list_coll_on();
    blocked = coll_line(&muzzle, &tip, 0, moby, &damage);
    if (blocked != 0) {
        struct Moby *hit_moby = coll_line_result.moby;
        if (hit_moby != 0 && hit_moby->oclass == 0x186D && hit_moby->state != 2 && hit_moby->state != 5) {
            hit_moby->state = 4;
        }
    }
    moby_list_coll_off();
    if (blocked != 0) {
        hit_distance = vec_distance(&muzzle, &coll_line_result.position);
        full_distance = vec_distance(&muzzle, &vars->unk_470);
        hit_distance /= full_distance;
        vars->hit_distance = hit_distance;
        if (hit_distance > 1.0f) {
            vars->hit_distance = 1.0f;
        }
        if (coll_line_result.moby == hero_moby[0]) {
            vars->unk_4D7 = 1;
        }
    }
}
/* localdecomp:end func_L07_003C9280 */
