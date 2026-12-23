#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "names/variants/levels/07_annihilation_nation/gameplay/arena_controller_update.h"

/* localdecomp:start func_L07_0032F598 */
extern u8 arena_challenge_table_0032F598[];
extern f32 annihilation_screen_fade;
extern f32 hero_position[];
extern u8 hero[];
extern s32 annihilation_moby_base;
extern u16 D_001A7466[];
extern f32 pickup_radius[];
/* Update of the Annihilation Nation challenge controller. States: 2 and 3 fade the screen out
   and back in around the round setup, 4 sets up the round's obstacles, items and enemies, 5
   waits for them to arrive, 6 waits until the enemies are dead, 7 starts the next round or ends
   the challenge, and 8 waits to be triggered before cleaning up and returning to state 1. */
void arena_controller_update(u8 *moby) {
    extern void arena_controller_init(u8 *);
    extern void arena_challenge_rules_update(u8 *);
    extern void level_chunk_load(s32,s32);
    extern void arena_challenge_intro(u8 *);
    extern void hud_bolts_resume(void);
    extern s32 hud_health_resume(void);
    extern void hud_weapon_resume(void);
    extern void hero_change_state(s32,s32);
    extern void arena_challenge_begin(u8 *);
    extern void arena_obstacles_set_for_round(u8 *);
    extern void arena_items_dispense(u8 *);
    extern void arena_wave_spawn(u8 *);
    extern void arena_boss_spawn(u8 *);
    extern void moby_set_state(void *,s32,s32);
    extern void arena_share_all_group_tokens(s32);
    extern f32 vec_distance_squared(void *,void *);
    extern f32 fast_atan2(f32,f32);
    extern f32 angle_add(f32,f32);
    extern f32 angle_to_positive(f32);
    extern s32 enemy_spawner_is_open(void *);
    extern f32 angle_between(f32,f32);
    extern s32 arena_obstacles_unsettled(u8 *);
    extern s32 arena_spawners_busy(u8 *);
    extern s32 arena_enemies_alive(u8 *);
    extern void arena_round_setup(u8 *);
    extern void arena_announce_win(u8 *);
    extern void arena_challenge_end(u8 *);
    extern s32 moby_is_triggered(u8 *);
    extern void arena_challenge_cleanup(s32);
    u8 *pvars;
    f32 distance, angle;
    s32 sector, index;
    if (!moby[0x20]) arena_controller_init(moby);
    arena_challenge_rules_update(moby);
    pvars=*(u8 **)(moby+0x68);
    switch(moby[0x20]) {
    case 1: break;
    case 2:
        if (annihilation_screen_fade<1.0f) annihilation_screen_fade+=0.09600000083446503f;
        else {
            annihilation_screen_fade=1.0f;
            level_chunk_load(1,0);
            arena_challenge_intro(moby);
        }
        break;
    case 3:
        annihilation_screen_fade-=0.09600000083446503f;
        if (annihilation_screen_fade<=0.0f) {
            annihilation_screen_fade=0;
            hud_bolts_resume();hud_health_resume();hud_weapon_resume();
            hero_change_state(0,1);
            arena_challenge_begin(moby);
        }
        break;
    case 4:
        arena_obstacles_set_for_round(moby);arena_items_dispense(moby);arena_wave_spawn(moby);arena_boss_spawn(moby);
        moby_set_state(moby,5,-1);
        break;
    case 5:
        if (++*(u16 *)(moby+0x96)>=31) { arena_share_all_group_tokens((s32)moby);*(u16 *)(moby+0x96)=0; }
        distance=vec_distance_squared(hero_position,moby+0x10);
        if (distance>576.0f && distance<615.0399780273438f) {
            u8 *ratchet=(u8 *)hero_position-0x80;
            angle=fast_atan2(*(f32 *)(ratchet+0x80)-*(f32 *)(moby+0x10),*(f32 *)(ratchet+0x84)-*(f32 *)(moby+0x14));
            /* Near the arena's edge the hero's bearing is split into eight sectors; two opposite
               ones have no spawner. */
            sector=((s32)(angle_to_positive(angle_add(angle,0.39269909262657166f))/0.39269909262657166f))>>1;
            if ((sector&3)!=2) {
                if (sector<7) index=sector-(sector>=3);
                else index=sector-2;
                if (enemy_spawner_is_open((void *)(annihilation_moby_base+(*(s32 *)((s32)pvars+(index<<2))<<8)))) {
                    if(angle_between(angle,(f32)sector*0.785398006439209f)<0.12217304855585098f) D_001A7466[0]=*(u16 *)(pvars+0x7C);
                }
            }
        }
        if(arena_obstacles_unsettled(moby)) break;
        if(arena_spawners_busy(moby)) break;
        moby_set_state(moby,6,-1);
        break;
    case 6:
        if (++*(u16 *)(moby+0x96)>=31) { arena_share_all_group_tokens((s32)moby);*(u16 *)(moby+0x96)=0; }
        if(arena_enemies_alive(moby)) break;
        moby_set_state(moby,7,-1);
        break;
    case 7:
        if(pvars[0x9F]<*(s16 *)(arena_challenge_table_0032F598+pvars[0x9E]*16)-1) {
            arena_round_setup(moby);
            moby_set_state(moby,4,-1);
        } else {
            if(!pvars[0xAA]) arena_announce_win(moby);
            pvars[0xA8]=0;
            arena_challenge_end(moby);
        }
        break;
    case 8:
        pickup_radius[0]=200.0f;
        if(moby_is_triggered(moby)) {
            arena_challenge_cleanup((s32)moby);
            moby_set_state(moby,1,-1);
        }
        break;
    }
}
/* localdecomp:end func_L07_0032F598 */

