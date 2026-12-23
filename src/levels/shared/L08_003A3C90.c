#include "common.h"

/* localdecomp:start func_L08_003A3C90 */
extern u8 *D_L08_001DF21C;
typedef struct { u8 pad0[0x464]; u8 f464[1]; } S_003A3C90;
extern S_003A3C90 D_L08_00235280;
extern u8 D_001BBE90[];
extern s32 D_001D545C;
__asm__(".extern D_001D545C, 16");
extern s32 func_L01_00456500(u8 *, s32);
extern s32 func_L01_00456250(void *);
extern f32 func_L01_0040E548(void *, void *);

/* Tests the trigger conditions of set 0 or 1 (sel) in the moby's pvars: the tracked point is
   inside a shape group, a linked moby has been triggered or was killed within 7 units of the
   point, or a second linked moby is gone (its index is then cleared). Returns 1 if any holds. */
s32 func_L08_003A3C90(u8 *moby, s32 set)
{
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 shape_group = set ? *(s32 *)(pvars + 0x2EC) : *(s32 *)(pvars + 0x2D4);
    s32 trigger_index = set ? *(s32 *)(pvars + 0x2F4) : *(s32 *)(pvars + 0x2DC);
    s32 watched_index = set ? *(s32 *)(pvars + 0x2FC) : *(s32 *)(pvars + 0x2E4);
    u8 *trigger_moby;

    if (shape_group != -1 && func_L01_00456500(pvars + 0x220, shape_group) != 0) {
        return 1;
    }
    if (trigger_index != -1) {
        s16 uid;
        s32 kill_byte;
        u16 uid_raw;
        trigger_moby = D_L08_001DF21C + (trigger_index << 8);
        if (func_L01_00456250(trigger_moby) != 0) {
            return 1;
        }
        uid_raw = *(u16 *)(trigger_moby + 0xB2);
        uid = uid_raw;
        if (D_L08_00235280.f464[uid] != 0
            || ((kill_byte = D_001BBE90[(uid >> 1) + (D_001D545C << 10)]), ((uid_raw & 1) ? kill_byte >> 4 : kill_byte) & 7)) {
            if (func_L01_0040E548(pvars + 0x220, trigger_moby + 0x10) < 49.0f) {
                return 1;
            }
        }
    }
    if (watched_index != -1) {
        u8 *watched_moby = D_L08_001DF21C + (watched_index << 8);
        if (watched_moby == 0 || watched_moby[0x20] == 0xFE || watched_moby[0x20] == 0xFD) {
            if (set) {
                *(s32 *)(pvars + 0x2FC) = -1;
            } else {
                *(s32 *)(pvars + 0x2E4) = -1;
            }
            return 1;
        }
        return 0;
    }
    return 0;
}
/* localdecomp:end func_L08_003A3C90 */

/* localdecomp:start func_L08_003A3E20 */
extern s32 func_L01_00456500(u8 *, s32);

/* Returns 1 if the tracked point in the moby's pvars (+0x220) is inside the second shape group
   of set 0 or 1 (sel). */
s32 func_L08_003A3E20(u8 *moby, s32 set) {
    u8 *pvars = *(u8 **)(moby + 104);
    s32 shape_group;
    if (set != 0) {
        shape_group = *(s32 *)(pvars + 752);
    } else {
        shape_group = *(s32 *)(pvars + 728);
    }
    if (shape_group != -1) {
        if (func_L01_00456500(pvars + 544, shape_group) != 0) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L08_003A3E20 */
