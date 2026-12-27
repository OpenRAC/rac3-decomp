#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_07.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "names/variants/levels/07_annihilation_nation/effects/fx_flash_update.h"
#include "pvars/annihilation_nation.h"
#include "structs/hero.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_003B9A90 */
typedef struct {
    u8 pad0[0x24];
    f32 unk_24;
} S_003B9A90_B;

typedef struct {
    f32 scale;
    f32 unk_04;
    f32 unk_08;
    f32 unk_0C;
    s32 unk_10;
    s32 unk_14;
    f32 unk_18;
    f32 unk_1C;
    s16 unk_20;
    s16 unk_22;
    u8 unk_24;
    u8 pad25[3];
} S_003B9A90_P;


extern s32 timer_tick_short(void *);
extern void moby_remove(s32);
extern f32 fast_cos(f32);
extern s32 colour_lerp(s32, s32, f32);
extern void moby_set_colour_packed(void *, s32);
extern f32 lerp(f32, f32, f32);
extern void vec_set_length(s32, s32, f32);

/* Update of a short-lived effect moby: fades its color, scales it and optionally stretches its
   height over its lifetime, fades it out at the end and removes it when the timer runs out. */
void fx_flash_update(struct Moby *moby) {
    S_003B9A90_P *vars = moby->pvar;
    if (timer_tick_short(&vars->unk_20) != 0) {
        moby_remove((s32)moby);
        return;
    }
    if ((vars->unk_24 & 7) != 7) {
        f32 progress = 1.0f - (f32)vars->unk_20 * vars->unk_18;
        f32 eased = (1.0f - fast_cos(progress * 3.1415927f)) * 0.5f;
        f32 scale;
        if ((vars->unk_24 ^ 1) & 1) {
            moby_set_colour_packed(moby, colour_lerp(vars->unk_10, vars->unk_14, eased));
        }
        if (!(vars->unk_24 & 2)) {
            scale = lerp(vars->scale, vars->unk_04, progress);
            moby->scale = ((S_003B9A90_B *)moby->pclass)->unk_24 * scale;
        } else {
            scale = vars->scale;
        }
        if (!(vars->unk_24 & 4)) {
            f32 height_ratio = lerp(vars->unk_08, vars->unk_0C, eased) / scale;
            vec_set_length((s32)moby + 0xE0, (s32)moby + 0xE0, height_ratio);
        }
    }
    if (vars->unk_20 < vars->unk_22) {
        moby->opacity = (u8)(s32)(vars->unk_1C * (f32)vars->unk_20 * 128.0f);
    }
}
/* localdecomp:end func_L07_003B9A90 */

/* localdecomp:start func_L07_003B9C28 */
#include "vu0.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x24];
    /* 0x24 */ f32 unk_24;
} ObjModel;

typedef struct {
    /* 0x00 */ f32 base;
    /* 0x04 */ f32 speed;
    /* 0x08 */ f32 low;
    /* 0x0C */ f32 high;
    /* 0x10 */ s32 from;
    /* 0x14 */ s32 end_color;
    /* 0x18 */ f32 inv_total;
    /* 0x1C */ f32 inv_part;
    /* 0x20 */ s16 total;
    /* 0x22 */ s16 part;
    /* 0x24 */ u8 flags;
} FxFlashVars;
typedef struct { u8 pad0[0x10]; vu0_q pos; u8 pad20[4]; u8 *model; u8 pad28[4]; f32 scale; u8 opacity,kind; s16 mode; u16 flags; u8 pad36[0x32]; FxFlashVars *state; u8 pad6C[0x84]; union { vu0_q zero; struct { u8 pad[8]; f32 phase; } f; } motion; } Obj;
/* Spawns a class 0x1A64 effect moby at pos that lives delay + duration frames and fades out over
   the last duration frames, going from color from to color to. A negative speed keeps the scale
   fixed and a negative low or high skips the height change. Returns the moby, or 0. */
