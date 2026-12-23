#include "common.h"

/* localdecomp:start func_L07_003CA7D8 */
void func_L01_004450F0(void *, s32, s32);
s32 func_L01_004561B8(void *);
s32 func_L07_003CA8A0(void *);
void func_L07_003CA918(void *);
void func_L07_003CAA48(void *);

/* Update of a controller that enables its group of mobys until both of its two linked mobys pass
   func_L07_003B28B8, then disables the group, and switches back if that stops holding. */
void func_L07_003CA7D8(void *moby) {
    u8 state;

    if ((*(u8 *)((u8 *)moby + 0x20)) == 0) {
        *(u8 *)((u8 *)moby + 0x20) = 1U;
    }
    state = *(u8 *)((u8 *)moby + 0x20);
    switch (state) {                              /* irregular */
    case 1:
        if (func_L01_004561B8(moby) != 0) {
            func_L07_003CAA48(moby);
        }
        if (func_L07_003CA8A0(moby) != 0) {
            func_L01_004450F0(moby, 2, -1);
            return;
        }
        return;
    case 2:
        if (func_L01_004561B8(moby) != 0) {
            func_L07_003CA918(moby);
        }
        if (func_L07_003CA8A0(moby) == 0) {
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    }
}
/* localdecomp:end func_L07_003CA7D8 */

/* localdecomp:start func_L07_003CA8A0 */
extern u8 *D_L07_001DF41C;
__asm__(".extern D_L07_001DF41C, 16");
s32 func_L07_003B28B8(void *);

/* Returns 1 if both linked mobys are set and each passes func_L07_003B28B8. */
s32 func_L07_003CA8A0(void *moby) {
    s32 i;
    s32 *links = *(s32 **)((char *)moby + 0x68);
    for (i = 0; i < 2; i++, links++) {
        if (*links == -1) {
            return 0;
        }
        if (func_L07_003B28B8(D_L07_001DF41C + (*links << 8)) == 0) {
            return 0;
        }
    }
    return 1;
}
/* localdecomp:end func_L07_003CA8A0 */

/* localdecomp:start func_L07_003CA918 */
extern u16 *D_L07_0021C020[];
extern u8 *D_L07_001DF41C;
__asm__(".extern D_L07_001DF41C, 16");
extern u8 *D_001DF41C;
extern s32 D_L07_001DF458;
extern s32 func_L07_003BAC58(u8 *);

/* Disables the controller's single moby and every member of its moby group for which
   func_L07_003BAC58 returns 0: flags them, clears byte 0x31 and drops their collision. */
void func_L07_003CA918(void *moby_ptr) {
    u8 *moby = moby_ptr;
    u8 *vars = *(u8 **)(moby + 0x68);
    u16 *member;
    u8 *other;

    if (*(s32 *)(vars + 8) != -1) {
        other = D_001DF41C + (*(s32 *)(vars + 8) << 8);
        if (func_L07_003BAC58(other) == 0) {
            *(s32 *)(other + 0x98) = 0;
            other[0x31] = 0;
            *(u16 *)(other + 0x34) |= 3;
        }
    }
    if (*(s32 *)(vars + 0xC) == -1) return;
    member = D_L07_0021C020[*(s32 *)(vars + 0xC)];
    while ((*(s32 *)(vars + 0xC) & 0xFF) != 0xFF && *(s32 *)(vars + 0xC) <= D_L07_001DF458 && member != 0 &&
           ((s16)member[-1] >= 0 || member == D_L07_0021C020[*(s32 *)(vars + 0xC)])) {
        other = D_L07_001DF41C + ((*member & 0x7FFF) << 8);
        if (other == 0) break;
        if (func_L07_003BAC58(other) == 0) {
            *(s32 *)(other + 0x98) = 0;
            other[0x31] = 0;
            *(u16 *)(other + 0x34) |= 3;
        }
        member++;
    }
}
/* localdecomp:end func_L07_003CA918 */

/* localdecomp:start func_L07_003CAA48 */
extern u16 *D_L07_0021C020[];
extern u8 *D_L07_001DF41C;
__asm__(".extern D_L07_001DF41C, 16");
extern u8 *D_001DF41C;
extern s32 D_L07_001DF458;
extern s32 func_L07_003BAC58(u8 *);

/* Enables the controller's single moby and every member of its moby group for which
   func_L07_003BAC58 returns 0: clears the hidden flags and restores collision. */
void func_L07_003CAA48(void *moby_ptr) {
    u8 *moby = moby_ptr;
    u8 *vars = *(u8 **)(moby + 0x68);
    u16 *member;
    u8 *other;

    if (*(s32 *)(vars + 8) != -1) {
        other = D_001DF41C + (*(s32 *)(vars + 8) << 8);
        if (func_L07_003BAC58(other) == 0) {
            other[0x31] = 1;
            *(u16 *)(other + 0x34) &= 0xFFFC;
            *(s32 *)(other + 0x98) = *(s32 *)(*(u8 **)(other + 0x24) + 0x10);
        }
    }
    if (*(s32 *)(vars + 0xC) == -1) return;
    member = D_L07_0021C020[*(s32 *)(vars + 0xC)];
    while ((*(s32 *)(vars + 0xC) & 0xFF) != 0xFF && *(s32 *)(vars + 0xC) <= D_L07_001DF458 && member != 0 &&
           ((s16)member[-1] >= 0 || member == D_L07_0021C020[*(s32 *)(vars + 0xC)])) {
        other = D_L07_001DF41C + ((*member & 0x7FFF) << 8);
        if (other == 0) break;
        if (func_L07_003BAC58(other) == 0) {
            other[0x31] = 1;
            *(u16 *)(other + 0x34) &= 0xFFFC;
            *(s32 *)(other + 0x98) = *(s32 *)(*(u8 **)(other + 0x24) + 0x10);
        }
        member++;
    }
}
/* localdecomp:end func_L07_003CAA48 */
