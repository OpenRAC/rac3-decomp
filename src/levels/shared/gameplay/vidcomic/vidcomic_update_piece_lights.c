#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/sound.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"


extern u8 zero_vector_vidcomic_boss[8];

/* localdecomp:start func_L31_0034ACA8 */

typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 pad21[0x34 - 0x21];
    u16 flags34;
    u8 pad36[0x68 - 0x36];
    void *vars;
} VidcomicBossPiece;


typedef struct {
    u8 pad0[0x158];
    u8 *unk_158;
} Vars;


__asm__(".extern D_L31_001DD2C8, 4");
__asm__(".extern D_L31_001DD2A8, 4");
extern s32 vidcomic_boss_piece_light_slots[8] __attribute__((section(".sdata")));
extern s32 vidcomic_boss_piece_light_ids[8] __attribute__((section(".sdata")));
extern struct VidcomicLightArray vidcomic_light_array[];
extern void light_remove(s32);

/* Keeps each of up to 8 piece lights on its moby, and removes the light when the moby is gone or
   hidden. */
void vidcomic_update_piece_lights(struct Moby *moby) {
    VidcomicBossPiece **pieces = ((struct Moby *)((Vars *)moby->pvar)->unk_158)->pvar;
    s32 i;

    for (i = 0; pieces != 0 && i < 8; i++) {
        if (vidcomic_boss_piece_light_slots[i] >= 0) {
            s32 light = vidcomic_boss_piece_light_ids[vidcomic_boss_piece_light_slots[i]];
            VidcomicBossPiece *piece = pieces[i];
            if (piece == 0 || piece->state == 0xFE || piece->state == 0xFD || (piece->flags34 & 2) || piece->vars == 0) {
                if (light != -1) {
                    light_remove(light);
                    vidcomic_boss_piece_light_ids[vidcomic_boss_piece_light_slots[i]] = -1;
                }
            } else {
                vu0_v4 pos = piece->pos;
                if (light >= 0) {
                    struct VidcomicLightArray *slot = &vidcomic_light_array[light];
                    slot->x = pos.x;
                    slot->y = pos.y;
                    slot->z = pos.z;
                }
            }
        }
    }
}
/* localdecomp:end func_L31_0034ACA8 */

/* localdecomp:start func_L31_0034ADF0 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x158];
    struct Moby *owner;
    s32 unk_15C;
} Vars_0034ADF0;

__asm__(".extern D_L31_001DD308, 4");
__asm__(".extern D_L31_001DD30C, 4");
__asm__(".extern D_L31_001DD310, 4");
extern f32 vidcomic_boss_piece_spread_speed;
extern f32 vidcomic_boss_piece_back_speed;
extern f32 vidcomic_boss_piece_up_speed;
__asm__(".extern D_L31_001DD2A8, 8");
extern s32 vidcomic_boss_piece_light_ids[] __attribute__((section(".sdata")));
extern void *vidcomic_boss_thrown_pieces[] __attribute__((section(".sdata")));
extern void rand_direction(void *, f32, f32);
extern void vec_scale(void *, void *, f32);
extern f32 rand_range(f32, f32);
extern void *debris_moby_spawn(void *, s32, s32, s32, void *, void *, void *, s32, f32, f32, s32, s32, s32);
extern void vidcomic_add_piece_light(struct Moby *, s32);

/* Throws piece idx (a class 0x165E drop) from base with a random velocity, offset along the
   moby's facing, and gives even-numbered pieces a light. */
void vidcomic_throw_piece(struct Moby *moby, vu0_v4 *base, s32 index) {
    Vars_0034ADF0 *vars = moby->pvar;
    void **pieces = *(void * **)&vars->owner->pvar;
    vu0_v4 velocity;
    vu0_v4 backward;
    vu0_v4 offset;
    s32 type;
    void *piece;

    rand_direction(&velocity, vidcomic_boss_piece_spread_speed * 0.6f * 0.0200000014f, vidcomic_boss_piece_spread_speed * 0.0200000014f);
    vec_scale(&backward, &moby->matrix[0].x, -(vidcomic_boss_piece_back_speed * 0.0200000014f));
    vec_add_ab(&velocity, &velocity, &backward);
    velocity.z += rand_range(vidcomic_boss_piece_up_speed * 0.5f, vidcomic_boss_piece_up_speed) * 0.0200000014f;
    velocity.y = rand_range(-1.0f, 1.0f) * 0.0200000014f;
    qzero(&offset);
    type = 1;
    if (index == 0) {
        type = 13;
        offset.x = moby->matrix[0].x * 12.0f;
    } else if (index == 13) {
        type = 0;
    } else {
        offset.x = moby->matrix[0].x * 2.0f;
    }
    vec_add_ba(&offset, &offset, base);
    piece = debris_moby_spawn(moby, 2, 0x165E, type, &offset, zero_vector_vidcomic_boss, &velocity, 0xFF, 30.0f, 15.0f, 0xB4, 0, 0x80);
    vidcomic_boss_thrown_pieces[index] = piece;
    if (!(index & 1)) {
        if (vidcomic_boss_piece_light_ids[vars->unk_15C] == -1) {
            void **e = pieces + index;

            *e = piece;
            vidcomic_add_piece_light(moby, index);
        }
    }
}
/* localdecomp:end func_L31_0034ADF0 */

