#include "common.h"
#include "vu0.h"

/* declared by functions of L07_003A9DB0.c, which this file was cut from */
void func_L07_00334740(void *);
void func_L07_00334800();
extern void func_003C2F58(u8 *a, s32 b, f32 *out);

/* localdecomp:start func_L07_003ACA00 */
void func_L07_00334740(void *);
void func_L07_003ACA90(void *, s32);

/* Reset callback of the trail enemy: clears its wheel angle and turning flag, resets the shared
   enemy data and returns it to state 1. */
void func_L07_003ACA00(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);

    *(s32 *)(pvars + 0x56C) = 0;
    *(s32 *)(pvars + 0x188) &= ~0x10;
    func_L07_00334740(moby);
    func_L07_003ACA90(moby, 1);
}
/* localdecomp:end func_L07_003ACA00 */

/* localdecomp:start func_L07_003ACA48 */
void func_L07_00334800();
void func_L07_003ACA90(void *, s32);

/* Activate callback of the trail enemy: sets its scale to three quarters of its class's,
   switches it on and puts it in state 2. */
void func_L07_003ACA48(void *moby) {
    *(f32 *)((u8 *)moby + 0x2C) = (f32) ((*(f32 *)((u8 *)((*(void **)((u8 *)moby + 0x24))) + 0x24)) * 0.75f);
    func_L07_00334800();
    func_L07_003ACA90(moby, 2);
}
/* localdecomp:end func_L07_003ACA48 */

/* localdecomp:start func_L07_003ACA90 */
/* Puts the trail enemy into a state: picks its animation and walking speed. State 10 clears the
   trails and picks an attack at random, which decides which of the two points leave trails. */
void func_L07_003ACA90(void *moby_ptr, s32 state) {
    extern void func_003C3A10(void *, s32, s32, s32);
    extern void func_L07_003AD058(void *);
    extern f32 func_003824E0(f32, f32);
    extern void func_L01_004450F0(void *, s32, s32);
    u8 *moby = moby_ptr;
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 roll;
    switch (state) {
    case 1: break;
    case 2:
        if (moby[0x43] != 0) func_003C3A10(moby_ptr, 0, 0, 0);
        break;
    case 4:
        if (moby[0x43] != 4) func_003C3A10(moby_ptr, 4, 0, 4);
        *(f32 *)(pvars + 0x170) = 0.0026000002399086952f;
        *(f32 *)(pvars + 0x174) = 0.0026000002399086952f;
        *(f32 *)(pvars + 0x178) = 0.1300000101327896f;
        *(u16 *)(moby + 0x34) |= 0x5000;
        break;
    case 6:
        if (moby[0x43] != 3) func_003C3A10(moby_ptr, 3, 0, 4);
        break;
    case 7:
        *(f32 *)(pvars + 0x170) = 0.0026000002399086952f;
        *(f32 *)(pvars + 0x174) = 0.0026000002399086952f;
        *(f32 *)(pvars + 0x178) = 0.1300000101327896f;
        if (moby[0x43] != 4) func_003C3A10(moby_ptr, 4, 0, 4);
        break;
    case 8:
        *(u32 *)(pvars + 0x188) |= 0x10;
        *(f32 *)(pvars + 0x170) = 0.0014000000664964318f;
        *(f32 *)(pvars + 0x174) = 0.0014000000664964318f;
        *(f32 *)(pvars + 0x178) = 0.07000000774860382f;
        if (moby[0x43] != 3) func_003C3A10(moby_ptr, 3, 0, 4);
        break;
    case 10:
        *(s16 *)(pvars + 0x564) = 0;
        func_L07_003AD058(moby_ptr);
        pvars[0x566] = 0;
        /* pvars +0x567 is a mask of the trailing points; the roll is below 1, so the both-points
           attack (and state 11) is probably never chosen. */
        roll = func_003824E0(0.0f, 1.0f);
        if (roll < 0.5f) {
            pvars[0x567] = 1;
            if (moby[0x43] != 5) func_003C3A10(moby_ptr, 5, 0, 2);
        } else if (roll < 1.0f) {
            pvars[0x567] = 2;
            if (moby[0x43] != 6) func_003C3A10(moby_ptr, 6, 0, 2);
        } else {
            pvars[0x567] = 3;
            if (moby[0x43] != 7) func_003C3A10(moby_ptr, 7, 0, 2);
            state = 11;
        }
        break;
    case 12:
        if (moby[0x43] != 8) func_003C3A10(moby_ptr, 8, 0, 2);
        break;
    case 13:
        *(u32 *)(pvars + 0x188) |= 0x10;
        *(f32 *)(pvars + 0x170) = 0.0014000000664964318f;
        *(f32 *)(pvars + 0x174) = 0.0014000000664964318f;
        *(f32 *)(pvars + 0x178) = 0.07000000774860382f;
        if (moby[0x43] != 3) func_003C3A10(moby_ptr, 3, 0, 4);
        break;
    }
    func_L01_004450F0(moby_ptr, state, -1);
}
/* localdecomp:end func_L07_003ACA90 */

