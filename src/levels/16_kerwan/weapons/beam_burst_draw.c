#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_16.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_16.h"
#include "names/levels/shared.h"
#include "names/variants/levels/16_kerwan/weapons/beam_burst_draw.h"
#include "pvars/kerwan.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L16_003E93F8 */

typedef struct {
    vu0_v4 v[4];
    f32 unk_40[4];
    f32 t[4];
    f32 unk_60;
    f32 unk_64;
    u8 unk_68[6];
    u8 unk_6E;
    u8 unk_6F;
    vu0_v4 center;
    vu0_v4 center2;
} BeamBurst;

extern void random_point_around(vu0_v4 *, vu0_v4 *, f32, f32);
extern f32 vec_distance_xy(void *, void *);
extern f32 rand_range(f32, f32);
extern void beam_burst_draw_pulse(void *, u8 *, f32 *);
__asm__(".extern D_L16_001DF63C, 4");
extern f32 beam_burst_age_base;
__asm__(".extern D_L16_001DF640, 4");
extern f32 beam_burst_lifetime;

/* Draw callback of a beam burst: draws its four beams, the first ones steady and the rest
   pulsing; a pulsing beam that has finished is moved to a new random point and restarted. */
void beam_burst_draw(struct Moby *moby) {
    BeamBurst *pvars = moby->pvar;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (i < (s32)(pvars->unk_6E * 0.5f)) {
            beam_burst_draw_steady(moby, &pvars->v[i], &pvars->t[i]);
        } else {
            if (beam_burst_age_base + beam_burst_lifetime < pvars->v[i].w) {
                f32 dist;
                random_point_around(&pvars->v[i], &pvars->center, 0.25f, 0.75f);
                dist = vec_distance_xy(&pvars->v[i], &pvars->center2);
                if (pvars->unk_60 * 0.4f < dist) {
                    random_point_around(&pvars->v[i], &pvars->center2, 1.0f, 3.0f);
                }
                pvars->center = pvars->v[i];
                pvars->v[i].w = beam_burst_age_base + rand_range(0.0f, 0.3f);
                pvars->t[i] = pvars->unk_64 * rand_range(0.75f, 0.95f);
            }
            beam_burst_draw_pulse(moby, (u8 *)&pvars->v[i], &pvars->t[i]);
        }
    }
}
/* localdecomp:end func_L16_003E93F8 */

/* localdecomp:start func_L16_003E95A8 */
extern void draw_callback3_add(void *, struct Moby *);
extern void moby_set_state(s32, s32, s32);
extern void moby_remove(void *);
extern void beam_burst_draw();
extern u8 hero_position[];

/* Update of a beam burst: registers its draw callback every frame while the hero is within 40
   units, and removes the moby once he is farther away. */
void beam_burst_update(struct Moby *moby) {
    s32 state = moby->state;
    f32 dist;

    switch (state) {
    case 0:
        moby_set_state((s32)moby, 1, -1);
        break;
    case 1:
        draw_callback3_add(beam_burst_draw, moby);
        dist = vec_distance_xy(hero_position, &moby->position);
        if (40.0f < dist) {
            moby_set_state((s32)moby, 2, -1);
        }
        break;
    case 2:
        moby_remove(moby);
        break;
    }
}
/* localdecomp:end func_L16_003E95A8 */

/* localdecomp:start func_L16_003E9660 */
#include "vu0.h"


extern s32 level_chunk_is_current_at(void *);
extern s32 moby_state_entered(void *);
extern void kerwan_boss_arena_set_visible(struct Moby *, s32, s32);
extern s32 point_in_cuboid(void *, s32, s32);
extern s32 timer_tick(void *);
extern s32 moby_is_triggered(void *);
extern void progress_flag_set(s32);
extern void autosave_request(s32, s32);
extern void hero_change_state(s32, s32);
extern f32 approach_float(f32 *, f32, f32);
extern void item_machine_init(u8 *);
extern f32 fast_atan2(f32, f32);
extern void hero_teleport(void *, void *, s32, s32);
extern s32 camera_volume_add(s32, s32);
extern void hero_ground_carry_hold_kerwan(s32);
extern void approach_eased(f32 *, void *, f32, f32, f32, f32);
extern void func_L16_00402D30(s32, void *);
extern void camera_volume_remove(s32, void *);
extern s32 popup_queue_push(void *, s32);
extern s32 popup_queue_show_next(void *);
extern void scene_start_fade_begin(void);
extern void moby_sounds_stop(void *, s32);
extern s32 objectives_refresh_all(void);

