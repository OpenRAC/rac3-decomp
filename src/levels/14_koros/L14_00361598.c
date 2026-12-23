#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L14_00361598 */
__asm__(".extern D_L14_001DF71C, 16");
extern u8 *D_L14_001DF71C;
extern char D_001A4C60[];
extern s32 func_L01_00456500(void *, s32);
extern f32 func_003C3BE8(f32, f32, f32);
extern void func_003C7C38(void *);
extern s32 func_0038CB00(void *);
/* Once the hero enters a trigger shape group, eases another moby's rotation by three angles
   (degrees) over a set time. */
void func_L14_00361598(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *target;
    f32 progress;
    if (moby[0x20] == 0) {
        moby[0x20] = 1;
    }
    switch (moby[0x20]) {
    case 1:
        if (func_L01_00456500(D_001A4C60, *(s32 *)pvars) != 0) {
            moby[0x20] = 2;
            *(s16 *)(pvars + 0x12) = (*(s16 *)(pvars + 0x10) * 5 + 2) / 6;
            *(f32 *)(pvars + 0x14) = *(f32 *)(moby + 0xF0);
            *(f32 *)(pvars + 0x18) = *(f32 *)(moby + 0xF4);
            *(f32 *)(pvars + 0x1C) = *(f32 *)(moby + 0xF8);
        }
        break;
    case 2:
        target = D_L14_001DF71C + (*(s32 *)(pvars + 0x20) << 8);
        progress = 1.0f - (f32)*(s16 *)(pvars + 0x12) / (f32)((*(s16 *)(pvars + 0x10) * 5 + 2) / 6);
        if (*(f32 *)(pvars + 4) != 0.0f) {
            *(f32 *)(target + 0xF0) = *(f32 *)(pvars + 0x14) + func_003C3BE8(0.0f, *(f32 *)(pvars + 4) * 0.017453292f, progress);
        }
        if (*(f32 *)(pvars + 8) != 0.0f) {
            *(f32 *)(target + 0xF4) = *(f32 *)(pvars + 0x18) + func_003C3BE8(0.0f, *(f32 *)(pvars + 8) * 0.017453292f, progress);
        }
        if (*(f32 *)(pvars + 0xC) != 0.0f) {
            *(f32 *)(target + 0xF8) = *(f32 *)(pvars + 0x1C) + func_003C3BE8(0.0f, *(f32 *)(pvars + 0xC) * 0.017453292f, progress);
        }
        func_003C7C38(target);
        if (func_0038CB00(pvars + 0x12) != 0) {
            moby[0x20] = 3;
        }
        break;
    case 3:
        break;
    }
}
/* localdecomp:end func_L14_00361598 */

/* localdecomp:start func_L14_00361788 */
s32 func_L14_00362868(s32, s32);
void func_L01_00404A10(void *, void *);
void func_L01_0044F450(void *, s32);
void func_L14_00361F40(void *, s32);
void func_L14_00361F98(void *, s32);
extern u8 D_L14_00362D30[];

/* Per-frame update of a beam cannon: runs its state machine and, unless that says to stop,
   places the attached parts, updates the muzzle glows and queues the beam draw. */
void func_L14_00361788(void *moby) {
    s32 pvars;

    pvars = *(s32 *)((u8 *)moby + 0x68);
    if (func_L14_00362868((s32) moby, pvars) != 0) {
        func_L01_0044F450(moby, pvars + 0x60);
        func_L14_00361F40(moby, pvars);
        func_L14_00361F98(moby, pvars);
        func_L01_00404A10(D_L14_00362D30, moby);
    }
}
/* localdecomp:end func_L14_00361788 */

