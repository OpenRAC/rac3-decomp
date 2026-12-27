#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "names/variants/levels/07_annihilation_nation/gameplay/arena_controller_update.h"
#include "pvars/annihilation_nation.h"
#include "structs/annihilation_nation_records.h"
#include "structs/enemy.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L07_0032F598 */
extern u8 arena_challenge_table_0032F598[];
extern f32 annihilation_screen_fade;
extern f32 hero_position[];
extern struct Hero hero;
extern s32 annihilation_moby_base;
extern u16 D_001A7466[];
extern f32 pickup_radius[];


/* Update of the Annihilation Nation challenge controller. States: 2 and 3 fade the screen out
   and back in around the round setup, 4 sets up the round's obstacles, items and enemies, 5
   waits for them to arrive, 6 waits until the enemies are dead, 7 starts the next round or ends
   the challenge, and 8 waits to be triggered before cleaning up and returning to state 1. */
void arena_controller_update(struct Moby *moby) {
    extern void arena_controller_init(struct Moby *);
    extern void arena_challenge_rules_update(struct Moby *);
    extern void level_chunk_load(s32,s32);
    extern void arena_challenge_intro(struct Moby *);
    extern void hud_bolts_resume(void);
    extern s32 hud_health_resume(void);
    extern void hud_weapon_resume(void);
    extern void hero_change_state(s32,s32);
    extern void arena_challenge_begin(struct Moby *);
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
    extern void arena_round_setup(struct Moby *);
    extern void arena_announce_win(u8 *);
    extern void arena_challenge_end(u8 *);
    extern s32 moby_is_triggered(u8 *);
    extern void arena_challenge_cleanup(s32);
    struct ArenaVars *pvars;
    f32 distance, angle;
    s32 sector, index;
    if (!moby->state) arena_controller_init(moby);
    arena_challenge_rules_update(moby);
    pvars=moby->pvar;
    switch(moby->state) {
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
        arena_obstacles_set_for_round((u8 *)moby);arena_items_dispense((u8 *)moby);arena_wave_spawn((u8 *)moby);arena_boss_spawn((u8 *)moby);
        moby_set_state(moby,5,-1);
        break;
    case 5:
        if (++moby->state_time>=31) { arena_share_all_group_tokens((s32)moby);moby->state_time=0; }
        distance=vec_distance_squared(hero_position,(u8 *)moby+0x10);
        if (distance>576.0f && distance<615.0399780273438f) {
            struct Hero *ratchet=(struct Hero *)((u8 *)hero_position-0x80);
            angle=fast_atan2(ratchet->pos.x-moby->position.x,ratchet->pos.y-moby->position.y);
            /* Near the arena's edge the hero's bearing is split into eight sectors; two opposite
               ones have no spawner. */
            sector=((s32)(angle_to_positive(angle_add(angle,0.39269909262657166f))/0.39269909262657166f))>>1;
            if ((sector&3)!=2) {
                if (sector<7) index=sector-(sector>=3);
                else index=sector-2;
                if (enemy_spawner_is_open((void *)(annihilation_moby_base+(*(s32 *)((s32)pvars+(index<<2))<<8)))) {
                    if(angle_between(angle,(f32)sector*0.785398006439209f)<0.12217304855585098f) D_001A7466[0]=pvars->unk_7C;
                }
            }
        }
        if(arena_obstacles_unsettled((u8 *)moby)) break;
        if(arena_spawners_busy((u8 *)moby)) break;
        moby_set_state(moby,6,-1);
        break;
    case 6:
        if (++moby->state_time>=31) { arena_share_all_group_tokens((s32)moby);moby->state_time=0; }
        if(arena_enemies_alive((u8 *)moby)) break;
        moby_set_state(moby,7,-1);
        break;
    case 7:
        if(pvars->index<((ArenaChallengeTableEntry *)arena_challenge_table_0032F598)[pvars->mode].unk_00-1) {
            arena_round_setup(moby);
            moby_set_state(moby,4,-1);
        } else {
            if(!pvars->unk_AA) arena_announce_win((u8 *)moby);
            pvars->result=0;
            arena_challenge_end((u8 *)moby);
        }
        break;
    case 8:
        pickup_radius[0]=200.0f;
        if(moby_is_triggered((u8 *)moby)) {
            arena_challenge_cleanup((s32)moby);
            moby_set_state(moby,1,-1);
        }
        break;
    }
}
/* localdecomp:end func_L07_0032F598 */

