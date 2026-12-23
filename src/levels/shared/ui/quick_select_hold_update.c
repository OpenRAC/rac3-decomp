#include "common.h"

/* localdecomp:start func_L01_00422480 */
/* Ps2EeAs only uses $gp for these if it knows they are small before the use. */
__asm__(".extern D_L01_001D6A40, 4");
__asm__(".extern D_L01_001D6A44, 4");
__asm__(".extern D_L01_001DFCF8, 4");
__asm__(".extern D_001D52FC, 4");
extern s32 D_L01_001D6A40;
extern s32 D_L01_001D6A44;
extern s32 D_L01_001DFCF8;
extern u8 *D_001D52FC;
extern u8 func_L01_00422440(void);
extern void func_L01_00422448(void);
extern void func_L01_00422450(void);

/* quick_select_hold_update: the ring's hold check. The state (D_L01_001D6A40) goes 1 -> 2
   with a countdown (D_L01_001DFCF8) from the hold delay (D_L01_001D6A44); in 2 a tap
   cancels, reaching 0 with Triangle held gives 3 (ring ready), letting go gives 0. */
void func_L01_00422480(void) {
    switch (D_L01_001D6A40) {
    case 0: /* idle */
        break;
    case 1:
        D_L01_001D6A40 = 2;
        D_L01_001DFCF8 = D_L01_001D6A44;
        break;
    case 2:
        D_L01_001DFCF8--;
        if (func_L01_00422440()) {
            func_L01_00422448();
            func_L01_00422450();
            return;
        }
        if (D_L01_001DFCF8 == 0) {
            /* 0x10: Triangle held */
            if (*(s32 *)(D_001D52FC + 0x1A0) & 0x10) {
                D_L01_001D6A40++;
            } else {
                D_L01_001D6A40 = 0;
            }
        } else if (!(*(s32 *)(D_001D52FC + 0x1A0) & 0x10)) {
            D_L01_001D6A40 = 0;
        }
        break;
    }
}
/* localdecomp:end func_L01_00422480 */

LINKER_REMNANT("asm/levels", func_L01_00422538);

/* localdecomp:start func_L01_00422548 */
extern s32 D_001A1EDC[];
extern s32 D_001D4BB4;
extern s32 D_001D4BB0;
extern s32 D_001D545C;
extern s32 D_L01_001D76D8;
extern u8 D_L01_001DFBC0[];
extern u8 D_L01_001FDBD0[];
extern u8 D_L01_00200DF0[];
extern u8 D_L01_00200670[];
extern u8 D_L01_0023C800[];
extern u8 D_L01_00243C00[];
extern u8 D_L01_00243800[];
extern u8 D_L01_002385F0[];
extern u8 D_L01_0023A3F0[];
extern u8 D_L01_00239DF0[];
extern void func_003A1330(void);
extern void func_003A9050(void);
extern void func_00397EA8(void);
extern void func_0038CB78(void *, s32, s32);
extern void func_00387268(void);
extern void func_003873C0(void);
extern void func_L01_004077D0(void);
extern void func_003A9108(void);
extern void func_L01_00462978(void);
extern void func_003A9A40(void);
extern void func_L01_0043B5C8(void);
extern void func_L01_004227D8(void);
extern void func_L01_0044CCC8(s32);
extern void func_0039EF28(void);

/* Resets engine state at level start: sound, graphics and memory systems, clears a set of
   tables, gives the starting items and, outside level 0, loads the per-level setup. */
