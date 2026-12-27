#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_03.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l03_001df99c.h"
#include "names/levels/single/d_l03_001dfa80.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"

/* localdecomp:start func_L03_0039B248 */
extern void moby_set_state(struct Moby *o, s32 a, s32 b);

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ s32 unk_08;
} HingeFlapInitVars;


/* In state 0, zeroes the openness at pvars +8 and goes to state 4 (closed). */
void hinge_flap_init(struct Moby *moby) {
    if (moby->state == 0) {
        ((HingeFlapInitVars *)moby->pvar)->unk_08 = 0;
        moby_set_state(moby, 4, -1);
    }
}
/* localdecomp:end func_L03_0039B248 */

/* localdecomp:start func_L03_0039B280 */
#include "vu0.h"
extern u8 hero_position[];
extern u8 *cuboids;
__asm__(".extern D_L03_001DFA80, 16");
extern u8 *moby_array;
__asm__(".extern D_L03_001DF99C, 16");
extern s16 *moby_group_member_lists[];
extern s32 moby_group_last_index;
extern f32 vec3_dot(void *, void *);
extern s32 point_in_cuboid(void *, s32, s32);
/*
 * Returns 1 when the trigger cuboid at pvars +0 is occupied: by the hero, or by any moby of the
 * group at pvars +4. With the byte set, the hero being on the positive side of the cuboid's first
 * axis also counts.
 */
s32 hinge_flap_trigger_occupied(struct Moby *moby) {
    struct HingeFlapTriggerOccupiedVars *pvars = moby->pvar;
    s16 *members;
    u8 *other;
    s32 cuboid;
    vu0_v4 hero_offset;
    cuboid = pvars->cuboid;
    if (cuboid == -1) return 0;
    if (pvars->check_side != 0) {
        vec_sub_ba(&hero_offset, hero_position, &moby->position);
        if (0.0f < vec3_dot(cuboids + (cuboid << 7), &hero_offset)) return 1;
    }
    if (point_in_cuboid(hero_position, pvars->cuboid, 0) != 0) {
ret1:
        return 1;
    }
    if (pvars->moby_group == -1) return 0;
    members = moby_group_member_lists[pvars->moby_group];
    while ((pvars->moby_group & 0xFF) != 0xFF && pvars->moby_group <= moby_group_last_index && members != 0
           && (members[-1] >= 0 || members == moby_group_member_lists[pvars->moby_group])) {
        other = moby_array + ((*members & 0x7FFF) << 8);
        if (other == 0) return 0;
        if (point_in_cuboid(other + 0x10, pvars->cuboid, 0) != 0) goto ret1;
        members++;
    }
    return 0;
}
/* localdecomp:end func_L03_0039B280 */
