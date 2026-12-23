#include "common.h"

/* declared by functions of L40_00420998.c, which this file was cut from */
extern s32 func_L39_005F33E0(s32, s32, u8 *);

/* localdecomp:start func_L40_00421920 */
extern u8 *D_L40_0035746C __attribute__((section(".data")));
extern u16 *D_L40_0028EA20[];
extern u8 *D_L40_0024845C;
__asm__(".extern D_L40_0024845C, 16");
extern s32 D_L40_00248498;
extern u8 D_L40_00249FC0[];
extern s32 func_L40_0053DAE8(s32, s32);
extern f32 func_003C3D30(void *, s32, s32, f32);
extern void func_L01_004450F0(u8 *, s32, s32);
extern s32 func_L40_0053F850(void *, void *, s32);
extern s32 func_L40_0053F018(void *);
extern void func_L39_0066C470(s32);
extern void func_L40_00421300(s32, u8 *);
extern void func_L40_00420A38(u8 *, u8 *);
extern f32 func_L01_0040E548(void *, void *);
extern void func_L01_004472C0(void *);
typedef struct { u8 pad[0x88]; s32 a[1]; } S_00421920;
typedef struct { u8 pad[0x310]; u8 *a310[6]; s32 a328[6]; } R_00421920;
typedef s32 u128_00421920 __attribute__((mode(TI)));
typedef union {
    u128_00421920 q;
    f32 f[4];
} V_00421920;

/* One frame of a Shock Droid spawner (called by droid_spawner_net_update). State 0: adds it to
   the target registry, sets its target variables (health from pVar +0x2B4), puts up to 6 of the
   mobys in its group into its list (pVar +0x310) and starts state 1. Then it takes hits
   (func_L40_0053F850), sends the destroy message when it died, handles messages and updates its
   parts (func_L40_00420A38). @param moby the spawner moby @param pvar its pVar @param uid its
   guber UID */
void func_L40_00421920(u8 *moby, u8 *pvar, s32 uid) {
    V_00421920 pos;
    u16 *group_entry;
    u8 *linked_moby;
    u8 *class_data;
    s32 part_count;
    s32 hit_result;
    f32 old_health;

    if (moby[0x20] == 0) {
        func_L40_0053DAE8(uid, ((S_00421920 *)D_L40_0035746C)->a[*(s32 *)(pvar + 0x290)]);
        *(u16 *)(pvar + 0x118) &= 0xFFFC;
        pvar[0xF0] = 3;
        pvar[0x128] = 0xFF;
        pvar[0xF1] = 0xFF;
        pvar[0xF2] = 0xFF;
        *(f32 *)(pvar + 0x13C) = 0.0005f;
        *(f32 *)(pvar + 0x138) = 0.0001f;
        *(f32 *)(pvar + 0x30) = *(f32 *)(pvar + 0x2B4);
        pvar[0x3E] = 1;
        *(s32 *)(pvar + 0x298) = 0;
        pos.q = *(u128_00421920 *)(moby + 0x10);
        pos.f[2] += 1.0f;
        *(f32 *)(moby + 0x18) = func_003C3D30(&pos, 0, 0, 0.5f);
        part_count = 0;
        group_entry = D_L40_0028EA20[*(s32 *)(pvar + 0x464)];
        while ((*(s32 *)(pvar + 0x464) & 0xFF) != 0xFF && *(s32 *)(pvar + 0x464) <= D_L40_00248498 && group_entry != 0
               && ((s16)group_entry[-1] >= 0 || group_entry == D_L40_0028EA20[*(s32 *)(pvar + 0x464)])) {
            linked_moby = D_L40_0024845C + ((*group_entry & 0x7FFF) << 8);
            if (linked_moby == 0) {
                break;
            }
            if (part_count < 6) {
                ((R_00421920 *)pvar)->a310[part_count] = linked_moby;
                ((R_00421920 *)pvar)->a328[part_count] = 0;
                part_count++;
            }
            class_data = *(u8 **)(linked_moby + 0x24);
            *(u16 *)(linked_moby + 0x34) &= 0xFFBE;
            *(u16 *)(linked_moby + 0x34) |= *(u16 *)(class_data + 0x44) & 0x1000;
            *(s32 *)(linked_moby + 0x98) = *(s32 *)(class_data + 0x10);
            group_entry++;
        }
        func_L01_004450F0(moby, 1, -1);
    }
    *(u16 *)(moby + 0x34) |= 0x1000;
    old_health = *(f32 *)(pvar + 0x30);
    hit_result = func_L40_0053F850(moby, pvar + 0xE0, 0);
    if (old_health != *(f32 *)(pvar + 0x30)) {
        func_L39_005F33E0(1, 0, moby);
    }
    if (hit_result == 4 || *(f32 *)(pvar + 0x30) < 0.0f) {
        if (func_L40_0053F018(moby) != 0 || *(f32 *)(pvar + 0x30) < 0.0f) {
            func_L39_0066C470(uid);
        }
    }
    func_L40_00421300(uid, moby);
    func_L40_00420A38(moby, pvar);
    if (moby[0x31] != 0 && func_L01_0040E548(D_L40_00249FC0, moby + 0x10) < 256.0f) {
        func_L01_004472C0(moby);
        moby[0x6F] = 0xF;
    }
}
/* localdecomp:end func_L40_00421920 */

/* localdecomp:start func_L40_00421C08 */
#include "vu0.h"

