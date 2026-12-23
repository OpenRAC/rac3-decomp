#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
typedef int u128_t __attribute__((mode(TI)));
extern void func_003A5830(void);
extern s32 func_003A57E8(u32, s32);
extern void func_003A5950();
extern void func_003A5908();
/* --- end of declarations from other files --- */

/* localdecomp:start func_003A57E8 */
extern u8 D_001A30B0[];
/* Sets the volume scale of sound slot slot, if the slot number is valid. Always returns 1. */
s32 func_003A57E8(u32 slot, s32 volume) {
    if (slot < 0x34) {
        u8 *slot_base = (u8 *)&D_001A30B0[0] + slot * 0x80;
        *(u16 *)(slot_base + 0xcc) = volume;
    }
    return 1;
}
/* localdecomp:end func_003A57E8 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003A5810);

/* localdecomp:start func_003A5830 */
#include "vu0.h"
extern s32 D_001D6E1C;
extern u8 D_1A3100[];
extern void func_13CA28(void);
extern s32 func_13B620(void);
extern void func_13C170(void);
extern s32 func_12C908(s32);
extern void func_003A5A20(void);
/* Stops all sounds: waits up to 180 vblanks for the sound library, then clears the listener
   history, every sound slot and the table at D_0022D430. */
void func_003A5830(void) {
    s32 frames_left;
    s32 i;
    u8 *sound;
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
    sound = D_001A30B0;
    *(s32 *)(sound + 0x48) = 0;
    for (i = 0x33; i >= 0; i--) {
        *(s32 *)(sound + 0xC0) = 0;
        *(u8 *)(sound + 0xD0) = 0;
        sound += 0x80;
    }
    func_003A5A20();
}
/* localdecomp:end func_003A5830 */

/* localdecomp:start func_003A58F0 */
/* Sound library callback: stores result at the address passed as user data, if there is one. */
void func_003A58F0(s32 result, long user_data) {
    s32 *dest = (s32 *)(u32)user_data;
    if (dest != 0) {
        *dest = result;
    }
}
/* localdecomp:end func_003A58F0 */

/* localdecomp:start func_003A5908 */
/* Completion callback for starting a sound: stores the handle and moves the slot from state 1 to
   2; a zero handle frees the slot. */
