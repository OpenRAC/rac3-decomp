#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    f32 f24;
} Vec_00349D18;
typedef struct {
    u8 pad[0x68];
    Vec_00349D18 *w68;
} Obj_00349D18;

extern f32 vidcomic_target_height_margin;
extern float vidcomic_hazard_damage;
extern float vidcomic_hazard_radius;
extern u8 zero_vector_vidcomic_boss[8];
extern void vidcomic_ball_damage(s32, u8 *, s32, s32, s32, s32, float, float);

/* localdecomp:start func_L31_0034ACA8 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_0034ACA8;

typedef struct {
    u8 pad0[0x10];
    V4_0034ACA8 pos;
    u8 state;
    u8 pad21[0x34 - 0x21];
    u16 flags34;
    u8 pad36[0x68 - 0x36];
    void *vars;
} VidcomicBossPiece;

typedef struct {
    u8 pad0[0x10];
    f32 x, y, z;
    u8 pad1C[0x20 - 0x1C];
} VidcomicPieceLight;

typedef struct {
    u8 pad0[0x158];
    u8 *w158;
} Vars_0034ACA8;

typedef struct {
    u8 pad0[0x68];
    Vars_0034ACA8 *vars;
} Moby_0034ACA8;

__asm__(".extern D_L31_001DD2C8, 4");
__asm__(".extern D_L31_001DD2A8, 4");
extern s32 vidcomic_boss_piece_light_slots[8] __attribute__((section(".sdata")));
extern s32 vidcomic_boss_piece_light_ids[8] __attribute__((section(".sdata")));
extern VidcomicPieceLight vidcomic_light_array[];
extern void light_remove(s32);

/* Keeps each of up to 8 piece lights on its moby, and removes the light when the moby is gone or
   hidden. */
void vidcomic_update_piece_lights(Moby_0034ACA8 *moby) {
    VidcomicBossPiece **pieces = *(VidcomicBossPiece ***)(moby->vars->w158 + 0x68);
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
                V4_0034ACA8 pos = piece->pos;
                if (light >= 0) {
                    VidcomicPieceLight *slot = &vidcomic_light_array[light];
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
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_0034ADF0;
typedef struct {
    u8 pad0[0x68];
    void **vars;
} VidcomicBossPieceOwner;
typedef struct {
    u8 pad0[0x158];
    VidcomicBossPieceOwner *owner;
    s32 x15C;
} Vars_0034ADF0;
typedef struct {
    u8 pad0[0x68];
    Vars_0034ADF0 *vars;
    u8 pad6C[0xC0 - 0x6C];
    f32 xC0;
} Moby_0034ADF0;

__asm__(".extern D_L31_001DD308, 4");
__asm__(".extern D_L31_001DD30C, 4");
__asm__(".extern D_L31_001DD310, 4");
extern f32 vidcomic_boss_piece_spread_speed;
extern f32 vidcomic_boss_piece_back_speed;
extern f32 vidcomic_boss_piece_up_speed;
__asm__(".extern D_L31_001DD2A8, 8");
extern s32 vidcomic_boss_piece_light_ids[] __attribute__((section(".sdata")));
extern void *vidcomic_boss_thrown_pieces[] __attribute__((section(".sdata")));
extern u8 zero_vector_vidcomic_boss[8];
extern void rand_direction(void *, f32, f32);
extern void vec_scale(void *, void *, f32);
extern f32 rand_range(f32, f32);
extern void *func_L01_003F79D8(void *, s32, s32, s32, void *, void *, void *, s32, f32, f32, s32, s32, s32);
extern void vidcomic_add_piece_light(Moby_0034ADF0 *, s32);

/* Throws piece idx (a class 0x165E drop) from base with a random velocity, offset along the
   moby's facing, and gives even-numbered pieces a light. */
void vidcomic_throw_piece(Moby_0034ADF0 *moby, V4_0034ADF0 *base, s32 index) {
    Vars_0034ADF0 *vars = moby->vars;
    void **pieces = vars->owner->vars;
    V4_0034ADF0 velocity;
    V4_0034ADF0 backward;
    V4_0034ADF0 offset;
    s32 type;
    void *piece;

    rand_direction(&velocity, vidcomic_boss_piece_spread_speed * 0.6f * 0.0200000014f, vidcomic_boss_piece_spread_speed * 0.0200000014f);
    vec_scale(&backward, &moby->xC0, -(vidcomic_boss_piece_back_speed * 0.0200000014f));
    vec_add_ab(&velocity, &velocity, &backward);
    velocity.z += rand_range(vidcomic_boss_piece_up_speed * 0.5f, vidcomic_boss_piece_up_speed) * 0.0200000014f;
    velocity.y = rand_range(-1.0f, 1.0f) * 0.0200000014f;
    qzero(&offset);
    type = 1;
    if (index == 0) {
        type = 13;
        offset.x = moby->xC0 * 12.0f;
    } else if (index == 13) {
        type = 0;
    } else {
        offset.x = moby->xC0 * 2.0f;
    }
    vec_add_ba(&offset, &offset, base);
    piece = func_L01_003F79D8(moby, 2, 0x165E, type, &offset, zero_vector_vidcomic_boss, &velocity, 0xFF, 30.0f, 15.0f, 0xB4, 0, 0x80);
    vidcomic_boss_thrown_pieces[index] = piece;
    if (!(index & 1)) {
        if (vidcomic_boss_piece_light_ids[vars->x15C] == -1) {
            void **e = pieces + index;

            *e = piece;
            vidcomic_add_piece_light(moby, index);
        }
    }
}
/* localdecomp:end func_L31_0034ADF0 */

/* localdecomp:start func_L31_0034AFD8 */
#include "vu0.h"
typedef int u128_0034AFD8 __attribute__((mode(TI)));

typedef struct {
    u8 b[16];
} VidcomicBossColor;

typedef struct {
    u8 pad0[0x30];
    f32 f30;
    s16 s34;
    u8 pad36[0x70 - 0x36];
    VidcomicBossColor c70;
    u8 pad80[0xD4 - 0x80];
    s32 timer;
    u8 padD8[0xE8 - 0xD8];
    s32 wE8;
    s32 wEC;
    s32 wF0;
    u8 padF4[0xFC - 0xF4];
    s32 sound;
    u8 pad100[0x118 - 0x100];
    s32 w118;
    u8 pad11C[0x154 - 0x11C];
    s32 w154;
    u8 *w158;
    u8 pad15C[0x160 - 0x15C];
    s32 w160;
} VidcomicBossStateVars;

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0x68 - 0x21];
    VidcomicBossStateVars *vars;
} VidcomicBossStateMoby;