/* localdecomp:start func_L31_0034AFD8 */
#include "vu0.h"

typedef struct {
    u8 b[16];
} VidcomicBossColor;

typedef struct {
    u8 pad0[0x30];
    f32 health;
    s16 max_health;
    u8 pad36[0x70 - 0x36];
    VidcomicBossColor colour;
    u8 pad80[0xD4 - 0x80];
    s32 timer;
    u8 padD8[0xE8 - 0xD8];
    s32 moby_index;
    s32 moby_index2;
    s32 cuboid_index;
    u8 padF4[0xFC - 0xF4];
    s32 sound;
    u8 pad100[0x118 - 0x100];
    s32 timer2;
    u8 pad11C[0x154 - 0x11C];
    s32 unk_154;
    u8 *unk_158;
    u8 pad15C[0x160 - 0x15C];
    s32 track;
} VidcomicBossStateVars;


typedef struct {
    vu0_q unk_00;
    vu0_q unk_10;
    vu0_q unk_20;
    vu0_q unk_30;
    vu0_q unk_40;
    vu0_q unk_50;
    vu0_q unk_60;
    vu0_q unk_70;
    u8 pad80[0x10];
    s32 unk_90;
} VidcomicHeroMotionBlock;

__asm__(".extern D_L31_001DD2A0, 4");
__asm__(".extern D_L31_001DD25C, 4");
__asm__(".extern D_L31_001DD260, 4");
__asm__(".extern D_L31_001DD250, 4");
__asm__(".extern D_L31_001DD254, 4");
__asm__(".extern D_L31_001DD240, 4");
extern s32 vidcomic_boss_timer_hold;
extern f32 vidcomic_boss_speed_full_health;
extern f32 vidcomic_boss_speed_no_health;
extern s32 vidcomic_boss_death_frames;
extern s32 vidcomic_boss_explode_delay_frames;
extern s32 vidcomic_boss_victory_delay_frames;
extern f32 vidcomic_boss_path_length;
extern s32 hero_moby[];
extern u8 sound_slots_base[];
extern u8 vidcomic_level_request __attribute__((section(".data")));
extern u8 D_001426D7 __attribute__((section(".data")));
extern u8 D_001A6718 __attribute__((section(".data")));
extern u8 hero_position[];
extern u8 vidcomic_boss_joint_layers[];
extern VidcomicHeroMotionBlock hero_intended_velocity;
extern u8 *vidcomic_moby_array;

extern void vidcomic_boss_rain_attack(struct Moby *);
extern s32 moby_state_entered(u8 *);
extern f32 lerp(f32, f32, f32);
extern void vidcomic_boss_place_segments(struct Moby *, f32);
extern s32 timer_tick(void *);
extern s32 class_sound_play(s32, s32, s32, s32);
extern void vidcomic_boss_remove(struct Moby *);
extern s32 moby_play_sound(s32, s32, void *);
extern void moby_set_colour(u8 *, s32, s32, s32);
extern u8 *vidcomic_piece_group_spawn(s32 n, u8 **arr, s32 unused, f32 x, s32 c, s32 d, f32 y);
extern void sound_stop(s32);
extern void vidcomic_boss_death_update(struct Moby *);
extern void vidcomic_update_piece_lights(struct Moby *);
extern void vidcomic_boss_init(struct Moby *);
extern s32 point_in_cuboid(void *, s32, s32);
extern void moby_remove_joint_layer(void *, void *);
extern void joint_layer_hook(u8 *, s32, u8 *);
extern void moby_set_state(void *, s32, s32);
extern void vidcomic_boss_next_path(struct Moby *);
extern s32 hero_change_state_vidcomic(s32, s32);
extern void vidcomic_boss_select_arena_parts(struct Moby *, s32);
extern void moby_set_triggered(u8 *, s32);
extern void music_request_track(s32, s32);
extern void vidcomic_boss_body_update(struct Moby *);
extern void vidcomic_boss_breach_debris(struct Moby *);

/* State machine of a vid-comic boss: waits for the hero to enter its cuboid, plays the entrance,
   attacks at intervals that shorten as health drops, then breaks apart on defeat and sets a
   flag. */