extern s32 game_mode_current;
__asm__(".extern D_L16_001D6694, 4");
extern s32 D_L16_001D6690;
extern s32 level_current;
extern s32 level_current_sda;
__asm__(".extern D_001D545C_sda, 4");
extern u8 progress_flags[][16];
extern struct Hero hero;
extern s32 player_bolts[];
extern u8 story_flags[];
extern u32 D_00142C50[];
extern f32 kerwan_fight_transition_progress;
extern s16 *moby_group_table[];
extern u8 *moby_array;
extern u8 *moby_array_sda;
__asm__(".extern D_001E015C_sda, 4");
extern s32 moby_group_max_id_kerwan;
extern s32 moby_group_max_id_kerwan_sda;
__asm__(".extern D_001E0198_sda, 4");
extern const f32 kerwan_fight_teleport_lift;
__asm__(".extern D_L16_001DF654, 4");
extern const f32 D_L16_001DF658;
__asm__(".extern D_L16_001DF658, 4");
extern const f32 D_L16_001DF65C;
__asm__(".extern D_L16_001DF65C, 4");
extern const f32 D_L16_001DF660;
__asm__(".extern D_L16_001DF660, 4");
extern u8 D_L16_001E9680[];
extern u8 *cuboids;

/* Runs the Kerwan boss fight: waits for the hero to enter the arena (or for a trigger), plays
   the transition, places the boss and the hero and shows the arena, lowers a barrier when the
   boss is weak, and on victory cleans up, teleports the hero out and sets the progress flag. */
