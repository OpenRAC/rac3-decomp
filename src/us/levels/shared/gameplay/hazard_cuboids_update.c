#include "common.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"

typedef struct HazardCuboidTable {
    s32 entries[64];
    s32 count;
} HazardCuboidTable;
typedef struct HazardCuboidsMoby {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0xF];
    u8 flag;
    u8 pad31[0x37];
    HazardCuboidTable *table;
} HazardCuboidsMoby;

/* localdecomp:start func_L04_00345568 */
extern u8 hero_us[];
extern u8 hero_position_us[];
extern s32 func_0037E0F0(void *, s32, s32);
extern void func_00385B60(s32);
extern void hero_death_done_us(void);
extern void hero_change_state_marcadia_us(s32, s32);

/* Moby update: state 0 just initializes; state 1 checks each entry of its table with
 * point_in_cuboid and, when hit, either kills the hero via `hero_death_done_us` or triggers
 * `hero_change_state_marcadia_us`, depending on the table's count and hero state. */
void hazard_cuboids_update(HazardCuboidsMoby *a0)
{
    HazardCuboidTable *t = a0->table;
    s32 *e;
    u8 *q;
    u8 *m;
    s32 i;
    s32 j;
    s32 v;

    switch (a0->state) {
    case 0:
        a0->state = 1;
        a0->flag = 0xFF;
        break;
    case 1:
        q = hero_us;
        e = t->entries + 32;
        for (i = 0; i < 32; i++) {
            v = t->entries[i];
            if (v < 0)
                continue;
            if (func_0037E0F0(hero_position_us, v, 0) == 0)
                continue;
            if (t->count != 0) {
                *(f32 *)(q + 0x284C) = 0.25f;
                continue;
            }
            m = hero_position_us - 0x80;
            if (m[0x25E4] != 0) {
                func_00385B60(10);
                hero_death_done_us();
            } else if (*(s32 *)(m + 0x25C4) != 0x79) {
                hero_change_state_marcadia_us(0x79, 1);
            }
        }
        for (j = 0; j < 32; j++) {
            v = e[j];
            if (v < 0)
                continue;
            if (func_0037E0F0(hero_position_us, v, 0) == 0)
                continue;
            func_00385B60(10);
            hero_death_done_us();
        }
        break;
    }
}
/* localdecomp:end func_L04_00345568 */
