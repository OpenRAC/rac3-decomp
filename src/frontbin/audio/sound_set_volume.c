#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
typedef int u128_t __attribute__((mode(TI)));
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_003A5430(void);
extern s32 func_003A53E8(u32, s32);
extern void func_003A5550();
extern void func_003A5508();
/* --- end of declarations from other files --- */

/* localdecomp:start func_003A53E8 */
extern u8 D_001A30B0[];
/* Sets the volume scale of sound slot slot_index, ignoring indexes past the 52 slots. Always
   returns 1. */
s32 func_003A53E8(u32 slot_index, s32 volume) {
    if (slot_index < 0x34) {
        u8 *slot_base = (u8 *)&D_001A30B0[0] + slot_index * 0x80;
        *(u16 *)(slot_base + 0xcc) = volume;
    }
    return 1;
}
/* localdecomp:end func_003A53E8 */

LINKER_REMNANT("asm/remnants", func_003A5410);

/* localdecomp:start func_003A5430 */
#include "vu0.h"
extern s32 D_001D6E1C;
extern u8 D_1A3100[];
extern void func_13CA28(void);
extern s32 func_13B620(void);
extern void func_13C170(void);
extern s32 func_12C908(s32);
extern void func_003A5620(void);
/* Stops all sound: tells the sound library to stop, waits up to 180 frames for it to finish,
   then clears the listener history, the slots and the records at D_0022D430. */
void func_003A5430(void) {
    s32 frames_left;
    s32 i;
    u8 *manager;
    func_13CA28();
    func_13B620();
    func_13C170();
    D_001D6E1C = 0xB4;
    while (func_13B620() != 0) {
        func_12C908(0);
        frames_left = D_001D6E1C;
        if (frames_left == 0) break;
        D_001D6E1C = frames_left - 1;
    }
    for (i = 3; i >= 0; i--) {
        qzero(D_1A3100 + i * 0x10);
    }
    manager = D_001A30B0;
    *(s32 *)(manager + 0x48) = 0;
    for (i = 0x33; i >= 0; i--) {
        *(s32 *)(manager + 0xC0) = 0;
        *(u8 *)(manager + 0xD0) = 0;
        manager += 0x80;
    }
    func_003A5620();
}
/* localdecomp:end func_003A5430 */

/* localdecomp:start func_003A54F0 */
/* Completion callback: stores result in the word at address user_data, unless that is 0. */
void func_003A54F0(s32 result, long user_data) {
    s32 *p = (s32 *)(u32)user_data;
    if (p != 0) {
        *p = result;
    }
}
/* localdecomp:end func_003A54F0 */

/* localdecomp:start func_003A5508 */
/* Callback for a started sound: stores the handle in the slot and marks a starting slot as
   playing, or frees the slot when the handle is 0. */
void func_003A5508(s32 handle, long slot_address) {
    u8 *slot = (u8 *)(s32)slot_address;
    if (slot != 0) {
        *(s32 *)slot = handle;
        if (handle != 0) {
            if (slot[0x10] == 1) {
                slot[0x10] = 2;
            }
        } else {
    *(s32 *)(slot + 0x1C) = 0;
    *(s32 *)(slot + 0x40) = 0;
    slot[0x10] = 0;
        }
    }
}
/* localdecomp:end func_003A5508 */

/* localdecomp:start func_003A5550 */
/* Callback for an updated or stopped sound: unless the slot has been reused since the request
   (its serial differs), stores the handle and frees the slot when the handle is 0. */
void func_003A5550(s32 handle, long slot_address) {
    u8 *slot = (u8 *)(u32)slot_address;
    if (slot == 0) return;
    if (slot[0x13] != *(s32 *)(slot + 0x4C)) return;
    *(s32 *)slot = handle;
    if (handle == 0) {
        *(s32 *)(slot + 0x1C) = 0;
        *(s32 *)(slot + 0x40) = 0;
        slot[0x10] = 0;
    }
    slot[0x13] = 0;
}
/* localdecomp:end func_003A5550 */

LINKER_REMNANT("asm/remnants", func_003A5590);

/* localdecomp:start func_003A5598 */
/* Sets one field of record, chosen by field_id: 0 and 1 copy 16 bytes to +0x40 and +0x50, 2 sets
   the float at +8, 3, 4 and 6 set the words at +0xC, +0x10 and +0x18, and 5 stores the pointer
   value itself at +0x14. */
void func_003A5598(u8 *record, s32 field_id, s32 *value) {
    switch (field_id) {
    case 3:
        *(s32 *)(record + 0xC) = *value;
        break;
    case 0:
        *(u128_t *)(record + 0x40) = *(u128_t *)value;
        break;
    case 1:
        *(u128_t *)(record + 0x50) = *(u128_t *)value;
        break;
    case 2:
        *(f32 *)(record + 8) = *(f32 *)value;
        break;
    case 4:
        *(s32 *)(record + 0x10) = *value;
        break;
    case 5:
        *(s32 **)(record + 0x14) = value;
        break;
    case 6:
        *(s32 *)(record + 0x18) = *value;
        break;
    }
}
/* localdecomp:end func_003A5598 */