typedef struct {
    u128_0034AFD8 q0;
    u128_0034AFD8 q10;
    u128_0034AFD8 q20;
    u128_0034AFD8 q30;
    u128_0034AFD8 q40;
    u128_0034AFD8 q50;
    u128_0034AFD8 q60;
    u128_0034AFD8 q70;
    u8 pad80[0x10];
    s32 w90;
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

extern void vidcomic_boss_rain_attack(VidcomicBossStateMoby *);
extern s32 moby_state_entered(u8 *);
extern f32 lerp(f32, f32, f32);
extern void vidcomic_boss_place_segments(VidcomicBossStateMoby *, f32);
extern s32 timer_tick(void *);
extern s32 class_sound_play(s32, s32, s32, s32);
extern void vidcomic_boss_remove(VidcomicBossStateMoby *);
extern s32 moby_play_sound(s32, s32, void *);
extern void moby_set_colour(u8 *, s32, s32, s32);
extern u8 *vidcomic_piece_group_spawn(s32 n, u8 **arr, s32 unused, f32 x, s32 c, s32 d, f32 y);
extern void sound_stop(s32);
extern void vidcomic_boss_death_update(VidcomicBossStateMoby *);
extern void vidcomic_update_piece_lights(Moby_0034ACA8 *);
extern void vidcomic_boss_init(VidcomicBossStateMoby *);
extern s32 point_in_cuboid(void *, s32, s32);
extern void moby_remove_joint_layer(void *, void *);
extern void joint_layer_hook(u8 *, s32, u8 *);
extern void moby_set_state(void *, s32, s32);
extern void vidcomic_boss_next_path(VidcomicBossStateMoby *);
extern s32 hero_change_state_vidcomic(s32, s32);
extern void vidcomic_boss_select_arena_parts(VidcomicBossStateMoby *, s32);
extern void moby_set_triggered(u8 *, s32);
extern void music_request_track(s32, s32);
extern void vidcomic_boss_body_update(VidcomicBossStateMoby *);
extern void vidcomic_boss_breach_debris(VidcomicBossStateMoby *);

/* State machine of a vid-comic boss: waits for the hero to enter its cuboid, plays the entrance,
   attacks at intervals that shorten as health drops, then breaks apart on defeat and sets a
   flag. */
void vidcomic_boss_update(VidcomicBossStateMoby *moby) {
    VidcomicBossStateVars *vars = moby->vars;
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
            vars->timer = vars->w118 = vidcomic_boss_path_length / lerp(vidcomic_boss_speed_full_health, vidcomic_boss_speed_no_health, 1.0f - vars->f30 / vars->s34);
        }
        if (vars->timer > vars->w118) {
            vars->timer = vars->w118;
        }
        vidcomic_boss_place_segments(moby, (f32)(vars->w118 - vars->timer) / vars->w118);
        if (timer_tick(&vars->timer)) {
            if (vars->w154 == 0) {
                vidcomic_boss_next_path(moby);
            } else {
                vidcomic_boss_remove(moby);
            }
        }
        break;
    case 3:
        if (moby_state_entered((u8 *)moby)) {
            vars->timer = vars->w118 = vidcomic_boss_path_length / lerp(vidcomic_boss_speed_full_health, vidcomic_boss_speed_no_health, 1.0f - vars->f30 / vars->s34);
        }
        if (vars->timer > vars->w118) {
            vars->timer = vars->w118;
        }
        vidcomic_boss_place_segments(moby, (f32)(vars->w118 - vars->timer) / vars->w118);
        if (timer_tick(&vars->timer)) {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 66:
        if (moby_state_entered((u8 *)moby)) {
            class_sound_play(0, 0, hero_moby[0], 0x165E);
        }
        if (timer_tick(&vars->timer)) {
            u8 *q = *(u8 **)(vars->w158 + 0x68);
            if (q != 0) {
                q[0x4B] = 1;
            }
            if (vars->w154 == 0) {
                vidcomic_level_request = 1;
            }
            vidcomic_boss_remove(moby);
        }
        break;
    case 4:
        if (moby_state_entered((u8 *)moby)) {
            vars->timer = vidcomic_boss_death_frames;
            class_sound_play(3, 0, hero_moby[0], 0x165E);
            if (vars->sound == -1 || *(VidcomicBossStateMoby **)((e = sound_slots_base + (vars->sound << 7)) + 0xDC) != moby ||
                e[0xD0] == 0) {
                vars->sound = moby_play_sound(5, 4, moby);
            }
            colour = vars->c70;
            moby_set_colour((u8 *)moby, colour.b[4], colour.b[5], colour.b[6]);
            for (j = 13; j >= 0; j--) {
                pieces[j] = 0;
            }
            pieces[0] = (u8 *)moby;
            vars->w158 = vidcomic_piece_group_spawn(14, pieces, 100, 1.0f, 7, 5, 280.0f);
        }
        if (timer_tick(&vars->timer)) {
            vars->timer = vidcomic_boss_explode_delay_frames;
            if (vars->sound != -1 && *(VidcomicBossStateMoby **)((e = sound_slots_base + (vars->sound << 7)) + 0xDC) == moby &&
                e[0xD0] != 0) {
                sound_stop(vars->sound);
            }
            vars->sound = -1;
            moby_set_state(moby, 0x42, -1);
        } else {
            vidcomic_boss_death_update(moby);
            vidcomic_update_piece_lights((Moby_0034ACA8 *)moby);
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
        if (point_in_cuboid(hero_position, vars->wF0, 0)) {
            p = vidcomic_boss_joint_layers;
            for (i = 0; i < 31; i++) {
                if (p[1] != 0) {
                    moby_remove_joint_layer(moby, p);
                }
                joint_layer_hook((u8 *)moby, i, p);
                p += 0x40;
            }
            if (vars->w154 == 0) {
                moby_set_state(moby, 6, -1);
            } else if ((D_001A6718 ^ 1) & 1) {
                vidcomic_boss_next_path(moby);
            }
        }
        break;
    case 6:
        if (moby_state_entered((u8 *)moby)) {
            hero_change_state_vidcomic(0x74, 1);
            qzero(&hero_intended_velocity.q0);
            qzero(&hero_intended_velocity.q20);
            qzero(&hero_intended_velocity.q30);
            qzero(&hero_intended_velocity.q40);
            qzero(&hero_intended_velocity.q70);
            hero_intended_velocity.w90 = 0;
            vidcomic_boss_select_arena_parts(moby, 1);
            moby_set_triggered(vidcomic_moby_array + (vars->wE8 << 8), 1);
            moby_set_triggered(vidcomic_moby_array + (vars->wEC << 8), 1);
            vars->timer = vidcomic_boss_victory_delay_frames;
            music_request_track(vars->w160, -1);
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
