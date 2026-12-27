#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"
#include "structs/globals_weapons.h"

/* localdecomp:start func_L07_003AB2B0 */
#include "vu0.h"

typedef struct {
    u8 pad[0x18];
    u8 kind;
    u8 flags;
    u16 oclass;
    u8 rest[0x14];
} ArenaBeamDamageInfo;


extern struct CollLineResult coll_line_result;
extern u8 *hero_moby[];

/* Deals the beam's damage: casts a line from the firing arm along the current beam, shortens the
   beam to where it hits and notes in pvars when it hits the hero. A hit moby of class 0x186D is
   put into state 4. */
void arena_beam_enemy_beam_hit(void *moby_ptr) {
    extern void moby_point_position(struct Moby *, s32, f32 *);
    extern void vec_scale(void *, void *, f32);
    extern void vec_set_length(void *, void *, f32);
    extern void damage_info_fill(void *, void *, s32, f32, void *);
    extern void moby_list_coll_on(void);
    extern s32 coll_line(void *, void *, s32, void *, void *);
    extern void moby_list_coll_off(void);
    extern f32 vec_distance(void *, void *);
    vu0_v4 start, end, direction;
    ArenaBeamDamageInfo hit;
    struct Moby *moby = moby_ptr;
    struct ArenaBeamEnemy2Vars *pvars = moby->pvar;
    s32 result;
    f32 fraction, full_length;

    moby_point_position(moby, pvars->unk_533, &start.x);
    if (pvars->fraction == 1.0f) {
        end = pvars->unk_520;
    } else {
        vec_sub_ba(&end, &pvars->unk_520, &start);
        vec_scale(&end, &end, pvars->fraction);
        vec_add_ab(&end, &start, &end);
    }
    vec_sub_ab(&direction, &end, &start);
    direction.z = 0.0f;
    vec_set_length(&direction, &direction, 1.0f);
    direction.z = 1.0f;
    direction.w = 5627.9248046875f;
    damage_info_fill(&hit, moby, 0x10001, (f32)pvars->damage_record.damage, &direction);
    hit.kind = 5;
    hit.oclass = moby->oclass;
    hit.flags = 2;
    moby_list_coll_on();
    result = coll_line(&start, &end, 0, moby, &hit);
    if (result != 0) {
        struct Moby *hit_moby = coll_line_result.moby;
        if (hit_moby != 0 && hit_moby->oclass == 0x186D && hit_moby->state != 2 && hit_moby->state != 5) {
            hit_moby->state = 4;
        }
    }
    moby_list_coll_off();
    if (result != 0) {
        fraction = vec_distance(&start, &coll_line_result.position);
        full_length = vec_distance(&start, &pvars->unk_520);
        fraction /= full_length;
        pvars->fraction = fraction;
        if (fraction > 1.0f) {
            pvars->fraction = 1.0f;
        }
        if (coll_line_result.moby == hero_moby[0]) {
            pvars->unk_532 = 1;
        }
    }
}
/* localdecomp:end func_L07_003AB2B0 */
