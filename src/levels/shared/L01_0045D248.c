#include "common.h"
#include "vu0.h"

typedef struct { u8 pad[0x10]; f32 x; f32 y; } M_4574A0;
typedef struct {
    u8 pad[0xDC];
    f32 fDC;
    s16 hE0;
    s16 hE2;
    s16 hE4;
} S_4574A0;

/* localdecomp:start func_L01_0045D248 */
extern S_4574A0 *func_L01_0045B958(M_4574A0 *);
extern s32 D_L01_001DFB40;
extern void func_0038D5B0(void *, void *);
extern void func_L01_0045D4B8(u8 *, u8 *, s32);
extern void func_L01_0045E1B8(void *, void *, void *);
extern void func_0038D000(void *, void *, void *);
extern void func_L01_0045B908(u8 *, u8 *);
extern void func_L01_0045B8D8(u8 *, u8 *);
extern void func_L01_0045D5C0(u8 *, u8 *);
extern void func_L01_0045D788(u8 *, u8 *, u8 *, s32, void *, void *, void *);
extern void func_L01_0045DA60(u8 *, u8 *, void *, void *);
extern void func_L01_0045DBF0(u8 *, u8 *, u8 *, void *);
extern void func_0038CF68(f32, void *, void *);
extern f32 func_0038CE68(void *, void *);
extern u8 D_L01_001EAA00[];
extern s32 func_003D3CB0(void *, void *, s32, u8 *, s32);


/* One frame of a walker that moves in its own frame and tilts to the surface under it: realigns
   the moby, then steers, moves, collides and checks the ground. Returns the status flags, or 8
   without a walker. */
s32 func_L01_0045D248(u8 *moby, u8 *goal, s32 direction) {
    u8 *walker;
    f32 matrix[16];
    f32 surface_down[4];
    f32 tilt[12];
    f32 *matrix_ptr;
    f32 v3[4];
    f32 move_target[4];
    f32 top[4];
    f32 bottom[4];

    walker = ((u8 * (*)(u8 *))func_L01_0045B958)(moby);
    if (walker == 0) {
        return 8;
    }
    if (D_L01_001DFB40 != *(s32 *)(walker + 0xBC)) {
        func_0038D5B0(matrix, moby + 0xC0);
        matrix_ptr = matrix;
        func_L01_0045D4B8(moby, (u8 *)surface_down, 0);
        func_L01_0045E1B8(moby + 0xC0, surface_down, tilt);
        func_0038D000(walker + 0xA0, walker + 0xA0, tilt);
        *(s32 *)(walker + 0x98) = *(s32 *)(walker + 0x94);
        *(s32 *)(walker + 0x94) = 0;
        func_L01_0045B908(moby, walker);
        func_L01_0045B8D8(moby, walker);
        if (D_L01_001DFB40 - *(s32 *)(walker + 0xBC) >= 2 || *(s32 *)(walker + 0xBC) == 0) {
            func_L01_0045D5C0(moby, walker);
            *(s32 *)(walker + 0xB4) = 0;
            *(u8 *)(walker + 0xEA) = 0xFF;
            /* Sets every state bit except bit 1, unlike the other walkers, which clear that bit. */
            *(s32 *)(walker + 0x9C) |= -3;
            qzero(walker + 0xA0);
        }
        *(s32 *)(walker + 0xBC) = D_L01_001DFB40;
        func_L01_0045D788(moby, walker, goal, direction, v3, move_target, matrix_ptr);
        func_L01_0045DA60(moby, walker, move_target, matrix_ptr);
        func_L01_0045DBF0(moby, walker, goal, matrix_ptr);
        if (*(s32 *)(walker + 0x38) & 0x400) {
            return *(s32 *)(walker + 0x94);
        }
        func_0038CF68(0.1f, top, moby + 0xE0);
        func_0038CF68(-3.0f, bottom, moby + 0xE0);
        vec_add_ba(top, top, moby + 0x10);
        vec_add_ba(bottom, bottom, moby + 0x10);
        if (func_0038CE68(D_L01_001EAA00 + 0x40, moby + 0xE0) > 0.7f) {
            if (func_003D3CB0(top, bottom, 2, moby, 0) != 0) {
                *(vu0_q *)(moby + 0x10) = *(vu0_q *)(D_L01_001EAA00 + 0x20);
            }
        }
    }
    return *(s32 *)(walker + 0x94);
}
/* localdecomp:end func_L01_0045D248 */