/* localdecomp:start func_L07_003ACD58 */
extern s32 D_L07_001DEF40;

/* Walks the trail enemy towards the point the given radius from its target at its assigned
   bearing, steering round obstacles (refreshed every eighth frame), and turns it to face the way
   it moves or the reverse, whichever keeps it towards the target. */
void func_L07_003ACD58(u8 *moby, f32 radius)
{
    extern void func_L03_0032FAF0(void *, void *, f32, f32);
    extern void func_L07_00333DB8(void *, void *, s32, s32, f32);
    extern f32 func_0038DB00(f32, f32);
    extern f32 func_L07_00332CF0(void *, void *, void *, f32);
    extern void func_L01_0045A7A8(void *, void *, f32);
    extern f32 func_0038CE68(void *, void *);
    extern f32 func_0038DAB8(f32, f32);
    extern f32 func_L01_0040E570(void *, void *);
    extern f32 func_0038D160(f32, f32);
    extern f32 func_0038DBA0(f32, f32);
    extern void func_L01_00448890(void *, void *, s32, f32, f32, f32, f32);
    vu0_v4 goal;
    vu0_v4 old_position;
    vu0_v4 movement;
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *position;
    f32 angle;
    f32 target_yaw;

    func_L03_0032FAF0(&goal, pvars + 0x130, *(f32 *)(pvars + 0x254), radius);
    if ((D_L07_001DEF40 & 7) == (((s32)moby >> 8) & 7)) {
        func_L07_00333DB8(*(void **)(pvars + 0x240), moby, 0, 0, radius);
        *(f32 *)(pvars + 0x258) = func_L07_00332CF0(*(void **)(pvars + 0x240), moby, &goal,
            func_0038DB00(*(f32 *)(pvars + 0x250), *(f32 *)(pvars + 0x254)) * 0.25f);
    }
    *(vu0_q *)&old_position = *(vu0_q *)(moby + 0x10);
    position = moby + 0x10;
    func_L01_0045A7A8(moby, &goal, *(f32 *)(pvars + 0x258));
    vec_sub_ba(&movement, moby + 0x10, &old_position);
    *(f32 *)(pvars + 0x56C) = func_0038DAB8(*(f32 *)(pvars + 0x56C), func_0038CE68(&movement, moby + 0xC0) / 0.3f);
    if ((*(s32 *)(pvars + 0x188) & 0x10) && func_L01_0040E570(&old_position, position) > 0.0001f) {
        angle = func_0038D160(*(f32 *)(moby + 0x10) - old_position.x, *(f32 *)(moby + 0x14) - old_position.y);
        target_yaw = func_0038D160(*(f32 *)(pvars + 0x130) - *(f32 *)(moby + 0x10), *(f32 *)(pvars + 0x134) - *(f32 *)(moby + 0x14));
        if (func_0038DBA0(target_yaw, angle) > 1.5707964f) {
            angle = func_0038DAB8(angle, 3.1415927f);
        }
        func_L01_00448890(moby + 0xF8, pvars + 0x204, 0, angle, *(f32 *)(pvars + 0x164), *(f32 *)(pvars + 0x168), *(f32 *)(pvars + 0x16C));
    }
}
/* localdecomp:end func_L07_003ACD58 */

