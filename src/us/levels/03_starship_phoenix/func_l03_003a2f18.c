#include "common.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L03_003A2F18 */
extern u8 *D_L03_001DE560;
__asm__(".extern D_L03_001DE560, 4");
extern u8 hero_us[];
extern u8 player_bolts_us[];
extern void moby_set_state(u8 *, s32, s32);
extern void help_records_clear_high_bit(void);
extern void func_00385B60(s32);
extern void armor_change(s16);
extern void func_003BD360(s32);

/* Steps a trigger moby: on state 0 stores itself in a global and moves to state 1; on state 2 fades
 * the screen, restores the armor choice from a table, clears the hero's linked moby and sets a hero
 * flag. */
void func_L03_003A2F18(u8 *a0) {
    s32 a;
    u16 h;
    u8 *hero;
    u8 *tab;
    if (a0[0x20] == 0) {
        D_L03_001DE560 = a0;
        moby_set_state(a0, 1, -1);
    }
    if (a0[0x20] == 2) {
        help_records_clear_high_bit();
        func_00385B60(0x10);
        hero = hero_us;
        if (*(s32 *)(hero + 0x234) != 0) {
            tab = player_bolts_us;
            h = *(u16 *)(tab + 0x78);
            *(u16 *)(tab + 0x40) = h;
            armor_change(h);
            a = *(s32 *)(hero + 0x28CC);
            hero[0x28C9] = 0;
            if (a != 0) {
                func_003BD360(a);
                *(s32 *)(hero + 0x28CC) = 0;
            }
        }
        hero_us[0x25F2] = 1;
        moby_set_state(a0, 1, -1);
    }
}
/* localdecomp:end func_L03_003A2F18 */