Obj *fx_flash_spawn(vu0_q *pos, s16 delay, s16 duration, s32 start_color, s32 end_color, f32 start_scale, f32 end_scale, f32 start_height, f32 end_height) {
    extern Obj *moby_spawn(s32,s32);
    extern void moby_lights_from_hero(void *);
    extern f32 rand_angle(void);
    extern void moby_set_colour_packed(void *,s32);
    extern void moby_update_bounds(void *);
    Obj *moby=moby_spawn(0x1A64,0x80);
    FxFlashVars *vars;
    if(moby!=0) {
        moby->kind=1;
        moby->opacity=255;
        moby->mode=64;
        moby_lights_from_hero(moby);
        moby->pos=*pos;
        qzero(&moby->motion.zero);
        moby->motion.f.phase=rand_angle();
        vars=moby->state;
        vars->total=delay+duration;
        vars->part=duration;
        vars->from=start_color;
        vars->end_color=end_color;
        vars->inv_part=1.0f/(f32)duration;
        vars->inv_total=1.0f/(f32)vars->total;
        if(start_color==end_color) {
            moby_set_colour_packed(moby,start_color);
            vars->flags|=1;
        }
        vars->base=start_scale;
        vars->speed=end_scale;
        if(end_scale<0.0f) {
            moby->scale=((ObjModel *)moby->model)->unk_24*start_scale;
            vars->flags|=2;
        }
        vars->low=start_height;
        vars->high=end_height;
        if(start_height<0.0f || end_height<0.0f) vars->flags|=4;
        moby_update_bounds(moby);
        moby->flags|=0x100;
    }
    return moby;
}
/* localdecomp:end func_L07_003B9C28 */

/* localdecomp:start func_L07_003B9DF8 */
extern struct Hero hero;
/* Update of a collapsing platform: once placed, it waits for the hero to stand on it, shakes for
   a set time, then falls and returns to its original place. Its controller's cuboid flag must be
   set for it to run. */
void collapsing_platform_update(struct Moby *moby) {
    extern s32 arena_controller_hero_in_area(s32,s32);
    extern void moby_set_state(struct Moby *,s32,s32);
    extern void moby_play_sound(s32,s32,struct Moby *);
    extern s32 moby_state_entered(struct Moby *);
    extern void vec_random_direction_length(void *,f32,f32);
    extern void collapsing_platform_return(struct Moby *);
    struct CollapsingPlatformL07Vars *vars=moby->pvar;
    vu0_v4 shake;
    if (moby->state!=0 && vars->other!=0) {
        if (!arena_controller_hero_in_area(vars->other,vars->index)) return;
    }
    switch(moby->state) {
    case 0:
        moby->update_dist=255;
        moby->draw_dist=64;
        moby->in_view=0;
        vars->other=0;
        vars->index=-1;
        moby_set_state(moby,1,-1);
        break;
    case 1:
        if(vars->index!=-1) moby_set_state(moby,2,-1);
        break;
    case 2:
        if(hero.ground_moby==moby && hero.ground_frames>=2) {
            moby_play_sound(0,0,moby);
            moby_set_state(moby,3,-1);
        }
        break;
    case 3:
        if(moby_state_entered(moby)) vars->timer=vars->delay;
        if(timer_tick_short(&vars->timer)) {
            moby_set_state(moby,4,-1);
        } else if(vars->toggle) {
            vars->saved=moby->position;
            vec_random_direction_length(&shake,0.0f,0.1f);
            __asm__("lqc2 $vf1,%1\n\tlqc2 $vf2,%2\n\tvadd.xyz $vf1,$vf1,$vf2\n\tsqc2 $vf1,%0" : "=m"(moby->position) : "m"(moby->position),"m"(shake) : "vf1","vf2");
            vars->toggle=0;
        } else {
            moby->position=vars->saved;
            vars->toggle=1;
        }
        break;
    case 4:
        if(moby_state_entered(moby)) {
            vars->flags&=~1;
            moby->position=vars->saved;
            vars->toggle=1;
        }
        vars->unk_A0.z+=0.004f;
        moby->position.z-=vars->unk_A0.z;
        if(moby->position.z<200.0f) collapsing_platform_return(moby);
        break;
    case 5:
        break;
    }
}
/* localdecomp:end func_L07_003B9DF8 */

/* localdecomp:start func_L07_003BA000 */
extern u8 zero_vector[] __attribute__((section(".sdata")));
/* Places a free platform at a position for a challenge, saving where it was; shake_frames is how
   long it shakes before falling and key selects the controller's cuboid flag. Returns 0 if it is
   already in use. */