/* localdecomp:start func_L07_0032F988 */
typedef struct {
    /* 0x00 */ s32 spawners[7];
    /* 0x1C */ s32 groups[7];
    /* 0x38 */ s32 lone_enemies[3];
    /* 0x44 */ s32 obstacle_groups[3];
    /* 0x50 */ s32 item_machines[8];
    /* 0x70 */ void *data;
    /* 0x74 */ u8 gap74[0x4B];
    /* 0xBF */ u8 ammo_saved;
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
extern void arena_obstacles_collision_off(struct Moby *);
extern void moby_set_state(void *, s32, s32);
/* Initializes the challenge controller: links the enemies, obstacles and spawners in its groups
   to itself and raises their update and draw distances to 150, restores ammo left over from a
   weapon roulette round, puts back item 22's stashed ammo and enters state 1. */
void arena_controller_init(struct Moby *controller) {
    ArenaGroupVars *pvars = controller->pvar;
    s32 i, k, j, m, d;
    for (i = 0; i < 7; i++) {
        if (i != 3 && i != 4) {
            u16 *member;
            for (member = annihilation_group_members[pvars->groups[i]];
                 (pvars->groups[i] & 0xFF) != 0xFF && pvars->groups[i] <= annihilation_last_group_id && member &&
                 ((s16)member[-1] >= 0 || member == annihilation_group_members[pvars->groups[i]]); member++) {
                struct Moby *moby = (u8 *)annihilation_moby_base + ((*member & 0x7FFF) << 8);
                if (!moby) break;
                moby->draw_dist = 150;
                moby->update_dist = 150;
                *(u8 **)enemy_group_block(moby) = controller;
                if (i == 2 || i == 5 || i == 6) moby->lod_dist = 0;
            }
        }
    }
    for (k = 0; k < 3; k++) {
        struct Moby *moby = (u8 *)annihilation_moby_base + (pvars->lone_enemies[k] << 8);
        moby->draw_dist = 150;
        moby->update_dist = 150;
        *(u8 **)enemy_group_block(moby) = controller;
    }
    for (j = 0; j < 3; j++) {
        u16 *member;
        for (member = annihilation_group_members[pvars->obstacle_groups[j]];
             (pvars->obstacle_groups[j] & 0xFF) != 0xFF && pvars->obstacle_groups[j] <= annihilation_last_group_id && member &&
             ((s16)member[-1] >= 0 || member == annihilation_group_members[pvars->obstacle_groups[j]]); member++) {
            struct Moby *moby = (u8 *)annihilation_moby_base + ((*member & 0x7FFF) << 8);
            if (!moby) break;
            moby->draw_dist = 150;
            moby->update_dist = 150;
            *(u8 **)arena_obstacle_block(moby) = controller;
        }
    }
    for (m = 0; m < 6; m++) {
        struct Moby *moby = (u8 *)annihilation_moby_base + (pvars->spawners[m] << 8);
        moby->draw_dist = 150;
        moby->update_dist = 150;
        *(u8 **)arena_spawner_block(moby) = controller;
    }
    {
        struct Moby *moby = (u8 *)annihilation_moby_base + (pvars->spawners[6] << 8);
        moby->draw_dist = 150;
        moby->update_dist = 150;
        *(u8 **)arena_spawner_block(moby) = controller;
    }
    for (d = 0; d < 8; d++) {
        struct Moby *moby = (u8 *)annihilation_moby_base + (pvars->item_machines[d] << 8);
        moby->draw_dist = 150;
        moby->update_dist = 150;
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
    controller->mode_flags |= 1;
    moby_set_state(controller, 1, -1);
}
/* localdecomp:end func_L07_0032F988 */

/* localdecomp:start func_L07_0032FDC8 */
typedef struct {
    /* 0x00 */ u8 damage_allowed;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 health_drain;
    /* 0x03 */ u8 weapon_roulette;
    /* 0x04 */ s32 time_limit;
    /* 0x08 */ s32 weapon;
} ArenaObjective;
extern struct ArenaRouletteWeapons arena_roulette_weapons[];
extern struct Hero hero_0032FDC8;
extern s32 hero_max_health[];
extern s32 item_ammo[];
__asm__(".extern D_L07_001DD104, 1");
extern s32 play_time_ticks;
extern s32 D_L07_001D7B20;
extern s32 D_L07_001DF518;
extern void arena_camera_volume_update_0032FDC8(u8 *);
extern s32 arena_objective_get(s32, s32);
extern void arena_challenge_end(u8 *);
extern void moby_play_sound(s32, s32, u8 *);
extern void arena_hud_text_update(struct Moby *);
extern s32 timer_tick_short(void *);
extern s32 sound_stream_queue_add_0032FDC8(s32, u8 *, s32, s32);
extern s32 rand_below(s32);
extern void hud_health_show_0032FDC8(s32);
extern f32 angle_add(f32, f32);
extern f32 fast_cos(f32);
extern s32 colour_lerp(u32, u32, f32);
extern s32 gui_element_set_colour(s32, u32);
extern s32 timer_tick_byte(u8 *);
extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void arena_roulette_hud_update(u8 *);
extern s32 arena_roulette_next_weapon(u8 *);
extern void arena_announce_weapon_change(u8 *, s32);
extern void hero_item_request(s32);
extern s32 arena_weapon_exhausted(u8 *, s32);
extern void arena_announcer_update(struct Moby *);
/* Applies the current objective's rules each frame while a round runs (states 4 to 7): the time
   limit, draining health, blinking the new rule icons, the gradual health refund, weapon
   roulette or a forced weapon, and the no-damage rule. A broken rule records why in pvars and
   ends the challenge. */
void arena_challenge_rules_update(struct Moby *controller) {
    struct ArenaVars *pvars = controller->pvar;
    ArenaObjective *objective;
    arena_camera_volume_update_0032FDC8(controller);
    if ((u32)(controller->state - 4) >= 4) return;
    objective = (ArenaObjective *)arena_objective_get(pvars->mode, pvars->index);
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
            if (timer_tick_short(pvars->unk_BC)) pvars->new_rule_mask = 0;
        }
        if (pvars->refund_left && timer_tick_byte(&pvars->refund_timer)) {
            if (hero_0032FDC8.health < hero_max_health[0]) hero_0032FDC8.health++;
            pvars->refund_timer = 3;
            pvars->refund_left--;
            hud_health_show_0032FDC8(30);
        }
    }
    if (objective->weapon_roulette) {
        s32 weapon, low_ammo_count, shots_left;
        s32 *ammo_counts;
        struct ArenaRouletteWeapons *roulette_row;
        message_slot_show(0, 5, 0, 1, 0, 0, 0);
        arena_roulette_hud_update(controller);
        roulette_row = &arena_roulette_weapons[pvars->current];
        weapon = roulette_row->idx;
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
        if (!hero_0032FDC8.item_slots[0].moby || hero_0032FDC8.item_slots[0].item != weapon) {
            hero_0032FDC8.unk_28C9 = 0;
            hero_0032FDC8.unk_28CA[0] = 1;
            hero_item_request(weapon);
        } else {
            hero_0032FDC8.unk_28C9 = 1;
        }
    } else if (objective->weapon != -1) {
        message_slot_show(0, 5, 0, 1, 0, 0, 0);
        if (!hero_0032FDC8.item_slots[0].moby || hero_0032FDC8.item_slots[0].item != objective->weapon) {
            hero_0032FDC8.unk_28C9 = 0;
            hero_item_request(objective->weapon);
        } else {
            hero_0032FDC8.unk_28C9 = 1;
        }
        if (arena_weapon_exhausted(controller, objective->weapon)) {
            pvars->result = 2;
            arena_challenge_end(controller);
        }
    } else {
        hero_0032FDC8.unk_28C9 = 0;
    }
    if (!objective->damage_allowed) {
        if (pvars->highest_health < hero_0032FDC8.health) pvars->highest_health = hero_0032FDC8.health;
        if (hero_0032FDC8.health < pvars->highest_health) {
            pvars->result = 3;
            arena_challenge_end(controller);
        }
    }
    arena_announcer_update(controller);
    D_L07_001D7B20 = pvars->mode + 10;
    D_L07_001DF518 = play_time_ticks;
}
/* localdecomp:end func_L07_0032FDC8 */