void vidcomic_boss_update(struct Moby *moby) {
    VidcomicBossStateVars *vars = moby->pvar;
    VidcomicBossColor colour;
    u8 *pieces[14];
    s32 i;
    s32 j;
    u8 *p;
    u8 *e;

    switch (moby->state) {
    case 1:
        vidcomic_boss_rain_attack(moby);
        break;
    case 2:
        if (moby_state_entered((u8 *)moby)) {
            vars->timer = vars->timer2 = vidcomic_boss_path_length / lerp(vidcomic_boss_speed_full_health, vidcomic_boss_speed_no_health, 1.0f - vars->health / vars->max_health);
        }
        if (vars->timer > vars->timer2) {
            vars->timer = vars->timer2;
        }
        vidcomic_boss_place_segments(moby, (f32)(vars->timer2 - vars->timer) / vars->timer2);
        if (timer_tick(&vars->timer)) {
            if (vars->unk_154 == 0) {
                vidcomic_boss_next_path(moby);
            } else {
                vidcomic_boss_remove(moby);
            }
        }
        break;
    case 3:
        if (moby_state_entered((u8 *)moby)) {
            vars->timer = vars->timer2 = vidcomic_boss_path_length / lerp(vidcomic_boss_speed_full_health, vidcomic_boss_speed_no_health, 1.0f - vars->health / vars->max_health);
        }
        if (vars->timer > vars->timer2) {
            vars->timer = vars->timer2;
        }
        vidcomic_boss_place_segments(moby, (f32)(vars->timer2 - vars->timer) / vars->timer2);
        if (timer_tick(&vars->timer)) {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 66:
        if (moby_state_entered((u8 *)moby)) {
            class_sound_play(0, 0, hero_moby[0], 0x165E);
        }
        if (timer_tick(&vars->timer)) {
            u8 *q = ((struct Moby *)vars->unk_158)->pvar;
            if (q != 0) {
                q[0x4B] = 1;
            }
            if (vars->unk_154 == 0) {
                vidcomic_level_request = 1;
            }
            vidcomic_boss_remove(moby);
        }
        break;
    case 4:
        if (moby_state_entered((u8 *)moby)) {
            vars->timer = vidcomic_boss_death_frames;
            class_sound_play(3, 0, hero_moby[0], 0x165E);
            if (vars->sound == -1 || ((struct SoundSlot *)(e = sound_slots_base + (vars->sound << 7)))->owner != moby ||
                e[0xD0] == 0) {
                vars->sound = moby_play_sound(5, 4, moby);
            }
            colour = vars->colour;
            moby_set_colour((u8 *)moby, colour.b[4], colour.b[5], colour.b[6]);
            for (j = 13; j >= 0; j--) {
                pieces[j] = 0;
            }
            pieces[0] = (u8 *)moby;
            vars->unk_158 = vidcomic_piece_group_spawn(14, pieces, 100, 1.0f, 7, 5, 280.0f);
        }
        if (timer_tick(&vars->timer)) {
            vars->timer = vidcomic_boss_explode_delay_frames;
            if (vars->sound != -1 && ((struct SoundSlot *)(e = sound_slots_base + (vars->sound << 7)))->owner == moby &&
                e[0xD0] != 0) {
                sound_stop(vars->sound);
            }
            vars->sound = -1;
            moby_set_state(moby, 0x42, -1);
        } else {
            vidcomic_boss_death_update(moby);
            vidcomic_update_piece_lights((struct Moby *)moby);
        }
        break;
    case 0:
        vidcomic_boss_init(moby);
        if (D_001426D7 & 0x10) {
            moby_set_state(moby, 0x42, -1);
        } else {
            moby_set_state(moby, 5, -1);
        }
        break;
    case 5:
        if (point_in_cuboid(hero_position, vars->cuboid_index, 0)) {
            p = vidcomic_boss_joint_layers;
            for (i = 0; i < 31; i++) {
                if (p[1] != 0) {
                    moby_remove_joint_layer(moby, p);
                }
                joint_layer_hook((u8 *)moby, i, p);
                p += 0x40;
            }
            if (vars->unk_154 == 0) {
                moby_set_state(moby, 6, -1);
            } else if ((D_001A6718 ^ 1) & 1) {
                vidcomic_boss_next_path(moby);
            }
        }
        break;
    case 6:
        if (moby_state_entered((u8 *)moby)) {
            hero_change_state_vidcomic(0x74, 1);
            qzero(&hero_intended_velocity.unk_00);
            qzero(&hero_intended_velocity.unk_20);
            qzero(&hero_intended_velocity.unk_30);
            qzero(&hero_intended_velocity.unk_40);
            qzero(&hero_intended_velocity.unk_70);
            hero_intended_velocity.unk_90 = 0;
            vidcomic_boss_select_arena_parts(moby, 1);
            moby_set_triggered(vidcomic_moby_array + (vars->moby_index << 8), 1);
            moby_set_triggered(vidcomic_moby_array + (vars->moby_index2 << 8), 1);
            vars->timer = vidcomic_boss_victory_delay_frames;
            music_request_track(vars->track, -1);
        }
        if (timer_tick(&vars->timer)) {
            hero_change_state_vidcomic(0x9A, 1);
            vidcomic_boss_next_path(moby);
        }
        break;
    }
    if (vidcomic_boss_timer_hold != 0) {
        vars->timer++;
    }
    if (moby->state != 0xFD && moby->state != 0xFE && moby->state != 0xFF) {
        vidcomic_boss_body_update(moby);
        vidcomic_boss_breach_debris(moby);
    }
}
/* localdecomp:end func_L31_0034AFD8 */