/* localdecomp:start func_L07_003ACF40 */
typedef struct {
    u8 pad_0[0x25C0];
    void *moby;         /* 0x25C0 */
} S_003ACF40_HERO;

extern S_003ACF40_HERO D_001A4BE0;
extern void *D_001ECC80[];

extern void func_003C2F58(u8 *a, s32 b, f32 *out);
extern s32 func_L01_00446780(void *, void *, s32, s32, s32, s32, f32, f32, f32);

/* Applies damage around each trailing point of the trail enemy and notes in pvars +0x566 when
   the hero is among those hit. */
void func_L07_003ACF40(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 point[3];
    s32 i;
    s32 j;
    s32 hit_count;

    for (i = 0; i < 2; i++) {
        if ((pvars[0x567] >> i) & 1) {
            func_003C2F58(moby, i, point);
            hit_count = func_L01_00446780(moby, point, 0x10001, 0, 1, 0, 0.5625f, (f32)pvars[0x44], 1.0f);
            for (j = 0; j < hit_count; j++) {
                if (D_001ECC80[j] == D_001A4BE0.moby) {
                    pvars[0x566] = 1;
                    break;
                }
            }
        }
    }
}
/* localdecomp:end func_L07_003ACF40 */

/* localdecomp:start func_L07_003AD058 */
/* Empties both of the trail enemy's point trails by zeroing their point counts and start indices
   in pvars. */
void func_L07_003AD058(void *moby) {
    s32 i;
    void *counts;

    i = 1;
    counts = (*(s32 *)((u8 *)moby + 0x68)) + 0x560;
    do {
        *(s8 *)((u8 *)counts + 2) = 0;
        i -= 1;
        (*(s8 *)counts) = 0;
        counts += 1;
    } while (i >= 0);
}
/* localdecomp:end func_L07_003AD058 */

/* localdecomp:start func_L07_003AD088 */
extern void func_003C2F58(u8 *a, s32 b, f32 *out);

/* Appends the current position of each trailing point to its ring of 10 trail points, dropping
   the oldest when the ring is full. */
void func_L07_003AD088(void *moby) {
    u8 *pvars = *(u8 **)((u8 *)moby + 0x68);
    u8 *starts = pvars + 0x562;
    u8 *counts = pvars + 0x560;
    s32 max_points = 10;
    s32 i;

    for (i = 0; i < 2; i++) {
        if ((pvars[0x567] >> i) & 1) {
            u8 *count_ptr = counts + i;
            u8 *start_ptr = pvars + 0x562;
            if (++starts[i - 2] > 10) {
                starts[i - 2] = max_points;
                starts[i] = (starts[i] + 1) % max_points;
            }
            func_003C2F58(moby, i, (f32 *)(pvars + 0x420 + i * 0xA0 + ((start_ptr[i] + *count_ptr - 1) % max_points) * 16));
        }
    }
}
/* localdecomp:end func_L07_003AD088 */

/* localdecomp:start func_L07_003AD180 */
void func_L07_003AD210(void *, void *, s32, s32, s32);

/* Draw callback that draws the ribbon for each of the trail enemy's active trails. */
void func_L07_003AD180(void *moby) {
    u8 *pvars = *(u8 **)((u8 *)moby + 0x68);
    u8 *start_ptr = pvars + 0x562;
    s32 i;

    for (i = 0; i < 2; i++) {
        if ((pvars[0x567] >> i) & 1) {
            func_L07_003AD210(moby, pvars + 0x420 + i * 0xA0, start_ptr[-2], start_ptr[0], pvars[0x568] + 0x64);
        }
        start_ptr++;
    }
}
/* localdecomp:end func_L07_003AD180 */

