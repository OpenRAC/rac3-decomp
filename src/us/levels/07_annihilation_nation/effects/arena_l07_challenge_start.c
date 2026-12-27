#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `arena_l07_challenge_start` in
 * src/levels/07_annihilation_nation/effects/fx_flash_update.c: the random timer is 60 + 120
 * frames, not 50 + 100.
 */
/* localdecomp:start func_L07_003B8C10 */
extern struct Hero hero_us;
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
extern s32 rand_below_us(s32);
extern void arena_announcer_random_line_us(u8 *);
extern void moby_set_state(u8 *, s32, s32);
extern s16 *annihilation_group_members_us[];
extern u8 *annihilation_moby_base_us;
extern u8 *annihilation_moby_end_us;
extern s32 annihilation_last_group_id_us;
extern s32 player_bolts_us[];

typedef struct {
    /* 0x00 */ u8 pad_00[0xA2];
    /* 0xA2 */ s16 unk_A2;
} ArenaL07ChallengeStartVars;

/* Starts a challenge: passes its index to two moby groups and to every object class that takes
   part, clears the controller's counters, sets the hero to full health and enters state 2. */
void arena_l07_challenge_start_us(struct Moby *obj, s32 state) {
    struct Moby *vars = obj->pvar;
    struct Moby *m;
    s32 index = *(s32 *)&vars->prev_key;
    s16 *list;
    ((u8 *)vars)[0xAE] = state;
    list = annihilation_group_members_us[index];
    while ((*(s32 *)&vars->prev_key & 0xFF) != 0xFF &&
           *(s32 *)&vars->prev_key <= annihilation_last_group_id_us &&
           list != 0 &&
           (list[-1] >= 0 || list == annihilation_group_members_us[*(s32 *)&vars->prev_key])) {
        m = annihilation_moby_base_us + ((list[0] & 0x7FFF) << 8);
        if (m == 0) break;
        floor_switch_reset(m, ((u8 *)vars)[0xAE]);
        list++;
    }
    { s16 *second = annihilation_group_members_us[*(s32 *)&vars->anim_time];
    while ((*(s32 *)&vars->anim_time & 0xFF) != 0xFF &&
           *(s32 *)&vars->anim_time <= annihilation_last_group_id_us &&
           second != 0 &&
           (second[-1] >= 0 || second == annihilation_group_members_us[*(s32 *)&vars->anim_time])) {
        m = annihilation_moby_base_us + ((second[0] & 0x7FFF) << 8);
        if (m == 0) break;
        extending_platform_reset(m);
        second++;
    }
    }
    for (m = annihilation_moby_base_us; m < annihilation_moby_end_us; m++) {
        if (m->mission == *(s32 *)&vars->anim_step) continue;
        switch (m->oclass) {
        case 0x1982: arena_sliding_block_attach(m, ((u8 *)vars)[0xAE], obj); break;
        case 0x1A4A: arena_object_placer_start(m, ((u8 *)vars)[0xAE], obj); break;
        case 0x19D2:
        case 0x1A85:
        case 0x1D88: arena_hover_enemy_start(m, ((u8 *)vars)[0xAE], obj); break;
        case 0x19BD:
        case 0x1ADB:
        case 0x1D8A: laser_bot_respawn(m, ((u8 *)vars)[0xAE], obj); break;
        case 0x19BE:
        case 0x1A9B:
        case 0x1D89: arena_blade_enemy_start(m, ((u8 *)vars)[0xAE], obj); break;
        case 0x19DA: beam_turret_activate(m, ((u8 *)vars)[0xAE], obj); break;
        case 0x161E: arena_enemy_161e_revive(m, ((u8 *)vars)[0xAE], obj); break;
        case 0x1769:
        case 0x1B36:
        case 0x1D8B: blade_bot_respawn(m, ((u8 *)vars)[0xAE], obj); break;
        case 0x1C34: moby_enable_if_flagged(m, ((u8 *)vars)[0xAE], obj); break;
        case 0x1A58: camera_volume_trigger_start(m, ((u8 *)vars)[0xAE]); break;
        case 0x1E26: hover_drone_activate(m, ((u8 *)vars)[0xAE]); break;
        }
    }
    *(s16 *)&vars->free_until = 0;
    ((ArenaL07ChallengeStartVars *)vars)->unk_A2 = 0;
    *(s16 *)vars->grid_bounds = 0;
    *(s32 *)&vars->prev_state = 0;
    vars->collision = 0;
    *(s16 *)&vars->grid_bounds[2] = 0;
    vars->oclass = 0;
    *(s16 *)&vars->hit = rand_below_us(60) + 120;
    *(s16 *)&vars->pose_key = 0;
    hero_us.health = player_bolts_us[2];
    arena_announcer_random_line_us(obj);
    moby_set_state(obj, 2, -1);
}
/* localdecomp:end func_L07_003B8C10 */
