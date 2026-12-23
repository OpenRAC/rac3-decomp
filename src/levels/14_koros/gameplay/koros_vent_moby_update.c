#include "common.h"

/* localdecomp:start func_L14_0035DBA8 */
#include "vu0.h"
typedef struct {
    f32 v[5];
} S_35DBA8_f;
typedef struct {
    u8 b[4];
} S_35DBA8_b;
typedef struct {
    u8 pad[0x44];
    s32 vent_frames;
    s32 vent_side;
} Choice_35DBA8;
extern S_35DBA8_f D_L14_001DD720;
extern S_35DBA8_b D_L14_001DD738[];
extern S_35DBA8_b D_L14_001DD740[];
extern S_35DBA8_b D_L14_001DD748[];
extern S_35DBA8_b D_L14_001DD750[];
__asm__(".extern D_L14_001DD6E4, 4");
extern s32 D_L14_001DD6E4;
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038D0C8(f32);
extern void func_L14_0035DA48(void *, s32);
extern void func_L01_004450F0(void *, s32, s32);
/* Picks the side of the moby that was hit. If enough health is gone, breaks off the first bangle
   still attached in that quadrant's order, starts venting from it and enters state 2. */
void func_L14_0035DBA8(void *moby_ptr, void *hit_point) {
    u8 *moby = moby_ptr;
    S_35DBA8_f quadrant_bounds = D_L14_001DD720;
    S_35DBA8_b order0 = D_L14_001DD738[0];
    S_35DBA8_b order1 = D_L14_001DD740[0];
    S_35DBA8_b order2 = D_L14_001DD748[0];
    S_35DBA8_b order3 = D_L14_001DD750[0];
    u8 *orders[4] = { order0.b, order1.b, order2.b, order3.b };
    vu0_v4 to_hit;
    u8 *pvars;
    u8 *order;
    f32 angle;
    s32 i;
    s32 j;
    s32 quarters_lost;
    s32 bangle;
    u16 bangles_left;
    pvars = *(u8 **)(moby + 0x68);
    vec_sub_ba(&to_hit, hit_point, moby + 0x10);
    to_hit.z = 0.0f;
    func_0038CF68(&to_hit, &to_hit, 1.0f);
    angle = fabs_asm(func_0038D0C8(func_0038CE68(&to_hit, moby + 0xD0)) - 1.5707964f);
    if (0.0f < func_0038CE68(&to_hit, moby + 0xC0)) {
        angle = 6.2831855f - angle;
    }
    quarters_lost = 4 - (s32)(*(f32 *)pvars / (f32)*(s16 *)(pvars + 4) * 4.0f);
    angle += 0.7853982f;
    order = order1.b;
    i = 0;
    do {
        bangles_left = *(u16 *)(moby + 0x7C);
loop:
        if (i < 4) {
            j = i++;
            if (!(quadrant_bounds.v[j] < angle)) goto loop;
            if (!(angle <= quadrant_bounds.v[i])) goto loop;
            order = orders[j];
        }
    } while (0);
    for (j = 0; j < 4; j++) {
        bangle = order[j];
        if ((bangles_left >> bangle) & 1) {
            if (quarters_lost + *(s16 *)(pvars + 0x36) >= 5) {
                func_L14_0035DA48(moby, bangle);
                func_L01_004450F0(moby, 2, -1);
                ((Choice_35DBA8 *)pvars)->vent_side = bangle;
                ((Choice_35DBA8 *)pvars)->vent_frames = (D_L14_001DD6E4 * 5 + 2) / 6;
                return;
            }
        }
    }
}
/* localdecomp:end func_L14_0035DBA8 */

/* localdecomp:start func_L14_0035DE68 */
void func_L14_0035DBA8(void *, void *);
void func_L01_004450F0(void *, s32, s32);

/* Takes the hit's damage off the health in the first pvar word. While health and bangles remain
   it reacts on the side that was hit; otherwise it clears the bangles and enters state 3. */
void func_L14_0035DE68(void *moby, void *hit) {
    f32 *health;
    f32 health_left;

    health = *(f32 **)((u8 *)moby + 0x68);
    health_left = *health - (*(f32 *)((u8 *)hit + 0x2C));
    *health = health_left;
    if ((health_left > 0.0f) && ((*(u16 *)((u8 *)moby + 0x7C)) != 0)) {
        func_L14_0035DBA8(moby, hit);
        return;
    }
    *(u16 *)((u8 *)moby + 0x7C) = 0U;
    func_L01_004450F0(moby, 3, -1);
}
/* localdecomp:end func_L14_0035DE68 */

/* localdecomp:start func_L14_0035DED8 */
void func_L14_0035D670(u8 *a0, s32 a1);
void func_L14_0035DE68(void *a0, void *a1);
void func_L01_00439880(u8 *a0, u16 *a1, s32 *a2);
void func_L01_004450F0(void *a0, s32 a1, s32 a2);
extern s32 func_L01_00447490(void *, s32, s32);
extern s32 func_0038CAD0(void *);
/* Update of a moby that loses bangles as it is damaged: state 0 reads the bangles and health,
   state 1 waits for hits, state 2 vents from the broken side until a timer ends. */
void func_L14_0035DED8(u8 *moby) {
    u16 bangle_mask;
    s32 bangle_count;
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 hit;
    switch (moby[0x20]) {
    case 0:
        func_L01_00439880(moby, &bangle_mask, &bangle_count);
        *(u16 *)(moby + 0x7C) = bangle_mask;
        *(f32 *)pvars = *(s32 *)(pvars + 0x40);
        *(u16 *)(pvars + 4) = *(u16 *)(pvars + 0x40);
        *(u16 *)(pvars + 0x36) = bangle_count;
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1:
        hit = func_L01_00447490(moby, 1, 1);
        if (hit != 0) {
            func_L14_0035DE68(moby, (void *)hit);
        }
        break;
    case 2:
        func_L14_0035D670(moby, *(s32 *)(pvars + 0x48));
        if (func_0038CAD0(pvars + 0x44) != 0) {
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    }
    moby[0xA8] = 0xFF;
}
/* localdecomp:end func_L14_0035DED8 */

/* localdecomp:start func_L14_0035DFE0 */
extern u8 D_L14_001D66B0;
extern s32 func_L01_00447490(void *, s32, s32);
extern void func_003A52A0(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, u8 *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32);
extern void func_L02_00429840(void *, void *, s32, s32, u8 *, u32, s32, s32, f32, f32, f32, f32);
extern void func_L01_00451E78(void *, s32, f32);
extern void func_003C2880(void *);
/* Update of a breakable object: once hit it plays its class sound, throws debris and glinting
   pieces, drops bolts and removes itself. */
void func_L14_0035DFE0(u8 *moby) {
    if (func_L01_00447490(moby, -1, 0) != 0) {
        func_003A52A0(0, 0, moby);
        func_L01_00451FE0(moby, 0xF, &D_L14_001D66B0, 0xFF, 0xB4, 0, 0, 0x23, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f, 0, 3);
        func_L02_00429840(moby, moby + 0x10, 5, 0, &D_L14_001D66B0, 0x463C5028, 0, 0xD0, 4.0f, 8.0f, 1.5f, 2.5f);
        func_L01_00451E78(moby, 1, 0.0f);
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L14_0035DFE0 */
