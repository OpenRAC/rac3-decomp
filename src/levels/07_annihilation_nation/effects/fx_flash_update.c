#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_07.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "names/variants/levels/07_annihilation_nation/effects/fx_flash_update.h"

/* localdecomp:start func_L07_003B9A90 */
typedef struct {
    u8 pad0[0x24];
    f32 f24;
} S_003B9A90_B;

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    s32 f10;
    s32 f14;
    f32 f18;
    f32 f1C;
    s16 f20;
    s16 f22;
    u8 f24;
    u8 pad25[3];
} S_003B9A90_P;

typedef struct {
    u8 pad0[0x23];
    u8 f23;
    S_003B9A90_B *f24;
    u8 pad28[4];
    f32 f2C;
    u8 pad30[0x38];
    S_003B9A90_P *f68;
    u8 pad6C[0x74];
} FxFlashMoby;

extern s32 timer_tick_short(void *);
extern void moby_remove(s32);
extern f32 fast_cos(f32);
extern s32 colour_lerp(s32, s32, f32);
extern void moby_set_colour_packed(void *, s32);
extern f32 lerp(f32, f32, f32);
extern void vec_set_length(s32, s32, f32);

/* Update of a short-lived effect moby: fades its color, scales it and optionally stretches its
   height over its lifetime, fades it out at the end and removes it when the timer runs out. */
void fx_flash_update(FxFlashMoby *moby) {
    S_003B9A90_P *vars = moby->f68;
    if (timer_tick_short(&vars->f20) != 0) {
        moby_remove((s32)moby);
        return;
    }
    if ((vars->f24 & 7) != 7) {
        f32 progress = 1.0f - (f32)vars->f20 * vars->f18;
        f32 eased = (1.0f - fast_cos(progress * 3.1415927f)) * 0.5f;
        f32 scale;
        if ((vars->f24 ^ 1) & 1) {
            moby_set_colour_packed(moby, colour_lerp(vars->f10, vars->f14, eased));
        }
        if (!(vars->f24 & 2)) {
            scale = lerp(vars->f0, vars->f4, progress);
            moby->f2C = moby->f24->f24 * scale;
        } else {
            scale = vars->f0;
        }
        if (!(vars->f24 & 4)) {
            f32 height_ratio = lerp(vars->f8, vars->fC, eased) / scale;
            vec_set_length((s32)moby + 0xE0, (s32)moby + 0xE0, height_ratio);
        }
    }
    if (vars->f20 < vars->f22) {
        moby->f23 = (u8)(s32)(vars->f1C * (f32)vars->f20 * 128.0f);
    }
}
/* localdecomp:end func_L07_003B9A90 */

/* localdecomp:start func_L07_003B9C28 */
#include "vu0.h"
typedef struct { f32 base, speed, low, high; s32 from,to; f32 inv_total, inv_part; s16 total,part; u8 flags; } FxFlashVars;
typedef struct { u8 pad0[0x10]; vu0_q pos; u8 pad20[4]; u8 *model; u8 pad28[4]; f32 scale; u8 opacity,kind; s16 mode; u16 flags; u8 pad36[0x32]; FxFlashVars *state; u8 pad6C[0x84]; union { vu0_q zero; struct { u8 pad[8]; f32 phase; } f; } motion; } Obj_003B9C28;
/* Spawns a class 0x1A64 effect moby at pos that lives delay + duration frames and fades out over
   the last duration frames, going from color from to color to. A negative speed keeps the scale
   fixed and a negative low or high skips the height change. Returns the moby, or 0. */