/* localdecomp:start func_L07_0032F988 */
typedef struct {
    s32 spawners[7]; s32 groups[7]; s32 lone_enemies[3]; s32 obstacle_groups[3]; s32 item_machines[8];
    void *data; u8 gap74[0x4B]; u8 ammo_saved;
} ArenaGroupVars;
extern u16 *annihilation_group_members[];
extern s32 annihilation_last_group_id;
extern u8 arena_ammo_restore_pending;
__asm__(".extern D_L07_001DD104, 1");
extern u8 story_flags[];
extern s32 item_ammo_22[];
extern s32 *enemy_group_block(void *);
extern s32 *arena_obstacle_block(void *);
extern s32 *arena_spawner_block(void *);
extern void arena_roulette_ammo_restore(s32);
extern void arena_obstacles_collision_off(u8 *);
extern void moby_set_state(void *, s32, s32);
/* Initializes the challenge controller: links the enemies, obstacles and spawners in its groups
   to itself and raises their update and draw distances to 150, restores ammo left over from a
   weapon roulette round, puts back item 22's stashed ammo and enters state 1. */
void arena_controller_init(u8 *controller) {
    ArenaGroupVars *pvars = *(ArenaGroupVars **)(controller + 0x68);
    s32 i, k, j, m, d;
    for (i = 0; i < 7; i++) {
        if (i != 3 && i != 4) {
            u16 *member;
            for (member = annihilation_group_members[pvars->groups[i]];
                 (pvars->groups[i] & 0xFF) != 0xFF && pvars->groups[i] <= annihilation_last_group_id && member &&
                 ((s16)member[-1] >= 0 || member == annihilation_group_members[pvars->groups[i]]); member++) {
                u8 *moby = (u8 *)annihilation_moby_base + ((*member & 0x7FFF) << 8);
                if (!moby) break;
                *(s16 *)(moby + 0x32) = 150;
                moby[0x30] = 150;
                *(u8 **)enemy_group_block(moby) = controller;
                if (i == 2 || i == 5 || i == 6) moby[0x62] = 0;
            }
        }
    }
    for (k = 0; k < 3; k++) {
        u8 *moby = (u8 *)annihilation_moby_base + (pvars->lone_enemies[k] << 8);
        *(s16 *)(moby + 0x32) = 150;
        moby[0x30] = 150;
        *(u8 **)enemy_group_block(moby) = controller;
    }
    for (j = 0; j < 3; j++) {
        u16 *member;
        for (member = annihilation_group_members[pvars->obstacle_groups[j]];
             (pvars->obstacle_groups[j] & 0xFF) != 0xFF && pvars->obstacle_groups[j] <= annihilation_last_group_id && member &&
             ((s16)member[-1] >= 0 || member == annihilation_group_members[pvars->obstacle_groups[j]]); member++) {
            u8 *moby = (u8 *)annihilation_moby_base + ((*member & 0x7FFF) << 8);
            if (!moby) break;
            *(s16 *)(moby + 0x32) = 150;
            moby[0x30] = 150;
            *(u8 **)arena_obstacle_block(moby) = controller;
        }
    }
    for (m = 0; m < 6; m++) {
        u8 *moby = (u8 *)annihilation_moby_base + (pvars->spawners[m] << 8);
        *(s16 *)(moby + 0x32) = 150;
        moby[0x30] = 150;
        *(u8 **)arena_spawner_block(moby) = controller;
    }
    {
        u8 *moby = (u8 *)annihilation_moby_base + (pvars->spawners[6] << 8);
        *(s16 *)(moby + 0x32) = 150;
        moby[0x30] = 150;
        *(u8 **)arena_spawner_block(moby) = controller;
    }
    for (d = 0; d < 8; d++) {
        u8 *moby = (u8 *)annihilation_moby_base + (pvars->item_machines[d] << 8);
        *(s16 *)(moby + 0x32) = 150;
        moby[0x30] = 150;
    }
    if (arena_ammo_restore_pending) {
        pvars->ammo_saved = 1;
        arena_roulette_ammo_restore((s32)controller);
        arena_ammo_restore_pending = 0;
    }
    if (story_flags[0xE3]) {
        s32 stashed = story_flags[0xE3];
        story_flags[0xE3] = 0;
        item_ammo_22[0] = stashed - 1;
    }
    pvars->data = 0;
    arena_obstacles_collision_off(controller);
    *(u16 *)(controller + 0x34) |= 1;
    moby_set_state(controller, 1, -1);
}
/* localdecomp:end func_L07_0032F988 */

/* localdecomp:start func_L07_0032FDC8 */
typedef struct { u8 damage_allowed, f1, health_drain, weapon_roulette; s32 time_limit; s32 weapon; } ArenaObjective;
typedef struct {
    u8 pad[0x9E]; u8 challenge, round; u8 gapA0[4]; s16 time; u8 gapA6[2];
    u8 result, gapA9, boss_round, health_drained; f32 drain_progress; u8 roulette_current, gapB1; s16 saved_ammo, shots_left, timer;
    f32 blink_phase; s16 blink_frames; u8 new_rule_mask; u8 gapBF[0x1D]; u8 refund_left, refund_timer, highest_health, previous;
    s32 said_lines;
} ArenaRulesVars;
typedef struct { s32 weapon; u8 count; u8 gap[3]; } ArenaRouletteWeapon;
typedef struct {
    u8 pad[0x1200]; s32 active; u8 gap1204[0x24]; s32 weapon;
    u8 gap122C[0x1398]; s32 state; u8 gap25C8[0x25]; u8 no_firing;
    u8 gap25EE[0x262]; s32 health; u8 gap2854[0x75]; u8 locked, request;
} ArenaRulesHeroView;
extern ArenaRouletteWeapon arena_roulette_weapons[];
extern ArenaRulesHeroView hero_0032FDC8;
extern s32 hero_max_health[];
extern s32 item_ammo[];
extern u8 arena_ammo_restore_pending;
__asm__(".extern D_L07_001DD104, 1");
extern s32 play_time_ticks;
extern s32 D_L07_001D7B20;
extern s32 D_L07_001DF518;
extern void arena_camera_volume_update_0032FDC8(u8 *);
extern s32 arena_objective_get(s32, s32);
extern void arena_challenge_end(u8 *);
extern void moby_play_sound(s32, s32, u8 *);
extern void arena_hud_text_update(u8 *);
extern s32 timer_tick_short(void *);
extern s32 sound_stream_queue_add_0032FDC8(s32, u8 *, s32, s32);
extern s32 rand_below(s32);
extern void hud_health_show_0032FDC8(s32);
extern f32 angle_add(f32, f32);
extern f32 fast_cos(f32);
extern s32 colour_lerp(u32, u32, f32);
extern s32 gui_element_set_colour(s32, u32);
extern s32 fast_subtract_rotations_cf(u8 *);
extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void arena_roulette_hud_update(u8 *);
extern s32 arena_roulette_next_weapon(u8 *);
extern void arena_announce_weapon_change(u8 *, s32);
extern void hero_item_request(s32);
extern s32 arena_weapon_exhausted(u8 *, s32);
extern void arena_announcer_update(u8 *);
/* Applies the current objective's rules each frame while a round runs (states 4 to 7): the time
   limit, draining health, blinking the new rule icons, the gradual health refund, weapon
   roulette or a forced weapon, and the no-damage rule. A broken rule records why in pvars and
   ends the challenge. */
