#include "common.h"

/* localdecomp:start func_L07_003B90F0 */
void func_L01_004450F0(void *, s32, s32);
void func_L01_004AA7E8(void *, s32);

/* Update of a simple prop: state 0 sets up its visibility and collision and enters state 1;
   state 2 stops its sounds, hides it and removes its collision. */
void func_L07_003B90F0(u8 *moby) {
    u8 *moby_class;
    s32 mode_flags;

    switch (*(u8 *)(moby + 0x20)) {
    case 0:
        *(u8 *)(moby + 0x30) = 0xFF;
        mode_flags = *(u16 *)(moby + 0x34);
        moby_class = *(u8 **)(moby + 0x24);
        mode_flags = mode_flags & 0xFFBE;
        *(u16 *)(moby + 0x34) = mode_flags;
        mode_flags = mode_flags | (*(u16 *)(moby_class + 0x44) & 0x1000);
        *(u16 *)(moby + 0x34) = mode_flags;
        mode_flags = mode_flags | 2;
        *(s32 *)(moby + 0x98) = *(s32 *)(moby_class + 0x10);
        *(s32 *)(moby + 0x98) = *(s32 *)(moby_class + 0x10);
        *(u16 *)(moby + 0x34) = mode_flags;
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1:
        break;
    case 2:
        *(s32 *)(moby + 0x98) = 0;
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        func_L01_004AA7E8(moby, 1);
        *(s32 *)(moby + 0x98) = 0;
        *(u16 *)(moby + 0x34) = *(u16 *)(moby + 0x34) | 2;
        break;
    }
}
/* localdecomp:end func_L07_003B90F0 */

/* localdecomp:start func_L07_003B91C8 */
/* localdecomp:start func_L07_003B91C8 */
typedef struct { u8 kind[8], extra[8]; s16 a[8], b[8], c[8], d[8]; s32 params[8]; s32 index1, index3, index2, slot; u8 *target; } Data_003B91C8;
extern s16 *D_L07_0021C020[];

extern u8 *D_L07_001DF41C;
__asm__(".extern D_L07_001DF41C, 16");
extern s32 D_L07_001DF458;
extern s32 func_L07_003A7178_003B91C8(u8 *, u8 *, s32, u8, s32);
extern s32 func_L07_003BA000_003B91C8(u8 *, u8 *, u8, s32, u8, s32);
extern s32 func_L07_003A6C90(u8 *, u8 *, s16, s16, s16, s16, s32, u8, s32);

/* Starts a placer moby for a challenge: by the kind set for that challenge, moves the first free
   member of one of its three groups to the placer's position, remembers it and enters state 2. */
void func_L07_003B91C8(u8 *moby, s32 challenge, s32 controller) {
    Data_003B91C8 *vars;
    s16 *entry;
    u8 *target;
    s32 placed;
    s16 *first_entry;
    u8 *first_target;
    *(u16 *)(moby + 0x34) &= 0xFFFD;
    vars = *(Data_003B91C8 **)(moby + 0x68);
    vars->slot = challenge;
    switch (vars->kind[challenge]) {
    case 0: break;
found1:
    vars->target = first_target;
    goto done;
found:
    vars->target = target;
    goto done;
    case 1:
        first_entry = D_L07_0021C020[vars->index1];
        while ((vars->index1 & 255) != 255 &&
               vars->index1 <= D_L07_001DF458 && first_entry != 0 &&
               (first_entry[-1] >= 0 || first_entry == D_L07_0021C020[vars->index1])) {
            first_target = D_L07_001DF41C + ((*first_entry & 0x7FFF) << 8);
            if (first_target == 0) break;
            placed = func_L07_003A7178_003B91C8(first_target, moby + 0x10, controller, moby[0x21], vars->params[challenge]);
            if (placed) {
                goto found1;
            }
            first_entry++;
        }
        break;
    case 2:
        entry = D_L07_0021C020[vars->index2];
        while ((vars->index2 & 255) != 255 &&
               vars->index2 <= D_L07_001DF458 && entry != 0 &&
               (entry[-1] >= 0 || entry == D_L07_0021C020[vars->index2])) {
            target = D_L07_001DF41C + ((*entry & 0x7FFF) << 8);
            if (target == 0) break;
            placed = func_L07_003BA000_003B91C8(target, moby + 0x10, vars->extra[challenge], controller, moby[0x21], vars->params[challenge]);
            if (placed) {
                goto found;
            }
            entry++;
        }
        break;
    case 3:
        entry = D_L07_0021C020[vars->index3];
        while ((vars->index3 & 255) != 255 &&
               vars->index3 <= D_L07_001DF458 && entry != 0 &&
               (entry[-1] >= 0 || entry == D_L07_0021C020[vars->index3])) {
            target = D_L07_001DF41C + ((*entry & 0x7FFF) << 8);
            if (target == 0) break;
            placed = func_L07_003A6C90(target, moby + 0x10, vars->d[challenge], vars->a[challenge], vars->b[challenge], vars->c[challenge], controller, moby[0x21], vars->params[challenge]);
            if (placed) {
                goto found;
            }
            entry++;
        }
        break;
    }
done:
    func_L01_004450F0(moby, 2, -1);
}
/* localdecomp:end func_L07_003B91C8 */
/* localdecomp:end func_L07_003B91C8 */

