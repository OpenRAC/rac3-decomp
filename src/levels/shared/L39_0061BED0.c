#include "common.h"

/* localdecomp:start func_L39_0061BED0 */
__asm__(".extern D_L39_0024CE20, 32");
extern void *D_L39_0024CE20[1];
typedef struct { u8 pad[0xE0]; s16 ids[8]; } S_0061BED0;
extern S_0061BED0 *D_L39_00241640;
__asm__(".extern D_L39_00241640, 16");

/* Returns the player record (D_L39_0024CE20) of the n-th of the eight slots whose entry in the
   match settings' array at +0xE0 equals id, or 0 if there is none. The array probably holds each
   slot's client id. */
void *func_L39_0061BED0(s32 id, s32 nth) {
    s32 slot;

    if (D_L39_00241640 == 0) {
        return 0;
    }
    for (slot = 0; slot < 8; slot++) {
        if (D_L39_00241640->ids[slot] == id) {
            if (nth == 0) {
                return D_L39_0024CE20[slot];
            }
            nth--;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_0061BED0 */

/* localdecomp:start func_L39_0061BF38 */
typedef struct {
    u8 pad0[0x4500];
} D_002FB100_t;
extern D_002FB100_t D_L39_002FB000[];

/* Returns local player i's hero block (0x4500 bytes each). */
D_002FB100_t *func_L39_0061BF38(s32 player) {
    return &D_L39_002FB000[player];
}
/* localdecomp:end func_L39_0061BF38 */

/* localdecomp:start func_L39_0061BF50 */
__asm__(".extern D_L39_0024CE20, 32");
extern void *D_L39_0024CE20[1];
/* Returns the player record in slot i of D_L39_0024CE20. */
void *func_L39_0061BF50(s32 slot) {
    return D_L39_0024CE20[slot];
}
/* localdecomp:end func_L39_0061BF50 */

/* localdecomp:start func_L39_0061BF68 */
__asm__(".extern D_L39_00241120, 16");
extern s32 *D_L39_00241120;
extern D_002FB100_t D_L39_002FB000[];

/* Returns the byte at +0x24C9 of the local hero a, or -1 if a is not one of the local players'
   hero blocks. */
s32 func_L39_0061BF68(D_002FB100_t *hero) {
    s32 i;

    for (i = 0; i < *D_L39_00241120; i++) {
        D_002FB100_t *candidate = &D_L39_002FB000[i];
        if (hero == candidate) {
            return ((u8 *)candidate)[0x24C9];
        }
    }
    return -1;
}
/* localdecomp:end func_L39_0061BF68 */

/* localdecomp:start func_L39_0061BFB0 */
__asm__(".extern D_L39_0024CE20, 32");
typedef struct { s32 w0; } E_0061BFB0;

/* Returns the player record among the eight whose first word equals a, or 0 if none does. */
u8 *func_L39_0061BFB0(u32 id) {
    s32 slot;

    for (slot = 0; slot < 8; slot++) {
        E_0061BFB0 *player = D_L39_0024CE20[slot];
        if (player != 0 && player->w0 == id) {
            return (u8 *)player;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_0061BFB0 */

/* localdecomp:start func_L39_0061BFF8 */
extern u8 D_001A5810[];
typedef struct { s32 f0; s32 f4; s32 f8; u8 pad[0x15C]; u8 b168; u8 b169; u8 pad2[2]; s32 f16C; } G_001A5CD0_0061BFF8;
extern G_001A5CD0_0061BFF8 D_001A5CD0[];
void func_L39_00620BE8(void);
void func_L39_0061D1B0(s32, s32);
void func_L39_00661A40(s32);
void func_L39_0066DEB0(void);
void func_L39_0061C2D0(void);
s32 func_L39_005A8D48(void *, void *, s32);
void func_L39_006729B0(void);
void func_L39_00674E08(void);
s32 func_L39_0054C780(s32, s32, s32, u8 *);
extern s32 (*D_L39_002405F0)(s32, s32, s32, u8 *);
__asm__(".extern D_L39_00241120, 16");
__asm__(".extern D_L39_002405F0, 16");
extern s32 *D_L39_00241120;

/* Initializes the multiplayer level's systems for a new round: resets the local players, clears
   the eight bytes at D_001A5810+0xA4, gathers mobys, registers interface callbacks and installs
   the rocket status message handler. */
void func_L39_0061BFF8(void) {
    s32 player;
    s32 slot;
    func_L39_00620BE8();
    func_L39_0061D1B0(D_001A5CD0->f8, D_001A5CD0->f16C);
    for (player = 0; player < *D_L39_00241120; player++) {
        func_L39_00661A40(player);
    }
    for (slot = 7; slot >= 0; slot--) {
        D_001A5810[0xA4 + slot] = 0;
    }
    func_L39_0066DEB0();
    func_L39_0061C2D0();
    func_L39_005A8D48(0, func_L39_00674E08, 0);
    D_001A5CD0->b169 = 0;
    func_L39_006729B0();
    D_L39_002405F0 = func_L39_0054C780;
}
/* localdecomp:end func_L39_0061BFF8 */

/* localdecomp:start func_L39_0061C0E0 */
extern D_002FB100_t *func_L39_0061BF38(s32 i);
extern void func_L01_0041A6E0(void);

/* Sets the byte at +0x2518 of local player a0's hero to a1, which makes the screen fade in while
   set, and resets the help system when turning it on. */
void func_L39_0061C0E0(int player, int enable) {
    ((char * (*)())func_L39_0061BF38)(player)[9496] = enable;
    if (enable) {
        func_L01_0041A6E0();
    }
}
/* localdecomp:end func_L39_0061C0E0 */

/* localdecomp:start func_L39_0061C118 */
void func_00199868(void *);
void func_00199870(void *);
void func_L39_0051E200();
void func_L39_00528A88();
void func_L39_00556C10();
void func_L39_00557C80();
void func_L39_0061C1B0();
void func_L39_0061D150();
void func_L39_00662528();
void func_L39_00668BD8();
void func_L39_0066B700();
void func_L39_0066CDA0();
void func_L39_006774F0();
extern s8 D_001A58C6[];
extern s32 D_001D5A50_sda;
extern s8 D_001DA700_sda;
extern u8 D_L39_00666518[];
extern u8 D_L39_00666E48[];

/* Initializes the level's multiplayer state: installs the network player attach and detach
   callbacks and calls the init routines of the autoaim table, moby lists and other subsystems. */
void func_L39_0061C118(void) {
    D_001A58C6[0] = 0;
    D_001D5A50_sda = 5;
    func_00199868(D_L39_00666518);
    func_00199870(D_L39_00666E48);
    func_L39_006774F0();
    func_L39_0061C1B0();
    func_L39_0061D150();
    func_L39_00668BD8();
    func_L39_0066B700();
    D_001DA700_sda = 0;
    func_L39_00662528();
    func_L39_0066CDA0();
    func_L39_0051E200();
    func_L39_00528A88();
    func_L39_00556C10();
    func_L39_00557C80();
}
/* localdecomp:end func_L39_0061C118 */

/* localdecomp:start func_L39_0061C1B0 */
extern s32 D_L39_00264D68[];

/* from rac4-decomp's func_L00_006A9690, renamed */
/* Clears the 256 entries of the autoaim target table D_L39_00264D68. */
void func_L39_0061C1B0(void) {
    s32 i;
    for (i = 0xFF; i >= 0; i--) {
        D_L39_00264D68[i] = 0;
    }
}
/* localdecomp:end func_L39_0061C1B0 */

/* localdecomp:start func_L39_0061C1E0 */
__asm__(".extern D_L39_0024BF60, 16");
extern u32 D_L39_0024BF60;
extern s32 D_L39_00264D68[];

/* Stores a in the autoaim target table: at slot idx, or with idx -1 in the highest slot that is
   empty or already holds it. With idx -1 a value above D_L39_0024BF60 is ignored. */
void func_L39_0061C1E0(u32 target, s32 slot) {
    s32 i;

    if (D_L39_0024BF60 < target && slot == -1) {
        return;
    }
    if (slot == -1) {
        for (i = 0xFF; i >= 0; i--) {
            if (D_L39_00264D68[i] == 0 || D_L39_00264D68[i] == target) {
                D_L39_00264D68[i] = target;
                break;
            }
        }
    } else {
        D_L39_00264D68[slot] = target;
    }
}
/* localdecomp:end func_L39_0061C1E0 */

/* localdecomp:start func_L39_0061C258 */
extern s32 D_L39_00264D68[];

/* Removes a0 from the autoaim target table, clearing its first matching slot. */
void func_L39_0061C258(s32 target) {
    s32 i = 0;

    if (D_L39_00264D68[0] == target) {
        D_L39_00264D68[0] = 0;
        return;
    }
loop:
    i++;
    if (i >= 0x100)
        return;
    if (D_L39_00264D68[i] != target)
        goto loop;
    D_L39_00264D68[i] = 0;
}
/* localdecomp:end func_L39_0061C258 */

/* localdecomp:start func_L39_0061C2A8 */
/* from rac4-decomp's func_L41_005CDA90, renamed */
/* Counts down from 255 and does nothing else; an empty loop left over from a table that probably
   used to be cleared here. */
void func_L39_0061C2A8(void) {
    s32 i;
    i = 255;
    do {
        i -= 1;
    } while (i >= 0);
}
/* localdecomp:end func_L39_0061C2A8 */

/* localdecomp:start func_L39_0061C2D0 */
typedef struct { u8 pad0[0xAA]; s16 class_id; u8 pad1[0x100 - 0xAC]; } E_0061C2D0;
__asm__(".extern D_L39_0024BF5C, 16");
__asm__(".extern D_L39_0024BF64, 16");
extern E_0061C2D0 *D_L39_0024BF5C;
extern E_0061C2D0 *D_L39_0024BF64;
extern E_0061C2D0 *D_L39_00264B68[32];
extern E_0061C2D0 *D_L39_00264BE8[32];
extern E_0061C2D0 *D_L39_00264C68[32];
extern E_0061C2D0 *D_L39_00264CE8[32];

/* Clears four 32-entry moby lists, then puts every moby of class 0x19C4 in the moby table into
   the first one. */
void func_L39_0061C2D0(void) {
    s32 slot;
    s32 j;
    E_0061C2D0 *moby;
    for (j = 31; j >= 0; j--) {
        D_L39_00264B68[j] = 0;
    }
    for (j = 31; j >= 0; j--) {
        D_L39_00264BE8[j] = 0;
    }
    for (j = 31; j >= 0; j--) {
        D_L39_00264C68[j] = 0;
    }
    for (j = 31; j >= 0; j--) {
        D_L39_00264CE8[j] = 0;
    }
    for (moby = D_L39_0024BF5C; moby < D_L39_0024BF64; moby++) {
        if (moby->class_id == 0x19C4) {
            for (slot = 0; slot < 32; slot++) {
                if (D_L39_00264B68[slot] == 0) {
                    D_L39_00264B68[slot] = moby;
                    break;
                }
            }
        }
    }
}
/* localdecomp:end func_L39_0061C2D0 */

/* localdecomp:start func_L39_0061C400 */
typedef struct {
    u8 pad00[0x56C];
    s32 f56C;
    s32 f570;
    u8 pad01[0x5C0 - 0x574];
} Entry;
extern Entry D_00225780[];
extern void func_L39_006775B8(void);

/* from rac4-decomp's func_L00_006A98C0, renamed */
/* Removes the network player attach and detach callbacks, calls func_L39_006775B8 and zeroes the
   two words at +0x56C of all eight controllers. */
void func_L39_0061C400(void) {
    Entry *controller;
    s32 end;
    func_00199868(0);
    func_00199870(0);
    func_L39_006775B8();
    controller = D_00225780;
    end = (s32)controller + 0x2E00;
    do {
        controller->f56C = 0;
        controller->f570 = 0;
        controller++;
    } while ((s32)controller < end);
}
/* localdecomp:end func_L39_0061C400 */
