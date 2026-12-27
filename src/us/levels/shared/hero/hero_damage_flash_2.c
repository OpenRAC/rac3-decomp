#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/hero_types.h"

/*
 * NTSC-U version of `hero_damage_flash` in src/levels/shared/hero/hero_damage_flash.c: flash below
 * 30 frames for 25, gun table at 0x2C5640.
 */
/* localdecomp:start func_L01_004DEE80 */
typedef struct {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 active;
    /* 0x02 */ u8 pad2[0xF0 - 2];
} Gun;
extern struct Hero hero_us;
extern u8 item_weapon_rows_us[];
extern u8 weapon_table_l01_us[];
extern void get_moby_color_us(u8 *, s32 *, s32 *, s32 *);
extern void moby_set_colour(u8 *, s32, s32, s32);
extern void copy_hero_color_to_item_mobys(void);
extern void func_L01_004DEA00_004DEE80(u8 *, u8 *);


/* While in states 0x82, 0xB1 or 0x84, for the first 30 frames, flashes the hero's body moby black
   with a light blue tick every fourth frame and copies the color to the item mobys; afterwards
   restores the saved color. Then, if the held item's weapon row has a nonzero level, calls a hook
   that is empty here. */
void hero_damage_flash_us(void) {
    s32 r, g, b;
    s32 flash = 0;

    if (hero_us.state == 0x82 ||
        hero_us.state == 0xB1 ||
        hero_us.state == 0x84) {
        flash = hero_us.state_timer < 30;
    }
    if (flash) {
        if (!(*(HeroDamageFlash *)&(*(struct Hero *)&hero_us)).flashing) {
            (*(HeroDamageFlash *)&(*(struct Hero *)&hero_us)).saved_color =
                ((HeroBodyMobyView *)hero_us.body_moby)->saved_color;
            (*(HeroDamageFlash *)&(*(struct Hero *)&hero_us)).flashing = 1;
        }
        get_moby_color_us((u8 *)hero_us.body_moby, &r, &g, &b);
        if (hero_us.state_timer % 4 < 3) {
            r = 0;
            g = 0;
            b = 0;
        } else {
            r = 0x90;
            g = 0x90;
            b = 0xF0;
        }
        moby_set_colour((u8 *)hero_us.body_moby, r, g, b);
        copy_hero_color_to_item_mobys();
    } else if ((*(HeroDamageFlash *)&(*(struct Hero *)&hero_us)).flashing) {
        ((HeroBodyMobyView *)hero_us.body_moby)->saved_color =
            (*(HeroDamageFlash *)&(*(struct Hero *)&hero_us)).saved_color;
        (*(HeroDamageFlash *)&(*(struct Hero *)&hero_us)).flashing = 0;
    }
    if ((*(HeroDamageFlash *)&(*(struct Hero *)&hero_us)).weapon >= 0 &&
        ((Gun *)weapon_table_l01_us)[item_weapon_rows_us[(*(HeroDamageFlash *)&(*(struct Hero *)&hero_us)).weapon]].active &&
        (*(HeroDamageFlash *)&(*(struct Hero *)&hero_us)).attachment) {
        func_L01_004DEA00_004DEE80((*(HeroDamageFlash *)&(*(struct Hero *)&hero_us)).attachment,
                          (u8 *)hero_us.body_moby);
    }
}
/* localdecomp:end func_L01_004DEE80 */