/* localdecomp:start func_L07_003B94E0 */
void func_L07_003A71E8(s32);
void func_L07_003BA098(s32);
void func_L07_003A6EA8(s32);
void func_L01_004450F0(void *, s32, s32);

/* Resets a placer moby: returns the object it moved for the current challenge to where it was
   and goes back to state 0. */
void func_L07_003B94E0(void *moby) {
    void *vars;
    u8 kind;

    *(u16 *)((u8 *)moby + 0x34) = (u16)(*(u16 *)((u8 *)moby + 0x34) & 0xFFFD);
    vars = *(void **)((u8 *)moby + 0x68);
    kind = *(u8 *)((u8 *)vars + *(s32 *)((u8 *)vars + 0x7C));
    switch (kind) {
    case 1:
        func_L07_003A71E8(*(s32 *)((u8 *)vars + 0x80));
        break;
    case 2:
        func_L07_003BA098(*(s32 *)((u8 *)vars + 0x80));
        break;
    case 3:
        func_L07_003A6EA8(*(s32 *)((u8 *)vars + 0x80));
        break;
    case 0:
    default:
        break;
    }
    *(s32 *)((u8 *)vars + 0x7C) = 0;
    func_L01_004450F0(moby, 0, -1);
}
/* localdecomp:end func_L07_003B94E0 */

/* localdecomp:start func_L07_003B9590 */
typedef int Q_003B9590 __attribute__((mode(TI)));
typedef struct {
    s32 w0;
    u8 p4[0x2C];
    s32 on[4];
    s32 handle[4];
    u8 p50[0x10];
    s32 w60;
} P_003B9590;

extern u8 D_001A4C60[];
extern s32 func_00382380(void *, s32, s32);
extern s32 func_L01_00445AD0(s32, s32, s32);
extern s32 func_L01_003F2A50(s32, s32);
void func_L01_003F2AF8(s32, s32);
void func_L07_003B98E0(void *);
void func_L07_003B96F8(u8 *, s32);

/* Update of a camera volume trigger: adds a camera volume while the hero is inside its cuboid
   (and, if a group is set, while that group has mobys left), and removes it otherwise. */
void func_L07_003B9590(u8 *moby) {
    Q_003B9590 hero_position;
    P_003B9590 *vars;
    s32 i;
    s32 volume;

    hero_position = *(Q_003B9590 *)D_001A4C60;
    vars = *(P_003B9590 **)(moby + 0x68);
    i = 0;
    switch (moby[0x20]) {
    case 0:
        func_L07_003B98E0(moby);
        break;
    case 1:
        break;
    case 2:
        if (func_00382380(&hero_position, vars->w0, 0) && vars->on[i] == 0
            && (vars->w60 == -1 || func_L01_00445AD0(vars->w60, -1, 0))) {
            volume = func_L01_003F2A50(0, 5);
            vars->on[i] = 1;
            vars->handle[i] = volume;
            func_L07_003B96F8(moby, i);
        } else if (vars->on[i] != 0) {
            if (!func_00382380(&hero_position, vars->w0, 0)
                || (vars->w60 != -1 && !func_L01_00445AD0(vars->w60, -1, 0))) {
                func_L01_003F2AF8(0, vars->handle[i]);
                vars->on[i] = 0;
            }
        }
        break;
    }
}
/* localdecomp:end func_L07_003B9590 */