LINKER_REMNANT("asm/levels", func_L01_0045D4A8);

/* localdecomp:start func_L01_0045D4B8 */
#include "vu0.h"

extern void func_0038CF68(f32, void *, void *);
extern s32 func_003D3CB0(void *, void *, s32, u8 *, s32);
extern void func_0038CE20(void *, void *, float);
extern u8 D_L01_001EAA00_0045D4B8[];

/* Writes the normal of the surface under the moby, along its up axis, or the reverse of that
   axis when nothing is there; when keep_sign is 0 the result is negated. */
void func_L01_0045D4B8(u8 *moby, u8 *out, s32 keep_sign) {
    f32 top[4];
    f32 bottom[4];

    func_0038CF68(0.4f, top, moby + 0xE0);
    func_0038CF68(-3.0f, bottom, moby + 0xE0);
    vec_add_ba(top, top, moby + 0x10);
    vec_add_ba(bottom, bottom, moby + 0x10);
    if (func_003D3CB0(top, bottom, 2, moby, 0) != 0) {
        func_0038CF68(1.0f, out, D_L01_001EAA00_0045D4B8 + 0x40);
    } else {
        func_0038CF68(-1.0f, out, moby + 0xE0);
    }
    if (keep_sign == 0) {
        func_0038CE20((f32 *)out, (f32 *)out, -1.0f);
    }
}
/* localdecomp:end func_L01_0045D4B8 */

/* localdecomp:start func_L01_0045D5C0 */
extern void func_0038CF68(f32, void *, void *);
extern void func_0038CF68_0045D5C0(void *, void *, f32);
extern f32 func_0038CE68(void *, void *);
extern s32 func_003D3CB0(void *, void *, s32, u8 *, s32);
extern void func_L01_0045D4B8(u8 *, u8 *, s32);
extern u8 D_L01_001EAA00_0045D5C0[];

/* Probes the ground along the moby's own up direction and records its signed height relative to
   the moby (-1000 when nothing is found), its moby and normal. */
void func_L01_0045D5C0(u8 *moby, u8 *walker) {
    f32 up[4] __attribute__((aligned(16)));
    f32 top[4] __attribute__((aligned(16)));
    f32 bottom[4] __attribute__((aligned(16)));
    f32 to_hit[4] __attribute__((aligned(16)));
    f32 unit_up[4] __attribute__((aligned(16)));
    u8 *hit;

    func_L01_0045D4B8(moby, (u8 *)up, 1);
    func_0038CF68(*(f32 *)(walker + 8) + 0.1f, top, up);
    func_0038CF68(-*(f32 *)(walker + 0xC) - 0.1f, bottom, up);
    vec_add_ba(top, top, moby + 0x10);
    vec_add_ba(bottom, bottom, moby + 0x10);
    if (func_003D3CB0(top, bottom, 0, moby, 0) != 0) {
        func_0038CF68(1.0f, unit_up, up);
        vec_sub_ba(to_hit, D_L01_001EAA00_0045D5C0 + 0x20, moby + 0x10);
        *(f32 *)(walker + 0x90) = func_0038CE68(unit_up, to_hit);
        hit = D_L01_001EAA00_0045D5C0;
        *(s32 *)(walker + 0x88) = *(s32 *)(hit + 0x18);
        *(s32 *)(walker + 0x8C) = *(s32 *)(hit + 0x1C);
        *(s32 *)(walker + 0xD8) = -1;
        func_0038CF68_0045D5C0(walker + 0x50, hit + 0x40, 1.0f);
    } else {
        *(f32 *)(walker + 0x90) = -1000.0f;
        *(s32 *)(walker + 0xD8) = -1;
        *(s32 *)(walker + 0x88) = 0;
        *(s32 *)(walker + 0x8C) = 0;
        qzero(walker + 0x50);
    }
}
/* localdecomp:end func_L01_0045D5C0 */

/* localdecomp:start func_L01_0045D728 */
extern f32 func_0038CED8(u8 *);
extern void func_L01_0040EE50(void *, void *);
extern void func_0038D000(void *, void *, void *);
extern f32 func_0038D160(f32, f32);