void func_003A5908(s32 handle, long user_data) {
    u8 *slot = (u8 *)(s32)user_data;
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
/* localdecomp:end func_003A5908 */

/* localdecomp:start func_003A5950 */
/* Sound library callback for a slot: ignored unless the slot's sequence byte (+0x13) matches the
   one recorded at +0x4C, so late replies for a reused slot are dropped. Stores the handle and
   frees the slot if it is 0. */
void func_003A5950(s32 handle, long user_data) {
    u8 *slot = (u8 *)(u32)user_data;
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
/* localdecomp:end func_003A5950 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003A5990);

/* localdecomp:start func_003A5998 */
/* Sets one field of an object, chosen by field (0 to 6), from value; field 5 stores the pointer
   itself, fields 0 and 1 copy 16 bytes. */
void func_003A5998(u8 *object, s32 field, s32 *value) {
    switch (field) {
    case 3:
        *(s32 *)(object + 0xC) = *value;
        break;
    case 0:
        *(u128_t *)(object + 0x40) = *(u128_t *)value;
        break;
    case 1:
        *(u128_t *)(object + 0x50) = *(u128_t *)value;
        break;
    case 2:
        *(f32 *)(object + 8) = *(f32 *)value;
        break;
    case 4:
        *(s32 *)(object + 0x10) = *value;
        break;
    case 5:
        *(s32 **)(object + 0x14) = value;
        break;
    case 6:
        *(s32 *)(object + 0x18) = *value;
        break;
    }
}
/* localdecomp:end func_003A5998 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003A5A18);

/* localdecomp:start func_003A5A20 */
typedef struct { u8 x0; s8 x1; s8 x2; s8 x3; u16 x4; u16 x6; s32 x8; s32 xC; u32 x10; s32 x14; s32 x18; u8 pad[0x60-0x1C]; } S_3A0200;
extern S_3A0200 D_0022D430[];
/* Resets the 12 records of 0x60 bytes at D_0022D430 to their empty values. */
void func_003A5A20(void) {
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
/* localdecomp:end func_003A5A20 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003A5A88);

/* localdecomp:start func_003A5AA0 */
extern s32 D_0022D8B0[];
extern void func_003C2C38(s32 p);
/* Removes the 20 mobys listed at D_0022D8B0 and clears the list. */
void func_003A5AA0(void) {
    s32 *part = D_0022D8B0;
    s32 i;
    for (i = 19; i >= 0; i--) {
        if (*part) func_003C2C38(*part);
        *part = 0;
        part++;
    }
}
/* localdecomp:end func_003A5AA0 */

typedef struct O2_3A02D8 { u8 pad[8]; void *f8; } O2_3A02D8;
typedef struct { u8 pad[0x30]; u8 f30; u8 pad31; s16 f32; u16 f34; u8 pad36[0x63 - 0x36]; u8 f63; u8 pad64[4]; O2_3A02D8 *f68; } O_3A02D8;
typedef struct { O_3A02D8 *f0; u8 pad[0x40]; } S_16C580_3A02D8;
extern S_16C580_3A02D8 D_0016C580_003A5AF8;
extern u32 D_001D54D0;
extern s16 D_001D5BB0[4];
extern s16 D_001D5BB6;
extern s16 D_001D5BB8;
extern s16 D_001D5BBA;
extern s16 D_001D5BBC;
extern O_3A02D8 *func_003C2868_003A5AF8(s32, s32);
/* localdecomp:start func_003A5AF8 */
__asm__(".extern D_001D54D0, 16");
__asm__(".extern D_001D5BB0, 16");
__asm__(".extern D_001D5BB6, 16");
__asm__(".extern D_001D5BB8, 16");
__asm__(".extern D_001D5BBA, 16");
__asm__(".extern D_001D5BBC, 16");
/* Rebuilds the extra mobys attached to a ship: removes the old ones, spawns nine parts whose
   classes follow the ship configuration, and sets their flags. With obj 0 it uses the moby at
   D_0016C580. */
void func_003A5AF8(O_3A02D8 *ship) {
    extern void func_003A5AA0(void);
    extern O_3A02D8 *func_003C2868_003A5AF8(s32, s32);
    s16 *hull_class;
    O_3A02D8 **parts;
    s32 i;
    if (ship == 0) ship = D_0016C580_003A5AF8.f0;
    func_003A5AA0();
    ship->f30 = 255;
    parts = (O_3A02D8 **)D_0022D8B0;
    hull_class = (s16 *)((u8 *)D_001D5BB0 + ((D_001D54D0 >> 1) & 6));
    parts[0] = func_003C2868_003A5AF8(*hull_class, 128);
    parts[1] = func_003C2868_003A5AF8(*hull_class, 128);
    parts[1]->f34 |= 0x8000;
    parts[2] = func_003C2868_003A5AF8(D_001D5BB6, 128);
    parts[3] = func_003C2868_003A5AF8(D_001D5BB8, 128);
    parts[4] = func_003C2868_003A5AF8(D_001D5BB8, 128);
    parts[4]->f34 |= 0x8000;
    parts[5] = func_003C2868_003A5AF8(D_001D5BBA, 128);
    parts[6] = func_003C2868_003A5AF8(D_001D5BBA, 128);
    parts[6]->f34 |= 0x8000;
    parts[7] = func_003C2868_003A5AF8(D_001D5BBC, 128);
    parts[8] = func_003C2868_003A5AF8(D_001D5BBC, 128);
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
/* localdecomp:end func_003A5AF8 */