s32 collapsing_platform_place(struct Moby *moby, u8 *position, u8 shake_frames, s32 controller, s32 key) {
    struct CollapsingPlatformL07Vars *vars = moby->pvar;
    if (vars->index != -1) {
        return 0;
    }
    moby->update_dist = 0x40;
    moby->draw_dist = 0x40;
    moby->in_view = 1;
    moby->scale = moby->pclass->scale;
    moby->mode_flags |= 0x40;
    vars->position = moby->position;
    *(vu0_q *)&moby->position = *(vu0_q *)position;
    *(vu0_q *)&vars->unk_A0 = *(vu0_q *)zero_vector;
    vars->flags |= 1;
    vars->delay = shake_frames;
    vars->toggle = 1;
    vars->other = controller;
    vars->index = key;
    return 1;
}
/* localdecomp:end func_L07_003BA000 */

/* localdecomp:start func_L07_003BA098 */
extern void moby_set_state(struct Moby *, s32, s32);
/* If the platform is in use, puts it back where it was, frees it and returns it to state 0. */
void collapsing_platform_return(struct Moby *moby) {
    struct CollapsingPlatformL07Vars *vars = moby->pvar;
    if (vars->index != -1) {
        moby->position = vars->position;
        *(vu0_q *)&vars->position = *(vu0_q *)zero_vector;
        vars->index = -1;
        moby_set_state(moby, 0, -1);
    }
}
/* localdecomp:end func_L07_003BA098 */

/* localdecomp:start func_L07_003BA0E8 */
extern u8 *arena_controller_moby;
__asm__(".extern D_L07_001DE508, 4");
extern f32 annihilation_screen_fade;
extern f32 annihilation_screen_fade_sda;
__asm__(".extern D_001DED50_sda, 4");
extern s32 D_L07_001F2140 __attribute__((section(".data")));
extern s32 level_current;
extern u32 D_001A8018 __attribute__((section(".data")));
extern u32 D_001A8060 __attribute__((section(".data")));
extern u32 D_001A7F4C __attribute__((section(".data")));
extern u16 D_001A7D00 __attribute__((section(".data")));
extern u16 D_001A7DA8 __attribute__((section(".data")));
extern u8 hero_position[];
extern s32 play_time_ticks, D_L07_001D7B20, D_L07_001DF518;
extern s32 hero_health __attribute__((section(".data")));
extern f32 D_L07_001E0540 __attribute__((section(".sdata")));
__asm__(".extern D_L07_001E0540, 16");
/* Update of the arena challenge controller: waits for a fade to finish before starting the
   challenge, then tracks which cuboids the hero is in, runs the announcer, shows help messages
   and resets the challenge when the hero enters cuboid 7 or 15 of the announcer's list, probably
   the finish. */
void arena_l07_controller_update(struct Moby *moby) {
    extern void moby_set_state(struct Moby *, s32, s32);
    extern void hero_change_state(s32, s32);
    extern void music_request_track(s32, s32);
    extern void hud_bolts_resume(void);
    extern void hud_health_resume(void);
    extern void hud_weapon_resume(void);
    extern s32 moby_state_entered(struct Moby *);
    extern void moby_play_sound(s32, s32, struct Moby *);
    extern void arena_announcer_track_areas(struct Moby *);
    extern void arena_l07_announcer_update(struct Moby *);
    extern void help_show(s32, s32);
    extern s32 hero_camera_allowed(void);
    extern s32 point_in_cuboid(void *, s32, s32);
    extern s32 rand_below(s32);
    extern s32 rand_int(s32, s32);
    extern s32 sound_stream_queue_add(s32, struct Moby *, s32, s32);
    extern void arena_challenge_reset(struct Moby *);
    struct ArenaAnnouncerVars *vars=moby->pvar;
    s32 i;
    s32 *slot;
    f32 health;
    switch(moby->state) {
    case 0:
        arena_controller_moby=moby;
        moby->update_dist=255;
        vars->unk_AE=255;
        vars->unk_AF=0;
        moby->mode_flags|=1;
        moby_set_state(moby,1,-1);
        break;
    case 1:
        break;
    case 2:
        if(annihilation_screen_fade<=0.0f) {
            annihilation_screen_fade=0.0f;
            hero_change_state(0,1);
            vars->unk_B0=1;
            music_request_track(vars->track,-1);
            hud_bolts_resume();
            hud_health_resume();
            hud_weapon_resume();
            moby_set_state(moby,3,-1);
        } else annihilation_screen_fade_sda=annihilation_screen_fade-0.0960000008f;
        break;
    case 3:
        if(!D_L07_001F2140 && moby_state_entered(moby)) {
            moby_play_sound(0,4,moby);
            moby_play_sound(1,4,moby);
        }
        arena_announcer_track_areas(moby);
        arena_l07_announcer_update(moby);
        if(++moby->state_time>900) {
            if(!(D_001A8018&((u32)1<<level_current)) && !D_001A7D00) help_show(0xB87,0x2A);
        }
        if(!hero_camera_allowed()) {
            if(point_in_cuboid(hero_position,vars->cuboid_index,0) && !D_001A7DA8 && !(D_001A8060&((u32)1<<level_current))) help_show(0xB8D,0x30);
        }
        D_L07_001D7B20=vars->unk_AE+0x21;
        D_L07_001DF518=play_time_ticks;
        /* Bit i of +0xAF is set while the hero is inside cuboid i; objects ask for it by the key
           paired with that cuboid. */
        for(i=0;i<8;i++) {
            slot=(s32 *)((u8 *)vars+i*4);
            if(slot[0]!=-1 && slot[8]!=-1) {
                if(point_in_cuboid(hero_position,slot[0],0)) vars->unk_AF|=1<<i;
                else vars->unk_AF&=~(1<<i);
            }
        }
        if(vars->unk_B0==1) {
            health=(f32)hero_health+D_L07_001E0540;
            if(vars->health<health) vars->health=health;
            else if(health<vars->health) vars->unk_B0=0;
        }
        if(!hero_camera_allowed()) {
            if(vars->cuboid_index2!=-1 && point_in_cuboid(hero_position,vars->cuboid_index2,0) && !(D_001A7F4C&((u32)1<<level_current))) help_show(0xB76,0x19);
        }
        if(vars->new_areas&0x8080) {
            switch(rand_below(4)) {
            case 0: sound_stream_queue_add(0x4F,moby,0,100); break;
            case 1: sound_stream_queue_add(0x50,moby,0,100); break;
            default: sound_stream_queue_add(rand_int(0x67,0x69)&255,moby,0,100); break;
            }
            arena_challenge_reset(moby);
        }
        break;
    }
}
/* localdecomp:end func_L07_003BA0E8 */