/* Returns the angle between a direction and the moby's up axis, from the direction brought into
   the moby's frame. */
f32 func_L01_0045D728(u8 *moby, void *normal) {
    f32 local[4];
    f32 inverse[12];
    func_L01_0040EE50(inverse, moby + 192);
    func_0038D000(local, normal, inverse);
    return func_0038D160(local[2], ((f32 (*)(void *))func_0038CED8)(local));
}
/* localdecomp:end func_L01_0045D728 */

/* localdecomp:start func_L01_0045D788 */

extern f32 func_L01_0045E010_0045D788(char *, char *, vu0_v4 *, int);
extern f32 func_L01_00451738_0045D788(u8 *, void *, void *);
extern f32 func_0038CF00(void *, void *);
extern void func_L01_00451020_0045D788(u8 *, void *, f32);
extern void func_0038CF68(f32, void *, void *);
extern void func_L01_004510A8_0045D788(u8 *, void *, void *, f32, void *);
extern f32 func_0038CE68(void *, void *);
extern void func_003C4BB0(void *, f32);
extern f32 func_L01_004510F8_0045D788(u8 *, void *, void *);
extern void func_L01_00451388_0045D788(u8 *, void *, void *, f32);
extern f32 func_003C50E8(u8 *, u8 *, void *);
extern void func_003C4360(f32 *, f32, f32, f32, f32);

/* Steering for a walker in its own frame: turns towards direction, sets the wanted velocity
   (stopping short of goal), accelerates or brakes towards it and applies gravity or the landing.
   e and f are unused. */
void func_L01_0045D788(u8 *moby, u8 *walker, u8 *goal, s32 direction, void *e, void *f, void *frame) {
    vu0_v4 wanted_velocity;
    vu0_v4 velocity_change;
    f32 up_speed;
    f32 facing_error;
    f32 speed;

    if (!(*(s32 *)(walker + 0x38) & 0x10)) {
        func_L01_0045E010_0045D788((char *)moby, (char *)walker, (vu0_v4 *)direction, (int)frame);
    }
    facing_error = 0.0f;
    if (!(*(s32 *)(walker + 0x38) & 0x10)) {
        facing_error = func_L01_00451738_0045D788(moby, (void *)direction, frame);
    }
    if (*(f32 *)(walker + 0x30) < facing_error) {
        qzero(&wanted_velocity);
        *(s32 *)(walker + 0x9C) |= 2;
    } else {
        *(s32 *)(walker + 0x9C) &= ~2;
        *(f32 *)(walker + 0xCC) = func_0038CF00(moby + 0x10, goal);
        if (*(f32 *)(walker + 0xCC) <= *(f32 *)(walker + 0x34)) {
            qzero(&wanted_velocity);
        } else {
            speed = sqrt_asm((*(f32 *)(walker + 0xCC) - *(f32 *)(walker + 0x34)) * 2.0f * *(f32 *)(walker + 0x24));
            if (*(f32 *)(walker + 0x28) < speed) {
                speed = *(f32 *)(walker + 0x28);
            }
            func_L01_00451020_0045D788(moby, &wanted_velocity, speed);
        }
        if (*(s32 *)(walker + 0x38) & 0x10) {
            func_0038CF68(sqrt_asm((*(f32 *)(walker + 0xCC) - *(f32 *)(walker + 0x34)) * 2.0f * *(f32 *)(walker + 0x24)), &wanted_velocity, (void *)direction);
        }
    }
    vec_sub_ab(&velocity_change, &wanted_velocity, walker + 0xA0);
    func_L01_004510A8_0045D788(moby, &velocity_change, &velocity_change, 0.0f, frame);
    if (0.0f < func_0038CE68(&wanted_velocity, walker + 0xA0)) {
        func_003C4BB0(&velocity_change, *(f32 *)(walker + 0x20));
    } else {
        func_003C4BB0(&velocity_change, *(f32 *)(walker + 0x24));
    }
    vec_add_ab(walker + 0xA0, walker + 0xA0, &velocity_change);
    *(f32 *)(walker + 0xB0) = func_L01_004510F8_0045D788(moby, walker + 0xA0, frame);
    if (!(*(s32 *)(walker + 0x38) & 4)) {
        if (*(f32 *)(walker + 0x90) < 0.0f) {
            func_L01_00451388_0045D788(moby, walker + 0xA0, walker + 0xA0, *(f32 *)(walker + 0x2C));
            if (*(s16 *)(walker + 0xC0) == 0) {
                *(s32 *)(walker + 0x94) |= 0x20;
            }
        } else {
            up_speed = func_003C50E8(moby, walker + 0xA0, frame);
            if (*(f32 *)(walker + 0x90) < up_speed) {
                up_speed = *(f32 *)(walker + 0x90);
            } else if (up_speed < 0.0f) {
                up_speed = 0.0f;
            }
            func_003C4360(&up_speed, *(f32 *)(walker + 0x90), 0.016f, 0.016f, 1.0f);
            func_L01_004510A8_0045D788(moby, walker + 0xA0, walker + 0xA0, up_speed, frame);
        }
    }
}
/* localdecomp:end func_L01_0045D788 */

