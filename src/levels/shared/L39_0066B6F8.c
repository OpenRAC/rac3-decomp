#include "common.h"

/* declared by functions of L39_00668620.c, which this file was cut from */
typedef struct { s32 id; u8 p4[0x2CC]; s32 w2D0; u8 p2D4[0x340 - 0x2D4]; } E_665D48;
extern s32 D_L39_002461F8;
extern E_665D48 D_L39_00337700[];

/* localdecomp:start func_L39_0066B6F8 */
/* Returns the word at +0x2D0 of the object, which for a vehicle is its moby. */
s32 func_L39_0066B6F8(void *vehicle) {
    return (*(s32 *)((u8 *)vehicle + 0x2D0));
}
/* localdecomp:end func_L39_0066B6F8 */

/* localdecomp:start func_L39_0066B700 */
typedef struct S_0066B700 { u8 p0[0x80]; struct S_0066B700 *prev; struct S_0066B700 *next; u8 p88[8]; } S_0066B700;
extern S_0066B700 D_L39_0033C110[];
extern S_0066B700 D_L39_0033F950[];
extern S_0066B700 D_L39_0033C080[];
extern S_0066B700 D_L39_0033F8C0[];
extern S_0066B700 *D_L39_0024CF60;
__asm__(".extern D_L39_0024CF60, 12");
__asm__(".extern D_L39_0024CF64, 12");
__asm__(".extern D_L39_0024CF68, 12");
extern S_0066B700 *D_L39_0024CF68;
extern s32 D_L39_0024CF64;
extern s32 D_L39_0024CF6C;
extern void func_L39_0066C420_0066B700(void);

/* Links the two pools of 100 network message nodes into free lists (received and outgoing) and
   empties both pending lists. */
void func_L39_0066B700(void) {
    s32 i;
    for (i = 0; i < 100; i++) {
        if (i == 0) {
            D_L39_0033C110[i].prev = 0;
            D_L39_0033F950[i].prev = 0;
        } else {
            D_L39_0033C110[i].prev = &D_L39_0033C080[i];
            D_L39_0033F950[i].prev = &D_L39_0033F8C0[i];
        }
        if (i == 99) {
            D_L39_0033C110[i].next = 0;
            D_L39_0033F950[i].next = 0;
        } else {
            D_L39_0033C110[i].next = &D_L39_0033C110[i + 1];
            D_L39_0033F950[i].next = &D_L39_0033F950[i + 1];
        }
    }
    D_L39_0024CF60 = D_L39_0033C110;
    D_L39_0024CF68 = D_L39_0033F950;
    D_L39_0024CF64 = 0;
    D_L39_0024CF6C = 0;
    func_L39_0066C420_0066B700();
}
/* localdecomp:end func_L39_0066B700 */

/* localdecomp:start func_L39_0066B7C8 */
typedef struct { s32 w0, w4, w8; } S_0066B7C8b;
typedef struct { u8 p0[0x30]; u8 b30; u8 p31[0x68 - 0x31]; S_0066B7C8b *w68; } S_0066B7C8;
extern S_0066B7C8 *D_L39_0024CF40[8] __attribute__((section(".sdata")));
extern s32 *D_L39_0024CE20[8] __attribute__((section(".sdata")));
extern S_0066B7C8 *func_003C24B0(s32, s32);
extern void func_L39_0066C420_0066B7C8(void);

/* For each of the 8 players present, spawns a class 0x173D moby with 0x150 bytes of pvars that
   records the player and his UID. */
void func_L39_0066B7C8(void) {
    s32 i;
    for (i = 0; i < 8; i++) {
        s32 *player = D_L39_0024CE20[i];
        S_0066B7C8b *pvars;
        if (player != 0) {
            D_L39_0024CF40[i] = func_003C24B0(0x173D, 0x150);
            D_L39_0024CF40[i]->b30 = 0xFF;
            pvars = D_L39_0024CF40[i]->w68;
            pvars->w4 = *player;
            pvars->w8 = (s32)player;
            pvars->w0 = 0;
        }
    }
    func_L39_0066C420_0066B7C8();
}
/* localdecomp:end func_L39_0066B7C8 */

