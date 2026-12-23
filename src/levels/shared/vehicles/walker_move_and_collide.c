#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec4;
typedef struct Moby Moby;
typedef struct {
    u8 pad0[0x29C];
    s32 field_29C;
    u8 pad2A0[0x5C];
    s32 count;
    s32 field_300;
    s32 field_304;
    u8 pad308[8];
    Moby *items[1];
} Vars;
typedef struct {
    u8 pad0[0x354];
    s32 field_354;
    u8 pad358[8];
    Vec4 pos;
} VarsB;
struct Moby {
    u8 pad0[0x10];
    Vec4 pos;
    u8 field_20;
    u8 pad21[0x47];
    void *pVar;
};
typedef int u128_3F1460 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec4_003F1538;

/* localdecomp:start func_L40_003F1FA0 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x28];
    f32 x28;
    u8 pad2C[0xC];
    unsigned long x38;
    u8 pad40[0x20];
    Vec4 x60;
    Vec4 x70;
    s32 x80;
    s32 x84;
    u8 pad88[8];
    f32 x90;
    u8 pad94[0xC];
    Vec4 xA0;
    f32 xB0;
} MoveCollideWalker;
extern s32 walker_collide_sphere(Moby *, MoveCollideWalker *);
extern s32 walker_collide_boundary(Moby *, MoveCollideWalker *);
extern f32 vec_length_xy(void *);
extern void set_vector_length_xy(void *, void *, f32);
extern s32 timer_tick(void *);

/* walker_move_and_collide: Moves a walking unit by its velocity and slides it along level collision.
 * It runs up to 8 passes of the two collision tests, then clamps the corrected move to the speed budget (m +0xB0), lifts the unit to the start height when it is under the ground limit
 * and counts the frames the unit was blocked (m +0x80).
 * @param self the unit moby.
 * @param m its walker variables.
 * @param dst the position it started the frame at.
 */
void walker_move_and_collide(Moby *unit, MoveCollideWalker *walker, Vec4 *start) {
    Vec4 before;
    s32 any;
    s32 i;
    s32 r;
    f32 len;

    if ((walker->x38 & 0x404) == 4) {
        walker->xA0.z = 0.0f;
    }
    vec_add_ab(&unit->pos, &unit->pos, &walker->xA0);
    any = 0;
    before = unit->pos;
    walker->x84 = 0;
    qzero(&walker->x60);
    for (i = 0; i < 8; i++) {
        r = walker_collide_sphere(unit, walker);
        r |= walker_collide_boundary(unit, walker);
        any |= r;
        if (r == 0) {
            break;
        }
    }
    if (any) {
        vec_sub_ab(&walker->xA0, &unit->pos, start);
        len = vec_length_xy(&walker->xA0);
        if (walker->xB0 < len) {
            set_vector_length_xy(&walker->xA0, &walker->xA0, walker->xB0);
        } else {
            walker->xB0 = len;
        }
        if (unit->pos.z <= walker->x90) {
            if (unit->pos.z < start->z) {
                unit->pos.z = start->z;
            }
            if (walker->xA0.z < 0.0f) {
                walker->xA0.z = 0.0f;
            }
        }
        if (walker->xB0 < walker->x28 * 0.5f) {
            walker->x80++;
        } else {
            timer_tick(&walker->x80);
        }
    } else {
        timer_tick(&walker->x80);
    }
    vec_sub_ab(&walker->x70, &unit->pos, &before);
}
/* localdecomp:end func_L40_003F1FA0 */