/* localdecomp:start func_L07_003303B0 */

typedef struct {
    u8 pad0[9];
    u8 unk_09;
    u8 unk_0A;
    u8 pad1[1];
} ArenaRoundBossFlags;


typedef struct {
    u8 pad0[0x70];
    Vec3f *camera_volume;
    u8 pad1[0x2A];
    u8 challenge;
    u8 round;
} ArenaCameraVolumeVars;

typedef struct {
    u8 pad0[0x20];
    u8 unk_20;
    u8 pad1[0x47];
    ArenaCameraVolumeVars *pvars;
} ArenaCameraControllerView;

extern struct ArenaChallengeTable arena_challenge_table[];
extern void *camera_volume_add(s32, s32);
extern void camera_volume_remove(s32, void *);

/* Keeps a camera volume while the controller is in state 2 or higher, with settings that depend
   on whether the round's record has either of two bosses, and frees it in earlier states. */
void arena_camera_volume_update(ArenaCameraControllerView *controller) {
    ArenaCameraVolumeVars *pvars;
    ArenaRoundBossFlags *wave;

    pvars = controller->pvars;
    if (controller->unk_20 >= 2) {
        if (pvars->camera_volume == 0) {
            pvars->camera_volume = camera_volume_add(0, 5);
        } else {
            wave = (ArenaRoundBossFlags *)(arena_challenge_table[pvars->challenge].rows + pvars->round * 12);
            if (wave->unk_09 != 0) {
                pvars->camera_volume->x = 8.0f;
                pvars->camera_volume->y = 4.0f;
                pvars->camera_volume->z = 3.0f;
            } else if (wave->unk_0A != 0) {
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
extern s32 level_current_impact_fx;
extern u8 annihilation_alt_scale_flag[];
extern f32 hero_teleport_particle_count_mp;
extern f32 arena_announcer_level_scales[];
/* Drives the announcer during a round: comments on kill streaks, heavy damage and many kills
   since the last comment, reacts when the hero loses health and fills long silences. Each kind
   of line has its own cooldown of 2000 to 3000 frames, and the recent kill and damage totals
   decay each frame. */
void arena_announcer_update(struct Moby *controller) {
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
    struct ArenaVars *pvars = controller->pvar;
    f32 difficulty_scale;
    if ((u32)(controller->state-4) >= 4) return;
    if (hero.state == 116) return;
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
        s32 hurt = hero.health < pvars->previous_health;
        pvars->previous_health=(u8)(*(struct Hero *)&hero).health;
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
extern void arena_reset(void *);
extern s32 arena_round_has_boss(s32, s32);
extern void moby_set_triggered(void *, s32);

/* Starts a challenge: sets round 0, resets the arena, refills the hero's health, clears the kill
   and damage counters, keeps only the record of which opening idle lines have been said and puts
   the controller in state 2. */
void arena_challenge_start(struct Moby *controller, s32 challenge) {
    struct ArenaChallengeL07Vars *pvars;
    struct Hero *ratchet;

    pvars = controller->pvar;
    pvars->round = 0;
    pvars->challenge = challenge;
    arena_reset(controller);
    pvars->unk_A8 = 4;
    pvars->unk_AA = arena_round_has_boss(pvars->challenge, pvars->round);
    ratchet = &hero;
    ratchet->health = hero_max_health[0];
    pvars->health = ratchet->health;
    pvars->health2 = ratchet->health;
    pvars->unk_C0 = 0;
    pvars->unk_C4 = 0;
    pvars->unk_C8 = 0;
    pvars->unk_CC = 0;
    pvars->unk_D4 = 0;
    pvars->unk_D2 = 0;
    pvars->unk_D0 = 0;
    pvars->unk_D6 = 0;
    pvars->unk_D8 = rand_below(0x3E8) + 0x7D0;
    if (pvars->unk_E0 & 1) {
        pvars->unk_E0 = 3;
    } else {
        pvars->unk_E0 = 0;
    }
    moby_set_triggered(controller, 0);
    moby_set_state(controller, 2, -1);
}
/* localdecomp:end func_L07_00330748 */

/* localdecomp:start func_L07_00330828 */

extern void arena_hud_create(u8 *);
extern void arena_round_setup(struct Moby *);
extern void arena_roulette_order_reset(u8 *);
extern void arena_shuffle_bytes(u8 *, s32);

extern struct AnnihilationItemTable annihilation_item_table[];
extern u8 item_weapon_rows[];

/* Begins play after the introduction: creates the challenge HUD, sets up round 0, requests and
   refills a forced weapon (or shuffles the weapon order for roulette and per-round rules), plays
   the opening sounds and enters state 4. */
void arena_challenge_begin(struct Moby *controller) {
    s32 use_roulette = 0;
    struct ArenaVars *pvars = controller->pvar;
    struct ArenaAnnounceRulesObjective *objective;
    struct AnnihilationItemTable *weapon_row;

    arena_hud_create(controller);
    objective = arena_objective_get(pvars->mode, -1);
    if (objective == 0) {
        use_roulette = 1;
        objective = arena_objective_get(pvars->mode, pvars->index);
        pvars->index = 0xFF;
        arena_round_setup(controller);
    } else {
        pvars->index = 0xFF;
        arena_round_setup(controller);
    }
    if (objective->unk_03 != 0) {
        use_roulette = 1;
    } else {
        if (objective->unk_08 != -1) {
            hero_item_request(objective->unk_08);
            weapon_row = &annihilation_item_table[item_weapon_rows[objective->unk_08]];
            if (weapon_row->unk_84 != 0)
                item_ammo[objective->unk_08] = weapon_row->unk_8A;
        }
    }
    if (use_roulette) {
        arena_roulette_order_reset(controller);
        arena_shuffle_bytes(&pvars->order, 0x10);
        pvars->next = 0xFF;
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
extern s32 arena_challenge_seen(s32);
extern void arena_challenge_mark_seen(s32);
extern void arena_announce_rules_repeat(u8 *);
extern void arena_announce_rules_first_time(u8 *);
extern void arena_challenge_begin(struct Moby *);
extern void hero_teleport(void *, void *, s32, s32);
extern void hud_bolts_resume(void);
extern s32 hud_health_resume(void);
extern void hud_weapon_resume(void);
extern void camera_flythrough_reset(s32);
extern void camera_flythrough_start(s32);

/* Set up while the screen is faded: teleports the hero to the challenge's starting cuboid and
   announces the rules. On a boss challenge or one already seen it enters state 3; otherwise it
   marks it seen, begins play and starts the path camera flythrough. */
void arena_challenge_intro(struct Moby *controller) {
    struct ArenaVars *pvars = controller->pvar;
    u8 *cuboid;
    s32 *objective;

    cuboid = annihilation_cuboids + (pvars->cuboid_index << 7);
    hero_teleport(cuboid + 0x30, cuboid + 0x70, 0x74, 1);
    objective = (s32 *)arena_objective_get(pvars->mode, pvars->index);
    if (objective[2] != -1 && held_item[0] != objective[2]) {
        hero_item_request(9);
    }
    if (pvars->unk_AA != 0 || arena_challenge_seen(pvars->mode) != 0) {
        arena_announce_rules_repeat(controller);
        moby_set_state(controller, 3, -1);
    } else {
        arena_announce_rules_first_time(controller);
        hud_bolts_resume();
        hud_health_resume();
        hud_weapon_resume();
        arena_challenge_mark_seen(pvars->mode);
        arena_challenge_begin(controller);
        camera_flythrough_reset(pvars->camera_index);
        camera_flythrough_start(pvars->camera_index);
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
void arena_round_setup(struct Moby *controller) {
    extern s32 gui_element_set_colour(s32, u32);
    extern s32 arena_objective_get(s32, s32);
    extern void message_show(s32, s32, s32);
    extern s32 gui_element_set_sprite(s32, s32);
    extern void shield_charger_clear(void);
    extern void hud_health_show(s32, s32);
    extern void arena_roulette_ammo_save(struct Moby *);
    extern void arena_roulette_ammo_restore(s32);
    extern void sound_stream_queue_add(s32, struct Moby *, s32, s32);
    extern s32 rand_below(s32);
    extern void segment_gauge_set(s32);
    extern void arena_tracked_mobys_clear(struct Moby *);
    extern s32 arena_round_has_boss(s32, s32);
    extern void arena_item_machines_set_status(struct Moby *, s32);
    extern void music_request_track(s32, s32);
    extern void arena_hud_text_update(struct Moby *);
    struct ArenaRoundSetupVars *pvars = controller->pvar;
    struct ArenaRoundSetupPrevious *previous;
    struct ArenaRoundSetupObjective *objective;
    s32 rule_count;
    s32 i;
    s16 *token_limits;
    u16 *src;
    if (arena_challenge_table[pvars->challenge].unk_0C || pvars->round == 255) {
        pvars->unk_BE = 0;
        i = 0;
        token_limits = (s16 *)&pvars->unk_00[144];
        for (; i < 8; i++) gui_element_set_colour(0x150008 + i, 0x8066CCFF);
        rule_count = 0;
        pvars->unk_B8 = 0;
        previous = 0;
        if (pvars->round != 255) previous = (struct ArenaRoundSetupPrevious *)arena_objective_get(pvars->challenge, pvars->round);
        pvars->round++;
        objective = (struct ArenaRoundSetupObjective *)arena_objective_get(pvars->challenge, pvars->round);
        pvars->unk_A4 = -1;
        if (objective->unk_04 != -1) pvars->unk_A4 = (objective->unk_04 * 5 + 2) / 6;
        if (pvars->unk_A4 != -1) {
            message_show(0x125E, -1, 0);
            rule_count = 1;
            gui_element_set_sprite(0x150008, 0xEC5A);
            pvars->unk_BE |= 1;
        }
        if (objective->unk_00 == 0) {
            if (item_ammo[22]) {
                arena_stashed_item_ammo[0] = ((u8 *)item_ammo)[0x58] + 1;
                item_ammo[22] = 0;
            }
            shield_charger_clear();
            gui_element_set_sprite(0x150008 + rule_count, 0xEC56);
            if (previous == 0 || previous->unk_00 != 0) pvars->unk_BE |= 1 << rule_count;
            rule_count++;
        }
        if (objective->unk_08 != -1) {
            if (D_00142CB6[0]) {
                if (item_ammo[22]) {
                    arena_stashed_item_ammo[0] = ((u8 *)item_ammo)[0x58] + 1;
                    item_ammo[22] = 0;
                }
                shield_charger_clear();
            }
            gui_element_set_sprite(0x150008 + rule_count, 0xEC58);
            if (previous == 0 || previous->unk_08 != objective->unk_08) pvars->unk_BE |= 1 << rule_count;
            rule_count++;
        }
        if (objective->unk_02) {
            gui_element_set_sprite(0x150008 + rule_count, 0xEC57);
            if (previous == 0 || previous->unk_02 == 0) {
                pvars->drained = 0;
                pvars->unk_AC = 0;
                message_show(0x125F, -1, 0);
                pvars->unk_BE |= 1 << rule_count;
            }
            rule_count++;
        }
        if (previous != 0 && previous->unk_02 != 0 && objective->unk_02 == 0) {
            s32 refund = pvars->refund;
            s32 drained = pvars->drained;
            pvars->unk_DD = 3;
            pvars->refund = refund + drained;
            hud_health_show(30, drained);
        }
        if (objective->unk_03) {
            if (previous == 0 || previous->unk_03 == 0) {
                {
                    struct Hero *ratchet = &hero;
                    if (ratchet->giant_clank >= 3) ratchet->giant_clank = 2;
                }
                arena_roulette_ammo_save(controller);
                message_show(0x1260, -1, 0);
            }
        } else arena_roulette_ammo_restore((s32)controller);
        if (pvars->unk_BE) pvars->unk_BC = 200;
        if (pvars->round) {
            if (pvars->unk_BE) sound_stream_queue_add(59, controller, 0, 100);
            else if (rand_below(15) == 0) sound_stream_queue_add(42, controller, 0, 100);
        }
        segment_gauge_set(rule_count);
    } else {
        pvars->round++;
        if (rand_below(15) == 0) sound_stream_queue_add(42, controller, 0, 100);
    }
    token_limits = (s16 *)&pvars->unk_00[144];
    arena_tracked_mobys_clear(controller);
    pvars->unk_AA = arena_round_has_boss(pvars->challenge, pvars->round);
    if (pvars->unk_AA) {
        {
                    struct Hero *ratchet = &hero;
                    if (ratchet->giant_clank >= 3) ratchet->giant_clank = 2;
                }
        arena_item_machines_set_status(controller, 1);
        music_request_track(pvars->track_E8, -1);
    } else music_request_track(pvars->track_E4, -1);
    {
        s32 j;
        for (j = 0; j < 7; j++) token_limits[j] = ((u16 *)&arena_group_token_limits)[j * 2];
    }
    arena_hud_text_update(controller);
}
/* localdecomp:end func_L07_00330AA0 */

/* localdecomp:start func_L07_00330F30 */
extern u8 hero_item_locked[];
extern void font_color_codes_on_level(void);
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
extern void class_sounds_stop(s32, s32);
extern void weapon_objects_end(s32, void (*)(void));
extern void arena_leftover_remove(void);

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
    u8 unk_00[0x1C];
    u8 unk_1C;
    u8 arr_index;
} EnemyTokenBlock;

typedef struct {
    s16 arr[1];
} ArenaTokenCounts;

extern void arena_group_token_give_back(struct Moby *, void *);
extern s32 hero_state[];

/* Tries to give a member an attack token from its group's count (-1 is unlimited). Returns 1 if
   it holds one or is in token state 3, 0 if none is left. While the hero is in state 0x74 it
   takes the token back instead and returns 0. */
s32 enemy_group_token_take(struct Moby *controller, void *member) {
    EnemyTokenBlock *block;
    ArenaTokenCounts *limits;
    s32 pvars;
    s16 tokens;

    pvars = controller->pvar;
    block = (EnemyTokenBlock *)enemy_group_block(member);
    if (block->unk_1C == 3) {
        return 1;
    }
    if (hero_state[0] == 0x74) {
        if (block->unk_1C == 1) {
            arena_group_token_give_back(controller, member);
        }
        return 0;
    }
    if (block->unk_1C == 1) {
        return 1;
    }
    limits = (ArenaTokenCounts *)(pvars + 0x90);
    tokens = limits->arr[block->arr_index];
    if (tokens == -1) {
        block->unk_1C = 1;
        return 1;
    }
    if (tokens > 0) {
        block->unk_1C = 1;
        limits->arr[block->arr_index] -= 1;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L07_00331008 */

/* localdecomp:start func_L07_003310E8 */

/* Takes back a member's attack token, returning it to the group's count if it held one, and
   clears its token state. */
void arena_group_token_give_back(struct Moby *controller, void *member) {
    s32 *block = enemy_group_block(member);

    if (((struct ArenaGroupTokenGiveBackBlock *)block)->unk_1C == 1) {
        s16 *limits = (controller->pvar + 0x90);
        s16 *tokens = limits + ((struct ArenaGroupTokenGiveBackBlock *)block)->unk_1D;

        if (*tokens != -1) {
            *tokens += 1;
        }
    }
    ((struct ArenaGroupTokenGiveBackBlock *)block)->unk_1C = 0;
}
/* localdecomp:end func_L07_003310E8 */

/* localdecomp:start func_L07_00331158 */
extern struct TargetInfo *moby_target_info(struct Moby *);
extern struct DamageRecord *moby_damage_record(struct Moby *);
extern s32 enemy_infection_update(void *, void *, s32);
extern void enemy_roster_add(void *, s32);
extern void arena_enemy_retarget(void *, struct TargetInfo *, struct ArenaEnemyRecord *, s32, u8);

/* Per-frame targeting of an arena enemy: updates infection and, from moby state 5 on, puts it on
   the enemy roster and retargets it, with token state 3 and another team while infected. Below
   state 5 it gives up its token and target. */
void arena_enemy_targeting_update(struct Moby *moby) {
    struct TargetInfo *target_info;
    struct DamageRecord *damage;
    struct ArenaEnemyRecord *block;

    target_info = moby_target_info(moby);
    damage = moby_damage_record(moby);
    block = enemy_group_block(moby);
    enemy_infection_update(moby, damage, 0);
    if (moby->state < 5) {
        if (block->unk_1C == 1) {
            arena_group_token_give_back(block->controller, moby);
        }
        block->unk_1C = 0;
        target_info->valid = 0;
    } else {
        if (damage->infected != 0) {
            u8 had_token = 0;

            if (block->unk_1C == 1) {
                had_token = 1;
                arena_group_token_give_back(block->controller, moby);
            }
            block->unk_1C = 3;
            enemy_roster_add(moby, 5);
            arena_enemy_retarget(moby, target_info, block, 3, had_token);
        } else {
            if (block->unk_1C != 1) {
                block->unk_1C = 2;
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
typedef struct {
    /* 0x00 */ u8 pad[0x1C];
    /* 0x1C */ s32 groups[7];
    /* 0x38 */ u8 gap[0x58];
    /* 0x90 */ s16 limits[7];
} ArenaTokenShareVars;
extern u8 *annihilation_moby_base_003312E8;
extern u8 hero_position_003312E8[];
extern s32 enemy_group_token_take(struct Moby *, void *);
extern f32 vec_distance_xy(void *, void *);
/* Hands attack tokens of one enemy group to the member nearest the hero that is in moby state 6
   or higher, taking the token from the farthest holder when none is free. */
void arena_group_share_tokens(s32 controller, s32 group) {
    ArenaTokenShareVars *pvars = ((struct Moby *)controller)->pvar;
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
        struct Moby *moby;
        u8 *block;
        f32 distance;
        if (((s16 *)p)[-1] < 0 && p != annihilation_group_members[pvars->groups[group]]) break;
        moby = annihilation_moby_base_003312E8 + ((*p & 0x7FFF) << 8);
        if (!moby) break;
        block = (u8 *)enemy_group_block(moby);
        if (moby->state >= 6 && block[0x1D] == group && limited) {
            s32 state = block[0x1C];
            if (state == 3) continue;
            distance = vec_distance_xy(&moby->position, hero_position_003312E8);
            if (distance < nearest_distance) { nearest = moby; nearest_distance = distance; }
            if (none_free && block[0x1C] == 1 && distance > farthest_distance) {
                farthest_holder = moby; farthest_distance = distance;
            }
        }
    }
    if (nearest && ((u8 *)enemy_group_block(nearest))[0x1C] != 1) {
        if (farthest_holder) arena_group_token_give_back(controller, farthest_holder);
        enemy_group_token_take(controller, nearest);
    }
}
/* localdecomp:end func_L07_003312E8 */