/* localdecomp:start func_L07_003AD210 */
#include "vu0.h"
typedef struct { f32 x, y, z; } Point_003AD210;
typedef struct { f32 x, y, z, w; } UV_003AD210;
extern vu0_v4 D_L07_001E1EC0;
extern Point_003AD210 D_L07_002A22E0[];
extern f32 D_L07_001E1678[] __attribute__((section(".sdata")));
extern u32 D_L07_002A23D0[][2];
extern UV_003AD210 D_L07_002A2420[];
extern void func_0038C750(void);
extern long func_00389598(s32);
extern void func_003A9440(s32, unsigned long);
extern f32 func_0038CEA8(void *);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_0038DBD8(s32, s32, f32);
extern void func_003D3A24(s32, void *, void *, void *, s32);

/* Draws a camera-facing ribbon about one unit wide through a ring buffer of points, beginning at
   index start, with its color blended along its length. Does nothing with fewer than two points. */
void func_L07_003AD210(void *moby, void *points, s32 count, s32 start, s32 texture)
{
    vu0_v4 *ring = points;
    vu0_v4 segment, previous, tangent, to_camera, side, vertex;
    f32 length, u;
    s32 vertex_index, i, index, next, color, k;

    if (count < 2) return;
    func_0038C750();
    length = 0.0f;
    func_003A9440(6, func_00389598(texture));
    func_003A9440(0x14, 0x0000FF9000000260UL);
    func_003A9440(8, 0);
    func_003A9440(0x42, 0x4000000044UL);
    vertex_index = 0;
    for (i = 0; i < count; i++, vertex_index += 2) {
        index = (i + start) % count;
        next = (index + 1) % count;
        if (i != count - 1) {
            f32 d;
            vec_sub_ab(&segment, &ring[index], &ring[next]);
            d = func_0038CEA8(&segment);
            length += d;
            D_L07_001E1678[i] = d;
        }
        if (i != 0 && i != count - 1) {
            vec_add_ab(&tangent, &segment, &previous);
        } else {
            *(vu0_q *)&tangent = *(vu0_q *)&segment;
        }
        vec_sub_ab(&to_camera, &D_L07_001E1EC0, &ring[index]);
        func_0038CE90(&side, &to_camera, &tangent);
        func_0038CF68(&side, &side, 0.5f);
        vec_add_ba(&vertex, &ring[index], &side);
        D_L07_002A22E0[vertex_index].x = vertex.x;
        D_L07_002A22E0[vertex_index].y = vertex.y;
        D_L07_002A22E0[vertex_index].z = vertex.z;
        vec_sub_ba(&vertex, &ring[index], &side);
        D_L07_002A22E0[vertex_index + 1].x = vertex.x;
        D_L07_002A22E0[vertex_index + 1].y = vertex.y;
        D_L07_002A22E0[vertex_index + 1].z = vertex.z;
    }
    length = 1.0f / length;
    u = 0.0f;
    for (k = 0; k < count; k++) {
        color = func_0038DBD8(0x00804020, 0x30202080, u);
        D_L07_002A23D0[k][1] = color;
        D_L07_002A23D0[k][0] = color;
        D_L07_002A2420[k].x = u;
        D_L07_002A2420[k].y = 0.0f;
        D_L07_002A2420[k].z = u;
        D_L07_002A2420[k].w = 1.0f;
        u += D_L07_001E1678[k] * length;
    }
    func_003D3A24(count * 2, D_L07_002A22E0, D_L07_002A23D0, D_L07_002A2420, 1);
    func_003A9440(0x47, 0x5360B);
}
/* localdecomp:end func_L07_003AD210 */
