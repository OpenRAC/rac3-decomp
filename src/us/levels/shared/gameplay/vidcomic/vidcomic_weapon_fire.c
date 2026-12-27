#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

extern struct Hero hero_us;
extern void hero_anim_set(s32, s32, f32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void vidcomic_weapon_fire_us(s32);

/* localdecomp:start func_L30_004E2BD0 */


extern f32 vidcomic_aim_angle(void);
extern void vidcomic_muzzle_point(VidcomicMuzzlePoint *, f32);
extern void hero_anim_layer_play_us(s32, s32, s32, s32);
extern void moby_play_sound_us(s32, s32, void *);
extern void class_sound_play(s32, s32, u8 *, s32);
extern void vidcomic_missile_spawn(VidcomicMuzzlePoint *, f32);
extern void vidcomic_bomb_spawn(VidcomicMuzzlePoint *, f32);
extern void vidcomic_fireball_spawn(VidcomicMuzzlePoint *, f32);
extern void *vidcomic_flamethrower_spawn(void *);

/*
 * Sets the hero's flag bytes and picks the hero animation by the hero state (0x9A or 0xA3), then
 * by the mode plays sounds and calls one of the L30 effect helpers (`vidcomic_missile_spawn`,
 * 0034E298, 003465D8, 00350DA0).
 */
void vidcomic_weapon_fire_us(s32 a0) {
    VidcomicMuzzlePoint v;
    f32 f;
    struct Moby *obj;

    hero_us.firing = 1;
    hero_us.firing_held = a0;
    f = vidcomic_aim_angle();
    vidcomic_muzzle_point(&v, f);
    if (hero_us.state == 0x9A) {
        hero_anim_set(hero_us.vidcomic_weapon == 4 ? 0x3F : 0xF, 0, 4.0f);
    } else if (hero_us.state == 0xA3) {
        s32 a;

        a = hero_us.vidcomic_weapon == 4 ? 0x17 : 0x19;

        if (hero_us.body_moby->cur_seq != 0x10) {
            s32 off = hero_us.vidcomic_weapon == 4;
            if (hero_us.body_moby->cur_seq % 3 == 2) {
                off = 2;
                if (hero_us.vidcomic_weapon == 4) {
                    off = 0;
                }
            }
            if (hero_us.body_moby->cur_seq % 3 == 0) {
                off = 1;
                if (hero_us.vidcomic_weapon == 4) {
                    off = 2;
                }
            }
            a = hero_us.body_moby->cur_seq + off;
        }
        hero_anim_set(a, 0, 4.0f);
    } else if (hero_us.vidcomic_weapon != 4) {
        hero_anim_layer_play_us(1, 0x3E, 0, 0);
    }
    obj = hero_us.vidcomic_weapon_moby;
    if (obj != 0 && !((((u8 *)obj->pclass))[0xC] < 2) && obj->cur_seq != 1) {
        moby_anim_blend_us(obj, 1, 0, 5);
    }
    switch (hero_us.vidcomic_weapon) {
    case 0:
        break;
    case 2:
        moby_play_sound_us(0x1F, 0, hero_us.body_moby);
        vidcomic_missile_spawn(&v, f);
        break;
    case 3:
        class_sound_play(0, 0, hero_us.vidcomic_weapon_moby, 0x1C7D);
        vidcomic_bomb_spawn(&v, f);
        break;
    case 4:
        if (hero_us.vidcomic_flamethrower == 0) {
            *(void * *)&hero_us.vidcomic_flamethrower = vidcomic_flamethrower_spawn(hero_us.body_moby);
        }
        break;
    case 1:
    case 5:
        moby_play_sound_us(0, 0, hero_us.body_moby);
        vidcomic_fireball_spawn(&v, f);
        break;
    }
}
/* localdecomp:end func_L30_004E2BD0 */
