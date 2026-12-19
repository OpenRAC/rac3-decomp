#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* The last four instruction and padding pairs extend through 0029AEA7. */
LINKER_REMNANT("asm/mp_core/remnants", func_0029ADF0);

/* localdecomp:start func_0029AEA8 */
typedef struct Moby_0029AEA8 {
    u8 pad00[0xAA];
    s16 oClass;
    u8 padAC[0xB8 - 0xAC];
    struct Moby_0029AEA8 *pParent;
} Moby_0029AEA8;
typedef struct {
    u8 pad000[0x450];
    Moby_0029AEA8 *moby;
    u8 pad454[0x478 - 0x454];
    s32 team;
} Player_0029AEA8;
typedef struct {
    u8 pad00[4];
    s16 oClass;
    u8 pad06[0x80 - 6];
} ClassEntry_0029AEA8;
/* Small data: retail takes its address with one la (docs/build/globals.md). */
extern Player_0029AEA8 *D_00243F88[8] __attribute__((section(".sdata")));
extern ClassEntry_0029AEA8 D_00277790[16];

/* The team of a moby: fixed for seven classes, else the player who owns it (or its parent), else
   the index of its class in the class table, else 0xFF. */
s32 func_0029AEA8(Moby_0029AEA8 *moby) {
    s32 i;
    s32 j;
    Player_0029AEA8 *player;

    switch (moby->oClass) {
    case 0x1095:
        return 1;
    case 0x108E:
    case 0x108F:
    case 0x1090:
        return 5;
    case 0x1087:
        return 2;
    case 0x1097:
        return 3;
    case 0x108C:
        return 4;
    case 0x1099:
        return 6;
    case 0x10A4:
        return 7;
    }
    for (i = 0; i < 8; i++) {
        player = D_00243F88[i];
        if (player == 0) {
            continue;
        }
        if (moby == player->moby) {
            return player->team;
        }
        if (moby->pParent == 0) {
            continue;
        }
        if (moby->pParent == player->moby) {
            return player->team;
        }
    }
    for (j = 0; j < 16; j++) {
        if (moby->oClass == D_00277790[j].oClass) {
            return j;
        }
        if (moby->pParent != 0 && moby->pParent->oClass == D_00277790[j].oClass) {
            return j;
        }
    }
    return 0xFF;
}
/* localdecomp:end func_0029AEA8 */
