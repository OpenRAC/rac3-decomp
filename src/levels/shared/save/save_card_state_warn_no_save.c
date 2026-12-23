#include "common.h"

/* localdecomp:start func_L39_005A5C90 */
extern s32 D_001D4CE8_sda;
extern s32 D_001D4CEC_sda;
extern s32 D_001A43E8[];

/* Save screen state 27, warning about a card without a save: either answer (flags 0x2020) goes
   back to the no-save state. */
void func_L39_005A5C90(void)
{
    s32 flags;
    s32 card_type;

    card_type = D_001A43E8[0];
    if (2 != card_type) {
        D_001D4CE8_sda = 4;
        return;
    }
    flags = D_001D4CEC_sda;
    if (flags & 0x2020) {
        s32 new_flags = flags & ~0x20;
        *(s32 *)0x002403F8 = 14;
        *(s32 *)0x002403FC = new_flags & ~0x2000;
    }
}
/* localdecomp:end func_L39_005A5C90 */

/* localdecomp:start func_L39_005A5CE8 */
extern s32 D_L39_002403FC;
extern s32 D_L39_002403F8;
__asm__(".extern D_L39_002403FC, 16");
__asm__(".extern D_L39_002403F8, 16");
extern s32 D_001A43E8[];
extern void func_0039C028(void);
/* Save screen state 33, asks before overwriting a slot: 'no' (flag 0x20) returns to the has-save
   state, 'yes' (flag 0x2000) starts the save. */
void func_L39_005A5CE8(void) {
    s32 next_state;
    if (D_001A43E8[0] != 2) {
        next_state = 4;
    } else {
        s32 flags = D_L39_002403FC;
        if (flags & 0x20) {
            func_0039C028();
            next_state = 0x12;
        } else if (flags & 0x2000) {
            next_state = 0x1D;
        } else {
            return;
        }
    }
    D_L39_002403F8 = next_state;
}
/* localdecomp:end func_L39_005A5CE8 */

/* localdecomp:start func_L39_005A5D48 */
typedef struct S_005A5D48 { s32 pad0[4]; s32 info_result; s32 pad14[0x4D]; s32 x148; } S_005A5D48;
extern S_005A5D48 D_001A43E0;
extern s32 D_L39_002430A4;
extern s32 D_L39_002430A8;
extern s32 D_L39_002430AC;
extern s32 D_L39_002430B0;
extern s32 D_L39_002430B4;
extern s32 D_L39_002403FC_005A5D48;
extern u8 D_L39_0024BE70;
extern u8 D_L39_0024BE78;
extern s32 D_L39_002403FC;
__asm__(".extern D_L39_0024BE78, 16");
__asm__(".extern D_L39_002403FC, 16");
extern s32 func_0039BE48();
extern void func_0039C028(void);

/* Requests a new save in a slot: if the slot number is accepted, sets flag 0x10, drops the load,
   save and message requests and keeps only on_created as a callback. Returns 1, or 0 for a bad
   slot. */
s32 func_L39_005A5D48(s32 slot, s32 on_created)
{
    s32 accepted = func_0039BE48(slot);
    if (accepted != 0) {
        s32 flags = D_L39_002403FC_005A5D48;
        flags |= 0x10;
        flags &= ~4;
        flags &= ~2;
        D_L39_002430B4 = on_created;
        D_001A43E0.x148 = 0;
        D_L39_002403FC = flags & ~0x40;
        D_001A43E0.info_result = 0;
        D_L39_002430A4 = 0;
        D_L39_002430A8 = 0;
        D_L39_002430AC = 0;
        D_L39_002430B0 = 0;
        D_L39_0024BE78 = 0;
        D_L39_0024BE70 = 0;
        func_0039C028();
    }
    return accepted;
}
/* localdecomp:end func_L39_005A5D48 */

/* localdecomp:start func_L39_005A5DE0 */
extern s32 D_L39_002430A4;
extern s32 D_L39_002430A8;
extern s32 D_L39_002430AC;
extern s32 D_L39_002430B0;
extern s32 D_L39_002430B4;
extern s32 D_L39_002430B8;
extern u8 D_L39_0024BE70;
extern u8 D_L39_0024BE78;
extern s32 D_L39_002403FC;
__asm__(".extern D_L39_0024BE78, 16");
__asm__(".extern D_L39_002403FC, 16");
extern void func_0039C028(void);

/* Requests a save to a slot: stores the two save callbacks, sets the save flag (2) and clears
   the load, message and overwrite flags. */
void func_L39_005A5DE0(s32 on_start, s32 slot, s32 on_done)
{
    D_L39_002430A4 = on_start;
    D_L39_002430A8 = on_done;
    D_L39_002430B8 = slot;
    D_001A43E0.x148 = 0;
    D_L39_002430AC = 0;
    D_L39_002430B0 = 0;
    D_L39_002430B4 = 0;
    D_L39_0024BE78 = 0;
    D_L39_0024BE70 = 0;
    func_0039C028();
    D_001A43E0.info_result = 0;
    {
        s32 flags = D_L39_002403FC;
        flags &= ~4;
        flags |= 2;
        flags &= ~0x40;
        flags &= ~0x10;
        flags &= ~0x4000;
        D_L39_002403FC = flags;
    }
}
/* localdecomp:end func_L39_005A5DE0 */
