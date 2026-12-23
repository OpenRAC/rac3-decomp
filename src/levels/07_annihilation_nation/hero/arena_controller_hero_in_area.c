#include "common.h"

typedef struct { f32 f0; s16 h4; } P_003BB1F0;

typedef struct S_003BB7A8 {
    u8 pad[0xA4];
    u16 flags;
} S_003BB7A8;

/* localdecomp:start func_L07_003BAC00 */
/* Returns whether the hero is inside the controller's cuboid paired with key; 0 unless the
   controller is in state 3. */
s32 func_L07_003BAC00(u8 *controller, s32 key) {
    u8 *vars = *(u8 **)(controller + 0x68);
    s32 i;

    if (controller[0x20] != 3) {
        return 0;
    }
    for (i = 0; i < 8; i++) {
        if (*(s32 *)(vars + 0x20 + i * 4) == key) {
            return (vars[0xAF] >> i) & 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L07_003BAC00 */

/* localdecomp:start func_L07_003BAC58 */
extern s32 func_L07_003BCDC0(void *);
extern s32 func_L07_003C97D0(void *);
extern s32 func_L07_003BEAB0(void *);
extern s32 func_L07_003B05A0(void *);
extern s32 func_L07_00351230(void *);
extern s32 func_L07_003CCE58(void *);

/* localdecomp:start func_L07_003BAC58 */
/* Returns whether an enemy moby is in its class's inactive (or finished) state; other classes
   always count as such. */
s32 func_L07_003BAC58(u8 *moby) {
    switch (*(s16 *)(moby + 0xAA)) {
    case 0x1A85:
    case 0x19D2:
    case 0x1D88:
        return func_L07_003BCDC0(moby);
    case 0x19BD:
    case 0x1ADB:
    case 0x1D8A:
        return func_L07_003C97D0(moby);
    case 0x19BE:
    case 0x1A9B:
    case 0x1D89:
        return func_L07_003BEAB0(moby);
    case 0x19DA:
        return func_L07_003B05A0(moby);
    case 0x161E:
        return func_L07_00351230(moby);
    case 0x1769:
    case 0x1B36:
    case 0x1D8B:
        return func_L07_003CCE58(moby);
    }
    return 1;
}
/* localdecomp:end func_L07_003BAC58 */
/* localdecomp:end func_L07_003BAC58 */

/* localdecomp:start func_L07_003BADA8 */
extern u16 *D_L07_0021C020[];
extern s32 D_L07_001DF458;
__asm__(".extern D_L07_001DF458, 16");
extern u8 *D_L07_001DF41C;
__asm__(".extern D_L07_001DF41C, 16");

s32 func_L07_003BAC58(u8 *e);

/* Returns 1 if every member of the moby group is in its inactive or finished state. */
s32 func_L07_003BADA8(s32 group) {
    u16 *entry;
    u8 *member;

    entry = D_L07_0021C020[group];
    if ((group & 0xFF) != 0xFF && group <= D_L07_001DF458 && entry != 0) {
        do {
            member = D_L07_001DF41C + ((*entry & 0x7FFF) << 8);
            if (member == 0) {
                break;
            }
            if (func_L07_003BAC58(member) == 0) {
                return 0;
            }
            entry++;
            if ((group & 0xFF) == 0xFF || group > D_L07_001DF458 || entry == 0) {
                break;
            }
        } while ((s16)entry[-1] >= 0 || entry == D_L07_0021C020[group]);
    }
    return 1;
}
/* localdecomp:end func_L07_003BADA8 */

/* localdecomp:start func_L07_003BAEA0 */
/* Returns the queue record inside an enemy's pvars (+0x240 or +0x440, by class), or 0 for other
   classes. */
u8 *func_L07_003BAEA0(u8 *moby) {
    u8 *vars;

    switch (*(s16 *)(moby + 0xAA)) {
    case 0x1A85:
    case 0x19D2:
    case 0x1D88:
        vars = *(u8 **)(moby + 0x68);
        return vars + 0x240;
    case 0x19BD:
    case 0x1ADB:
    case 0x1D8A:
        vars = *(u8 **)(moby + 0x68);
        return vars + 0x440;
    default:
        return 0;
    }
}
/* localdecomp:end func_L07_003BAEA0 */

/* localdecomp:start func_L07_003BAF28 */
extern u16 *D_L07_0021C020[];
extern s32 D_001DF458_sda;
__asm__(".extern D_001DF458_sda, 4");
extern u8 *D_L07_001DF41C;
__asm__(".extern D_L07_001DF41C, 16");

u8 *func_L07_003BAEA0(u8 *a0);

/* Returns the enemy's place in its group's attack queue: the one it already holds, else one more
   than the highest held by the other members. */
s32 func_L07_003BAF28(u8 *moby) {
    s16 next_slot;
    u16 *entry;
    u8 *member;
    u8 *record;
    s16 held_slot;

    held_slot = *(s16 *)(func_L07_003BAEA0(moby) + 0x20);
    if (held_slot != -1) {
        return held_slot;
    }
    next_slot = 0;
    entry = D_L07_0021C020[moby[0x21]];
    while (moby[0x21] != 0xFF && moby[0x21] <= D_001DF458_sda && entry != 0 &&
           ((s16)entry[-1] >= 0 || entry == D_L07_0021C020[moby[0x21]])) {
        member = D_L07_001DF41C + ((*entry & 0x7FFF) << 8);
        if (member == 0) {
            break;
        }
        if (member != moby) {
            record = func_L07_003BAEA0(member);
            if (*(s16 *)(record + 0x20) >= next_slot) {
                next_slot = *(u16 *)(record + 0x20) + 1;
            }
        }
        entry++;
    }
    return next_slot;
}
/* localdecomp:end func_L07_003BAF28 */

/* localdecomp:start func_L07_003BB038 */
extern u8 *func_L07_003BAEA0(u8 *);
extern u16 *D_L07_0021C020[];
extern s32 D_001DF458_sda;
__asm__(".extern D_001DF458_sda, 4");
extern u8 *D_L07_001DF41C;
__asm__(".extern D_L07_001DF41C, 16");

/* Gives up the enemy's place in the attack queue and moves the members behind it up by one. */
void func_L07_003BB038(u8 *moby) {
    u8 *record;
    u16 *entry;
    u8 *member;
    u8 *other_record;

    record = func_L07_003BAEA0(moby);
    if (*(s16 *)(record + 0x20) == -1) {
        return;
    }
    entry = D_L07_0021C020[moby[0x21]];
    while (moby[0x21] != 0xFF && moby[0x21] <= D_001DF458_sda && entry != 0) {
        if ((s16)entry[-1] < 0 && entry != D_L07_0021C020[moby[0x21]]) {
            break;
        }
        member = D_L07_001DF41C + ((*entry & 0x7FFF) << 8);
        if (member == 0) {
            break;
        }
        if (member != moby) {
            other_record = func_L07_003BAEA0(member);
            if (*(s16 *)(other_record + 0x20) >= *(s16 *)(record + 0x20)) {
                *(u16 *)(other_record + 0x20) = *(u16 *)(other_record + 0x20) - 1;
            }
        }
        entry++;
    }
    *(s16 *)(record + 0x20) = -1;
}
/* localdecomp:end func_L07_003BB038 */

/* localdecomp:start func_L07_003BB148 */
void func_003A4F28(u32);
int func_L01_004AA710(int, int);

/* Stops whichever of the 52 sound slots are playing for the moby. */
void func_L07_003BB148(s32 moby) {
    s32 slot;

    slot = 0;
    do {
        if (func_L01_004AA710(moby, slot) != 0) {
            func_003A4F28(slot);
        }
        slot += 1;
    } while (slot < 0x34);
}
/* localdecomp:end func_L07_003BB148 */

/* localdecomp:start func_L07_003BB1A8 */
extern P_003BB1F0 *func_00382348(u8 *);

/* Resets the status bytes of the enemy's damage record and clears mode bits 2 and 4, as it is
   brought into play. */
void func_L07_003BB1A8(u8 *moby) {
    u8 *damage_record = (u8 *)func_00382348(moby);
    u16 mode_flags;

    damage_record[0xE] = 1;
    damage_record[0x30] = 0;
    damage_record[0x2F] = 0;
    damage_record[0x2E] = 0;
    mode_flags = *(u16 *)(moby + 0x34);
    mode_flags &= 0xFFF9;
    *(u16 *)(moby + 0x34) = mode_flags;
}
/* localdecomp:end func_L07_003BB1A8 */

/* localdecomp:start func_L07_003BB1F0 */
extern P_003BB1F0 *func_00382348(u8 *);
extern u8 *func_L01_00448FF0(u8 *);
extern u8 *func_L01_00449020(u8 *);
extern void func_L01_004AA7E8(u8 *, s32);
extern void func_L07_003BB148(s32);
extern u8 *D_001DE508;

/* Puts an enemy away: refills its health, clears pulses and sounds, hides it without collision
   and adds one to the arena controller's counter at pvars +0xAC. */
void func_L07_003BB1F0(u8 *moby) {
    P_003BB1F0 *damage_record;
    u8 *color_pulse;
    u8 *target_info;
    u8 *controller_vars;
    u8 *controller;
    u16 mode_flags;

    damage_record = func_00382348(moby);
    damage_record->f0 = (f32)damage_record->h4;
    color_pulse = func_L01_00448FF0(moby);
    if (color_pulse != 0) {
        *(s16 *)(color_pulse + 0x38) = 0;
        *(u8 *)(color_pulse + 7) = 0;
        *(u8 *)(color_pulse + 9) = 0;
        *(u8 *)(color_pulse + 8) = 0;
    }
    target_info = func_L01_00449020(moby);
    *(s16 *)(target_info + 0x14) = 0;
    func_L07_003BB148((s32)moby);
    mode_flags = *(u16 *)(moby + 0x34);
    *(u8 *)(moby + 0x7F) = 0;
    *(u8 *)(moby + 0xA8) = 0xFF;
    *(s32 *)(moby + 0x98) = 0;
    *(u16 *)(moby + 0x34) = (mode_flags | 0x41) & 0xEFFF;
    func_L01_004AA7E8(moby, 1);
    mode_flags = *(u16 *)(moby + 0x34) | 6;
    controller = D_001DE508;
    *(u16 *)(moby + 0x34) = mode_flags;
    controller_vars = *(u8 **)(controller + 0x68);
    *(u16 *)(controller_vars + 0xAC) += 1;
}
/* localdecomp:end func_L07_003BB1F0 */