void kerwan_boss_fight_update(struct Moby *moby) {
    struct KerwanBossL16Vars *pvars;
    KerwanFightMoby *m;
    s16 *group_ids;
    struct Moby *mobys;

    if (level_chunk_is_current_at(&moby->position) == 0) return;
    if (game_mode_current == 1 || game_mode_current == 2 || D_L16_001D6690 == 1 || D_L16_001D6690 == 2) return;
    pvars = moby->pvar;
    switch (moby->state) {
    case 0:
        pvars->target = 0;
        pvars->timer = 0;
        if (progress_flags[level_current][moby->mission] & 0x80) {
            moby_set_state((s32)moby, 4, -1);
        } else {
            moby_set_state((s32)moby, 1, -1);
        }
        break;
    case 1:
        if (moby_state_entered(moby)) {
            kerwan_boss_arena_set_visible(moby, 0, 1);
        }
        if ((progress_flags[level_current][pvars->flag] & 0x80) && point_in_cuboid(hero_position, pvars->cuboid_index, 0)) {
            if (++pvars->timer > 50) {
                moby_set_state((s32)moby, 2, -1);
            }
        } else {
            timer_tick(&pvars->timer);
        }
        if (!(progress_flags[level_current][pvars->flag] & 0x80) && moby_is_triggered(moby)) {
            progress_flag_set(pvars->flag);
            moby_set_state((s32)moby, 3, -1);
            autosave_request(0, -1);
        }
        break;
    case 2:
        if (moby_state_entered(moby)) {
            hero_change_state(0x74, 1);
        }
        approach_float(&kerwan_fight_transition_progress, 1.0f, 0.05882353f);
        if (1.0f <= kerwan_fight_transition_progress) {
            moby_set_state((s32)moby, 3, -1);
        }
        break;
    case 3:
        if (moby_state_entered(moby)) {
            vu0_v4 boss_pos, hero_pos, angles;
            kerwan_boss_arena_set_visible(moby, 1, 1);
            group_ids = moby_group_table[pvars->moby_group_index];
            while ((mobys = moby_array_sda, (pvars->moby_group_index & 0xFF) != 0xFF) && pvars->moby_group_index <= moby_group_max_id_kerwan && group_ids != 0 &&
                   (group_ids[-1] >= 0 || group_ids == moby_group_table[pvars->moby_group_index])) {
                KerwanGroupMobyClass *c;
                m = (KerwanFightMoby *)(moby_array + ((*(u16 *)group_ids & 0x7FFF) << 8));
                mobys = moby_array;
                if (m == 0) break;
                m->mode_flags &= 0xFFBE;
                c = m->pclass;
                m->mode_flags |= c->unk_44 & 0x1000;
                m->collision = c->unk_10;
                m->update_dist = 0xFF;
                m->draw_dist = 0xFF;
                group_ids++;
                item_machine_init((u8 *)m);
            }
            boss_pos = ((KerwanFightMoby *)mobys)[pvars->moby_index2].boss_pos;
            boss_pos.z += kerwan_fight_teleport_lift;
            hero_pos = ((KerwanFightMoby *)mobys)[pvars->moby_index3].boss_pos;
            hero_pos.z += kerwan_fight_teleport_lift;
            hero.health = player_bolts[2];
            ((KerwanFightMoby *)mobys)[pvars->moby_index].boss_pos = boss_pos;
            ((KerwanFightMoby *)moby_array)[pvars->moby_index].angle = fast_atan2(hero_pos.x - boss_pos.x, hero_pos.y - boss_pos.y);
            qzero(&angles);
            angles.z = fast_atan2(boss_pos.x - hero_pos.x, boss_pos.y - hero_pos.y);
            hero_teleport(&hero_pos, &angles, 0, 1);
            hero.pack_moves_locked = 1;
            moby_set_state((s32)(moby_array + (pvars->moby_index << 8)), 2, 1);
            if (pvars->target == 0) {
                pvars->target = (f32 *)camera_volume_add(0, 5);
            }
        }
        hero_ground_carry_hold_kerwan(2);
        if (pvars->unk_3C == 0) {
            KerwanBossFightUpdateKerwanBossVars *boss_pvars = ((KerwanFightMoby *)moby_array)[pvars->moby_index].boss_pvars;
            if (boss_pvars->unk_40 / (f32)boss_pvars->unk_44 < pvars->unk_28) {
                f32 *t = (f32 *)((u8 *)((KerwanFightMoby *)(moby_array + (pvars->moby_index4 << 8)))->boss_pvars + 0x7C);
                approach_eased(t, &pvars->unk_34[4], 0.0f, 0.016f, 0.004f, 0.40000004f);
                if (*t < 0.05f) {
                    *t = 0.0f;
                    pvars->unk_3C = 1;
                    boss_pvars->unk_1E8 = 1;
                }
            }
        }
        if (pvars->target != 0) {
            ((vu0_v4 *) pvars->target)->z = D_L16_001DF658;
            ((vu0_v4 *) pvars->target)->y = D_L16_001DF660;
            ((vu0_v4 *) pvars->target)->x = D_L16_001DF65C;
            func_L16_00402D30(0, pvars->target);
        }
        hero.pickup_instant = 1;
        hero.unk_214 = 2;
        if (hero.pos.z < pvars->unk_24) {
            if (hero.state != 0x79) {
                hero_change_state(0x79, 1);
            }
            break;
        }
        if (moby_is_triggered(moby_array + (pvars->moby_index << 8)) == 0) break;
        if (hero.health <= 0) break;
        moby_set_state((s32)moby, 4, -1);
        break;
    case 4:
        if (hero.health <= 0) break;
        if (hero.state == 0x79) break;
        if (moby_state_entered(moby)) {
            kerwan_boss_arena_set_visible(moby, 0, 1);
            if (pvars->target != 0) {
                camera_volume_remove(0, pvars->target);
                pvars->target = 0;
            }
            if (moby->prev_state == 3 && !(D_00142C50[0] & 0x10000) && popup_queue_push(D_L16_001E9680, 0xB0)) {
                popup_queue_show_next(D_L16_001E9680);
                scene_start_fade_begin();
            }
            ((KerwanFightMoby *)moby_array)[pvars->moby_index].mode_flags |= 0x41;
            ((KerwanFightMoby *)moby_array)[pvars->moby_index].mode_flags &= 0xEFFF;
            ((KerwanFightMoby *)moby_array)[pvars->moby_index].collision = 0;
            moby_sounds_stop(moby_array + (pvars->moby_index << 8), 1);
            break;
        }
        ((KerwanFightMoby *)moby_array)[pvars->moby_index].mode_flags |= 0x41;
        ((KerwanFightMoby *)moby_array)[pvars->moby_index].mode_flags &= 0xEFFF;
        ((KerwanFightMoby *)moby_array)[pvars->moby_index].collision = 0;
        moby_sounds_stop(moby_array + (pvars->moby_index << 8), 1);
        group_ids = moby_group_table[pvars->moby_group_index2];
        while ((pvars->moby_group_index2 & 0xFF) != 0xFF && pvars->moby_group_index2 <= moby_group_max_id_kerwan_sda && group_ids != 0 &&
               (group_ids[-1] >= 0 || group_ids == moby_group_table[pvars->moby_group_index2])) {
            struct Moby *grouped = (struct Moby *)(moby_array + ((*(u16 *)group_ids & 0x7FFF) << 8));
            if (grouped == 0) break;
            grouped->mode_flags = (grouped->mode_flags | 0x41) & 0xEFFF;
            grouped->collision = 0;
            moby_sounds_stop(grouped, 1);
            group_ids++;
        }
        progress_flag_set(moby->mission);
        hero_teleport(cuboids + (pvars->cuboid_index2 << 7) + 0x30, cuboids + (pvars->cuboid_index2 << 7) + 0x70, 0, 1);
        story_flags[0x28] = 1;
        hero.pack_moves_locked = 0;
        hero.pickup_instant = 0;
        objectives_refresh_all();
        moby->mode_flags |= 2;
        break;
    }
}
/* localdecomp:end func_L16_003E9660 */

