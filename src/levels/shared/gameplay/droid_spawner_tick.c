#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* declared by functions of L40_00420998.c, which this file was cut from */
extern s32 moby_play_sound_mp(s32, s32, u8 *);

/* localdecomp:start func_L40_00421920 */
extern u8 *team_code_table __attribute__((section(".data")));
extern u16 *moby_group_table[];
extern u8 *moby_array;
__asm__(".extern D_L40_0024845C, 16");
extern s32 moby_group_last_index;
extern u8 mp_game_cameras[];
extern s32 target_registry_add(s32, s32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern void moby_set_state(u8 *, s32, s32);
extern s32 unit_take_hit_mp(void *, void *, s32);
extern s32 moby_guber_kind(void *);
extern void net_msg_send_destroy(s32);
extern void droid_spawner_handle_messages(s32, u8 *);
extern void droid_spawner_drip_particles(u8 *, u8 *);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
typedef struct { u8 pad[0x88]; s32 a[1]; } TeamCodeTable;
typedef struct { u8 pad[0x310]; u8 *a310[6]; s32 a328[6]; } DroidSpawnerPartList;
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
void droid_spawner_tick(u8 *moby, u8 *pvar, s32 uid) {
    DroidSpawnerPosVec pos;
    u16 *group_entry;
    u8 *linked_moby;
    u8 *class_data;
    s32 part_count;
    s32 hit_result;
    f32 old_health;

    if (moby[0x20] == 0) {
        target_registry_add(uid, ((TeamCodeTable *)team_code_table)->a[*(s32 *)(pvar + 0x290)]);
        *(u16 *)(pvar + 0x118) &= 0xFFFC;
        pvar[0xF0] = 3;
        pvar[0x128] = 0xFF;
        pvar[0xF1] = 0xFF;
        pvar[0xF2] = 0xFF;
        *(f32 *)(pvar + 0x13C) = 0.0005f;
        *(f32 *)(pvar + 0x138) = 0.0001f;
        *(f32 *)(pvar + 0x30) = *(f32 *)(pvar + 0x2B4);
        pvar[0x3E] = 1;
        *(s32 *)(pvar + 0x298) = 0;
        pos.q = *(u128_00421920 *)(moby + 0x10);
        pos.f[2] += 1.0f;
        *(f32 *)(moby + 0x18) = raycast_down_height_front(&pos, 0, 0, 0.5f);
        part_count = 0;
        group_entry = moby_group_table[*(s32 *)(pvar + 0x464)];
        while ((*(s32 *)(pvar + 0x464) & 0xFF) != 0xFF && *(s32 *)(pvar + 0x464) <= moby_group_last_index && group_entry != 0
               && ((s16)group_entry[-1] >= 0 || group_entry == moby_group_table[*(s32 *)(pvar + 0x464)])) {
            linked_moby = moby_array + ((*group_entry & 0x7FFF) << 8);
            if (linked_moby == 0) {
                break;
            }
            if (part_count < 6) {
                ((DroidSpawnerPartList *)pvar)->a310[part_count] = linked_moby;
                ((DroidSpawnerPartList *)pvar)->a328[part_count] = 0;
                part_count++;
            }
            class_data = *(u8 **)(linked_moby + 0x24);
            *(u16 *)(linked_moby + 0x34) &= 0xFFBE;
            *(u16 *)(linked_moby + 0x34) |= *(u16 *)(class_data + 0x44) & 0x1000;
            *(s32 *)(linked_moby + 0x98) = *(s32 *)(class_data + 0x10);
            group_entry++;
        }
        moby_set_state(moby, 1, -1);
    }
    *(u16 *)(moby + 0x34) |= 0x1000;
    old_health = *(f32 *)(pvar + 0x30);
    hit_result = unit_take_hit_mp(moby, pvar + 0xE0, 0);
    if (old_health != *(f32 *)(pvar + 0x30)) {
        moby_play_sound_mp(1, 0, moby);
    }
    if (hit_result == 4 || *(f32 *)(pvar + 0x30) < 0.0f) {
        if (moby_guber_kind(moby) != 0 || *(f32 *)(pvar + 0x30) < 0.0f) {
            net_msg_send_destroy(uid);
        }
    }
    droid_spawner_handle_messages(uid, moby);
    droid_spawner_drip_particles(moby, pvar);
    if (moby[0x31] != 0 && vec_distance_squared(mp_game_cameras, moby + 0x10) < 256.0f) {
        moby_ground_probe(moby);
        moby[0x6F] = 0xF;
    }
}
/* localdecomp:end func_L40_00421920 */

/* localdecomp:start func_L40_00421C08 */
#include "vu0.h"

extern u8 *team_code_table __attribute__((section(".data")));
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
extern void net_msg_send_destroy(s32);
extern void moby_guber_destroy(void *);
extern void moby_sounds_stop_mp(void *, s32);
extern void moby_set_state(u8 *, s32, s32);
extern void droid_spawner_tick(u8 *, u8 *, s32);
extern s32 moby_state_entered(u8 *);
extern void moby_point_position(void *, s32, void *);
extern void *trail_effect_spawn(void *, void *, void *, void *, void *, void *, s32, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern f32 fast_atan2(f32, f32);
extern void moby_yaw_turn_towards(void *, void *, f32, f32, f32, f32);
extern f32 rand_angle_mp(void);
extern f32 fast_sin(f32);
extern f32 fast_cos(f32);
extern s32 moby_play_sound_mp(s32, s32, u8 *);
extern void walker_step_facing_point(void *, void *);
extern s32 enemy_knockback_update(void *, void *);

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_00421C08;

typedef struct {
    u8 p0[0x88];
    s32 f88[1];
} S2_00421C08;

/* droid_spawner_net_update: Guber update of the Shock Droid spawner: copies the team, handles death, runs droid_spawner_tick and then the state: 2 (spawning) plays its animation and shows the droid's target position, 1 hovers along its path (sine bobbing) with its hum, 3 recovers from a hit.
 * @param m the spawner moby.
 */
void droid_spawner_net_update(u8 *moby) {
    u8 *pvar = *(u8 **)(moby + 0x68);
    u8 *guber = *(u8 **)(moby + 0x90);
    s32 uid = *(s32 *)guber;
    u8 *sound_slot;
    f32 s, angle, hover_z;
    V_00421C08 pos;
    V_00421C08 zero;

    *(s32 *)(guber + 0x18) = ((S2_00421C08 *)team_code_table)->f88[*(s32 *)(pvar + 0x290)];
    if (pvar[0x3E] == 2) {
        net_msg_send_destroy(uid);
        moby_guber_destroy(moby);
        *(s32 *)(moby + 0x98) = 0;
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & ~0x1000;
        moby_sounds_stop_mp(moby, 1);
        moby_set_state(moby, 0x25, -1);
        return;
    }
    droid_spawner_tick(moby, pvar, uid);
    switch (moby[0x20]) {
    case 2:
        if (moby_state_entered(moby) != 0) {
            moby_point_position(moby, droid_spawner_launch_point, &pos);
            qzero(&zero);
            trail_effect_spawn(moby, &pos, &zero, pvar + 0x2D0, &zero, moby + 0xF0, (droid_spawner_launch_frames * 5 + 2) / 6, 0, 0);
        }
        if (moby[0x43] != 2) {
            moby_anim_blend(moby, 2, 0, 8);
        }
        angle = fast_atan2(*(f32 *)(pvar + 0x2D0) - *(f32 *)(moby + 0x10), *(f32 *)(pvar + 0x2D4) - *(f32 *)(moby + 0x14));
        moby_yaw_turn_towards(moby, pvar + 0x458, angle, 0.0025132743f, 0.0025132743f, 0.12566371f);
        s = (f32)*(s32 *)(pvar + 0x460) / 100.0f;
        *(f32 *)(pvar + 0x2FC) = s / 3.0f;
        *(f32 *)(pvar + 0x30C) = (s + s) / 3.0f;
        angle = rand_angle_mp();
        *(f32 *)(pvar + 0x2F4) = fast_sin(angle) * 0.25f * s;
        *(f32 *)(pvar + 0x2F8) = fast_cos(angle) * 0.25f * s;
        *(f32 *)(pvar + 0x304) = fast_sin(angle) * 0.25f * s;
        *(f32 *)(pvar + 0x308) = fast_cos(angle) * 0.25f * s;
        if ((*(s32 *)(pvar + 0x460))++ >= 0x54) {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 1:
        moby_state_entered(moby);
        if (*(s32 *)(pvar + 0x2AC) == -1
            || *(u8 **)((sound_slot = mp_sound_state + *(s32 *)(pvar + 0x2AC) * 0x80) + 0xDC) != moby
            || sound_slot[0xD0] == 0) {
            *(s32 *)(pvar + 0x2AC) = moby_play_sound_mp(3, 4, moby);
        }
        if (moby[0x43] != 1) {
            moby_anim_blend(moby, 1, 0, 8);
        }
        walker_step_facing_point(moby, &((V_00421C08 *)map_path_table[*(s32 *)(pvar + 0x454)])[*(s32 *)(pvar + 0x450) + 1]);
        s = fast_sin(*(f32 *)(pvar + 0x348) * 0.017453292f);
        hover_z = *(f32 *)(pvar + 0x230) + 0.6f + droid_spawner_bob_height * s;
        *(f32 *)(pvar + 0x348) += droid_spawner_bob_rate;
        if (*(f32 *)(pvar + 0x348) >= 360.0f) {
            *(f32 *)(pvar + 0x348) = 0.0f;
        }
        *(f32 *)(moby + 0x18) = hover_z;
        *(s32 *)(pvar + 0x460) = 0;
        break;
    case 3:
        moby_state_entered(moby);
        if (enemy_knockback_update(moby, pvar + 0xE0) & 2) {
            moby_set_state(moby, 1, -1);
        }
        break;
    }
}
/* localdecomp:end func_L40_00421C08 */
