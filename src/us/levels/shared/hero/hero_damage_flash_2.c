#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_004E2C48 (src/levels/shared/L01_004DF428.c): flash below 30 frames for 25, gun table at 0x2C5640 */
/* localdecomp:start func_L01_004DEE80 */
typedef struct {
    u8 pad0[4688];
    s32 f1250;
    u8 pad1254[36];
    s32 f1278;
    u8 pad127C[4932];
    s32 f25C0;
} HeroBlock;
typedef struct {
    u8 pad0[0x1B8]; s32 timer;
    u8 pad1BC[0x1200 - 0x1BC]; u8 *attachment;
    u8 pad1204[0x1228 - 0x1204]; s32 weapon;
    u8 pad122C[0x25C0 - 0x122C]; u8 *moby; s32 state;
    u8 pad25C8[0x2818 - 0x25C8]; unsigned long saved_color; s32 flashing;
} HeroDamageFlash;
typedef struct {
    u8 b0; u8 active;
    u8 pad2[0xF0 - 2];
} Gun_004DEE80;
extern HeroBlock hero_us;
extern u8 item_weapon_rows_us[];
extern u8 weapon_table_l01_us[];
extern void func_003C1A60(u8 *, s32 *, s32 *, s32 *);
extern void moby_set_colour(u8 *, s32, s32, s32);
extern void func_L01_004DE980(void);
extern void func_L01_004DEA00_004DEE80(u8 *, u8 *);

void hero_damage_flash(void) {
    s32 r, g, b;
    s32 flash = 0;

    if ((*(HeroDamageFlash *)&hero_us).state == 0x82 ||
        (*(HeroDamageFlash *)&hero_us).state == 0xB1 ||
        (*(HeroDamageFlash *)&hero_us).state == 0x84) {
        flash = (*(HeroDamageFlash *)&hero_us).timer < 30;
    }
    if (flash) {
        if (!(*(HeroDamageFlash *)&hero_us).flashing) {
            (*(HeroDamageFlash *)&hero_us).saved_color =
                *(unsigned long *)((*(HeroDamageFlash *)&hero_us).moby + 0x38);
            (*(HeroDamageFlash *)&hero_us).flashing = 1;
        }
        func_003C1A60((*(HeroDamageFlash *)&hero_us).moby, &r, &g, &b);
        if ((*(HeroDamageFlash *)&hero_us).timer % 4 < 3) {
            r = 0;
            g = 0;
            b = 0;
        } else {
            r = 0x90;
            g = 0x90;
            b = 0xF0;
        }
        moby_set_colour((*(HeroDamageFlash *)&hero_us).moby, r, g, b);
        func_L01_004DE980();
    } else if ((*(HeroDamageFlash *)&hero_us).flashing) {
        *(unsigned long *)((*(HeroDamageFlash *)&hero_us).moby + 0x38) =
            (*(HeroDamageFlash *)&hero_us).saved_color;
        (*(HeroDamageFlash *)&hero_us).flashing = 0;
    }
    if ((*(HeroDamageFlash *)&hero_us).weapon >= 0 &&
        ((Gun_004DEE80 *)weapon_table_l01_us)[item_weapon_rows_us[(*(HeroDamageFlash *)&hero_us).weapon]].active &&
        (*(HeroDamageFlash *)&hero_us).attachment) {
        func_L01_004DEA00_004DEE80((*(HeroDamageFlash *)&hero_us).attachment,
                          (*(HeroDamageFlash *)&hero_us).moby);
    }
}
/* localdecomp:end func_L01_004DEE80 */