/* localdecomp:start func_L07_003BA500 */
extern s16 *annihilation_group_members[];
extern u8 *annihilation_moby_base;
extern u8 *annihilation_moby_end;
extern s32 annihilation_last_group_id;
extern s32 player_bolts[];
/* Starts a challenge: passes its index to two moby groups and to every object class that takes
   part, clears the controller's counters, sets the hero to full health and enters state 2. */
void arena_l07_challenge_start(struct Moby *moby, s32 challenge) {
    extern void floor_switch_reset(u8 *, s32);
    extern void extending_platform_reset(u8 *);
    extern void arena_sliding_block_attach(u8 *, s32, struct Moby *);
    extern void arena_object_placer_start(u8 *, s32, struct Moby *);
    extern void arena_hover_enemy_start(u8 *, s32, struct Moby *);
    extern void laser_bot_respawn(u8 *, s32, struct Moby *);
    extern void arena_blade_enemy_start(u8 *, s32, struct Moby *);
    extern void beam_turret_activate(u8 *, s32, struct Moby *);
    extern void arena_enemy_161e_revive(u8 *, s32, struct Moby *);
    extern void blade_bot_respawn(u8 *, s32, struct Moby *);
    extern void moby_enable_if_flagged(u8 *, s32, struct Moby *);
    extern void camera_volume_trigger_start(u8 *, s32);
    extern void hover_drone_activate(u8 *, s32);
    extern s32 rand_below(s32);
    extern void arena_announcer_random_line(struct Moby *);
    extern void moby_set_state(struct Moby *, s32, s32);
    struct ArenaChallengeVars *vars = moby->pvar;
    struct Moby *other;
    s32 group = vars->group;
    s16 *entry;
    vars->challenge = challenge;
    entry = annihilation_group_members[group];
    while ((vars->group & 0xFF) != 0xFF &&
           vars->group <= annihilation_last_group_id &&
           entry != 0 &&
           (entry[-1] >= 0 || entry == annihilation_group_members[vars->group])) {
        other = annihilation_moby_base + ((entry[0] & 0x7FFF) << 8);
        if (other == 0) break;
        floor_switch_reset(other, vars->challenge);
        entry++;
    }
    { s16 *second_entry = annihilation_group_members[vars->second_group];
    while ((vars->second_group & 0xFF) != 0xFF &&
           vars->second_group <= annihilation_last_group_id &&
           second_entry != 0 &&
           (second_entry[-1] >= 0 || second_entry == annihilation_group_members[vars->second_group])) {
        other = annihilation_moby_base + ((second_entry[0] & 0x7FFF) << 8);
        if (other == 0) break;
        extending_platform_reset(other);
        second_entry++;
    }
    }
    for (other = annihilation_moby_base; other < annihilation_moby_end; other++) {
        if (other->mission == vars->mission) continue;
        switch (other->oclass) {
        case 0x1982: arena_sliding_block_attach(other, vars->challenge, moby); break;
        case 0x1A4A: arena_object_placer_start(other, vars->challenge, moby); break;
        case 0x19D2:
        case 0x1A85:
        case 0x1D88: arena_hover_enemy_start(other, vars->challenge, moby); break;
        case 0x19BD:
        case 0x1ADB:
        case 0x1D8A: laser_bot_respawn(other, vars->challenge, moby); break;
        case 0x19BE:
        case 0x1A9B:
        case 0x1D89: arena_blade_enemy_start(other, vars->challenge, moby); break;
        case 0x19DA: beam_turret_activate(other, vars->challenge, moby); break;
        case 0x161E: arena_enemy_161e_revive(other, vars->challenge, moby); break;
        case 0x1769:
        case 0x1B36:
        case 0x1D8B: blade_bot_respawn(other, vars->challenge, moby); break;
        case 0x1C34: moby_enable_if_flagged(other, vars->challenge, moby); break;
        case 0x1A58: camera_volume_trigger_start(other, vars->challenge); break;
        case 0x1E26: hover_drone_activate(other, vars->challenge); break;
        }
    }
    vars->unk_A0 = 0;
    vars->unk_A2 = 0;
    vars->unk_A4 = 0;
    vars->unk_94 = 0;
    vars->unk_98 = 0;
    vars->unk_A6 = 0;
    vars->unk_AA = 0;
    vars->unk_A8 = rand_below(50) + 100;
    vars->unk_AC = 0;
    hero.health = player_bolts[2];
    arena_announcer_random_line(moby);
    moby_set_state(moby, 2, -1);
}
/* localdecomp:end func_L07_003BA500 */

