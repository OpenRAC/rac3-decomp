#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec4;
typedef int u128_3F1460 __attribute__((mode(TI)));

/* localdecomp:start func_L40_003F1FA0 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x28];
    f32 unk_28;
    u8 pad2C[0xC];
    unsigned long unk_38;
    u8 pad40[0x20];
    Vec4 unk_60;
    Vec4 unk_70;
    s32 counter;
    s32 unk_84;
    u8 pad88[8];
    f32 unk_90;
    u8 pad94[0xC];
    Vec4 unk_A0;
    f32 len;
} MoveCollideWalker;
extern s32 walker_collide_sphere(struct Moby *, MoveCollideWalker *);
extern s32 walker_collide_boundary(struct Moby *, MoveCollideWalker *);
extern f32 vec_length_xy(void *);
extern void set_vector_length_xy(void *, void *, f32);
extern s32 timer_tick(void *);

/*
 * Moves a walking unit by its velocity and slides it along level collision. It runs up to 8 passes
 * of the two collision tests, then clamps the corrected move to the speed budget (m +0xB0), lifts
 * the unit to the start height when it is under the ground limit and counts the frames the unit
 * was blocked (m +0x80).
 * @param self the unit moby.
 * @param m its walker variables.
 * @param dst the position it started the frame at.
 */
void walker_move_and_collide(struct Moby *unit, MoveCollideWalker *walker, Vec4 *start) {
    Vec4 before;
    s32 any;
    s32 i;
    s32 r;
    f32 len;

    if ((walker->unk_38 & 0x404) == 4) {
        walker->unk_A0.z = 0.0f;
    }
    vec_add_ab(&unit->position, &unit->position, &walker->unk_A0);
    any = 0;
    before = *(Vec4 *)&unit->position;
    walker->unk_84 = 0;
    qzero(&walker->unk_60);
    for (i = 0; i < 8; i++) {
        r = walker_collide_sphere(unit, walker);
        r |= walker_collide_boundary(unit, walker);
        any |= r;
        if (r == 0) {
            break;
        }
    }
    if (any) {
        vec_sub_ab(&walker->unk_A0, &unit->position, start);
        len = vec_length_xy(&walker->unk_A0);
        if (walker->len < len) {
            set_vector_length_xy(&walker->unk_A0, &walker->unk_A0, walker->len);
        } else {
            walker->len = len;
        }
        if (unit->position.z <= walker->unk_90) {
            if (unit->position.z < start->z) {
                unit->position.z = start->z;
            }
            if (walker->unk_A0.z < 0.0f) {
                walker->unk_A0.z = 0.0f;
            }
        }
        if (walker->len < walker->unk_28 * 0.5f) {
            walker->counter++;
        } else {
            timer_tick(&walker->counter);
        }
    } else {
        timer_tick(&walker->counter);
    }
    vec_sub_ab(&walker->unk_70, &unit->position, &before);
}
/* localdecomp:end func_L40_003F1FA0 */
