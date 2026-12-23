#include "common.h"
#include "names/us/levels/level_30.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L30_004E58F8 (src/levels/shared/L30_004E5370.c) */
typedef struct {
    u8 pad0[0x25C0];
    u8 *p25C0;
    s32 w25C4;
} VidcomicHeroStateView;
extern VidcomicHeroStateView hero_us;
#include "vu0.h"
extern u8 *hero_pad_us;
#include "vu0.h"
extern u8 *hero_pad_us;

/* localdecomp:start func_L30_004E19F8 */
typedef struct VidcomicHeroAmmoView {
    u8 pad0[0x1B04];
    s32 x1B04;
    s32 x1B08;
    u8 pad1[0x1B10 - 0x1B0C];
    s32 x1B10;
    u8 pad2[0x1B24 - 0x1B14];
    u8 *x1B24;
    u8 pad3[0x1B34 - 0x1B28];
    s32 x1B34;
    u8 pad4[0x25C0 - 0x1B38];
    u8 *x25C0;
    u8 pad5[0x25CC - 0x25C4];
    s32 x25CC;
} VidcomicHeroAmmoView;

extern s32 vidcomic_weapon_max_ammo_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DBE78, 8");
extern s32 vidcomic_weapon_cooldown_frames_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DBE90, 8");
extern s32 vidcomic_flamethrower_drain_interval_us;
__asm__(".extern D_L30_001DBEA8, 4");
extern s32 level_current_us;
__asm__(".extern D_001D545C, 16");
extern s32 D_L30_001DF2C0_004E19F8;
__asm__(".extern D_L30_001DF2C0_004E19F8, 16");
extern s32 D_L30_001DF2C0_004E19F8;
__asm__(".extern D_L30_001DF2C0_004E19F8, 4");
extern u8 *hero_pad_us;
extern void func_003BD360(void *);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_attach_to_joint(void *, s32, s32, s32);
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern s32 hero_play_sound(s32, s32);
extern void vidcomic_flamethrower_remove(s32);
extern void vidcomic_spawn_weapon_us(void);
extern void vidcomic_weapon_fire_us(s32);

/* Per-frame update of the hero's current item (probably a weapon): creates or removes its held
 * moby, fires it on button press while ammo remains and spaced by a cooldown, and trims the ammo to
 * the cap for that item. */