void arena_challenge_rules_update(u8 *controller) {
    ArenaRulesVars *pvars = *(ArenaRulesVars **)(controller + 0x68);
    ArenaObjective *objective;
    arena_camera_volume_update_0032FDC8(controller);
    if ((u32)(controller[0x20] - 4) >= 4) return;
    objective = (ArenaObjective *)arena_objective_get(pvars->challenge, pvars->round);
    /* Hero state 57 is death. */
    if (hero_0032FDC8.state == 57) {
        if (objective->weapon_roulette) arena_ammo_restore_pending = 1;
        arena_challenge_end(controller);
    }
    if (hero_0032FDC8.state != 116) {
        if (pvars->time != -1) {
            if (pvars->time % 50 == 0) {
                if (pvars->time <= 500) moby_play_sound(3, 0, controller);
                arena_hud_text_update(controller);
            }
            if (timer_tick_short(&pvars->time)) {
                sound_stream_queue_add_0032FDC8(44, controller, 0, 100);
                pvars->result = 1;
                arena_challenge_end(controller);
            }
        }
        if (objective->health_drain) {
            pvars->drain_progress += 0.0060000005f;
            if (pvars->drain_progress >= 1.0f && hero_0032FDC8.health > 0) {
                s32 announced = 0;
                if (hero_0032FDC8.health <= (hero_max_health[0] >> 2) && !(pvars->said_lines & 0x800)) {
                    sound_stream_queue_add_0032FDC8(57, controller, 0, 100);
                    pvars->said_lines |= 0x800;
                    announced = 1;
                }
                if (!announced && !(pvars->said_lines & 0x400) && !rand_below(8)) {
                    sound_stream_queue_add_0032FDC8(56, controller, 0, 100);
                    pvars->said_lines |= 0x400;
                }
                hero_0032FDC8.health--;
                pvars->drain_progress -= 1.0f;
                pvars->health_drained++;
            }
            hud_health_show_0032FDC8(3);
        }
        if (pvars->new_rule_mask) {
            s32 color, i;
            pvars->blink_phase = angle_add(pvars->blink_phase, 0.2513274252f);
            color = colour_lerp(0x8066CCFF, 0x80FFFFFF, (1.0f - fast_cos(pvars->blink_phase)) * 0.5f);
            for (i = 0; i < 8; i++) {
                if ((pvars->new_rule_mask >> i) & 1) gui_element_set_colour(i + 0x150008, color);
            }
            if (timer_tick_short(&pvars->blink_frames)) pvars->new_rule_mask = 0;
        }
        if (pvars->refund_left && fast_subtract_rotations_cf(&pvars->refund_timer)) {
            if (hero_0032FDC8.health < hero_max_health[0]) hero_0032FDC8.health++;
            pvars->refund_timer = 3;
            pvars->refund_left--;
            hud_health_show_0032FDC8(30);
        }
    }
    if (objective->weapon_roulette) {
        s32 weapon, low_ammo_count, shots_left;
        s32 *ammo_counts;
        ArenaRouletteWeapon *roulette_row;
        message_slot_show(0, 5, 0, 1, 0, 0, 0);
        arena_roulette_hud_update(controller);
        roulette_row = &arena_roulette_weapons[pvars->roulette_current];
        weapon = roulette_row->weapon;
        ammo_counts = &item_ammo[weapon];
        if (pvars->saved_ammo < *ammo_counts) {
            pvars->saved_ammo = *ammo_counts;
        } else {
            pvars->shots_left -= pvars->saved_ammo - *ammo_counts;
            /* Roulette ammo is free: the item's count is put back and the shots are taken from
               the round's quota. */
            *ammo_counts = pvars->saved_ammo;
            low_ammo_count = roulette_row->count >> 3;
            shots_left = pvars->shots_left;
            if ((low_ammo_count && shots_left == low_ammo_count) || (!low_ammo_count && shots_left == 1)) {
                if (!(pvars->said_lines & 0x8000) && !rand_below(4)) {
                    sound_stream_queue_add_0032FDC8(49, controller, 0, 100);
                    pvars->said_lines |= 0x10000;
                }
                pvars->said_lines |= 0x8000;
            }
            if (pvars->shots_left <= 0) {
                pvars->timer++;
                hero_0032FDC8.no_firing = 1;
                if (pvars->timer > 25) {
                    weapon = arena_roulette_next_weapon(controller);
                    hero_0032FDC8.no_firing = 0;
                    arena_announce_weapon_change(controller, weapon);
                }
            } else {
                pvars->timer = 0;
            }
        }
        if (!hero_0032FDC8.active || hero_0032FDC8.weapon != weapon) {
            hero_0032FDC8.locked = 0;
            hero_0032FDC8.request = 1;
            hero_item_request(weapon);
        } else {
            hero_0032FDC8.locked = 1;
        }
    } else if (objective->weapon != -1) {
        message_slot_show(0, 5, 0, 1, 0, 0, 0);
        if (!hero_0032FDC8.active || hero_0032FDC8.weapon != objective->weapon) {
            hero_0032FDC8.locked = 0;
            hero_item_request(objective->weapon);
        } else {
            hero_0032FDC8.locked = 1;
        }
        if (arena_weapon_exhausted(controller, objective->weapon)) {
            pvars->result = 2;
            arena_challenge_end(controller);
        }
    } else {
        hero_0032FDC8.locked = 0;
    }
    if (!objective->damage_allowed) {
        if (pvars->highest_health < hero_0032FDC8.health) pvars->highest_health = hero_0032FDC8.health;
        if (hero_0032FDC8.health < pvars->highest_health) {
            pvars->result = 3;
            arena_challenge_end(controller);
        }
    }
    arena_announcer_update(controller);
    D_L07_001D7B20 = pvars->challenge + 10;
    D_L07_001DF518 = play_time_ticks;
}
/* localdecomp:end func_L07_0032FDC8 */

