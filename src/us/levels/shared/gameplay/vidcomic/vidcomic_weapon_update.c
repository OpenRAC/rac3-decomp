#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_30.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"

extern struct Hero hero_us;
#include "vu0.h"
extern struct Pad *hero_pad_us;
#include "vu0.h"
#include "structs/moby.h"
#include "structs/pad.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L30_004E19F8 */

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
__asm__(".extern D_L30_001DF2C0_004E19F8, 4");
extern void moby_remove_us(void *);
extern void moby_anim_blend_us(void *, s32, s32, s32);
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
    struct Moby *obj;
    s32 v;

    if (hero_us.vidcomic_weapon != 0 && hero_us.vidcomic_ammo != 0 && hero_us.vidcomic_weapon_moby == 0) {
        vidcomic_spawn_weapon_us();
    }
    if (hero_us.vidcomic_weapon == 0) {
        if (hero_us.vidcomic_weapon_moby != 0) {
            moby_remove_us(hero_us.vidcomic_weapon_moby);
        }
        hero_us.vidcomic_weapon_moby = 0;
    }
    obj = hero_us.vidcomic_weapon_moby;
    if (obj != 0) {
        if (!((((u8 *)obj->pclass))[0xC] < 2) && obj->cur_seq != 0) {
            if (obj->anim_flags & 2) {
                moby_anim_blend_us(obj, 0, 0, 5);
            }
        }
        if (hero_us.vidcomic_weapon_moby != 0) {
            moby_attach_to_joint(hero_us.body_moby, (s32)(&hero_us)->vidcomic_weapon_moby, 4, 0);
        }
    }
    if (hero_us.vidcomic_weapon != 0) {
        v = vidcomic_weapon_max_ammo_us[hero_us.vidcomic_weapon];
        if (level_current_us == 0x22) {
            v = 0x32;
        }
        if (v < hero_us.vidcomic_ammo) {
            hero_us.vidcomic_ammo = v;
        }
    }
    if (hero_us.state_type != 0x14 && hero_us.state_type != 6 && hero_us.state_type != 9 && hero_us.state_type != 0x24 && hero_us.state_type != 3) {
        if (pad_pressed_within(0x20, 4, 0, 0) != 0) {
            if (hero_us.vidcomic_weapon != 0 && hero_us.vidcomic_ammo > 0
                && (hero_us.vidcomic_last_shot_frame == -1 || hero_us.vidcomic_last_shot_frame + vidcomic_weapon_cooldown_frames_us[hero_us.vidcomic_weapon] < D_L30_001DF2C0_004E19F8)) {
                if (hero_us.vidcomic_weapon_moby == 0) {
                    vidcomic_spawn_weapon_us();
                }
                vidcomic_weapon_fire_us(0);
                hero_us.vidcomic_ammo = hero_us.vidcomic_ammo - 1;
                hero_us.vidcomic_last_shot_frame = D_L30_001DF2C0_004E19F8;
            } else if (hero_us.vidcomic_weapon != 0 && hero_us.vidcomic_ammo <= 0
                       && (hero_us.vidcomic_last_shot_frame == -1 || hero_us.vidcomic_last_shot_frame + vidcomic_weapon_cooldown_frames_us[hero_us.vidcomic_weapon] < D_L30_001DF2C0_004E19F8)) {
                hero_play_sound(0xD, 0);
            }
        }
    }
    if (hero_us.vidcomic_flamethrower != 0) {
        if (hero_us.vidcomic_weapon != 4 || hero_us.vidcomic_ammo <= 0 || hero_us.state_type == 0x14 || hero_us.state_type == 6 || hero_us.state_type == 9
            || hero_us.state_type == 0x24 || hero_us.state_type == 3 || hero_us.vidcomic_last_shot_frame < 0
            || !(hero_pad_us->held & 0x20)) {
            vidcomic_flamethrower_remove(hero_us.vidcomic_flamethrower);
            hero_us.vidcomic_flamethrower = 0;
            hero_us.vidcomic_last_shot_frame = -1;
        } else if (D_L30_001DF2C0_004E19F8 % vidcomic_flamethrower_drain_interval_us == 0) {
            hero_us.vidcomic_ammo = hero_us.vidcomic_ammo - 1;
        }
    }
}
/* localdecomp:end func_L30_004E19F8 */