/* localdecomp:start func_L01_0045DA60 */
#include "vu0.h"
extern vu0_q D_L01_001E0240[] __attribute__((section(".sdata")));
extern s32 func_L01_0045DF48(u8 *, u8 *);
extern f32 func_L01_004510F8(void *, void *, s32);
extern void func_L01_00451048(void *, void *, void *, s32, f32);
extern void func_L01_00450E48(void *, void *, f32, f32, f32);
extern void func_L01_004510A8(void *, void *, void *, f32, s32);

/* Adds the velocity, collides in up to 8 passes, limits the velocity to its speed, lifts the
   moby onto the ground and counts blocked frames, all in the moby's frame. */
void func_L01_0045DA60(u8 *moby, u8 *walker, void *move_target, void *frame) {
    f32 start_position[4];
    s32 frame_address = (s32)frame;
    s32 hit = 0;
    s32 hit_any = 0;
    s32 pass;
    f32 moved;

    vec_add_ab(moby + 0x10, moby + 0x10, walker + 0xA0);
    *(vu0_q *)start_position = *(vu0_q *)(moby + 0x10);
    *(s32 *)(walker + 0x84) = 0;
    qzero(walker + 0x60);
    for (pass = 0; pass < 8; pass++) {
        hit |= func_L01_0045DF48(moby, walker);
        hit_any |= hit;
        if (hit == 0) {
            break;
        }
    }
    if (hit_any != 0) {
        vec_sub_ab(walker + 0xA0, moby + 0x10, D_L01_001E0240);
        moved = func_L01_004510F8(moby, walker + 0xA0, frame_address);
        if (*(f32 *)(walker + 0xB0) < moved) {
            func_L01_00451048(moby, walker + 0xA0, walker + 0xA0, frame_address, *(f32 *)(walker + 0xB0));
        } else {
            *(f32 *)(walker + 0xB0) = moved;
        }
        if (0.0f < *(f32 *)(walker + 0x90)) {
            func_L01_00450E48(moby, moby + 0x10, 0.0f, 0.0f, *(f32 *)(walker + 0x90));
            func_L01_004510A8(moby, walker + 0xA0, walker + 0xA0, 0.0f, frame_address);
        }
        if (*(f32 *)(walker + 0xB0) < *(f32 *)(walker + 0x28) * 0.5f) {
            *(s32 *)(walker + 0x80) = *(s32 *)(walker + 0x80) + 1;
        } else {
            *(s32 *)(walker + 0x80) = 0;
        }
    } else {
        *(s32 *)(walker + 0x80) = 0;
    }
    vec_sub_ab(walker + 0x70, moby + 0x10, start_position);
}
/* localdecomp:end func_L01_0045DA60 */

/* localdecomp:start func_L01_0045DBF0 */
extern void func_L01_0045D5C0(u8 *, u8 *);
extern f32 func_L01_0045D728(u8 *, void *);
extern u8 *func_L01_00448FF0(u8 *);
extern void func_L01_0045B8F0(u8 *, u8 *);
extern void func_L01_0045D4B8(u8 *, u8 *, s32);
extern f32 func_003C50E8(u8 *, u8 *, void *);
extern void func_L01_00450E48(void *, void *, f32, f32, f32);
extern f32 func_0038CF00(void *, void *);
extern u8 D_L01_001EAA20_0045DBF0[];
extern s32 D_001D545C;