/* localdecomp:start func_L07_003303B0 */
typedef struct {
    u8 pad0[4];
    u8 *f4;
    u8 pad1[8];
} ArenaChallengeRoundsView;

typedef struct {
    u8 pad0[9];
    u8 f9;
    u8 fA;
    u8 pad1[1];
} ArenaRoundBossFlags;

typedef struct {
    float x;
    float y;
    float z;
} ArenaCameraVolumeSize;

typedef struct {
    u8 pad0[0x70];
    ArenaCameraVolumeSize *camera_volume;
    u8 pad1[0x2A];
    u8 challenge;
    u8 round;
} ArenaCameraVolumeVars;

typedef struct {
    u8 pad0[0x20];
    u8 f20;
    u8 pad1[0x47];
    ArenaCameraVolumeVars *f68;
} ArenaCameraControllerView;

extern ArenaChallengeRoundsView arena_challenge_table[];
extern void *camera_volume_add(s32, s32);
extern void camera_volume_remove(s32, void *);

/* Keeps a camera volume while the controller is in state 2 or higher, with settings that depend
   on whether the round's record has either of two bosses, and frees it in earlier states. */
void arena_camera_volume_update(ArenaCameraControllerView *controller) {
    ArenaCameraVolumeVars *pvars;
    ArenaRoundBossFlags *wave;

    pvars = controller->f68;
    if (controller->f20 >= 2) {
        if (pvars->camera_volume == 0) {
            pvars->camera_volume = camera_volume_add(0, 5);
        } else {
            wave = (ArenaRoundBossFlags *)(arena_challenge_table[pvars->challenge].f4 + pvars->round * 12);
            if (wave->f9 != 0) {
                pvars->camera_volume->x = 8.0f;
                pvars->camera_volume->y = 4.0f;
                pvars->camera_volume->z = 3.0f;
            } else if (wave->fA != 0) {
                pvars->camera_volume->x = 8.0f;
                pvars->camera_volume->y = 6.0f;
                pvars->camera_volume->z = 3.0f;
            } else {
                pvars->camera_volume->x = 8.0f;
                pvars->camera_volume->y = 4.0f;
                pvars->camera_volume->z = 1.0f;
            }
        }
    } else {
        if (pvars->camera_volume != 0) {
            camera_volume_remove(0, pvars->camera_volume);
            pvars->camera_volume = 0;
        }
    }
}
/* localdecomp:end func_L07_003303B0 */

/* localdecomp:start func_L07_003304C0 */
extern u8 hero[];
extern s32 level_current_impact_fx;
extern u8 annihilation_alt_scale_flag[];
extern f32 hero_teleport_particle_count_mp;
extern f32 arena_announcer_level_scales[];
typedef struct {
    u8 pad[0xC0];
    f32 damage_since_line, recent_damage;
    s32 kills_since_line;
    f32 recent_kills;
    s16 big_total_cooldown,damage_cooldown,streak_cooldown,hurt_cooldown,idle_cooldown;
    u8 pda[5];
    u8 previous_health;
} ArenaAnnouncerVars;
typedef struct { u8 pad[0x25C4]; s32 state; u8 p[0x2850-0x25C8]; s32 health; } ArenaAnnouncerHeroView;
/* Drives the announcer during a round: comments on kill streaks, heavy damage and many kills
   since the last comment, reacts when the hero loses health and fills long silences. Each kind
   of line has its own cooldown of 2000 to 3000 frames, and the recent kill and damage totals
   decay each frame. */