void func_L01_00422548(void) {
    s32 value;
    s32 level;
    func_003A1330();
    func_003A9050();
    func_00397EA8();
    value = D_001A1EDC[0];
    D_001D4BB0 = value;
    D_001D4BB4 = value;
    func_0038CB78(D_L01_001DFBC0, 0x87654321, 16);
    func_0038CB78(D_L01_001FDBD0, -1, 8192);
    func_0038CB78(D_L01_00200DF0, -1, 3840);
    func_0038CB78(D_L01_00200670, 0, 240);
    func_0038CB78(D_L01_0023C800, -1, 8192);
    func_0038CB78(D_L01_00243C00, -1, 2048);
    func_0038CB78(D_L01_00243800, 0, 128);
    func_0038CB78(D_L01_002385F0, -1, 4096);
    func_0038CB78(D_L01_0023A3F0, -1, 1024);
    func_0038CB78(D_L01_00239DF0, 0, 64);
    func_00387268();
    func_003873C0();
    func_L01_004077D0();
    func_003A9108();
    func_L01_00462978();
    func_003A9A40();
    func_L01_0043B5C8();
    func_L01_004227D8();
    level = D_001D545C;
    if (level != 0) {
        func_L01_0044CCC8(level % 60);
        func_0039EF28();
    }
    D_L01_001D76D8 = 0;
}
/* localdecomp:end func_L01_00422548 */

/* localdecomp:start func_L01_004226C8 */
extern u16 D_001D54D8[] __attribute__((section(".sdata")));
extern s32 func_L01_00419CC0(s32 a0);

/* Cleans the vendor's stock list: empties entries for unlisted items or item 0, then closes the
   gaps. Returns 0 if something was removed and no filled entry was moved afterwards, else 1. */
s32 func_L01_004226C8(void) {
    s32 result = 1;
    s32 i;
    s32 k;
    s32 id;
    s32 empty;

    for (i = 0; i < 32; i++) {
        u16 entry = D_001D54D8[i];
        if (entry != 0xFFFF) {
            id = entry & 0x3FFF;
            if (func_L01_00419CC0(id) == 0 || id == 0) {
                D_001D54D8[i] = 0xFFFF;
                result = 0;
            }
        }
    }
    for (i = 0, empty = 0xFFFF; i < 32; i++) {
        if (D_001D54D8[i] == empty) {
            for (k = i + 1; k < 32; k++) {
                u16 next_entry = D_001D54D8[k];
                if (next_entry != 0xFFFF) {
                    result = 1;
                }
                D_001D54D8[k - 1] = next_entry;
            }
            D_001D54D8[31] = 0xFFFF;
        }
    }
    return result;
}
/* localdecomp:end func_L01_004226C8 */

/* localdecomp:start func_L01_004227D8 */
extern u8 D_00142CA0[];
extern u8 D_00142D40[];
extern s32 D_001D4C48;
extern s32 D_001D545C;
extern void func_L01_00419188(s32 a0);
extern void func_0039EF28(void);
extern s32 func_L01_004226C8(void);
extern void func_L01_004228B0(s32 a0);

/* Gives the items every save has (items 23, 6, 36 to 38 and 3, making 23 the equipped suit),
   then cleans and restocks the vendor list for the current level. */
void func_L01_004227D8(void) {
    if (D_00142CA0[23] == 0) {
        func_L01_00419188(23);
        D_001D4C48 = 23;
    }
    if (D_00142CA0[6] == 0) {
        D_00142D40[6] = 1;
        D_00142CA0[6] = 1;
        func_0039EF28();
    }
    if (D_00142CA0[36] == 0) {
        D_00142CA0[36] = 1;
        D_00142D40[36] = 1;
        func_0039EF28();
        D_00142CA0[37] = 1;
        D_00142D40[37] = 1;
        func_0039EF28();
        D_00142D40[38] = 1;
        D_00142CA0[38] = 1;
        func_0039EF28();
    }
    func_L01_004226C8();
    D_00142CA0[3] = 1;
    D_00142D40[3] = 1;
    func_0039EF28();
    func_L01_004228B0(D_001D545C);
}
/* localdecomp:end func_L01_004227D8 */

/* localdecomp:start func_L01_004228B0 */
extern s32 func_L01_00419C18(s32 i, s32 a);
extern void func_L01_00419248(s32 i);

/* Adds to the vendor's stock every item from 1 to 155 that is on offer on the given level. */
void func_L01_004228B0(s32 level)
{
    s32 i;

    for (i = 0; i < 156; i++) {
        if (func_L01_00419C18(i, level) && i != 0) {
            func_L01_00419248(i);
        }
    }
}
/* localdecomp:end func_L01_004228B0 */