/* Ground checks for a walker in its own frame: flags drops, too steep or flagged ground (undoing
   the step), updates the grounded and airborne counts and sets the arrived flag near goal. */
void func_L01_0045DBF0(u8 *moby, u8 *walker, u8 *goal, void *frame) {
    f32 up[4];
    f32 top[4];
    f32 bottom[4];
    f32 to_hit[4];
    f32 unit_up[4];
    s32 blocked;
    s32 same_ground;
    u8 *zone;
    u8 *position;
    f32 value;

    blocked = 0;
    func_L01_0045D5C0(moby, walker);
    if (*(f32 *)(walker + 8) < fabs_asm(*(f32 *)(walker + 0x90))) {
        if (D_001D545C != 0x16 && D_001D545C != 0xD && *(s16 *)(moby + 0xAA) != 0x16E5) {
            blocked = 1;
            *(s32 *)(walker + 0x94) |= 2;
        }
    }
    if (((*(u8 *)(walker + 0x38) ^ 1) & 1) && *(s16 *)(walker + 0xC2) < 5) {
        if (*(f32 *)(walker + 0x90) < -*(f32 *)(walker + 0xC)) {
            blocked = 1;
            *(s32 *)(walker + 0x94) |= 1;
        }
    }
    if (*(s16 *)(walker + 0xC0) != 0) {
        value = func_L01_0045D728(moby, walker + 0x50);
        if (*(f32 *)(walker + 0x10) < value) {
            blocked = 1;
            *(s32 *)(walker + 0x94) |= 4;
        }
    }
    if (*(s32 *)(walker + 0xD8) != -1 && *(s16 *)(walker + 0xC0) != 0) {
        zone = func_L01_00448FF0(moby);
        if (zone != 0 && *(u8 *)(zone + 0x49) != 0 && *(u16 *)(zone + 0x4A) != 0 &&
            ((*(u16 *)(zone + 0x4A) >> *(s32 *)(walker + 0xD8)) & 1)) {
            blocked = 1;
            *(s32 *)(walker + 0x94) |= 0x200;
        }
    }
    if (blocked) {
        func_L01_0045B8F0(moby, walker);
        func_L01_0045D5C0(moby, walker);
    }
    same_ground = 1;
    func_L01_0045D4B8(moby, (u8 *)up, 1);
    func_0038CF68(0.05f, top, up);
    func_0038CF68(-*(f32 *)(walker + 0xC) - 0.1f, bottom, up);
    vec_add_ba(top, top, moby + 0x10);
    vec_add_ba(bottom, bottom, moby + 0x10);
    if (func_003D3CB0(top, bottom, 0, moby, 0) != 0) {
        func_0038CF68(1.0f, unit_up, up);
        vec_sub_ba(to_hit, D_L01_001EAA20_0045DBF0, moby + 0x10);
        if (func_0038CE68(unit_up, to_hit) != *(f32 *)(walker + 0x90)) {
            same_ground = 0;
        }
    } else {
        same_ground = 0;
    }
    if (same_ground == 0) {
        value = func_003C50E8(moby, walker + 0xA0, frame);
        position = moby + 0x10;
        if (value <= *(f32 *)(walker + 0x90)) {
            func_L01_00450E48(moby, position, 0.0f, 0.0f, -*(f32 *)(walker + 0x90));
        }
        *(s16 *)(walker + 0xC2) = 0;
        *(s16 *)(walker + 0xC0) = *(s16 *)(walker + 0xC0) + 1;
    } else {
        position = moby + 0x10;
        if (*(f32 *)(walker + 0x90) < -*(f32 *)(walker + 0xC)) {
            *(s16 *)(walker + 0xC0) = 0;
            *(s16 *)(walker + 0xC2) = *(s16 *)(walker + 0xC2) + 1;
        }
    }
    value = func_0038CF00(position, goal);
    *(f32 *)(walker + 0xCC) = value;
    if (value <= *(f32 *)(walker + 0x34)) {
        *(s32 *)(walker + 0x94) |= 0x80;
    }
}
/* localdecomp:end func_L01_0045DBF0 */

/* localdecomp:start func_L01_0045DF48 */
extern void func_0038D000(void *, void *, void *);
extern s32 func_L01_003FB640(void *, s32, u8 *, f32);
extern u8 D_L01_001EAA00[];