/* localdecomp:start func_L14_003617F8 */
extern u16 **D_L14_001D6764;
extern u8 *D_L14_001E05D4;
extern u8 D_L14_0023B0C0[];
__asm__(".extern D_L14_001DD860, 4");
__asm__(".extern D_L14_001DD864, 4");
__asm__(".extern D_L14_001DD868, 1");
__asm__(".extern D_L14_001DD86C, 4");
__asm__(".extern D_L14_001DD898, 4");
__asm__(".extern D_L14_001DD89C, 4");
__asm__(".extern D_L14_001DD8A0, 4");
extern s32 D_L14_001DD860;
extern f32 D_L14_001DD864;
extern u8 D_L14_001DD868;
extern f32 D_L14_001DD86C;
extern s32 D_L14_001DD898;
extern f32 D_L14_001DD89C;
extern f32 D_L14_001DD8A0;
extern void func_L01_0044ED88(void *, void *, s32, s32, s32, s32, s32, s32);
extern void func_L01_0044F888(void *, s32, s32, void *, s32);
extern void func_0038D308(void *, void *);
extern void func_L14_00361E90(u8 *, u8 *, f32 *);
extern s32 func_L01_00470150(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
/* Initializes the beam cannon: sets up its attachment links, ties the two barrel transforms to
   their joints, spawns the two muzzle glows and enters state 1. Returns 4. */
s32 func_L14_003617F8(u8 *moby, u8 *pvars) {
    f32 muzzle[3];
    f32 saved_yaw;
    s32 glow;
    f32 f;
    f32 g;
    s32 q;
    u16 *entry;
    u8 *link;
    moby[0x30] = 0xFF;
    *(s16 *)(moby + 0x32) = 0x1FF;
    saved_yaw = *(f32 *)(moby + 0xF8);
    qzero(moby + 0xF0);
    func_L01_0044ED88(moby, pvars + 0x60, 5, -1, *(s32 *)pvars, -1, 7, 0);
    pvars[0xAD] = 1;
    entry = D_L14_001D6764[*(s32 *)pvars];
    while (entry != 0 && ((s16)entry[-1] >= 0 || entry == D_L14_001D6764[*(s32 *)pvars])) {
        link = D_L14_001E05D4 + ((*entry & 0x7FFF) << 5);
        if (link == 0) {
            break;
        }
        if (D_L14_0023B0C0[*(s32 *)(pvars + 4)] == link[0x1D]) {
            func_L01_0044F888(pvars + 0x60, 1, *(u16 *)(link + 0x12), pvars + 0x1F0, 0xA0);
        } else if (D_L14_0023B0C0[*(s32 *)(pvars + 8)] == link[0x1D]) {
            func_L01_0044F888(pvars + 0x60, 1, *(u16 *)(link + 0x12), pvars + 0x210, 0xA0);
        }
        entry++;
    }
    *(f32 *)(moby + 0xF8) = saved_yaw;
    func_0038D308(moby + 0xC0, moby + 0xF0);
    *(s32 *)(pvars + 0x20) = 0;
    *(s32 *)(pvars + 0x24) = 0;
    *(s32 *)(pvars + 0x28) = 0;
    *(s32 *)(pvars + 0x38) = 0;
    *(s32 *)(pvars + 0x3C) = 0;
    *(s32 *)(pvars + 0x40) = 0;
    *(s32 *)(pvars + 0x44) = 0;
    *(s32 *)(pvars + 0x48) = -1;
    func_L14_00361E90(moby, pvars, muzzle);
    glow = func_L01_00470150(muzzle, moby, D_L14_001DD860, -1, 1, -1, 0, 0x1FF, D_L14_001DD864 * 210000.0f, D_L14_001DD86C, 1.0f, D_L14_001DD868, 0);
    f = D_L14_001DD89C * 210000.0f;
    g = D_L14_001DD8A0;
    q = D_L14_001DD898;
    *(s32 *)(pvars + 0x2C) = glow;
    *(s32 *)(pvars + 0x30) = func_L01_00470150(muzzle, moby, q, -1, 0, -1, 1, 0x1FF, f, g, 1.0f, 0, 0);
    func_L01_004450F0(moby, 1, 1);
    return 4;
}
/* localdecomp:end func_L14_003617F8 */

/* localdecomp:start func_L14_00361A50 */
extern f32 func_003824E0(f32, f32);
extern f32 func_0038DB48(f32);
extern f32 func_0038DB00(f32, f32);
extern f32 func_0038DAB8(f32, f32);
/* Picks a new random aim: a pitch and a yaw within the ranges in pvars, with the yaw then pushed
   15 degrees further from the current facing. */
void func_L14_00361A50(u8 *moby, u8 *pvars) {
    *(f32 *)(pvars + 0x18) = func_003824E0(-(*(f32 *)(pvars + 0xC) * 0.017453292f), *(f32 *)(pvars + 0x10) * 0.1f * 0.017453292f);
    *(f32 *)(pvars + 0x1C) = func_0038DB48(func_003824E0(*(f32 *)(pvars + 0x50) * 0.017453292f, *(f32 *)(pvars + 0x54) * 0.017453292f));
    if (func_0038DB00(*(f32 *)(pvars + 0x1C), *(f32 *)(moby + 0xF8)) < 0.0f) {
        *(f32 *)(pvars + 0x1C) = func_0038DAB8(*(f32 *)(pvars + 0x1C), -0.2617994f);
    } else {
        *(f32 *)(pvars + 0x1C) = func_0038DAB8(*(f32 *)(pvars + 0x1C), 0.2617994f);
    }
}
/* localdecomp:end func_L14_00361A50 */

/* localdecomp:start func_L14_00361B30 */
__asm__(".extern D_L14_001DD840, 4");
__asm__(".extern D_L14_001DD844, 4");
__asm__(".extern D_L14_001DD848, 4");
__asm__(".extern D_L14_001DD84C, 4");
__asm__(".extern D_L14_001DD85C, 4");
extern f32 D_L14_001DD840;
extern f32 D_L14_001DD844;
extern f32 D_L14_001DD848;
extern f32 D_L14_001DD84C;
extern f32 D_L14_001DD85C;
extern u8 D_001A30B0[];
extern f32 func_L01_00448890(void *, void *, s32, f32, f32, f32, f32);
extern void func_0038D308(void *, void *);
extern f32 func_0038DBA0(f32, f32);
extern void func_003A4F28(s32);
extern s32 func_L01_004AA710(void *, s32);
extern s32 func_L01_004AADE8(s32, s32, void *, s32);
/* Turns the cannon's yaw and barrel pitch towards the aim angles, keeping a turning sound
   playing until both arrive. Returns 1 once aimed. */
s32 func_L14_00361B30(u8 *moby, u8 *pvars) {
    s32 yaw_done = 0;
    s32 pitch_done = 0;
    s32 sound_slot;
    u8 *slot;
    f32 t;
    func_L01_00448890(moby + 0xF8, pvars + 0x20, 0, *(f32 *)(pvars + 0x1C), D_L14_001DD844 * 0.017453292f * 0.00040000002f, D_L14_001DD844 * 0.017453292f * 0.00040000002f, D_L14_001DD840 * 0.017453292f * 0.020000001f);
    func_0038D308(moby + 0xC0, moby + 0xF0);
    func_L01_00448890(pvars + 0x1F4, pvars + 0x24, 0, *(f32 *)(pvars + 0x18), D_L14_001DD84C * 0.017453292f * 0.00040000002f, D_L14_001DD84C * 0.017453292f * 0.00040000002f, D_L14_001DD848 * 0.017453292f * 0.020000001f);
    *(f32 *)(pvars + 0x214) = *(f32 *)(pvars + 0x1F4);
    if (fabs_asm(func_0038DBA0(*(f32 *)(pvars + 0x1C), *(f32 *)(moby + 0xF8))) < D_L14_001DD85C) {
        *(s32 *)(pvars + 0x20) = 0;
        yaw_done = 1;
    }
    if (fabs_asm(func_0038DBA0(*(f32 *)(pvars + 0x18), *(f32 *)(pvars + 0x1F4))) < D_L14_001DD85C) {
        *(s32 *)(pvars + 0x24) = 0;
        pitch_done = 1;
    }
    if (yaw_done != 0 && pitch_done != 0) {
        sound_slot = *(s32 *)(pvars + 0x48);
        if (sound_slot != -1) {
            slot = D_001A30B0 + (sound_slot << 7);
            if (*(u8 **)(slot + 0xDC) == moby && slot[0xD0] != 0) {
                func_003A4F28(sound_slot);
            }
        }
        *(s32 *)(pvars + 0x48) = -1;
    } else if (func_L01_004AA710(moby, *(s32 *)(pvars + 0x48)) == 0) {
        *(s32 *)(pvars + 0x48) = func_L01_004AADE8(0x10, 4, moby, 0);
    }
    return yaw_done && pitch_done;
}
/* localdecomp:end func_L14_00361B30 */

/* localdecomp:start func_L14_00361D00 */
extern u8 *D_L14_001E05DC;
__asm__(".extern D_L14_001DD820, 4");
extern f32 D_L14_001DD820;
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE20(f32 *, void *, f32);
/* Gets the muzzle of the first barrel: the joint's first axis as the aim direction, and the
   point that far along it (plus recoil) from the moby. Writes nothing if the link is not found. */
void func_L14_00361D00(u8 *moby, u8 *pvars, void *out_muzzle, void *out_dir) {
    vu0_v4 offset;
    u8 *link;
    for (link = pvars + 0x60;; link += 0x50) {
        if (*(s32 *)(link + 0x40) == (s32)(pvars + 0x1F0)) {
            func_0038CF68(out_dir, D_L14_001E05DC + (*(s16 *)(link + 0x48) << 6), 1.0f);
            func_0038CE20((f32 *)&offset, out_dir, D_L14_001DD820 + *(f32 *)(pvars + 0x200));
            vec_add_ba(out_muzzle, &offset, moby + 0x10);
            return;
        }
        if (*(u8 *)(link + 0x4A) == 1) {
            break;
        }
    }
}
/* localdecomp:end func_L14_00361D00 */

/* localdecomp:start func_L14_00361DC0 */
extern vu0_q D_L14_001E9160;
__asm__(".extern D_L14_001DD8DC, 4");
extern f32 D_L14_001DD8DC;
extern void func_0038CE20(f32 *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, s32, s32);
/* Finds where the shot ends: traces from 5 units past the muzzle to the maximum range and stores
   the hit point, or the far end, at pvar +0x230. */
void func_L14_00361DC0(void *moby, u8 *pvars) {
    vu0_v4 muzzle;
    vu0_v4 dir;
    vu0_v4 trace_start;
    vu0_v4 trace_end;
    func_L14_00361D00(moby, pvars, &muzzle, &dir);
    func_0038CE20((f32 *)&trace_start, &dir, 5.0f);
    vec_add_ab(&trace_start, &trace_start, &muzzle);
    func_0038CE20((f32 *)&trace_end, &dir, D_L14_001DD8DC);
    vec_add_ab(&trace_end, &trace_end, &muzzle);
    if (func_003D3CB0(&trace_start, &trace_end, 2, 0, 0) != 0) {
        *(vu0_q *)(pvars + 0x230) = D_L14_001E9160;
    } else {
        *(vu0_q *)(pvars + 0x230) = *(vu0_q *)&trace_end;
    }
}
/* localdecomp:end func_L14_00361DC0 */

/* localdecomp:start func_L14_00361E90 */
__asm__(".extern D_L14_001DD824, 4");
extern f32 D_L14_001DD824;
extern void func_0038CE20(f32 *, void *, f32);
extern f32 func_0038CE68(void *, void *);
/* Writes the muzzle flash point (a set distance along the barrel from the muzzle) in the moby's
   local coordinates. */
void func_L14_00361E90(u8 *moby, u8 *pvars, f32 *out_local) {
    vu0_v4 muzzle;
    vu0_v4 dir;
    vu0_v4 point;
    vu0_v4 offset;
    func_L14_00361D00(moby, pvars, &muzzle, &dir);
    func_0038CE20((f32 *)&offset, &dir, D_L14_001DD824);
    vec_add_ba(&point, &offset, &muzzle);
    vec_sub_ba(&point, &point, moby + 0x10);
    out_local[0] = func_0038CE68(&point, moby + 0xC0);
    out_local[1] = func_0038CE68(&point, moby + 0xD0);
    out_local[2] = func_0038CE68(&point, moby + 0xE0);
}
/* localdecomp:end func_L14_00361E90 */

/* localdecomp:start func_L14_00361F40 */
typedef struct { u8 pad[0x10]; vu0_v4 v; } T_361F40;
/* Moves both muzzle glow particles to the current muzzle flash point, keeping each vector's
   fourth component. */
void func_L14_00361F40(void *moby, s32 pvars) {
    vu0_v4 local_point;
    u8 *glow0;
    u8 *glow1;
    T_361F40 *body;
    f32 w;
    func_L14_00361E90(moby, (u8 *)pvars, (f32 *)&local_point);
    glow0 = *(u8 **)(pvars + 0x2C);
    body = (T_361F40 *)(glow0 + 0x20);
    w = body->v.w;
    *(vu0_v4 *)(glow0 + 0x30) = local_point;
    body->v.w = w;
    glow1 = *(u8 **)(pvars + 0x30);
    body = (T_361F40 *)(glow1 + 0x20);
    w = body->v.w;
    *(vu0_v4 *)(glow1 + 0x30) = local_point;
    body->v.w = w;
}
/* localdecomp:end func_L14_00361F40 */

/* localdecomp:start func_L14_00361F98 */
__asm__(".extern D_L14_001DD830, 4");
__asm__(".extern D_L14_001DD838, 4");
__asm__(".extern D_L14_001DD860, 4");
__asm__(".extern D_L14_001DD870, 4");
__asm__(".extern D_L14_001DD874, 4");
__asm__(".extern D_L14_001DD878, 4");
__asm__(".extern D_L14_001DD87C, 4");
__asm__(".extern D_L14_001DD880, 4");
__asm__(".extern D_L14_001DD884, 4");
__asm__(".extern D_L14_001DD888, 4");
__asm__(".extern D_L14_001DD88C, 4");
__asm__(".extern D_L14_001DD890, 4");
__asm__(".extern D_L14_001DD894, 4");
__asm__(".extern D_L14_001DD898, 4");
__asm__(".extern D_L14_001DD8A4, 4");
__asm__(".extern D_L14_001DD8A8, 4");
__asm__(".extern D_L14_001DD8AC, 4");
__asm__(".extern D_L14_001DD8B0, 4");
__asm__(".extern D_L14_001DD8B4, 4");
__asm__(".extern D_L14_001DD8B8, 4");
__asm__(".extern D_L14_001DD8BC, 4");
__asm__(".extern D_L14_001DD8C0, 4");
__asm__(".extern D_L14_001DD8C4, 4");
__asm__(".extern D_L14_001DD8C8, 4");
extern s32 D_L14_001DD830;
extern s32 D_L14_001DD838;
extern s32 D_L14_001DD860;
extern f32 D_L14_001DD870;
extern f32 D_L14_001DD874;
extern f32 D_L14_001DD878;
extern s32 D_L14_001DD87C;
extern s32 D_L14_001DD880;
extern f32 D_L14_001DD884;
extern f32 D_L14_001DD888;
extern f32 D_L14_001DD88C;
extern s32 D_L14_001DD890;
extern s32 D_L14_001DD894;
extern s32 D_L14_001DD898;
extern f32 D_L14_001DD8A4;
extern f32 D_L14_001DD8A8;
extern f32 D_L14_001DD8AC;
extern s32 D_L14_001DD8B0;
extern s32 D_L14_001DD8B4;
extern f32 D_L14_001DD8B8;
extern f32 D_L14_001DD8BC;
extern f32 D_L14_001DD8C0;
extern s32 D_L14_001DD8C4;
extern s32 D_L14_001DD8C8;
extern f32 func_003824E0(f32, f32);
extern s32 func_0038DBD8(s32, s32, f32);
typedef struct {
    u8 pad0[4];
    s32 color;
    u8 pad8[4];
    f32 size;
} S_361F98;
/* Sets the size and color of the two muzzle glows for the cannon's state: growing while charging
   (3), flickering while held (4), shrinking while firing (5), and the idle color otherwise. */
void func_L14_00361F98(void *moby_ptr, s32 pvars_addr) {
    u8 *moby = moby_ptr;
    u8 *pvars = (u8 *)pvars_addr;
    f32 progress;
    f32 size;
    switch (moby[0x20]) {
    case 3:
        progress = 1.0f - (f32)*(s32 *)(pvars + 0x14) / (f32)D_L14_001DD830;
        size = D_L14_001DD870 + (D_L14_001DD874 - D_L14_001DD870) * progress;
        size *= func_003824E0(1.0f, D_L14_001DD878 + 1.0f);
        (*(S_361F98 **)(pvars + 0x2C))->size = size * 210000.0f;
        (*(S_361F98 **)(pvars + 0x2C))->color = func_0038DBD8(D_L14_001DD87C, D_L14_001DD880, progress);
        size = D_L14_001DD8A4 + (D_L14_001DD8A8 - D_L14_001DD8A4) * progress;
        size *= func_003824E0(1.0f, D_L14_001DD8AC + 1.0f);
        (*(S_361F98 **)(pvars + 0x30))->size = size * 210000.0f;
        (*(S_361F98 **)(pvars + 0x30))->color = func_0038DBD8(D_L14_001DD8B0, D_L14_001DD8B4, progress);
        break;
    case 4:
        size = D_L14_001DD874 * func_003824E0(1.0f, D_L14_001DD878 + 1.0f);
        (*(S_361F98 **)(pvars + 0x2C))->size = size * 210000.0f;
        size = D_L14_001DD8A8 * func_003824E0(1.0f, D_L14_001DD8AC + 1.0f);
        (*(S_361F98 **)(pvars + 0x30))->size = size * 210000.0f;
        (*(S_361F98 **)(pvars + 0x2C))->color = D_L14_001DD880;
        (*(S_361F98 **)(pvars + 0x30))->color = D_L14_001DD8B4;
        break;
    case 5:
        progress = 1.0f - (f32)*(s32 *)(pvars + 0x14) / (f32)D_L14_001DD838;
        progress *= 0.75f;
        if (progress < 1.0f) {
            size = D_L14_001DD888 - (D_L14_001DD888 - D_L14_001DD884) * progress;
            size *= func_003824E0(1.0f, D_L14_001DD88C + 1.0f);
            (*(S_361F98 **)(pvars + 0x2C))->size = size * 210000.0f;
            (*(S_361F98 **)(pvars + 0x2C))->color = func_0038DBD8(D_L14_001DD890, D_L14_001DD894, progress);
            progress *= 1.25f;
            if (progress < 1.0f) {
                size = D_L14_001DD8BC - (D_L14_001DD8BC - D_L14_001DD8B8) * progress;
                size *= func_003824E0(1.0f, D_L14_001DD8C0 + 1.0f);
                (*(S_361F98 **)(pvars + 0x30))->size = size * 210000.0f;
                (*(S_361F98 **)(pvars + 0x30))->color = func_0038DBD8(D_L14_001DD8C4, D_L14_001DD8C8, progress);
            } else {
                (*(S_361F98 **)(pvars + 0x30))->color = D_L14_001DD898;
            }
            break;
        }
    default:
        (*(S_361F98 **)(pvars + 0x2C))->color = D_L14_001DD860;
        (*(S_361F98 **)(pvars + 0x30))->color = D_L14_001DD898;
        break;
    }
}
/* localdecomp:end func_L14_00361F98 */
