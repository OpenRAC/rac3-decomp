#include "common.h"

/* localdecomp:start func_L01_0045C950 */
extern void func_L01_0045CDA0(u8 *, u8 *);
extern u8 D_L01_001DFC50[];
extern f32 func_0038CF00(void *, void *);
extern f32 func_L01_00450F60(u8 *, u8 *, s32);
extern u8 *func_L01_00448FF0(u8 *);
extern void func_L01_0045B8F0(u8 *, u8 *);
extern void func_003C50E8(u8 *, u8 *, s32);
extern void func_L01_00450E48(u8 *, f32 *, f32, f32, f32);
extern s32 func_L01_0045D158(u8 *, u8 *);
extern void func_L01_00446BC8(u8 *, s32, s32, u8 *, f32);

static __inline__ f32 d_01(u8 *p) {
    return func_0038CF00(p, D_L01_001DFC50);
}

/* Ground checks for a gravity walker, with height measured as distance from D_L01_001DFC50
   (probably the planet's center): undoes bad steps, updates grounded and airborne counts and
   status flags, and snaps to the ground when snap is set. */
void func_L01_0045C950(u8 *moby, u8 *walker, u8 *goal, s32 snap) {
    s32 blocked = 0;
    f32 height;
    f32 goal_distance;
    u8 *zone;
    u8 *position;

    func_L01_0045CDA0(moby, walker);
    height = d_01(moby + 16);
    if (height < *(f32 *)(walker + 144) - *(f32 *)(walker + 8)) {
        blocked = 1;
        *(s32 *)(walker + 148) |= 2;
    }
    if (((*(u8 *)(walker + 56) ^ 1) & 1) && *(s16 *)(walker + 194) < 5) {
        if (*(f32 *)(walker + 144) + *(f32 *)(walker + 12) < height) {
            blocked = 1;
            *(s32 *)(walker + 148) |= 1;
        }
    }
    if (*(s16 *)(walker + 192) != 0) {
        if (func_L01_00450F60(moby, walker + 80, 0) > *(f32 *)(walker + 16)) {
            blocked = 1;
            *(s32 *)(walker + 148) |= 4;
        }
    }
    if (*(s32 *)(walker + 216) != -1 && *(s16 *)(walker + 192) != 0) {
        zone = func_L01_00448FF0(moby);
        if (zone != 0 && *(u8 *)(zone + 73) != 0 && *(u16 *)(zone + 74) != 0 &&
            ((*(u16 *)(zone + 74) >> *(s32 *)(walker + 216)) & 1)) {
            blocked = 1;
            *(s32 *)(walker + 148) |= 0x200;
        }
    }
    position = moby + 16;
    if (blocked) {
        func_L01_0045B8F0(moby, walker);
        func_L01_0045CDA0(moby, walker);
        height = func_0038CF00(position, D_L01_001DFC50);
    }
    if (height <= *(f32 *)(walker + 144) + 0.005f) {
        func_003C50E8(moby, walker + 160, 0);
        if (snap != 0) {
            func_L01_00450E48(moby, (f32 *)position, 0.0f, 0.0f, *(f32 *)(walker + 144) - height);
        }
        *(u16 *)(walker + 192) += 1;
        *(u16 *)(walker + 194) = 0;
    } else if (*(f32 *)(walker + 144) + *(f32 *)(walker + 12) <= height) {
        *(u16 *)(walker + 192) = 0;
        *(u16 *)(walker + 194) += 1;
    }
    goal_distance = func_0038CF00(position, goal);
    *(f32 *)(walker + 204) = goal_distance;
    if (goal_distance <= *(f32 *)(walker + 52)) {
        *(s32 *)(walker + 148) |= 0x80;
    }
    if (*(s32 *)(walker + 56) & 0x200) {
        if (func_L01_0045D158(moby, walker)) {
            func_L01_00446BC8(moby, 0, 0x10000, position, 255.0f);
        }
    }
}
/* localdecomp:end func_L01_0045C950 */

/* localdecomp:start func_L01_0045CC18 */
#include "vu0.h"
typedef struct {
    f32 v[4];
} __attribute__((aligned(16))) V_0045CC18;
extern f32 func_L01_00451700(s32, void *, s32);
extern f32 func_L01_00448890(void *, void *, s32, f32, f32, f32, f32);
extern void func_0038D308(void *, void *);
extern void func_0038D5F0(void *, void *, void *);

/* Turns the moby about its up axis towards a direction at the walker's turn rate, and returns
   how much of the turn is left over. */
f32 func_L01_0045CC18(u8 *moby, u8 *walker, f32 *direction, s32 frame) {
    V_0045CC18 vector;
    V_0045CC18 rotation[3];
    f32 turned;
    f32 turn;

    vector = *(V_0045CC18 *)direction;
    turn = func_L01_00451700((s32)moby, &vector, frame);
    turned = 0.0f;
    func_L01_00448890(&turned, walker + 0xB4, 0, turn, *(f32 *)(walker + 0x14), *(f32 *)(walker + 0x18), 3.1415927f);
    qzero(&vector);
    vector.v[2] = *(f32 *)(walker + 0xB4);
    func_0038D308(rotation, &vector);
    func_0038D5F0(moby + 0xC0, moby + 0xC0, rotation);
    return fabs_asm(turn) - fabs_asm(*(f32 *)(walker + 0xB4));
}
/* localdecomp:end func_L01_0045CC18 */