void vidcomic_weapon_update_us(void) {
    u8 *obj;
    s32 v;

    if (((VidcomicHeroAmmoView *)&hero_us)->x1B04 != 0 && ((VidcomicHeroAmmoView *)&hero_us)->x1B08 != 0 && ((VidcomicHeroAmmoView *)&hero_us)->x1B24 == 0) {
        vidcomic_spawn_weapon_us();
    }
    if (((VidcomicHeroAmmoView *)&hero_us)->x1B04 == 0) {
        if (((VidcomicHeroAmmoView *)&hero_us)->x1B24 != 0) {
            func_003BD360(((VidcomicHeroAmmoView *)&hero_us)->x1B24);
        }
        ((VidcomicHeroAmmoView *)&hero_us)->x1B24 = 0;
    }
    obj = ((VidcomicHeroAmmoView *)&hero_us)->x1B24;
    if (obj != 0) {
        if (!((*(u8 **)(obj + 0x24))[0xC] < 2) && obj[0x43] != 0) {
            if (obj[0x60] & 2) {
                func_003BE4F0(obj, 0, 0, 5);
            }
        }
        if (((VidcomicHeroAmmoView *)&hero_us)->x1B24 != 0) {
            moby_attach_to_joint(((VidcomicHeroAmmoView *)&hero_us)->x25C0, (s32)((VidcomicHeroAmmoView *)&hero_us)->x1B24, 4, 0);
        }
    }
    if (((VidcomicHeroAmmoView *)&hero_us)->x1B04 != 0) {
        v = vidcomic_weapon_max_ammo_us[((VidcomicHeroAmmoView *)&hero_us)->x1B04];
        if (level_current_us == 0x22) {
            v = 0x32;
        }
        if (v < ((VidcomicHeroAmmoView *)&hero_us)->x1B08) {
            ((VidcomicHeroAmmoView *)&hero_us)->x1B08 = v;
        }
    }
    if (((VidcomicHeroAmmoView *)&hero_us)->x25CC != 0x14 && ((VidcomicHeroAmmoView *)&hero_us)->x25CC != 6 && ((VidcomicHeroAmmoView *)&hero_us)->x25CC != 9 && ((VidcomicHeroAmmoView *)&hero_us)->x25CC != 0x24 && ((VidcomicHeroAmmoView *)&hero_us)->x25CC != 3) {
        if (pad_pressed_within(0x20, 4, 0, 0) != 0) {
            if (((VidcomicHeroAmmoView *)&hero_us)->x1B04 != 0 && ((VidcomicHeroAmmoView *)&hero_us)->x1B08 > 0
                && (((VidcomicHeroAmmoView *)&hero_us)->x1B34 == -1 || ((VidcomicHeroAmmoView *)&hero_us)->x1B34 + vidcomic_weapon_cooldown_frames_us[((VidcomicHeroAmmoView *)&hero_us)->x1B04] < D_L30_001DF2C0_004E19F8)) {
                if (((VidcomicHeroAmmoView *)&hero_us)->x1B24 == 0) {
                    vidcomic_spawn_weapon_us();
                }
                vidcomic_weapon_fire_us(0);
                ((VidcomicHeroAmmoView *)&hero_us)->x1B08 = ((VidcomicHeroAmmoView *)&hero_us)->x1B08 - 1;
                ((VidcomicHeroAmmoView *)&hero_us)->x1B34 = D_L30_001DF2C0_004E19F8;
            } else if (((VidcomicHeroAmmoView *)&hero_us)->x1B04 != 0 && ((VidcomicHeroAmmoView *)&hero_us)->x1B08 <= 0
                       && (((VidcomicHeroAmmoView *)&hero_us)->x1B34 == -1 || ((VidcomicHeroAmmoView *)&hero_us)->x1B34 + vidcomic_weapon_cooldown_frames_us[((VidcomicHeroAmmoView *)&hero_us)->x1B04] < D_L30_001DF2C0_004E19F8)) {
                hero_play_sound(0xD, 0);
            }
        }
    }
    if (((VidcomicHeroAmmoView *)&hero_us)->x1B10 != 0) {
        if (((VidcomicHeroAmmoView *)&hero_us)->x1B04 != 4 || ((VidcomicHeroAmmoView *)&hero_us)->x1B08 <= 0 || ((VidcomicHeroAmmoView *)&hero_us)->x25CC == 0x14 || ((VidcomicHeroAmmoView *)&hero_us)->x25CC == 6 || ((VidcomicHeroAmmoView *)&hero_us)->x25CC == 9
            || ((VidcomicHeroAmmoView *)&hero_us)->x25CC == 0x24 || ((VidcomicHeroAmmoView *)&hero_us)->x25CC == 3 || ((VidcomicHeroAmmoView *)&hero_us)->x1B34 < 0
            || !(*(s32 *)(hero_pad_us + 0x1A0) & 0x20)) {
            vidcomic_flamethrower_remove(((VidcomicHeroAmmoView *)&hero_us)->x1B10);
            ((VidcomicHeroAmmoView *)&hero_us)->x1B10 = 0;
            ((VidcomicHeroAmmoView *)&hero_us)->x1B34 = -1;
        } else if (D_L30_001DF2C0_004E19F8 % vidcomic_flamethrower_drain_interval_us == 0) {
            ((VidcomicHeroAmmoView *)&hero_us)->x1B08 = ((VidcomicHeroAmmoView *)&hero_us)->x1B08 - 1;
        }
    }
}
/* localdecomp:end func_L30_004E19F8 */