void arena_announcer_update(u8 *controller) {
    extern s32 arena_get_mode(void);
    extern f32 annihilation_mode_scale(s32);
    extern s32 challenge_mode_active(void);
    extern void arena_announce_kill_streak(void *);
    extern void arena_announce_heavy_damage(void *);
    extern void arena_announce_big_total(void *);
    extern void arena_announce_hero_hurt(void *);
    extern s32 arena_announce_idle(void *);
    extern s32 sound_stream_queue_idle_frames(void);
    extern s32 rand_below(s32);
    extern s32 timer_tick_short(void *);
    ArenaAnnouncerVars *pvars = *(ArenaAnnouncerVars **)(controller + 0x68);
    f32 difficulty_scale;
    if ((u32)(controller[0x20]-4) >= 4) return;
    if ((*(ArenaAnnouncerHeroView *)hero).state == 116) return;
    difficulty_scale=annihilation_mode_scale(arena_get_mode());
    if (challenge_mode_active()) {
        f32 level_scale;
        if (level_current_impact_fx == 7 && annihilation_alt_scale_flag[0]) level_scale=hero_teleport_particle_count_mp;
        else level_scale=arena_announcer_level_scales[level_current_impact_fx];
        difficulty_scale*=level_scale;
    }
    if (!pvars->streak_cooldown && pvars->recent_kills > 3.0f) {
        arena_announce_kill_streak(controller);
        pvars->streak_cooldown=rand_below(1000)+2000;
        pvars->recent_kills=0.0f;
    }
    if (!pvars->damage_cooldown && pvars->recent_damage > difficulty_scale*20.0f) {
        arena_announce_heavy_damage(controller);
        pvars->damage_cooldown=rand_below(1000)+2000;
        pvars->recent_damage=0.0f;
    }
    if (!pvars->big_total_cooldown && ((f32)pvars->kills_since_line > 10.0f || pvars->damage_since_line > difficulty_scale*40.0f)) {
        arena_announce_big_total(controller);
        pvars->big_total_cooldown=rand_below(1000)+2000;
        pvars->kills_since_line=0;
        pvars->damage_since_line=0.0f;
    }
    {
        s32 hurt = (*(ArenaAnnouncerHeroView *)hero).health < pvars->previous_health;
        pvars->previous_health=(u8)(*(ArenaAnnouncerHeroView *)hero).health;
        if (!pvars->hurt_cooldown && hurt) {
            arena_announce_hero_hurt(controller);
            pvars->hurt_cooldown=rand_below(1000)+2000;
        }
    }
    if (!pvars->idle_cooldown && sound_stream_queue_idle_frames() >= 750 && arena_announce_idle(controller)) {
        pvars->idle_cooldown=rand_below(1000)+2000;
    }
    pvars->recent_kills *= 0.88f;
    pvars->recent_damage *= 0.88f;
    timer_tick_short(&pvars->streak_cooldown);
    timer_tick_short(&pvars->damage_cooldown);
    timer_tick_short(&pvars->big_total_cooldown);
    timer_tick_short(&pvars->hurt_cooldown);
    timer_tick_short(&pvars->idle_cooldown);
}
/* localdecomp:end func_L07_003304C0 */

/* localdecomp:start func_L07_00330748 */
extern u8 hero[];
extern s32 hero_max_health[];
extern void arena_reset(void *);
extern s32 arena_round_has_boss(s32, s32);
extern s32 rand_below(s32);
extern void moby_set_triggered(void *, s32);
extern void moby_set_state(void *, s32, s32);

/* Starts a challenge: sets round 0, resets the arena, refills the hero's health, clears the kill
   and damage counters, keeps only the record of which opening idle lines have been said and puts
   the controller in state 2. */
void arena_challenge_start(u8 *controller, s32 challenge) {
    u8 *pvars;
    u8 *ratchet;

    pvars = *(u8 **)(controller + 0x68);
    pvars[0x9F] = 0;
    pvars[0x9E] = challenge;
    arena_reset(controller);
    pvars[0xA8] = 4;
    pvars[0xAA] = arena_round_has_boss(pvars[0x9E], pvars[0x9F]);
    ratchet = hero;
    *(s32 *)(ratchet + 0x2850) = hero_max_health[0];
    pvars[0xDE] = ratchet[0x2850];
    pvars[0xDF] = ratchet[0x2850];
    *(s32 *)(pvars + 0xC0) = 0;
    *(s32 *)(pvars + 0xC4) = 0;
    *(s32 *)(pvars + 0xC8) = 0;
    *(s32 *)(pvars + 0xCC) = 0;
    *(s16 *)(pvars + 0xD4) = 0;
    *(s16 *)(pvars + 0xD2) = 0;
    *(s16 *)(pvars + 0xD0) = 0;
    *(s16 *)(pvars + 0xD6) = 0;
    *(s16 *)(pvars + 0xD8) = rand_below(0x3E8) + 0x7D0;
    if (*(s32 *)(pvars + 0xE0) & 1) {
        *(s32 *)(pvars + 0xE0) = 3;
    } else {
        *(s32 *)(pvars + 0xE0) = 0;
    }
    moby_set_triggered(controller, 0);
    moby_set_state(controller, 2, -1);
}
/* localdecomp:end func_L07_00330748 */

/* localdecomp:start func_L07_00330828 */
typedef struct {
    u8 pad0[0x84];
    u16 f84;
    u8 pad1[0x8A - 0x86];
    u16 f8A;
    u8 pad2[0xF0 - 0x8C];
} ArenaForcedWeaponRow;

extern void arena_hud_create(u8 *);
extern s32 arena_objective_get(s32, s32);
extern void arena_round_setup(u8 *);
extern void arena_roulette_order_reset(u8 *);
extern s32 arena_roulette_next_weapon(u8 *);
extern void arena_shuffle_bytes(u8 *, s32);
extern void hero_item_request(s32);
extern void moby_play_sound(s32, s32, u8 *);
extern void moby_set_state(void *, s32, s32);

extern ArenaForcedWeaponRow annihilation_item_table[];
extern u8 item_weapon_rows[];
extern s32 item_ammo[];

/* Begins play after the introduction: creates the challenge HUD, sets up round 0, requests and
   refills a forced weapon (or shuffles the weapon order for roulette and per-round rules), plays
   the opening sounds and enters state 4. */
void arena_challenge_begin(u8 *controller) {
    s32 use_roulette = 0;
    u8 *pvars = *(u8 **)(controller + 0x68);
    u8 *objective;
    ArenaForcedWeaponRow *weapon_row;

    arena_hud_create(controller);
    objective = (u8 *)arena_objective_get(pvars[0x9E], -1);
    if (objective == 0) {
        use_roulette = 1;
        objective = (u8 *)arena_objective_get(pvars[0x9E], pvars[0x9F]);
        pvars[0x9F] = 0xFF;
        arena_round_setup(controller);
    } else {
        pvars[0x9F] = 0xFF;
        arena_round_setup(controller);
    }
    if (objective[3] != 0) {
        use_roulette = 1;
    } else {
        if (*(s32 *)(objective + 8) != -1) {
            hero_item_request(*(s32 *)(objective + 8));
            weapon_row = &annihilation_item_table[item_weapon_rows[*(s32 *)(objective + 8)]];
            if (weapon_row->f84 != 0)
                item_ammo[*(s32 *)(objective + 8)] = weapon_row->f8A;
        }
    }
    if (use_roulette) {
        arena_roulette_order_reset(controller);
        arena_shuffle_bytes(pvars + 0x80, 0x10);
        pvars[0xB1] = 0xFF;
        arena_roulette_next_weapon(controller);
        arena_roulette_next_weapon(controller);
    }
    moby_play_sound(0, 4, controller);
    moby_play_sound(1, 4, controller);
    moby_play_sound(2, 4, controller);
    moby_set_state(controller, 4, -1);
}
/* localdecomp:end func_L07_00330828 */