/* localdecomp:start func_L07_003BA970 */
extern void arena_sliding_block_reset(u8 *);
extern void arena_object_placer_reset(u8 *);
extern void arena_l07_hover_enemy_reset(u8 *);
extern void laser_bot_deactivate(u8 *);
extern void arena_blade_enemy_reset(u8 *);
extern void beam_turret_deactivate(u8 *);
extern void enemy_reset_to_start(u8 *);
extern void blade_bot_deactivate(u8 *);
extern void moby_init_disabled(u8 *);
extern void camera_volume_trigger_reset(u8 *);
extern void hover_drone_deactivate(u8 *);
extern void skill_point_award(s32);
extern void class_sounds_stop(s32, struct Moby *);
/* Ends the challenge: resets every object that takes part, stops the controller's sounds and
   returns it to state 0. */
void arena_challenge_reset(struct Moby *moby) {
    struct ArenaAnnouncerVars *vars = moby->pvar;
    struct Moby *other;
    vars->unk_AE = 0;
    for (other = annihilation_moby_base; other < annihilation_moby_end; other++) {
        if (other->mission == vars->unk_4C) continue;
        switch (other->oclass) {
        case 0x1982: arena_sliding_block_reset(other); break;
        case 0x1A4A: arena_object_placer_reset(other); break;
        case 0x19D2:
        case 0x1A85:
        case 0x1D88: arena_l07_hover_enemy_reset(other); break;
        case 0x19BD:
        case 0x1ADB:
        case 0x1D8A: laser_bot_deactivate(other); break;
        case 0x19BE:
        case 0x1A9B:
        case 0x1D89: arena_blade_enemy_reset(other); break;
        case 0x19DA: beam_turret_deactivate(other); break;
        case 0x161E: enemy_reset_to_start(other); break;
        case 0x1769:
        case 0x1B36:
        case 0x1D8B: blade_bot_deactivate(other); break;
        case 0x1C34: moby_init_disabled(other); break;
        case 0x1A58: camera_volume_trigger_reset(other); break;
        case 0x1E26: hover_drone_deactivate(other); break;
        }
    }
    if (vars->unk_B0) {
        skill_point_award(10);
    }
    class_sounds_stop(0, moby);
    class_sounds_stop(1, moby);
    moby_set_state(moby, 0, -1);
}
/* localdecomp:end func_L07_003BA970 */
