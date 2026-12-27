#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/shared_collision_records.h"
#include "structs/sound.h"
#include "structs/gameplay_types.h"

/* declared by functions of L40_00420998.c, which this file was cut from */
extern s32 moby_play_sound_mp(s32, s32, struct Moby *);

/* localdecomp:start func_L40_00421920 */
extern u8 *team_code_table __attribute__((section(".data")));
extern u16 *moby_group_table[];
extern u8 *moby_array;
__asm__(".extern D_L40_0024845C, 16");
extern s32 moby_group_last_index;
extern u8 mp_game_cameras[];
extern s32 target_registry_add(s32, s32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern void moby_set_state(struct Moby *, s32, s32);
extern s32 unit_take_hit_mp(void *, void *, s32);
extern s32 moby_guber_kind(void *);
extern void net_msg_send_destroy(s32);
extern void droid_spawner_handle_messages(s32, struct Moby *);
extern void droid_spawner_drip_particles(struct Moby *, struct DroidSpawnerVars *);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
typedef struct {
    /* 0x000 */ u8 pad[0x310];
    /* 0x310 */ u8 *unk_310[6];
    /* 0x328 */ s32 unk_328[6];
} DroidSpawnerPartList;
typedef s32 u128_00421920 __attribute__((mode(TI)));
typedef union {
    u128_00421920 q;
    f32 f[4];
} DroidSpawnerPosVec;

/* One frame of a Shock Droid spawner (called by droid_spawner_net_update). State 0: adds it to
   the target registry, sets its target variables (health from pVar +0x2B4), puts up to 6 of the
   mobys in its group into its list (pVar +0x310) and starts state 1. Then it takes hits
   (`unit_take_hit_mp`), sends the destroy message when it died, handles messages and updates its
   parts (`droid_spawner_drip_particles`). @param moby the spawner moby @param pvar its pVar @param uid its
   guber UID */
void droid_spawner_tick(struct Moby *moby, struct DroidSpawnerVars *pvar, s32 uid) {
    DroidSpawnerPosVec pos;
    u16 *group_entry;
    struct Moby *linked_moby;
    struct MobyClass *class_data;
    s32 part_count;
    s32 hit_result;
    f32 old_health;

    if (moby->state == 0) {
        target_registry_add(uid, ((BallBotSpawnerNetThinkTeamCodeTable *)team_code_table)->a[pvar->unk_290]);
        pvar->reaction.flags &= 0xFFFC;
        pvar->reaction.state = 3;
        pvar->reaction.behavior = 0xFF;
        pvar->reaction.light_hit_sequence = 0xFF;
        pvar->reaction.heavy_hit_sequence = 0xFF;
        pvar->reaction.heavy_hit_share = 0.0005f;
        pvar->reaction.light_hit_share = 0.0001f;
        pvar->damage.health = pvar->unk_2B4;
        pvar->damage.life_state = 1;
        pvar->unk_298 = 0;
        pos.q = *(vu0_q *)&moby->position;
        pos.f[2] += 1.0f;
        moby->position.z = raycast_down_height_front(&pos, 0, 0, 0.5f);
        part_count = 0;
        group_entry = moby_group_table[pvar->moby_group_index];
        while ((pvar->moby_group_index & 0xFF) != 0xFF && pvar->moby_group_index <= moby_group_last_index && group_entry != 0
               && ((s16)group_entry[-1] >= 0 || group_entry == moby_group_table[pvar->moby_group_index])) {
            linked_moby = moby_array + ((*group_entry & 0x7FFF) << 8);
            if (linked_moby == 0) {
                break;
            }
            if (part_count < 6) {
                ((DroidSpawnerPartList *)pvar)->unk_310[part_count] = linked_moby;
                ((DroidSpawnerPartList *)pvar)->unk_328[part_count] = 0;
                part_count++;
            }
            class_data = linked_moby->pclass;
            linked_moby->mode_flags &= 0xFFBE;
            linked_moby->mode_flags |= class_data->mode_flags & 0x1000;
            linked_moby->collision = class_data->collision;
            group_entry++;
        }
        moby_set_state(moby, 1, -1);
    }
    moby->mode_flags |= 0x1000;
    old_health = pvar->damage.health;
    hit_result = unit_take_hit_mp(moby, &pvar->reaction, 0);
    if (old_health != pvar->damage.health) {
        moby_play_sound_mp(1, 0, moby);
    }
    if (hit_result == 4 || pvar->damage.health < 0.0f) {
        if (moby_guber_kind(moby) != 0 || pvar->damage.health < 0.0f) {
            net_msg_send_destroy(uid);
        }
    }
    droid_spawner_handle_messages(uid, moby);
    droid_spawner_drip_particles(moby, pvar);
    if (moby->in_view != 0 && vec_distance_squared(mp_game_cameras, &moby->position) < 256.0f) {
        moby_ground_probe(moby);
        moby->shadow_range = 0xF;
    }
}
/* localdecomp:end func_L40_00421920 */

/* localdecomp:start func_L40_00421C08 */
#include "vu0.h"

extern s32 *map_path_table[];
extern u8 mp_sound_state[];
extern s32 droid_spawner_launch_point;
__asm__(".extern D_L40_00247690, 4");
extern s32 droid_spawner_launch_frames;
__asm__(".extern D_L40_00247704, 4");
extern f32 droid_spawner_bob_rate;
__asm__(".extern D_L40_00247700, 4");
extern f32 droid_spawner_bob_height;
__asm__(".extern D_L40_002476FC, 4");
extern void moby_guber_destroy(void *);
extern void moby_sounds_stop_mp(void *, s32);
extern void droid_spawner_tick(struct Moby *, struct DroidSpawnerVars *, s32);
extern s32 moby_state_entered(struct Moby *);
extern void moby_point_position(void *, s32, void *);
extern void *trail_effect_spawn(void *, void *, void *, void *, void *, void *, s32, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern f32 fast_atan2(f32, f32);
extern void moby_yaw_turn_towards(void *, void *, f32, f32, f32, f32);
extern f32 rand_angle_mp(void);
extern f32 fast_sin(f32);
extern f32 fast_cos(f32);
extern void walker_step_facing_point(void *, void *);
extern s32 enemy_knockback_update(void *, void *);


/*
 * Guber update of the Shock Droid spawner: copies the team, handles death, runs droid_spawner_tick
 * and then the state: 2 (spawning) plays its animation and shows the droid's target position, 1
 * hovers along its path (sine bobbing) with its hum, 3 recovers from a hit.
 * @param m the spawner moby.
 */
void droid_spawner_net_update(struct Moby *moby) {
    struct DroidSpawnerVars *pvar = moby->pvar;
    struct GuberRecord *guber = moby->guber;
    s32 uid = guber->guber_uid;
    u8 *sound_slot;
    f32 s, angle, hover_z;
    vu0_v4 pos;
    vu0_v4 zero;

    guber->team_code = ((DroidSpawnerTickView *)team_code_table)->unk_88[pvar->unk_290];
    if (pvar->damage.life_state == 2) {
        net_msg_send_destroy(uid);
        moby_guber_destroy(moby);
        moby->collision = 0;
        moby->mode_flags = (moby->mode_flags | 0x41) & ~0x1000;
        moby_sounds_stop_mp(moby, 1);
        moby_set_state(moby, 0x25, -1);
        return;
    }
    droid_spawner_tick(moby, pvar, uid);
    switch (moby->state) {
    case 2:
        if (moby_state_entered(moby) != 0) {
            moby_point_position(moby, droid_spawner_launch_point, &pos);
            qzero(&zero);
            trail_effect_spawn(moby, &pos, &zero, &pvar->unk_2D0, &zero, &moby->rotation, (droid_spawner_launch_frames * 5 + 2) / 6, 0, 0);
        }
        if (moby->cur_seq != 2) {
            moby_anim_blend(moby, 2, 0, 8);
        }
        angle = fast_atan2(pvar->unk_2D0 - moby->position.x, pvar->unk_2D4 - moby->position.y);
        moby_yaw_turn_towards(moby, pvar->unk_458, angle, 0.0025132743f, 0.0025132743f, 0.12566371f);
        s = (f32)pvar->unk_460 / 100.0f;
        pvar->unk_2FC = s / 3.0f;
        pvar->unk_30C = (s + s) / 3.0f;
        angle = rand_angle_mp();
        pvar->unk_2F4 = fast_sin(angle) * 0.25f * s;
        pvar->unk_2F8 = fast_cos(angle) * 0.25f * s;
        pvar->unk_304 = fast_sin(angle) * 0.25f * s;
        pvar->unk_308 = fast_cos(angle) * 0.25f * s;
        if ((pvar->unk_460)++ >= 0x54) {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 1:
        moby_state_entered(moby);
        if (pvar->unk_2AC == -1
            || ((struct SoundSlot *)(sound_slot = mp_sound_state + pvar->unk_2AC * 0x80))->owner != moby
            || sound_slot[0xD0] == 0) {
            pvar->unk_2AC = moby_play_sound_mp(3, 4, moby);
        }
        if (moby->cur_seq != 1) {
            moby_anim_blend(moby, 1, 0, 8);
        }
        walker_step_facing_point(moby, &((vu0_v4 *)map_path_table[pvar->path_index])[pvar->unk_450 + 1]);
        s = fast_sin(pvar->unk_348 * 0.017453292f);
        hover_z = pvar->walker.ground_z + 0.6f + droid_spawner_bob_height * s;
        pvar->unk_348 += droid_spawner_bob_rate;
        if (pvar->unk_348 >= 360.0f) {
            pvar->unk_348 = 0.0f;
        }
        moby->position.z = hover_z;
        pvar->unk_460 = 0;
        break;
    case 3:
        moby_state_entered(moby);
        if (enemy_knockback_update(moby, &pvar->reaction) & 2) {
            moby_set_state(moby, 1, -1);
        }
        break;
    }
}
/* localdecomp:end func_L40_00421C08 */