/* localdecomp:start func_L16_003E9ED8 */
typedef struct {
    /* 0x00 */ u8 unk_00[0x34];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0x32];
    /* 0x68 */ void *unk_68;
    /* 0x6C */ u8 unk_6C[0x2C];
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ u8 unk_9C[0x64];
} M_003E9ED8;
typedef struct {
    /* 0x00 */ u8 unk_00[0x70];
    /* 0x70 */ M_003E9ED8 *owner;
    /* 0x74 */ s32 moby_index;
} KerwanArenaAnchorVars;
typedef struct {
    /* 0x000 */ u8 unk_00[0x1F0];
    /* 0x1F0 */ s32 unk_1F0[6];
} W_003E9ED8;
typedef struct {
    /* 0x00 */ s32 moby_index;
    /* 0x04 */ s32 moby_index2;
    /* 0x08 */ u8 unk_08[8];
    /* 0x10 */ s32 unk_10;
} P_003E9ED8;
__asm__(".extern D_L16_001E015C, 16");
__asm__(".extern D_001E015C_sda, 4");
__asm__(".extern D_001E0198_sda, 4");
extern void path_vehicle_set_running(u8 *, s32);

/* Shows or hides the boss arena's anchor mobys and the mobys linked to them. With the last
   argument zero it instead removes them all, together with the arena's moby group and their
   companions. */