LINKER_REMNANT("asm/remnants", func_003A5618);

/* localdecomp:start func_003A5620 */
typedef struct { u8 x0; s8 x1; s8 x2; s8 x3; u16 x4; u16 x6; s32 x8; s32 xC; u32 x10; s32 x14; s32 x18; u8 pad[0x60-0x1C]; } S_3A0200;
extern S_3A0200 D_0022D430[];
/* Resets the 12 records at D_0022D430 to their empty values. */
void func_003A5620(void) {
    s32 i;
    for (i = 0; i < 12; i++) {
        S_3A0200 *record = &D_0022D430[i];
        record->x0 = 0;
        record->x1 = -1;
        record->x2 = -1;
        record->x3 = -1;
        record->xC = 0;
        record->x8 = 0;
        record->x4 = 0xFFFF;
        record->x10 = 0xFFFFFFFF;
        record->x14 = 0;
        record->x18 = -1;
    }
}
/* localdecomp:end func_003A5620 */

LINKER_REMNANT("asm/remnants", func_003A5688);

/* localdecomp:start func_003A56A0 */
extern s32 D_0022D8B0[];
extern void func_003C2880(s32 p);
/* Removes the ship's part mobys listed in D_0022D8B0 (20 entries) and clears the list. */
void func_003A56A0(void) {
    s32 *part = D_0022D8B0;
    s32 i;
    for (i = 19; i >= 0; i--) {
        if (*part) func_003C2880(*part);
        *part = 0;
        part++;
    }
}
/* localdecomp:end func_003A56A0 */

typedef struct O2_3A02D8 { u8 pad[8]; void *f8; } O2_3A02D8;
typedef struct { u8 pad[0x30]; u8 f30; u8 pad31; s16 f32; u16 f34; u8 pad36[0x63 - 0x36]; u8 f63; u8 pad64[4]; O2_3A02D8 *f68; } O_3A02D8;
typedef struct { O_3A02D8 *f0; u8 pad[0x40]; } S_16C580_3A02D8;
extern S_16C580_3A02D8 D_0016C580_003A56F8;
extern u32 D_001D54D0;
extern s16 D_001D5BB0[4];
extern s16 D_001D5BB6;
extern s16 D_001D5BB8;
extern s16 D_001D5BBA;
extern s16 D_001D5BBC;
extern O_3A02D8 *func_003C24B0_003A56F8(s32, s32);
/* localdecomp:start func_003A56F8 */
/* from boot_elf's twin func_003A5AF8 (names through config/frontend_pairs.tsv) */
__asm__(".extern D_001D54D0, 16");
__asm__(".extern D_001D5BB0, 16");
__asm__(".extern D_001D5BB6, 16");
__asm__(".extern D_001D5BB8, 16");
__asm__(".extern D_001D5BBA, 16");
__asm__(".extern D_001D5BBC, 16");
/* Creates the nine part mobys of the ship (the moby at D_0016C580 when ship is 0), choosing the
   body class from the ship configuration and flagging the second of each pair (probably
   mirrored). */
void func_003A56F8(O_3A02D8 *ship) {
    s16 *body_class;
    O_3A02D8 **parts;
    s32 i;
    if (ship == 0) ship = D_0016C580_003A56F8.f0;
    func_003A56A0();
    ship->f30 = 255;
    parts = (O_3A02D8 **)D_0022D8B0;
    body_class = (s16 *)((u8 *)D_001D5BB0 + ((D_001D54D0 >> 1) & 6));
    parts[0] = func_003C24B0_003A56F8(*body_class, 128);
    parts[1] = func_003C24B0_003A56F8(*body_class, 128);
    parts[1]->f34 |= 0x8000;
    parts[2] = func_003C24B0_003A56F8(D_001D5BB6, 128);
    parts[3] = func_003C24B0_003A56F8(D_001D5BB8, 128);
    parts[4] = func_003C24B0_003A56F8(D_001D5BB8, 128);
    parts[4]->f34 |= 0x8000;
    parts[5] = func_003C24B0_003A56F8(D_001D5BBA, 128);
    parts[6] = func_003C24B0_003A56F8(D_001D5BBA, 128);
    parts[6]->f34 |= 0x8000;
    parts[7] = func_003C24B0_003A56F8(D_001D5BBC, 128);
    parts[8] = func_003C24B0_003A56F8(D_001D5BBC, 128);
    parts[8]->f34 |= 0x8000;
    for (i = 0; parts[i] != 0; i++) {
        if (parts[i]->f63 != 0) parts[i]->f63 = 8;
        parts[i]->f34 |= 0x124;
        parts[i]->f32 = 0x1FF;
        parts[i]->f68->f8 = (u8 *)parts[i]->f68 + 0x30;
    }
    ship->f34 |= 0x20;
    ship->f68->f8 = (u8 *)ship->f68 + 0x30;
}
/* localdecomp:end func_003A56F8 */