/* localdecomp:start func_L07_003B96F8 */
typedef int Q_003B96F8 __attribute__((mode(TI)));
typedef struct { u8 pad[0x40]; u8 *targets[1]; } Data_003B96F8;
/* Copies the trigger's settings over the camera volume it added; a field holding -1 (or 0 for
   the four bytes) leaves the volume's own value. */
void func_L07_003B96F8(u8 *moby, s32 index) {
    Data_003B96F8 *vars = *(Data_003B96F8 **)(moby + 0x68);
    if (*(f32 *)((u8 *)vars + 4) != -1.0f)
        *(f32 *)(vars->targets[index] + 0) = *(f32 *)((u8 *)vars + 4);
    if (*(f32 *)((u8 *)vars + 8) != -1.0f)
        *(f32 *)(vars->targets[index] + 4) = *(f32 *)((u8 *)vars + 8);
    if (*(f32 *)((u8 *)vars + 12) != -1.0f)
        *(f32 *)(vars->targets[index] + 8) = *(f32 *)((u8 *)vars + 12);
    if (*(f32 *)((u8 *)vars + 16) != -1.0f)
        *(f32 *)(vars->targets[index] + 12) = *(f32 *)((u8 *)vars + 16);
    if (*(f32 *)((u8 *)vars + 20) != -1.0f)
        *(f32 *)(vars->targets[index] + 16) = *(f32 *)((u8 *)vars + 20);
    if (*(f32 *)((u8 *)vars + 24) != -1.0f)
        *(f32 *)(vars->targets[index] + 20) = *(f32 *)((u8 *)vars + 24);
    if (*(s16 *)((u8 *)vars+0x1C) != -1)
        *(u8 *)(vars->targets[index]+0x18) = *(s16 *)((u8 *)vars+0x1C);
    if (*(s16 *)((u8 *)vars+0x1E) != -1)
        *(u16 *)(vars->targets[index]+0x1A) = *(s16 *)((u8 *)vars+0x1E);
    if (((u8 *)vars)[32] != 0)
        (vars->targets[index])[28] = ((u8 *)vars)[32];
    if (((u8 *)vars)[33] != 0)
        (vars->targets[index])[29] = ((u8 *)vars)[33];
    if (((u8 *)vars)[34] != 0)
        (vars->targets[index])[30] = ((u8 *)vars)[34];
    if (((u8 *)vars)[35] != 0)
        (vars->targets[index])[31] = ((u8 *)vars)[35];
    if (*(s16 *)((u8 *)vars+36) != -1)
        *(u16 *)(vars->targets[index]+48) = *(s16 *)((u8 *)vars+36);
    if (*(s16 *)((u8 *)vars+38) != -1)
        *(u16 *)(vars->targets[index]+50) = *(s16 *)((u8 *)vars+38);
    if (*(f32 *)((u8 *)vars+0x50) != -1.0f)
        *(Q_003B96F8 *)(vars->targets[index]+0x20) = *(Q_003B96F8 *)((u8 *)vars+0x50);
}
/* localdecomp:end func_L07_003B96F8 */

/* localdecomp:start func_L07_003B98E0 */
void func_L01_003F2AF8(s32, s32);
void func_L01_004450F0(void *, s32, s32);

/* Removes the trigger's camera volume if it has one, sets mode bit 2 and returns to state 1. */
void func_L07_003B98E0(void *moby) {
    void *vars;

    vars = *(void **)((u8 *)moby + 0x68);
    if ((*(s32 *)((u8 *)vars + 0x30)) != 0) {
        func_L01_003F2AF8(0, (*(s32 *)((u8 *)vars + 0x40)));
        *(s32 *)((u8 *)vars + 0x30) = 0;
    }
    *(u16 *)((u8 *)moby + 0x34) = (u16) ((*(u16 *)((u8 *)moby + 0x34)) | 2);
    func_L01_004450F0(moby, 1, -1);
}
/* localdecomp:end func_L07_003B98E0 */

/* localdecomp:start func_L07_003B9948 */
extern void func_L01_004450F0(void *, int, int);

/* Turns the trigger on (state 2) if it is flagged for this challenge. */
void func_L07_003B9948(char *moby, unsigned char challenge)
{
    if (*(unsigned char *)(*(char **)(moby + 0x68) + challenge + 0x64) != 0) {
        *(unsigned short *)(moby + 0x34) &= 0xFFFD;
        func_L01_004450F0(moby, 2, -1);
    }
}
/* localdecomp:end func_L07_003B9948 */