extern u8 *D_L40_0035746C __attribute__((section(".data")));
extern s32 *D_L40_0028FD80[];
extern u8 D_001FE020[];
extern s32 D_L40_00247690;
__asm__(".extern D_L40_00247690, 4");
extern s32 D_L40_00247704;
__asm__(".extern D_L40_00247704, 4");
extern f32 D_L40_00247700;
__asm__(".extern D_L40_00247700, 4");
extern f32 D_L40_002476FC;
__asm__(".extern D_L40_002476FC, 4");
extern void func_L39_0066C470(s32);
extern void func_L40_0053F6E0(void *);
extern void func_L39_005F2FF8(void *, s32);
extern void func_L01_004450F0(u8 *, s32, s32);
extern void func_L40_00421920(u8 *, u8 *, s32);
extern s32 func_L01_004561B8(u8 *);
extern void func_003C2F58(void *, s32, void *);
extern void *func_L40_00421FE0(void *, void *, void *, void *, void *, void *, s32, s32, s32);
extern void func_003C3A10(void *, s32, s32, s32);
extern f32 func_0038D160(f32, f32);
extern void func_L01_004455E8(void *, void *, f32, f32, f32, f32);
extern f32 func_L39_005B44C8(void);
extern f32 func_0038D0B0(f32);
extern f32 func_0038D098(f32);
extern s32 func_L39_005F33E0(s32, s32, u8 *);
extern void func_L01_0045A748(void *, void *);
extern s32 func_L01_00454370(void *, void *);

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_00421C08;

typedef struct {
    u8 p0[0x88];
    s32 f88[1];
} S2_00421C08;

/* droid_spawner_net_update: Guber update of the Shock Droid spawner: copies the team, handles death, runs droid_spawner_tick and then the state: 2 (spawning) plays its animation and shows the droid's target position, 1 hovers along its path (sine bobbing) with its hum, 3 recovers from a hit.
 * @param m the spawner moby.
 */
void func_L40_00421C08(u8 *moby) {
    u8 *pvar = *(u8 **)(moby + 0x68);
    u8 *guber = *(u8 **)(moby + 0x90);
    s32 uid = *(s32 *)guber;
    u8 *sound_slot;
    f32 s, angle, hover_z;
    V_00421C08 pos;
    V_00421C08 zero;

    *(s32 *)(guber + 0x18) = ((S2_00421C08 *)D_L40_0035746C)->f88[*(s32 *)(pvar + 0x290)];
    if (pvar[0x3E] == 2) {
        func_L39_0066C470(uid);
        func_L40_0053F6E0(moby);
        *(s32 *)(moby + 0x98) = 0;
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & ~0x1000;
        func_L39_005F2FF8(moby, 1);
        func_L01_004450F0(moby, 0x25, -1);
        return;
    }
    func_L40_00421920(moby, pvar, uid);
    switch (moby[0x20]) {
    case 2:
        if (func_L01_004561B8(moby) != 0) {
            func_003C2F58(moby, D_L40_00247690, &pos);
            qzero(&zero);
            func_L40_00421FE0(moby, &pos, &zero, pvar + 0x2D0, &zero, moby + 0xF0, (D_L40_00247704 * 5 + 2) / 6, 0, 0);
        }
        if (moby[0x43] != 2) {
            func_003C3A10(moby, 2, 0, 8);
        }
        angle = func_0038D160(*(f32 *)(pvar + 0x2D0) - *(f32 *)(moby + 0x10), *(f32 *)(pvar + 0x2D4) - *(f32 *)(moby + 0x14));
        func_L01_004455E8(moby, pvar + 0x458, angle, 0.0025132743f, 0.0025132743f, 0.12566371f);
        s = (f32)*(s32 *)(pvar + 0x460) / 100.0f;
        *(f32 *)(pvar + 0x2FC) = s / 3.0f;
        *(f32 *)(pvar + 0x30C) = (s + s) / 3.0f;
        angle = func_L39_005B44C8();
        *(f32 *)(pvar + 0x2F4) = func_0038D0B0(angle) * 0.25f * s;
        *(f32 *)(pvar + 0x2F8) = func_0038D098(angle) * 0.25f * s;
        *(f32 *)(pvar + 0x304) = func_0038D0B0(angle) * 0.25f * s;
        *(f32 *)(pvar + 0x308) = func_0038D098(angle) * 0.25f * s;
        if ((*(s32 *)(pvar + 0x460))++ >= 0x54) {
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    case 1:
        func_L01_004561B8(moby);
        if (*(s32 *)(pvar + 0x2AC) == -1
            || *(u8 **)((sound_slot = D_001FE020 + *(s32 *)(pvar + 0x2AC) * 0x80) + 0xDC) != moby
            || sound_slot[0xD0] == 0) {
            *(s32 *)(pvar + 0x2AC) = func_L39_005F33E0(3, 4, moby);
        }
        if (moby[0x43] != 1) {
            func_003C3A10(moby, 1, 0, 8);
        }
        func_L01_0045A748(moby, &((V_00421C08 *)D_L40_0028FD80[*(s32 *)(pvar + 0x454)])[*(s32 *)(pvar + 0x450) + 1]);
        s = func_0038D0B0(*(f32 *)(pvar + 0x348) * 0.017453292f);
        hover_z = *(f32 *)(pvar + 0x230) + 0.6f + D_L40_002476FC * s;
        *(f32 *)(pvar + 0x348) += D_L40_00247700;
        if (*(f32 *)(pvar + 0x348) >= 360.0f) {
            *(f32 *)(pvar + 0x348) = 0.0f;
        }
        *(f32 *)(moby + 0x18) = hover_z;
        *(s32 *)(pvar + 0x460) = 0;
        break;
    case 3:
        func_L01_004561B8(moby);
        if (func_L01_00454370(moby, pvar + 0xE0) & 2) {
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    }
}
/* localdecomp:end func_L40_00421C08 */