Obj_003B9C28 *fx_flash_spawn(vu0_q *pos, s16 delay, s16 duration, s32 start_color, s32 end_color, f32 start_scale, f32 end_scale, f32 start_height, f32 end_height) {
    extern Obj_003B9C28 *moby_spawn(s32,s32);
    extern void moby_lights_from_hero(void *);
    extern f32 rand_angle(void);
    extern void moby_set_colour_packed(void *,s32);
    extern void moby_update_bounds(void *);
    Obj_003B9C28 *moby=moby_spawn(0x1A64,0x80);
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
        vars->to=end_color;
        vars->inv_part=1.0f/(f32)duration;
        vars->inv_total=1.0f/(f32)vars->total;
        if(start_color==end_color) {
            moby_set_colour_packed(moby,start_color);
            vars->flags|=1;
        }
        vars->base=start_scale;
        vars->speed=end_scale;
        if(end_scale<0.0f) {
            moby->scale=*(f32 *)(moby->model+0x24)*start_scale;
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
typedef struct { u8 pad[0x6C]; s32 flags,index,other; u8 toggle,delay; s16 timer; u8 pad7C[0x14]; vu0_q saved; vu0_v4 motion; } CollapsingPlatformVars;
typedef struct { u8 pad[0x35C]; u8 *object; s32 mode; } HeroStandingRef;
extern HeroStandingRef hero;
/* Update of a collapsing platform: once placed, it waits for the hero to stand on it, shakes for
   a set time, then falls and returns to its original place. Its controller's cuboid flag must be
   set for it to run. */
void collapsing_platform_update(u8 *moby) {
    extern s32 arena_controller_hero_in_area(s32,s32);
    extern void moby_set_state(u8 *,s32,s32);
    extern void moby_play_sound(s32,s32,u8 *);
    extern s32 moby_state_entered(u8 *);
    extern void vec_random_direction_length(void *,f32,f32);
    extern void collapsing_platform_return(u8 *);
    CollapsingPlatformVars *vars=*(CollapsingPlatformVars **)(moby+0x68);
    vu0_v4 shake;
    if (moby[0x20]!=0 && vars->other!=0) {
        if (!arena_controller_hero_in_area(vars->other,vars->index)) return;
    }
    switch(moby[0x20]) {
    case 0:
        moby[0x30]=255;
        *(s16 *)(moby+0x32)=64;
        moby[0x31]=0;
        vars->other=0;
        vars->index=-1;
        moby_set_state(moby,1,-1);
        break;
    case 1:
        if(vars->index!=-1) moby_set_state(moby,2,-1);
        break;
    case 2:
        if(hero.object==moby && hero.mode>=2) {
            moby_play_sound(0,0,moby);
            moby_set_state(moby,3,-1);
        }
        break;
    case 3:
        if(moby_state_entered(moby)) vars->timer=vars->delay;
        if(timer_tick_short(&vars->timer)) {
            moby_set_state(moby,4,-1);
        } else if(vars->toggle) {
            vars->saved=*(vu0_q *)(moby+0x10);
            vec_random_direction_length(&shake,0.0f,0.1f);
            __asm__("lqc2 $vf1,%1\n\tlqc2 $vf2,%2\n\tvadd.xyz $vf1,$vf1,$vf2\n\tsqc2 $vf1,%0" : "=m"(*(vu0_v4 *)(moby+0x10)) : "m"(*(vu0_v4 *)(moby+0x10)),"m"(shake) : "vf1","vf2");
            vars->toggle=0;
        } else {
            *(vu0_q *)(moby+0x10)=vars->saved;
            vars->toggle=1;
        }
        break;
    case 4:
        if(moby_state_entered(moby)) {
            vars->flags&=~1;
            *(vu0_q *)(moby+0x10)=vars->saved;
            vars->toggle=1;
        }
        vars->motion.z+=0.004f;
        *(f32 *)(moby+0x18)-=vars->motion.z;
        if(*(f32 *)(moby+0x18)<200.0f) collapsing_platform_return(moby);
        break;
    case 5:
        break;
    }
}
/* localdecomp:end func_L07_003B9DF8 */

/* localdecomp:start func_L07_003BA000 */
typedef int Q_003BA000 __attribute__((mode(TI)));
extern u8 zero_vector[] __attribute__((section(".sdata")));
/* Places a free platform at a position for a challenge, saving where it was; shake_frames is how
   long it shakes before falling and key selects the controller's cuboid flag. Returns 0 if it is
   already in use. */
s32 collapsing_platform_place(u8 *moby, u8 *position, u8 shake_frames, s32 controller, s32 key) {
    u8 *vars = *(u8 **)(moby + 0x68);
    if (*(s32 *)(vars + 0x70) != -1) {
        return 0;
    }
    moby[0x30] = 0x40;
    *(u16 *)(moby + 0x32) = 0x40;
    moby[0x31] = 1;
    *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
    *(u16 *)(moby + 0x34) |= 0x40;
    *(Q_003BA000 *)(vars + 0x80) = *(Q_003BA000 *)(moby + 0x10);
    *(Q_003BA000 *)(moby + 0x10) = *(Q_003BA000 *)position;
    *(Q_003BA000 *)(vars + 0xA0) = *(Q_003BA000 *)zero_vector;
    *(s32 *)(vars + 0x6C) |= 1;
    vars[0x79] = shake_frames;
    vars[0x78] = 1;
    *(s32 *)(vars + 0x74) = controller;
    *(s32 *)(vars + 0x70) = key;
    return 1;
}
/* localdecomp:end func_L07_003BA000 */

/* localdecomp:start func_L07_003BA098 */
typedef int Q_003BA098 __attribute__((mode(TI)));
extern u8 zero_vector[] __attribute__((section(".sdata")));
extern void moby_set_state(u8 *, s32, s32);
/* If the platform is in use, puts it back where it was, frees it and returns it to state 0. */
void collapsing_platform_return(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    if (*(s32 *)(vars + 0x70) != -1) {
        *(Q_003BA098 *)(moby + 0x10) = *(Q_003BA098 *)(vars + 0x80);
        *(Q_003BA098 *)(vars + 0x80) = *(Q_003BA098 *)zero_vector;
        *(s32 *)(vars + 0x70) = -1;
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
void arena_l07_controller_update(u8 *moby) {
    extern void moby_set_state(u8 *, s32, s32);
    extern void hero_change_state(s32, s32);
    extern void music_request_track(s32, s32);
    extern void hud_bolts_resume(void);
    extern void hud_health_resume(void);
    extern void hud_weapon_resume(void);
    extern s32 moby_state_entered(u8 *);
    extern void moby_play_sound(s32, s32, u8 *);
    extern void arena_announcer_track_areas(u8 *);
    extern void arena_l07_announcer_update(u8 *);
    extern void help_show(s32, s32);
    extern s32 hero_camera_allowed(void);
    extern s32 point_in_cuboid(void *, s32, s32);
    extern s32 rand_below(s32);
    extern s32 rand_int(s32, s32);
    extern s32 sound_stream_queue_add(s32, u8 *, s32, s32);
    extern void arena_challenge_reset(u8 *);
    u8 *vars=*(u8 **)(moby+0x68);
    s32 i;
    s32 *slot;
    f32 health;
    switch(moby[0x20]) {
    case 0:
        arena_controller_moby=moby;
        moby[0x30]=255;
        vars[0xAE]=255;
        vars[0xAF]=0;
        *(u16 *)(moby+0x34)|=1;
        moby_set_state(moby,1,-1);
        break;
    case 1:
        break;
    case 2:
        if(annihilation_screen_fade<=0.0f) {
            annihilation_screen_fade=0.0f;
            hero_change_state(0,1);
            vars[0xB0]=1;
            music_request_track(*(s32 *)(vars+0x90),-1);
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
        if(++*(u16 *)(moby+0x96)>900) {
            if(!(D_001A8018&((u32)1<<level_current)) && !D_001A7D00) help_show(0xB87,0x2A);
        }
        if(!hero_camera_allowed()) {
            if(point_in_cuboid(hero_position,*(s32 *)(vars+0x48),0) && !D_001A7DA8 && !(D_001A8060&((u32)1<<level_current))) help_show(0xB8D,0x30);
        }
        D_L07_001D7B20=vars[0xAE]+0x21;
        D_L07_001DF518=play_time_ticks;
        /* Bit i of +0xAF is set while the hero is inside cuboid i; objects ask for it by the key
           paired with that cuboid. */
        for(i=0;i<8;i++) {
            slot=(s32 *)(vars+i*4);
            if(slot[0]!=-1 && slot[8]!=-1) {
                if(point_in_cuboid(hero_position,slot[0],0)) vars[0xAF]|=1<<i;
                else vars[0xAF]&=~(1<<i);
            }
        }
        if(vars[0xB0]==1) {
            health=(f32)hero_health+D_L07_001E0540;
            if(*(f32 *)(vars+0x9C)<health) *(f32 *)(vars+0x9C)=health;
            else if(health<*(f32 *)(vars+0x9C)) vars[0xB0]=0;
        }
        if(!hero_camera_allowed()) {
            if(*(s32 *)(vars+0xBC)!=-1 && point_in_cuboid(hero_position,*(s32 *)(vars+0xBC),0) && !(D_001A7F4C&((u32)1<<level_current))) help_show(0xB76,0x19);
        }
        if(*(s16 *)(vars+0xA0)&0x8080) {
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
typedef struct { u8 pad[0x2850]; s32 health; } HeroHealthRef;
extern s16 *annihilation_group_members[];
extern u8 *annihilation_moby_base;
extern u8 *annihilation_moby_end;
extern s32 annihilation_last_group_id;
extern s32 player_bolts[];
/* Starts a challenge: passes its index to two moby groups and to every object class that takes
   part, clears the controller's counters, sets the hero to full health and enters state 2. */
void arena_l07_challenge_start(u8 *moby, s32 challenge) {
    extern void floor_switch_reset(u8 *, s32);
    extern void extending_platform_reset(u8 *);
    extern void arena_sliding_block_attach(u8 *, s32, u8 *);
    extern void arena_object_placer_start(u8 *, s32, u8 *);
    extern void arena_hover_enemy_start(u8 *, s32, u8 *);
    extern void laser_bot_respawn(u8 *, s32, u8 *);
    extern void arena_blade_enemy_start(u8 *, s32, u8 *);
    extern void beam_turret_activate(u8 *, s32, u8 *);
    extern void arena_enemy_161e_revive(u8 *, s32, u8 *);
    extern void blade_bot_respawn(u8 *, s32, u8 *);
    extern void moby_enable_if_flagged(u8 *, s32, u8 *);
    extern void camera_volume_trigger_start(u8 *, s32);
    extern void hover_drone_activate(u8 *, s32);
    extern s32 rand_below(s32);
    extern void arena_announcer_random_line(u8 *);
    extern void moby_set_state(u8 *, s32, s32);
    u8 *vars = *(u8 **)(moby + 0x68);
    u8 *other;
    s32 group = *(s32 *)(vars + 0x40);
    s16 *entry;
    vars[0xAE] = challenge;
    entry = annihilation_group_members[group];
    while ((*(s32 *)(vars + 0x40) & 0xFF) != 0xFF &&
           *(s32 *)(vars + 0x40) <= annihilation_last_group_id &&
           entry != 0 &&
           (entry[-1] >= 0 || entry == annihilation_group_members[*(s32 *)(vars + 0x40)])) {
        other = annihilation_moby_base + ((entry[0] & 0x7FFF) << 8);
        if (other == 0) break;
        floor_switch_reset(other, vars[0xAE]);
        entry++;
    }
    { s16 *second_entry = annihilation_group_members[*(s32 *)(vars + 0x44)];
    while ((*(s32 *)(vars + 0x44) & 0xFF) != 0xFF &&
           *(s32 *)(vars + 0x44) <= annihilation_last_group_id &&
           second_entry != 0 &&
           (second_entry[-1] >= 0 || second_entry == annihilation_group_members[*(s32 *)(vars + 0x44)])) {
        other = annihilation_moby_base + ((second_entry[0] & 0x7FFF) << 8);
        if (other == 0) break;
        extending_platform_reset(other);
        second_entry++;
    }
    }
    for (other = annihilation_moby_base; other < annihilation_moby_end; other += 0x100) {
        if (other[0xB0] == *(s32 *)(vars + 0x4C)) continue;
        switch (*(s16 *)(other + 0xAA)) {
        case 0x1982: arena_sliding_block_attach(other, vars[0xAE], moby); break;
        case 0x1A4A: arena_object_placer_start(other, vars[0xAE], moby); break;
        case 0x19D2:
        case 0x1A85:
        case 0x1D88: arena_hover_enemy_start(other, vars[0xAE], moby); break;
        case 0x19BD:
        case 0x1ADB:
        case 0x1D8A: laser_bot_respawn(other, vars[0xAE], moby); break;
        case 0x19BE:
        case 0x1A9B:
        case 0x1D89: arena_blade_enemy_start(other, vars[0xAE], moby); break;
        case 0x19DA: beam_turret_activate(other, vars[0xAE], moby); break;
        case 0x161E: arena_enemy_161e_revive(other, vars[0xAE], moby); break;
        case 0x1769:
        case 0x1B36:
        case 0x1D8B: blade_bot_respawn(other, vars[0xAE], moby); break;
        case 0x1C34: moby_enable_if_flagged(other, vars[0xAE], moby); break;
        case 0x1A58: camera_volume_trigger_start(other, vars[0xAE]); break;
        case 0x1E26: hover_drone_activate(other, vars[0xAE]); break;
        }
    }
    *(s16 *)(vars + 0xA0) = 0;
    *(s16 *)(vars + 0xA2) = 0;
    *(s16 *)(vars + 0xA4) = 0;
    *(s32 *)(vars + 0x94) = 0;
    *(s32 *)(vars + 0x98) = 0;
    *(s16 *)(vars + 0xA6) = 0;
    *(s16 *)(vars + 0xAA) = 0;
    *(s16 *)(vars + 0xA8) = rand_below(50) + 100;
    *(s16 *)(vars + 0xAC) = 0;
    (*(HeroHealthRef *)&hero).health = player_bolts[2];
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
extern void class_sounds_stop(s32, u8 *);
/* Ends the challenge: resets every object that takes part, stops the controller's sounds and
   returns it to state 0. */
void arena_challenge_reset(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    u8 *other;
    vars[0xAE] = 0;
    for (other = annihilation_moby_base; other < annihilation_moby_end; other += 0x100) {
        if (other[0xB0] == *(s32 *)(vars + 0x4C)) continue;
        switch (*(s16 *)(other + 0xAA)) {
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
    if (vars[0xB0]) {
        skill_point_award(10);
    }
    class_sounds_stop(0, moby);
    class_sounds_stop(1, moby);
    moby_set_state(moby, 0, -1);
}
/* localdecomp:end func_L07_003BA970 */
