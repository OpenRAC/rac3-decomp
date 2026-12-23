#include "common.h"

typedef struct Table_003460F8 {
    s32 entries[64];
    s32 count;
} Table_003460F8;
typedef struct Obj_003460F8 {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0xF];
    u8 flag;
    u8 pad31[0x37];
    Table_003460F8 *table;
} Obj_003460F8;

/* localdecomp:start func_L04_003460F8 */
extern u8 D_001A4BE0[];
extern u8 D_001A4C60[];
extern s32 func_00382380(void *, s32, s32);
extern void func_0038A238(s32);
extern void func_L01_004EDE10(void);
extern void func_L04_0050CB28(s32, s32);

/* Update of a hazard volume moby. Its pvars list up to 32 cuboids that put the hero in state
   0x79 (or kill him when hero +0x25E4 is set, or only write 0.25 to hero +0x284C when the count
   is nonzero), and 32 more that kill him outright. */
void func_L04_003460F8(Obj_003460F8 *moby)
{
    Table_003460F8 *table = moby->table;
    s32 *kill_entries;
    u8 *hero_base;
    u8 *hero_block;
    s32 i;
    s32 j;
    s32 cuboid;

    switch (moby->state) {
    case 0:
        moby->state = 1;
        moby->flag = 0xFF;
        break;
    case 1:
        hero_base = D_001A4BE0;
        kill_entries = table->entries + 32;
        for (i = 0; i < 32; i++) {
            cuboid = table->entries[i];
            if (cuboid < 0)
                continue;
            if (func_00382380(D_001A4C60, cuboid, 0) == 0)
                continue;
            if (table->count != 0) {
                *(f32 *)(hero_base + 0x284C) = 0.25f;
                continue;
            }
            hero_block = D_001A4C60 - 0x80;
            if (hero_block[0x25E4] != 0) {
                func_0038A238(8);
                func_L01_004EDE10();
            } else if (*(s32 *)(hero_block + 0x25C4) != 0x79) {
                func_L04_0050CB28(0x79, 1);
            }
        }
        for (j = 0; j < 32; j++) {
            cuboid = kill_entries[j];
            if (cuboid < 0)
                continue;
            if (func_00382380(D_001A4C60, cuboid, 0) == 0)
                continue;
            func_0038A238(8);
            func_L01_004EDE10();
        }
        break;
    }
}
/* localdecomp:end func_L04_003460F8 */
