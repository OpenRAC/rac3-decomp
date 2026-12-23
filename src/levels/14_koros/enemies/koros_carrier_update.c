#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_14.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l14_001df71c.h"
#include "vu0.h"

/* localdecomp:start func_L14_0035C810 */
extern void koros_carrier_init(u8 *, u8 *);
extern int koros_carrier_hero_in_trigger(int, int *);
extern s32 koros_carrier_slide(u8 *, u8 *);
extern s32 koros_carrier_raise_lift(s32, u8 *);
extern void koros_carrier_show_group(void *, u8 *);
extern void koros_carrier_dismiss_group(void *, u8 *);
extern void moby_set_state(u8 *, s32, s32);
extern s32 timer_tick(void *);
__asm__(".extern D_L14_001DD6D0, 4");
__asm__(".extern D_L14_001DD6C0, 4");
extern s32 koros_carrier_start_delay;
extern f32 koros_carrier_slide_distance;
/* Per-frame update of a moving carrier. Once the hero is in its trigger cuboid it waits, slides
   out, shows the mobys of its group, optionally drives a second moby's height, and after another
   wait slides home. */
void koros_carrier_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    if (moby[0x20] == 0) {
        koros_carrier_init(moby, pvars);
    }
    switch (moby[0x20]) {
    case 1:
        if (koros_carrier_hero_in_trigger((int)moby, (int *)pvars)) {
            *(s32 *)pvars = -1;
            moby_set_state(moby, 2, -1);
            *(s32 *)(pvars + 0x18) = koros_carrier_start_delay;
        }
        break;
    case 2:
        if (timer_tick(pvars + 0x18)) {
            moby_set_state(moby, 3, -1);
            *(f32 *)(pvars + 0x10) = koros_carrier_slide_distance;
            koros_carrier_show_group(moby, pvars);
        }
        break;
    case 3:
        if (koros_carrier_slide(moby, pvars)) {
            moby_set_state(moby, 4, -1);
            if (*(s32 *)(pvars + 0x1C) == -1 || *(s32 *)(pvars + 0x20) == 0) {
                koros_carrier_dismiss_group(moby, pvars);
            }
            *(s32 *)(pvars + 0x18) = *(s32 *)(pvars + 8);
        }
        break;
    case 4:
        if (*(s32 *)(pvars + 0x1C) != -1) {
            if (koros_carrier_raise_lift((s32)moby, pvars)) {
                if (*(s32 *)(pvars + 0x20) != 0) {
                    koros_carrier_dismiss_group(moby, pvars);
                }
                *(s32 *)(pvars + 0x1C) = -1;
            }
        }
        if (timer_tick(pvars + 0x18)) {
            moby_set_state(moby, 5, -1);
            *(s32 *)(pvars + 0x10) = 0;
        }
        break;
    case 5:
        if (koros_carrier_slide(moby, pvars)) {
            moby_set_state(moby, 1, -1);
        }
        break;
    }
}
/* localdecomp:end func_L14_0035C810 */

/* localdecomp:start func_L14_0035C9C0 */
typedef int u128_t __attribute__((mode(TI)));
extern u8 *moby_array;
__asm__(".extern D_L14_001DF71C, 16");
extern void moby_set_state(u8 *, s32, s32);
/* Initializes the carrier: saves its home position, zeroes its speed and travel, records the
   second moby's rest height if it has one, and enters state 1. */
void koros_carrier_init(u8 *moby, u8 *pvars) {
    s32 lift_index;
    *(u128_t *)(pvars + 0x30) = *(u128_t *)(moby + 0x10);
    *(s32 *)(pvars + 0x14) = 0;
    *(s32 *)(pvars + 0xC) = 0;
    lift_index = *(s32 *)(pvars + 0x1C);
    if (lift_index != -1) {
        *(f32 *)(pvars + 0x24) = *(f32 *)(moby_array + (lift_index << 8) + 0x18);
        *(s32 *)(pvars + 0x28) = 0;
        *(s32 *)(pvars + 0x2C) = 0;
    }
    moby_set_state(moby, 1, -1);
}
/* localdecomp:end func_L14_0035C9C0 */

/* localdecomp:start func_L14_0035CA20 */
extern char hero_position[];
extern int point_in_cuboid(char *, int, int);

/* Returns 1 when the hero is inside the trigger cuboid whose index is in the first pvar word; -1
   means none. */
int koros_carrier_hero_in_trigger(int moby, int *pvars)
{
    int cuboid = *pvars;
    if (cuboid == -1)
        return 0;
    return point_in_cuboid(hero_position, cuboid, 0) != 0;
}
/* localdecomp:end func_L14_0035CA20 */