/* One collision pass in the moby's frame: tests the walker's body sphere, and on a touch records
   the contact and pushes the moby out. Returns whether it did. */
s32 func_L01_0045DF48(u8 *moby, u8 *walker) {
    f32 center[4];
    f32 offset[4];
    f32 local_offset[4];
    u8 *hit;

    *(vu0_q *)local_offset = 0;
    local_offset[2] = *(f32 *)(walker + 4) + *(f32 *)walker;
    *(vu0_q *)offset = *(vu0_q *)local_offset;
    func_0038D000(offset, offset, moby + 0xC0);
    vec_add_ba(center, moby + 0x10, offset);
    if (func_L01_003FB640(center, *(s32 *)(walker + 0x38) & 2, moby, *(f32 *)walker) != 0) {
        hit = D_L01_001EAA00;
        *(s32 *)(walker + 0x84) = *(s32 *)(hit + 0x18);
        *(vu0_q *)(walker + 0x60) = *(vu0_q *)(hit + 0x20);
        *(vu0_q *)center = *(vu0_q *)(hit + 0x30);
        vec_sub_ab(moby + 0x10, center, offset);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0045DF48 */

/* localdecomp:start func_L01_0045E010 */
#include "vu0.h"

extern float func_L01_00451700_0045E010(void*,void*,int);
extern float func_L01_00448890_0045E010(void*,void*,int,float,float,float,float);
extern void func_0038D308(void*,void*);
extern void func_0038D5F0(void*,void*,void*);
/* Turns the moby about its up axis towards a direction with fixed turn limits, and returns how
   much of the turn is left over. */
float func_L01_0045E010(char *moby,char *walker,vu0_v4 *direction,int frame) {
 vu0_v4 vector; float rotation[12] __attribute__((aligned(16)));int turned;float turn;
 vector=*direction;
 turn=func_L01_00451700_0045E010(moby,&vector,frame);
 turned=0;
 func_L01_00448890_0045E010(&turned,walker+0xb4,0,turn,0.005026548635214567f,0.005026548635214567f,0.3574434518814087f);
 qzero(&vector);
 vector.z=*(float*)(walker+0xb4);
 func_0038D308(rotation,&vector);
 func_0038D5F0(moby+0xc0,moby+0xc0,rotation);
 return fabs_asm(turn)-fabs_asm(*(float*)(walker+0xb4));
}
/* localdecomp:end func_L01_0045E010 */

/* localdecomp:start func_L01_0045E0D8 */
#include "vu0.h"

extern void func_0038CF68(f32, void *, void *);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038CE20(void *, void *, float);
extern f32 func_0038CEA8(void *);
extern void func_0038D810(void *, void *);
extern void func_0038D5F0(void *, void *, void *);
extern void func_0038CC88(void *, void *, s32);

/* Tilts a matrix a small step so that its third row moves towards the given direction, using a
   quaternion built from their cross product; also copies the rotation to out if that is given. */
void func_L01_0045E0D8(void *matrix, void *direction, void *out) {
    f32 rotation[12];
    f32 quaternion[4];
    f32 unit[4];
    f32 one = 1.0f;
    f32 length;

    func_0038CF68(one, unit, direction);
    func_0038CE90(quaternion, unit, (u8 *)matrix + 0x20);
    func_0038CE20(quaternion, quaternion, 0.05f);
    length = func_0038CEA8(quaternion);
    quaternion[3] = -sqrt_asm(one - length * length);
    func_0038D810(quaternion, rotation);
    func_0038D5F0(matrix, rotation, matrix);
    if (out != 0) {
        func_0038CC88(out, rotation, 0x30);
    }
}
/* localdecomp:end func_L01_0045E0D8 */

/* localdecomp:start func_L01_0045E1B8 */
extern void func_0038CE20(void *, void *, float);
extern void func_L01_0045E0D8(void *, void *, void *);
void func_L01_0045E0D8(void *a0, void *a1, void *a2);

/* from rac2-decomp's func_002B03B8, renamed */
/* Calls matrix_tilt_towards with the direction negated. */
void func_L01_0045E1B8(void *matrix, void *direction, void *out) {
    float negated[4];
    func_0038CE20(negated, direction, -1.0f);
    func_L01_0045E0D8(matrix, negated, out);
}
/* localdecomp:end func_L01_0045E1B8 */