/* localdecomp:start func_L39_0066B870 */
typedef struct { s32 id; u8 pad[44]; } S_00668F68;
extern S_00668F68 D_L39_0033B990[];

/* Returns the index of the unit group with the given ID among the 40 entries, or -1. */
s32 func_L39_0066B870(s32 group_id) {
    s32 i;
    for (i = 0; i < 40; i++) {
        if (D_L39_0033B990[i].id == group_id) {
            return i;
        }
    }
    return -1;
}
/* localdecomp:end func_L39_0066B870 */

/* localdecomp:start func_L39_0066B8A8 */
extern S_00668F68 D_L39_0033B990[];
extern u8 *func_L39_0066C1F0(s32);

/* Walks a unit group's member UIDs from *cursor and returns the next one that is still an active
   unit, advancing *cursor past dead entries; 0 at the end. ia is the group index. */
u8 *func_L39_0066B8A8(u8 *group_index, s32 *cursor) {
    s32 i = (s32)group_index;
    u8 *b = (u8 *)D_L39_0033B990;
    u8 *b4 = b + 4;
    while (*cursor < *(s32 *)(b4 + i * 48)) {
        s32 off = *cursor * 4 + i * 48;
        u8 *b8 = (u8 *)&D_L39_0033B990[0].pad[4];
        u8 *unit = func_L39_0066C1F0(*(s32 *)(off + b8));
        if (unit != 0) {
            return unit;
        }
        (*cursor)++;
    }
    return 0;
}
/* localdecomp:end func_L39_0066B8A8 */

/* localdecomp:start func_L39_0066B958 */
typedef struct { s32 a, b, c; } S_0066B958;
extern s32 D_001DAB38_sda;
extern S_0066B958 D_L39_00343190[];
/* On first use, fills all three words of the 30 entries of D_L39_00343190 with -1. */
void func_L39_0066B958(void) {
    s32 i;
    if (D_001DAB38_sda == 0) {
        for (i = 0; i < 30; i++) {
            D_L39_00343190[i].a = -1;
            D_L39_00343190[i].b = -1;
            D_L39_00343190[i].c = -1;
        }
        D_001DAB38_sda = 1;
    }
}
/* localdecomp:end func_L39_0066B958 */

/* localdecomp:start func_L39_0066B9A0 */
extern void func_L39_0066B958(void);

/* Unless an entry of D_L39_00343190 already has b as its third word, stores a in the first word
   and b in the third word of the first entry whose first two words are both -1. */
void func_L39_0066B9A0(s32 a, s32 b) {
    s32 i;
    func_L39_0066B958();
    for (i = 0; i < 30; i++) {
        if (D_L39_00343190[i].c == b) {
            return;
        }
        if (D_L39_00343190[i].a == -1 && D_L39_00343190[i].b == -1) {
            break;
        }
    }
    if (i != 30) {
        D_L39_00343190[i].a = a;
        D_L39_00343190[i].c = b;
    }
}
/* localdecomp:end func_L39_0066B9A0 */

/* localdecomp:start func_L39_0066BA78 */
extern void func_L39_0066B958(void);

/* Unless an entry of D_L39_00343190 already has a as its second word, stores a in the second
   word and b in the third word of the first entry whose first two words are both -1. */
void func_L39_0066BA78(s32 a, s32 b) {
    s32 i;
    func_L39_0066B958();
    for (i = 0; i < 30; i++) {
        if (D_L39_00343190[i].b == a) {
            return;
        }
        if (D_L39_00343190[i].a == -1 && D_L39_00343190[i].b == -1) {
            break;
        }
    }
    if (i != 30) {
        D_L39_00343190[i].b = a;
        D_L39_00343190[i].c = b;
    }
}
/* localdecomp:end func_L39_0066BA78 */