void kerwan_boss_arena_set_visible(struct Moby *moby, s32 visible, s32 toggle_only) {
    struct KerwanBossL16Vars *pvars = moby->pvar;
    W_003E9ED8 *boss_pvars;
    s16 *group_ids;
    M_003E9ED8 *m;

    if (pvars->moby_index == -1) return;
    boss_pvars = ((M_003E9ED8 *)moby_array)[pvars->moby_index].unk_68;
    if (boss_pvars->unk_1F0[2] == -1) return;
    path_vehicle_set_running(moby_array + (boss_pvars->unk_1F0[2] << 8), visible);
    path_vehicle_set_running(moby_array + (boss_pvars->unk_1F0[5] << 8), visible);
    if (toggle_only != 0) {
        u8 *mobys = moby_array_sda;
        if (visible != 0) {
            ((M_003E9ED8 *)mobys)[((KerwanArenaAnchorVars *)((M_003E9ED8 *)mobys)[boss_pvars->unk_1F0[0]].unk_68)->moby_index].unk_34 &= ~2;
            ((M_003E9ED8 *)mobys)[((KerwanArenaAnchorVars *)((M_003E9ED8 *)mobys)[boss_pvars->unk_1F0[3]].unk_68)->moby_index].unk_34 &= ~2;
            ((M_003E9ED8 *)mobys)[boss_pvars->unk_1F0[0]].unk_34 &= ~2;
            ((M_003E9ED8 *)mobys)[boss_pvars->unk_1F0[1]].unk_34 &= ~2;
            ((M_003E9ED8 *)mobys)[boss_pvars->unk_1F0[2]].unk_34 &= ~2;
            ((M_003E9ED8 *)mobys)[boss_pvars->unk_1F0[3]].unk_34 &= ~2;
            ((M_003E9ED8 *)mobys)[boss_pvars->unk_1F0[4]].unk_34 &= ~2;
            ((M_003E9ED8 *)mobys)[boss_pvars->unk_1F0[5]].unk_34 &= ~2;
        } else {
            ((M_003E9ED8 *)mobys)[((KerwanArenaAnchorVars *)((M_003E9ED8 *)mobys)[boss_pvars->unk_1F0[0]].unk_68)->moby_index].unk_34 |= 2;
            ((M_003E9ED8 *)mobys)[((KerwanArenaAnchorVars *)((M_003E9ED8 *)mobys)[boss_pvars->unk_1F0[3]].unk_68)->moby_index].unk_34 |= 2;
            ((M_003E9ED8 *)mobys)[boss_pvars->unk_1F0[0]].unk_34 |= 2;
            ((M_003E9ED8 *)mobys)[boss_pvars->unk_1F0[1]].unk_34 |= 2;
            ((M_003E9ED8 *)mobys)[boss_pvars->unk_1F0[2]].unk_34 |= 2;
            ((M_003E9ED8 *)mobys)[boss_pvars->unk_1F0[3]].unk_34 |= 2;
            ((M_003E9ED8 *)mobys)[boss_pvars->unk_1F0[4]].unk_34 |= 2;
            ((M_003E9ED8 *)mobys)[boss_pvars->unk_1F0[5]].unk_34 |= 2;
        }
        return;
    }
    {
        m = (M_003E9ED8 *)(moby_array + (((KerwanArenaAnchorVars *)((M_003E9ED8 *)moby_array)[boss_pvars->unk_1F0[0]].unk_68)->moby_index << 8));
        m->unk_34 = (m->unk_34 | 0x41) & 0xEFFF;
        m->unk_98 = 0;
        moby_sounds_stop(m, 1);
        ((KerwanArenaAnchorVars *)m->unk_68)->owner->unk_34 |= 0x41;
        ((KerwanArenaAnchorVars *)m->unk_68)->owner->unk_34 &= 0xEFFF;
        ((KerwanArenaAnchorVars *)m->unk_68)->owner->unk_98 = 0;
        moby_sounds_stop(((KerwanArenaAnchorVars *)m->unk_68)->owner, 1);
    }
    {
        m = (M_003E9ED8 *)(moby_array + (((KerwanArenaAnchorVars *)((M_003E9ED8 *)moby_array)[boss_pvars->unk_1F0[3]].unk_68)->moby_index << 8));
        m->unk_34 = (m->unk_34 | 0x41) & 0xEFFF;
        m->unk_98 = 0;
        moby_sounds_stop(m, 1);
        ((KerwanArenaAnchorVars *)m->unk_68)->owner->unk_34 |= 0x41;
        ((KerwanArenaAnchorVars *)m->unk_68)->owner->unk_34 &= 0xEFFF;
        ((KerwanArenaAnchorVars *)m->unk_68)->owner->unk_98 = 0;
        moby_sounds_stop(((KerwanArenaAnchorVars *)m->unk_68)->owner, 1);
    }
    ((M_003E9ED8 *)moby_array)[boss_pvars->unk_1F0[0]].unk_34 |= 0x41;
    ((M_003E9ED8 *)moby_array)[boss_pvars->unk_1F0[0]].unk_34 &= 0xEFFF;
    ((M_003E9ED8 *)moby_array)[boss_pvars->unk_1F0[0]].unk_98 = 0;
    moby_sounds_stop(((moby_array + (boss_pvars->unk_1F0[0] << 8))), 1);
    ((M_003E9ED8 *)moby_array)[boss_pvars->unk_1F0[1]].unk_34 |= 0x41;
    ((M_003E9ED8 *)moby_array)[boss_pvars->unk_1F0[1]].unk_34 &= 0xEFFF;
    ((M_003E9ED8 *)moby_array)[boss_pvars->unk_1F0[1]].unk_98 = 0;
    moby_sounds_stop(((moby_array + (boss_pvars->unk_1F0[1] << 8))), 1);
    ((M_003E9ED8 *)moby_array)[boss_pvars->unk_1F0[2]].unk_34 |= 0x41;
    ((M_003E9ED8 *)moby_array)[boss_pvars->unk_1F0[2]].unk_34 &= 0xEFFF;
    ((M_003E9ED8 *)moby_array)[boss_pvars->unk_1F0[2]].unk_98 = 0;
    moby_sounds_stop(((moby_array + (boss_pvars->unk_1F0[2] << 8))), 1);
    ((M_003E9ED8 *)moby_array)[boss_pvars->unk_1F0[3]].unk_34 |= 0x41;
    ((M_003E9ED8 *)moby_array)[boss_pvars->unk_1F0[3]].unk_34 &= 0xEFFF;
    ((M_003E9ED8 *)moby_array)[boss_pvars->unk_1F0[3]].unk_98 = 0;
    moby_sounds_stop(((moby_array + (boss_pvars->unk_1F0[3] << 8))), 1);
    ((M_003E9ED8 *)moby_array)[boss_pvars->unk_1F0[4]].unk_34 |= 0x41;
    ((M_003E9ED8 *)moby_array)[boss_pvars->unk_1F0[4]].unk_34 &= 0xEFFF;
    ((M_003E9ED8 *)moby_array)[boss_pvars->unk_1F0[4]].unk_98 = 0;
    moby_sounds_stop(((moby_array + (boss_pvars->unk_1F0[4] << 8))), 1);
    ((M_003E9ED8 *)moby_array)[boss_pvars->unk_1F0[5]].unk_34 |= 0x41;
    ((M_003E9ED8 *)moby_array)[boss_pvars->unk_1F0[5]].unk_34 &= 0xEFFF;
    ((M_003E9ED8 *)moby_array)[boss_pvars->unk_1F0[5]].unk_98 = 0;
    moby_sounds_stop(((moby_array + (boss_pvars->unk_1F0[5] << 8))), 1);
    group_ids = moby_group_table[pvars->moby_group_index];
    while ((pvars->moby_group_index & 0xFF) != 0xFF && pvars->moby_group_index <= moby_group_max_id_kerwan_sda && group_ids != 0 && (group_ids[-1] >= 0 || group_ids == moby_group_table[pvars->moby_group_index])) {
        P_003E9ED8 *v;
        m = (M_003E9ED8 *)(moby_array + ((*(u16 *)group_ids & 0x7FFF) << 8));
        if (m == 0) return;
        m->unk_34 = (m->unk_34 | 0x41) & 0xEFFF;
        m->unk_98 = 0;
        moby_sounds_stop(m, 1);
        v = m->unk_68;
        if (v->moby_index >= 0) {
            u8 *mobys = moby_array_sda;
            ((M_003E9ED8 *)mobys)[v->moby_index].unk_34 |= 0x41;
            ((M_003E9ED8 *)mobys)[v->moby_index].unk_34 &= 0xEFFF;
            ((M_003E9ED8 *)mobys)[v->moby_index].unk_98 = 0;
            moby_sounds_stop(mobys + (v->moby_index << 8), 1);
        }
        if (v->moby_index2 >= 0) {
            u8 *mobys = moby_array_sda;
            ((M_003E9ED8 *)mobys)[v->moby_index2].unk_34 |= 0x41;
            ((M_003E9ED8 *)mobys)[v->moby_index2].unk_34 &= 0xEFFF;
            ((M_003E9ED8 *)mobys)[v->moby_index2].unk_98 = 0;
            moby_sounds_stop(mobys + (v->moby_index2 << 8), 1);
        }
        group_ids++;
    }
}
/* localdecomp:end func_L16_003E9ED8 */