/* localdecomp:start func_L07_003309A0 */
extern u8 *annihilation_cuboids;
extern s32 held_item[];
extern s32 arena_objective_get(s32, s32);
extern s32 arena_challenge_seen(s32);
extern void arena_challenge_mark_seen(s32);
extern void arena_announce_rules_repeat(u8 *);
extern void arena_announce_rules_first_time(u8 *);
extern void arena_challenge_begin(u8 *);
extern void hero_teleport(void *, void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void hud_bolts_resume(void);
extern s32 hud_health_resume(void);
extern void hud_weapon_resume(void);
extern void camera_flythrough_reset(s32);
extern void camera_flythrough_start(s32);

/* Set up while the screen is faded: teleports the hero to the challenge's starting cuboid and
   announces the rules. On a boss challenge or one already seen it enters state 3; otherwise it
   marks it seen, begins play and starts the path camera flythrough. */
void arena_challenge_intro(u8 *controller) {
    u8 *pvars = *(u8 **)(controller + 0x68);
    u8 *cuboid;
    s32 *objective;

    cuboid = annihilation_cuboids + (*(s32 *)(pvars + 0xA0) << 7);
    hero_teleport(cuboid + 0x30, cuboid + 0x70, 0x74, 1);
    objective = (s32 *)arena_objective_get(pvars[0x9E], pvars[0x9F]);
    if (objective[2] != -1 && held_item[0] != objective[2]) {
        hero_item_request(9);
    }
    if (pvars[0xAA] != 0 || arena_challenge_seen(pvars[0x9E]) != 0) {
        arena_announce_rules_repeat(controller);
        moby_set_state(controller, 3, -1);
    } else {
        arena_announce_rules_first_time(controller);
        hud_bolts_resume();
        hud_health_resume();
        hud_weapon_resume();
        arena_challenge_mark_seen(pvars[0x9E]);
        arena_challenge_begin(controller);
        camera_flythrough_reset(*(s32 *)(pvars + 0x74));
        camera_flythrough_start(*(s32 *)(pvars + 0x74));
    }
}
/* localdecomp:end func_L07_003309A0 */

/* localdecomp:start func_L07_00330AA0 */
extern u8 arena_stashed_item_ammo[];
extern u8 D_00142CB6[];
__asm__(".extern D_L07_001DCE78, 4");
extern s32 arena_group_token_limits;
/* Advances to the next round. When the challenge has per-round rules, or at the first round, it
   builds the new rule icons (time limit, no damage, forced weapon, health drain, roulette),
   marks the changed ones to blink and announces them. It also starts or ends health draining and
   roulette, sets the enemy group token limits and picks the music. */
void arena_round_setup(u8 *controller) {
    extern s32 gui_element_set_colour(s32, u32);
    extern s32 arena_objective_get(s32, s32);
    extern void message_show(s32, s32, s32);
    extern s32 gui_element_set_sprite(s32, s32);
    extern void shield_charger_clear(void);
    extern void hud_health_show(s32, s32);
    extern void arena_roulette_ammo_save(u8 *);
    extern void arena_roulette_ammo_restore(s32);
    extern void sound_stream_queue_add(s32, u8 *, s32, s32);
    extern s32 rand_below(s32);
    extern void segment_gauge_set(s32);
    extern void arena_tracked_mobys_clear(u8 *);
    extern s32 arena_round_has_boss(s32, s32);
    extern void arena_item_machines_set_status(u8 *, s32);
    extern void music_request_track(s32, s32);
    extern void arena_hud_text_update(u8 *);
    u8 *pvars = *(u8 **)(controller + 0x68);
    u8 *previous;
    u8 *objective;
    s32 rule_count;
    s32 i;
    s16 *token_limits;
    u16 *src;
    if (arena_challenge_table[pvars[0x9E]].pad1[4] || pvars[0x9F] == 255) {
        pvars[0xBE] = 0;
        i = 0;
        token_limits = (s16 *)(pvars + 0x90);
        for (; i < 8; i++) gui_element_set_colour(0x150008 + i, 0x8066CCFF);
        rule_count = 0;
        *(s32 *)(pvars + 0xB8) = 0;
        previous = 0;
        if (pvars[0x9F] != 255) previous = (u8 *)arena_objective_get(pvars[0x9E], pvars[0x9F]);
        pvars[0x9F]++;
        objective = (u8 *)arena_objective_get(pvars[0x9E], pvars[0x9F]);
        *(s16 *)(pvars + 0xA4) = -1;
        if (*(s32 *)(objective + 4) != -1) *(s16 *)(pvars + 0xA4) = (*(s32 *)(objective + 4) * 5 + 2) / 6;
        if (*(s16 *)(pvars + 0xA4) != -1) {
            message_show(0x125E, -1, 0);
            rule_count = 1;
            gui_element_set_sprite(0x150008, 0xEC5A);
            pvars[0xBE] |= 1;
        }
        if (objective[0] == 0) {
            if (item_ammo[22]) {
                arena_stashed_item_ammo[0] = ((u8 *)item_ammo)[0x58] + 1;
                item_ammo[22] = 0;
            }
            shield_charger_clear();
            gui_element_set_sprite(0x150008 + rule_count, 0xEC56);
            if (previous == 0 || previous[0] != 0) pvars[0xBE] |= 1 << rule_count;
            rule_count++;
        }
        if (*(s32 *)(objective + 8) != -1) {
            if (D_00142CB6[0]) {
                if (item_ammo[22]) {
                    arena_stashed_item_ammo[0] = ((u8 *)item_ammo)[0x58] + 1;
                    item_ammo[22] = 0;
                }
                shield_charger_clear();
            }
            gui_element_set_sprite(0x150008 + rule_count, 0xEC58);
            if (previous == 0 || *(s32 *)(previous + 8) != *(s32 *)(objective + 8)) pvars[0xBE] |= 1 << rule_count;
            rule_count++;
        }
        if (objective[2]) {
            gui_element_set_sprite(0x150008 + rule_count, 0xEC57);
            if (previous == 0 || previous[2] == 0) {
                pvars[0xAB] = 0;
                *(s32 *)(pvars + 0xAC) = 0;
                message_show(0x125F, -1, 0);
                pvars[0xBE] |= 1 << rule_count;
            }
            rule_count++;
        }
        if (previous != 0 && previous[2] != 0 && objective[2] == 0) {
            s32 refund = pvars[0xDC];
            s32 drained = pvars[0xAB];
            pvars[0xDD] = 3;
            pvars[0xDC] = refund + drained;
            hud_health_show(30, drained);
        }
        if (objective[3]) {
            if (previous == 0 || previous[3] == 0) {
                {
                    u8 *ratchet = hero;
                    if (*(s32 *)(ratchet + 0x234) >= 3) *(s32 *)(ratchet + 0x234) = 2;
                }
                arena_roulette_ammo_save(controller);
                message_show(0x1260, -1, 0);
            }
        } else arena_roulette_ammo_restore((s32)controller);
        if (pvars[0xBE]) *(s16 *)(pvars + 0xBC) = 200;
        if (pvars[0x9F]) {
            if (pvars[0xBE]) sound_stream_queue_add(59, controller, 0, 100);
            else if (rand_below(15) == 0) sound_stream_queue_add(42, controller, 0, 100);
        }
        segment_gauge_set(rule_count);
    } else {
        pvars[0x9F]++;
        if (rand_below(15) == 0) sound_stream_queue_add(42, controller, 0, 100);
    }
    token_limits = (s16 *)(pvars + 0x90);
    arena_tracked_mobys_clear(controller);
    pvars[0xAA] = arena_round_has_boss(pvars[0x9E], pvars[0x9F]);
    if (pvars[0xAA]) {
        {
                    u8 *ratchet = hero;
                    if (*(s32 *)(ratchet + 0x234) >= 3) *(s32 *)(ratchet + 0x234) = 2;
                }
        arena_item_machines_set_status(controller, 1);
        music_request_track(*(s32 *)(pvars + 0xE8), -1);
    } else music_request_track(*(s32 *)(pvars + 0xE4), -1);
    {
        s32 j;
        for (j = 0; j < 7; j++) token_limits[j] = ((u16 *)&arena_group_token_limits)[j * 2];
    }
    arena_hud_text_update(controller);
}
/* localdecomp:end func_L07_00330AA0 */

/* localdecomp:start func_L07_00330F30 */
extern u8 story_flags[];
extern u8 hero_item_locked[];
extern s32 item_ammo_22[];
extern void font_color_codes_on_level(void);
extern void moby_set_state(void *, s32, s32);
/* Ends the challenge: unlocks the weapon, restores item 22's stashed ammo, sets `font_colour_codes_enabled_level`
   and puts the controller in state 8. */
void arena_challenge_end(u8 *controller) {
    hero_item_locked[0] = 0;
    if (story_flags[0xE3] != 0) {
        item_ammo_22[0] = story_flags[0xE3] - 1;
        story_flags[0xE3] = 0;
    }
    font_color_codes_on_level();
    moby_set_state(controller, 8, -1);
}
/* localdecomp:end func_L07_00330F30 */

/* localdecomp:start func_L07_00330F98 */
extern void arena_roulette_ammo_restore(s32);
extern void class_sounds_stop(s32, s32);
extern void weapon_objects_end(s32, void (*)(void));
extern void arena_leftover_remove(void);
extern s32 D_L07_001D7B20;

/* Cleans up after a challenge: restores roulette ammo, stops the arena's class sounds, removes
   weapon devices and leftover attack mobys and resets the arena. */
void arena_challenge_cleanup(s32 controller) {
    void (*fallback)(void);

    arena_roulette_ammo_restore(controller);
    class_sounds_stop(0, controller);
    class_sounds_stop(1, controller);
    class_sounds_stop(2, controller);
    fallback = arena_leftover_remove;
    D_L07_001D7B20 = -1;
    weapon_objects_end(0, fallback);
    arena_reset(controller);
}
/* localdecomp:end func_L07_00330F98 */

/* localdecomp:start func_L07_00331008 */
typedef struct {
    u8 p00[0x1C];
    u8 f1C;
    u8 f1D;
} EnemyTokenBlock;

typedef struct {
    s16 arr[1];
} ArenaTokenCounts;

extern s32 *enemy_group_block(void *);
extern void arena_group_token_give_back(u8 *, void *);
extern s32 hero_state[];

/* Tries to give a member an attack token from its group's count (-1 is unlimited). Returns 1 if
   it holds one or is in token state 3, 0 if none is left. While the hero is in state 0x74 it
   takes the token back instead and returns 0. */
s32 enemy_group_token_take(u8 *controller, void *member) {
    EnemyTokenBlock *block;
    ArenaTokenCounts *limits;
    s32 pvars;
    s16 tokens;

    pvars = *(s32 *)(controller + 0x68);
    block = (EnemyTokenBlock *)enemy_group_block(member);
    if (block->f1C == 3) {
        return 1;
    }
    if (hero_state[0] == 0x74) {
        if (block->f1C == 1) {
            arena_group_token_give_back(controller, member);
        }
        return 0;
    }
    if (block->f1C == 1) {
        return 1;
    }
    limits = (ArenaTokenCounts *)(pvars + 0x90);
    tokens = limits->arr[block->f1D];
    if (tokens == -1) {
        block->f1C = 1;
        return 1;
    }
    if (tokens > 0) {
        block->f1C = 1;
        limits->arr[block->f1D] -= 1;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L07_00331008 */

/* localdecomp:start func_L07_003310E8 */
extern s32 *enemy_group_block(void *);

/* Takes back a member's attack token, returning it to the group's count if it held one, and
   clears its token state. */
void arena_group_token_give_back(u8 *controller, void *member) {
    s32 *block = enemy_group_block(member);

    if (*(u8 *)((u8 *)block + 0x1C) == 1) {
        s16 *limits = (s16 *)(*(s32 *)(controller + 0x68) + 0x90);
        s16 *tokens = limits + *(u8 *)((u8 *)block + 0x1D);

        if (*tokens != -1) {
            *tokens += 1;
        }
    }
    *(u8 *)((u8 *)block + 0x1C) = 0;
}
/* localdecomp:end func_L07_003310E8 */

/* localdecomp:start func_L07_00331158 */
extern s32 *enemy_group_block(void *);
extern void arena_group_token_give_back(u8 *, void *);
extern u8 *moby_target_info(u8 *);
extern u8 *moby_damage_record(u8 *);
extern s32 enemy_infection_update(void *, void *, s32);
extern void enemy_roster_add(void *, s32);
extern void arena_enemy_retarget(void *, u8 *, u8 *, s32, u8);

/* Per-frame targeting of an arena enemy: updates infection and, from moby state 5 on, puts it on
   the enemy roster and retargets it, with token state 3 and another team while infected. Below
   state 5 it gives up its token and target. */
void arena_enemy_targeting_update(u8 *moby) {
    u8 *target_info;
    u8 *damage;
    u8 *block;

    target_info = moby_target_info(moby);
    damage = moby_damage_record(moby);
    block = (u8 *)enemy_group_block(moby);
    enemy_infection_update(moby, damage, 0);
    if (moby[0x20] < 5) {
        if (block[0x1C] == 1) {
            arena_group_token_give_back(*(u8 **)block, moby);
        }
        block[0x1C] = 0;
        *(s16 *)(target_info + 0x14) = 0;
    } else {
        if (damage[0x2F] != 0) {
            u8 had_token = 0;

            if (block[0x1C] == 1) {
                had_token = 1;
                arena_group_token_give_back(*(u8 **)block, moby);
            }
            block[0x1C] = 3;
            enemy_roster_add(moby, 5);
            arena_enemy_retarget(moby, target_info, block, 3, had_token);
        } else {
            if (block[0x1C] != 1) {
                block[0x1C] = 2;
            }
            enemy_roster_add(moby, 3);
            arena_enemy_retarget(moby, target_info, block, 1, 0);
        }
    }
}
/* localdecomp:end func_L07_00331158 */

/* localdecomp:start func_L07_00331288 */
extern void arena_group_share_tokens(s32, s32);

/* Shares out attack tokens for enemy groups 0, 1, 2 and 5. */
void arena_share_all_group_tokens(s32 controller)
{
    s32 i;

    for (i = 0; i < 6; i++) {
        if (i < 3 || i > 4) {
            arena_group_share_tokens(controller, i);
        }
    }
}
/* localdecomp:end func_L07_00331288 */

/* localdecomp:start func_L07_003312E8 */
typedef struct { u8 pad[0x1C]; s32 groups[7]; u8 gap[0x58]; s16 limits[7]; } ArenaTokenShareVars;
extern u16 *annihilation_group_members[];
extern s32 annihilation_last_group_id;
extern u8 *annihilation_moby_base_003312E8;
extern u8 hero_position_003312E8[];
extern s32 *enemy_group_block(void *);
extern void arena_group_token_give_back(u8 *, void *);
extern s32 enemy_group_token_take(u8 *, void *);
extern f32 vec_distance_xy(void *, void *);
/* Hands attack tokens of one enemy group to the member nearest the hero that is in moby state 6
   or higher, taking the token from the farthest holder when none is free. */
void arena_group_share_tokens(s32 controller, s32 group) {
    ArenaTokenShareVars *pvars = *(ArenaTokenShareVars **)((u8 *)controller + 0x68);
    s32 limited = 0;
    s32 none_free = 1;
    u8 *farthest_holder = 0, *nearest = 0;
    f32 farthest_distance = -1.0f, nearest_distance = 10000000.0f;
    u16 *p;
    if (pvars->limits[group] != -1) limited = none_free;
    if (pvars->limits[group] > 0) none_free = 0;
    for (p = annihilation_group_members[pvars->groups[group]];
         (pvars->groups[group] & 255) != 255 && pvars->groups[group] <= annihilation_last_group_id && p;
         p++) {
        u8 *moby;
        u8 *block;
        f32 distance;
        if (((s16 *)p)[-1] < 0 && p != annihilation_group_members[pvars->groups[group]]) break;
        moby = annihilation_moby_base_003312E8 + ((*p & 0x7FFF) << 8);
        if (!moby) break;
        block = (u8 *)enemy_group_block(moby);
        if (moby[0x20] >= 6 && block[0x1D] == group && limited) {
            s32 state = block[0x1C];
            if (state == 3) continue;
            distance = vec_distance_xy(moby + 0x10, hero_position_003312E8);
            if (distance < nearest_distance) { nearest = moby; nearest_distance = distance; }
            if (none_free && block[0x1C] == 1 && distance > farthest_distance) {
                farthest_holder = moby; farthest_distance = distance;
            }
        }
    }
    if (nearest && ((u8 *)enemy_group_block(nearest))[0x1C] != 1) {
        if (farthest_holder) arena_group_token_give_back((u8 *)controller, farthest_holder);
        enemy_group_token_take((u8 *)controller, nearest);
    }
}
/* localdecomp:end func_L07_003312E8 */
