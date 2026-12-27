#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/vidcomic/vidcomic_weapon_fire.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
#include "structs/aquatos_records.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"


extern struct Hero hero;
extern struct Moby *moby_spawn(s32, s32);
extern void hero_anim_set(s32, s32, f32);
extern void hero_change_state_vidcomic(s32, s32);

typedef struct {
    u8 pad0[0x43];
    u8 unk_43;
} VidcomicRecoilBody;

/* declared by functions of L30_004E5158.c, which this file was cut from */
extern void vidcomic_swap_hero_costume(s32);
extern void moby_remove(void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern s32 hero_play_sound(s32, s32);
extern void vidcomic_weapon_fire(s32);
extern struct CollResult coll_result;

/* localdecomp:start func_L30_004E6AD0 */


extern f32 vidcomic_aim_angle(void);
extern void vidcomic_muzzle_point(VidcomicMuzzlePoint *, f32);
extern void hero_anim_layer_play(s32, s32, s32, s32);
extern void moby_play_sound(s32, s32, void *);
extern void class_sound_play(s32, s32, u8 *, s32);
extern void vidcomic_missile_spawn(VidcomicMuzzlePoint *, f32);
extern void vidcomic_bomb_spawn(VidcomicMuzzlePoint *, f32);
extern void vidcomic_fireball_spawn(VidcomicMuzzlePoint *, f32);
extern void *vidcomic_flamethrower_spawn(void *);

/* Fires the vid-comic hero's weapon: marks him as firing, starts the firing animation for his
   state, animates the held moby and creates the shot for the current weapon type. */
void vidcomic_weapon_fire(s32 held) {
    VidcomicMuzzlePoint muzzle;
    f32 aim_angle;
    struct Moby *weapon;

    hero.firing = 1;
    hero.firing_held = held;
    aim_angle = vidcomic_aim_angle();
    vidcomic_muzzle_point(&muzzle, aim_angle);
    if (hero.state == 0x9A) {
        hero_anim_set(hero.vidcomic_weapon == 4 ? 0x3F : 0xF, 0, 3.0f);
    } else if (hero.state == 0xA3) {
        s32 sequence;

        sequence = hero.vidcomic_weapon == 4 ? 0x17 : 0x19;

        if (hero.body_moby->cur_seq != 0x10) {
            s32 frame_offset = hero.vidcomic_weapon == 4;
            if (hero.body_moby->cur_seq % 3 == 2) {
                frame_offset = 2;
                if (hero.vidcomic_weapon == 4) {
                    frame_offset = 0;
                }
            }
            if (hero.body_moby->cur_seq % 3 == 0) {
                frame_offset = 1;
                if (hero.vidcomic_weapon == 4) {
                    frame_offset = 2;
                }
            }
            sequence = hero.body_moby->cur_seq + frame_offset;
        }
        hero_anim_set(sequence, 0, 3.0f);
    } else if (hero.vidcomic_weapon != 4) {
        hero_anim_layer_play(1, 0x3E, 0, 0);
    }
    weapon = hero.vidcomic_weapon_moby;
    if (weapon != 0 && !((((u8 *)weapon->pclass))[0xC] < 2) && weapon->cur_seq != 1) {
        moby_anim_blend(weapon, 1, 0, 4);
    }
    switch (hero.vidcomic_weapon) {
    case 0:
        break;
    case 2:
        moby_play_sound(0x1F, 0, hero.body_moby);
        vidcomic_missile_spawn(&muzzle, aim_angle);
        break;
    case 3:
        class_sound_play(0, 0, hero.vidcomic_weapon_moby, 0x1C7D);
        vidcomic_bomb_spawn(&muzzle, aim_angle);
        break;
    case 4:
        if (hero.vidcomic_flamethrower == 0) {
            *(void * *)&hero.vidcomic_flamethrower = vidcomic_flamethrower_spawn(hero.body_moby);
        }
        break;
    case 1:
    case 5:
        moby_play_sound(0, 0, hero.body_moby);
        vidcomic_fireball_spawn(&muzzle, aim_angle);
        break;
    }
}
/* localdecomp:end func_L30_004E6AD0 */

LINKER_REMNANT("asm/levels", func_L30_004E6D00);

/* localdecomp:start func_L30_004E6D08 */
/* Ends the vid-comic hero's firing pose: once the animation ends (and the shot is not
   hold-to-fire) it steps a recoil sequence back to its aiming one and clears the firing flag,
   which is also cleared when no object is at hero +0x1AC0 and his state type is not idle. */
void vidcomic_end_firing(void) {
    if ((hero.anim_flags & 2) != 0 && hero.firing_held == 0) {
        s32 sequence = hero.body_moby->cur_seq;
        if (sequence == 19 || sequence == 22 || sequence == 25 || sequence == 28 || sequence == 31) {
            hero_anim_set(hero.body_moby->cur_seq - 2, 0, 3.0f);
        }
        hero.firing = 0;
    }
    if (hero.state_type != 0) {
        if (*(s32 *)&((struct Hero *)&(*(struct Hero *)&hero))->anim_layers[1].layer == 0) {
            hero.firing = 0;
        }
    }
}
/* localdecomp:end func_L30_004E6D08 */

/* localdecomp:start func_L30_004E6DC8 */
/* Returns the armed version of a hero animation sequence when a weapon moby is held (0x2C to
   0x30, 7 to 0x2F, 1 to 0x31 or 0x3F), else the sequence unchanged. */
s32 vidcomic_armed_sequence(s32 sequence) {
    struct Hero *base = &hero;
    s32 armed;
    if (base->vidcomic_weapon_moby != 0) {
        armed = 1;
    } else {
        armed = 0;
    }
    switch (sequence) {
    case 0x2C:
        if (armed) {
            return 0x30;
        }
        break;
    case 7:
        if (armed) {
            return 0x2F;
        }
        break;
    case 1:
        if (armed) {
            return base->vidcomic_flamethrower == 0 ? 0x31 : 0x3F;
        }
        break;
    }
    return sequence;
}
/* localdecomp:end func_L30_004E6DC8 */

/* localdecomp:start func_L30_004E6E50 */
/* Starts the vid-comic hero's melee swing: plays sequence 0x3A (restarting partway through if
   already playing), flags the swing, sets attack row 0, changes to state 0x9C unless walking and
   sets the landing lockout. */
void vidcomic_start_swing(void) {
    struct Hero *base = &hero;
    struct BodyRecord *body = base->body_moby;
    s32 start_key = 0xE;
    s32 blend_ticks = 2;
    s32 state_type;

    if (body->unk_43 == 0x3A) {
        start_key = 0xB;
        blend_ticks = 4;
    }
    hero_anim_set(0x3A, start_key, (f32)blend_ticks);
    state_type = base->state_type;
    base->unk_1B3C = 1;
    base->attack_record = 0;
    if (state_type != 2) {
        hero_change_state_vidcomic(0x9C, 0);
    }
    base->land_lockout = 0x11;
}
/* localdecomp:end func_L30_004E6E50 */

/* localdecomp:start func_L30_004E6ED8 */


extern f32 vidcomic_melee_sound_frame;
__asm__(".extern D_L30_001DBFD4, 4");
extern void vec_scale(void *, void *, f32);
extern s32 anim_frame_crossed(f32);
extern void vidcomic_ball_damage(void *, void *, s32, s32, s32, s32, f32, f32);
extern s32 vidcomic_armed_sequence(s32);

/* Per-frame update of the melee swing begun with sequence 0x3A: plays its cue sound, damages
   between animation frames 11 and 19, chains into the follow-up sequences and clears the swing
   flag once the sequence has changed. */
void vidcomic_swing_update(void) {
    vu0_v4 push_dir;

    if (hero.unk_1B3C == 0) {
        return;
    }
    *(vu0_q *)&push_dir = 0;
    push_dir.x = 1.0f;
    push_dir.w = 1.0f;
    if (hero.body_moby->mode_flags & 0x8000) {
        vec_scale(&push_dir, &push_dir, -1.0f);
    }
    if (anim_frame_crossed(vidcomic_melee_sound_frame) != 0) {
        hero_play_sound(7, 0);
    }
    if (hero.anim_changing == 0 && 11.0f < hero.anim_frame
        && hero.anim_frame < 19.0f) {
        vidcomic_ball_damage(hero.body_moby, &push_dir, 0, 0, 0, 0, hero.unk_1AE4, 0.75f);
    }
    if (hero.state_type == 2 && hero.body_moby->cur_seq == 0x3A
        && 27.5f <= hero.anim_frame && hero.anim_changing == 0) {
        hero_anim_set(0x2D, 0, 6.0f);
    }
    if (hero.state_type == 0 && hero.body_moby->cur_seq == 0x3A
        && (hero.anim_flags & 2)) {
        hero_anim_set(vidcomic_armed_sequence(1), 0, 4.0f);
    }
    if (hero.body_moby->cur_seq != 0x3A) {
        hero.unk_1B3C = 0;
    }
}
/* localdecomp:end func_L30_004E6ED8 */

/* localdecomp:start func_L30_004E70A8 */

extern u8 *coll_hit_mobys_vidcomic[];
extern s32 vidcomic_melee_window_active(void);
extern f32 vec3_dot(void *, void *);
extern void damage_queue(void *, void *);

/*
 * Queues a damage record on each of n target mobys (the last ray-hit moby when n is below 2). For
 * the hero's own moby, the hit is skipped while his melee window is active and the source is ahead
 * of him, unless the record has flag 0x20000. Returns 1 if the hero was hit and his timer is
 * clear.
 */
s32 vidcomic_damage_targets(u8 *source, struct FireballDamage *damage, s32 unused, s32 count) {
    f32 to_source[4] __attribute__((aligned(16)));
    s32 hero_hit = 0;
    s32 i;
    u8 *target;

    for (i = 0; i < count; i++) {
        if (count >= 2) {
            target = coll_hit_mobys_vidcomic[i];
        } else {
            target = ((struct CollResult *)&coll_result)->moby;
        }
        if (target == (u8 *)hero.body_moby) {
            __asm__ __volatile__(
                "lqc2 $vf2, 0x10(%1)\n"
                "lqc2 $vf1, 0x10(%2)\n"
                "vsub.xyz $vf1, $vf1, $vf2\n"
                "sqc2 $vf1, 0(%0)\n"
                : : "r"(to_source), "r"(target), "r"(source) : "memory");
            if (!vidcomic_melee_window_active() || vec3_dot(hero.body_moby->matrix, to_source) < 0.0f
                || (damage->unk_14 & 0x20000)) {
                damage_queue(target, damage);
                if (hero.invulnerable_frames == 0) {
                    hero_hit = 1;
                }
            }
        } else if (target != 0) {
            damage_queue(target, damage);
        }
    }
    return hero_hit;
}
/* localdecomp:end func_L30_004E70A8 */

/* localdecomp:start func_L30_004E71F0 */

typedef struct E_004E71F0 {
    s32 unk_00;
    u8 pad[0xC];
} E_004E71F0;

typedef struct VidcomicHeroCostumeView {
    u8 pad0[0x80];
    vu0_q pos;
    vu0_q rot;
    u8 pad1[0x1AB0 - 0xA0];
    E_004E71F0 unk_1AB0[3];
    u8 pad2[0x1AFC - 0x1AE0];
    s32 unk_1AFC;
    u8 pad3[0x25C0 - 0x1B00];
    u8 *body_moby;
} VidcomicHeroCostumeView;


extern struct PlayerBolts player_bolts;
__asm__(".extern D_00142660_004E71F0, 16");
extern s32 moby_get_colour_packed(void *);
extern void moby_set_colour_packed(void *, s32);

/* Replaces the hero's body moby with one of class 0x1EF9 (when a0 is set) or 0x1363, keeping
   position, lighting and animation state, and sets or clears the matching save flag. */
void vidcomic_swap_hero_costume(s32 alternate) {
    u8 sequences[2];
    u8 frames[2];
    struct Moby *moby;
    s32 i;
    s32 class_id = alternate != 0 ? 0x1EF9 : 0x1363;

    sequences[0] = hero.body_moby->prev_seq;
    sequences[1] = hero.body_moby->cur_seq;
    frames[0] = hero.body_moby->prev_key;
    frames[1] = hero.body_moby->cur_key;
    if (alternate != 0) {
        player_bolts.checkpoint_flags |= 0x80;
    } else {
        player_bolts.checkpoint_flags &= 0x7F;
    }
    moby = moby_spawn(class_id, 0x80);
    if (moby == 0) {
        return;
    }
    moby->draw_dist = 0xFF;
    *(vu0_q *)&moby->position = ((vu0_q *)((u8 *)&(*(struct Hero *)&hero) + 0x80))[0];
    *(vu0_q *)&moby->rotation = ((vu0_q *)((u8 *)&(*(struct Hero *)&hero) + 0x80))[1];
    moby->light = hero.body_moby->light;
    moby_remove(((VidcomicHeroCostumeView *)&(*(struct Hero *)&hero))->body_moby);
    ((VidcomicHeroCostumeView *)&(*(struct Hero *)&hero))->body_moby = moby;
    moby->update = 0;
    hero.body_moby->mode_flags |= 2;
    hero.body_moby->scale *= 0.83f;
    if (hero.body_moby->oclass == 0x1EF9) {
        ((VidcomicHeroCostumeView *)&(*(struct Hero *)&hero))->unk_1AFC = moby_get_colour_packed(((VidcomicHeroCostumeView *)&(*(struct Hero *)&hero))->body_moby);
        moby_set_colour_packed(((VidcomicHeroCostumeView *)&(*(struct Hero *)&hero))->body_moby, 0x606060);
    } else {
        moby_set_colour_packed(((VidcomicHeroCostumeView *)&(*(struct Hero *)&hero))->body_moby, ((VidcomicHeroCostumeView *)&(*(struct Hero *)&hero))->unk_1AFC);
    }
    hero.body_moby->prev_seq = sequences[0];
    hero.body_moby->cur_seq = sequences[1];
    hero.body_moby->prev_key = frames[0];
    hero.body_moby->cur_key = frames[1];
    for (i = 2; i >= 0; i--) {
        ((VidcomicHeroCostumeView *)&(*(struct Hero *)&hero))->unk_1AB0[i].unk_00 = 0;
    }
}
/* localdecomp:end func_L30_004E71F0 */
