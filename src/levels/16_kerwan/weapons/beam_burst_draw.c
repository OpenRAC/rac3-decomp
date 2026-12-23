#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_16.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_16.h"
#include "names/levels/shared.h"
#include "names/variants/levels/16_kerwan/weapons/beam_burst_draw.h"

/* localdecomp:start func_L16_003E93F8 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_003E93F8;

typedef struct {
    V_003E93F8 v[4];
    f32 f40[4];
    f32 t[4];
    f32 f60;
    f32 f64;
    u8 p68[6];
    u8 b6E;
    u8 p6F;
    V_003E93F8 v70;
    V_003E93F8 v80;
} BeamBurst;

extern void random_point_around(V_003E93F8 *, V_003E93F8 *, f32, f32);
extern f32 vec_distance_xy(void *, void *);
extern f32 rand_range(f32, f32);
extern void beam_burst_draw_pulse(void *, u8 *, f32 *);
__asm__(".extern D_L16_001DF63C, 4");
extern f32 beam_burst_age_base;
__asm__(".extern D_L16_001DF640, 4");
extern f32 beam_burst_lifetime;

/* Draw callback of a beam burst: draws its four beams, the first ones steady and the rest
   pulsing; a pulsing beam that has finished is moved to a new random point and restarted. */
void beam_burst_draw(u8 *moby) {
    BeamBurst *pvars = *(BeamBurst **)(moby + 0x68);
    s32 i;

    for (i = 0; i < 4; i++) {
        if (i < (s32)(pvars->b6E * 0.5f)) {
            beam_burst_draw_steady(moby, (u8 *)&pvars->v[i], &pvars->t[i]);
        } else {
            if (beam_burst_age_base + beam_burst_lifetime < pvars->v[i].w) {
                f32 dist;
                random_point_around(&pvars->v[i], &pvars->v70, 0.25f, 0.75f);
                dist = vec_distance_xy(&pvars->v[i], &pvars->v80);
                if (pvars->f60 * 0.4f < dist) {
                    random_point_around(&pvars->v[i], &pvars->v80, 1.0f, 3.0f);
                }
                pvars->v70 = pvars->v[i];
                pvars->v[i].w = beam_burst_age_base + rand_range(0.0f, 0.3f);
                pvars->t[i] = pvars->f64 * rand_range(0.75f, 0.95f);
            }
            beam_burst_draw_pulse(moby, (u8 *)&pvars->v[i], &pvars->t[i]);
        }
    }
}
/* localdecomp:end func_L16_003E93F8 */

/* localdecomp:start func_L16_003E95A8 */
extern void draw_callback3_add(void *, u8 *);
extern f32 vec_distance_xy(void *, void *);
extern void moby_set_state(s32, s32, s32);
extern void moby_remove(void *);
extern void beam_burst_draw();
extern u8 hero_position[];

/* Update of a beam burst: registers its draw callback every frame while the hero is within 40
   units, and removes the moby once he is farther away. */
void beam_burst_update(u8 *moby) {
    s32 state = moby[0x20];
    f32 dist;

    switch (state) {
    case 0:
        moby_set_state((s32)moby, 1, -1);
        break;
    case 1:
        draw_callback3_add(beam_burst_draw, moby);
        dist = vec_distance_xy(hero_position, moby + 0x10);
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
/* log:
   v1: first draft (struct layout from the offsets): 436 diff; M padding fixed, gp floats hinted: 395.
   6694/6690 as one || chain, scalar externs in the lui form, mobys loaded before the head test: 336.
   qzero for the zeroed vector, f98 before b30: 38. const on the .lit floats (loads move over stores): 25.
   loop 2 with its own pointer and q++ after the call: 23; hero stores reordered: 21;
   `player_bolts`[2] store after b.z: 5; `objectives_refresh_all` returns s32 (as in src/frontbin/39E5E0.c): MATCH.
*/
typedef struct {
    u8 p0[0x40];
    f32 f40;
    s16 h44;
    u8 p46[0x1E8 - 0x46];
    s32 f1E8;
} KerwanBossVars;

typedef struct {
    u8 p0[0x10];
    s32 f10;
    u8 p14[0x30];
    u16 h44;
} KerwanGroupMobyClass;

typedef struct {
    u8 p0[0x10];
    V_003E93F8 v10;
    u8 p20[4];
    KerwanGroupMobyClass *f24;
    u8 p28[8];
    u8 b30;
    u8 p31;
    u16 h32;
    u16 h34;
    u8 p36[0x68 - 0x36];
    void *f68;
    u8 p6C[0x98 - 0x6C];
    s32 f98;
    u8 p9C[0xF8 - 0x9C];
    f32 fF8;
    u8 pFC[4];
} KerwanFightMoby;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    u8 p18[4];
    s32 f1C;
    s32 f20;
    f32 f24;
    f32 f28;
    s32 f2C;
    f32 *f30;
    u8 p34[4];
    u8 f38[4];
    s32 f3C;
    s32 f40;
} KerwanBossFight;

typedef struct {
    u8 p0[0x88];
    f32 f88;
    u8 p8C[0x214 - 0x8C];
    s16 h214;
    u8 p216[0x25C4 - 0x216];
    s32 f25C4;
    u8 p25C8[0x25F3 - 0x25C8];
    u8 b25F3;
    u8 p25F4[0x2850 - 0x25F4];
    s32 f2850;
    u8 p2854[0x2884 - 0x2854];
    s16 h2884;
} KerwanFightHero;

extern s32 level_chunk_is_current_at(void *);
extern s32 moby_state_entered(void *);
extern void kerwan_boss_arena_set_visible(u8 *, s32, s32);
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
extern u8 hero_position[];
extern KerwanFightHero hero;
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
void kerwan_boss_fight_update(u8 *moby) {
    KerwanBossFight *pvars;
    KerwanFightMoby *m;
    s16 *group_ids;
    u8 *mobys;

    if (level_chunk_is_current_at(moby + 0x10) == 0) return;
    if (game_mode_current == 1 || game_mode_current == 2 || D_L16_001D6690 == 1 || D_L16_001D6690 == 2) return;
    pvars = *(KerwanBossFight **)(moby + 0x68);
    switch (moby[0x20]) {
    case 0:
        pvars->f30 = 0;
        pvars->f2C = 0;
        if (progress_flags[level_current][moby[0xB0]] & 0x80) {
            moby_set_state((s32)moby, 4, -1);
        } else {
            moby_set_state((s32)moby, 1, -1);
        }
        break;
    case 1:
        if (moby_state_entered(moby)) {
            kerwan_boss_arena_set_visible(moby, 0, 1);
        }
        if ((progress_flags[level_current][pvars->f14] & 0x80) && point_in_cuboid(hero_position, pvars->f20, 0)) {
            if (++pvars->f2C > 50) {
                moby_set_state((s32)moby, 2, -1);
            }
        } else {
            timer_tick(&pvars->f2C);
        }
        if (!(progress_flags[level_current][pvars->f14] & 0x80) && moby_is_triggered(moby)) {
            progress_flag_set(pvars->f14);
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
            V_003E93F8 boss_pos, hero_pos, angles;
            kerwan_boss_arena_set_visible(moby, 1, 1);
            group_ids = moby_group_table[pvars->f10];
            while ((mobys = moby_array_sda, (pvars->f10 & 0xFF) != 0xFF) && pvars->f10 <= moby_group_max_id_kerwan && group_ids != 0 &&
                   (group_ids[-1] >= 0 || group_ids == moby_group_table[pvars->f10])) {
                KerwanGroupMobyClass *c;
                m = (KerwanFightMoby *)(moby_array + ((*(u16 *)group_ids & 0x7FFF) << 8));
                mobys = moby_array;
                if (m == 0) break;
                m->h34 &= 0xFFBE;
                c = m->f24;
                m->h34 |= c->h44 & 0x1000;
                m->f98 = c->f10;
                m->b30 = 0xFF;
                m->h32 = 0xFF;
                group_ids++;
                item_machine_init((u8 *)m);
            }
            boss_pos = ((KerwanFightMoby *)mobys)[pvars->f4].v10;
            boss_pos.z += kerwan_fight_teleport_lift;
            hero_pos = ((KerwanFightMoby *)mobys)[pvars->f8].v10;
            hero_pos.z += kerwan_fight_teleport_lift;
            hero.f2850 = player_bolts[2];
            ((KerwanFightMoby *)mobys)[pvars->f0].v10 = boss_pos;
            ((KerwanFightMoby *)moby_array)[pvars->f0].fF8 = fast_atan2(hero_pos.x - boss_pos.x, hero_pos.y - boss_pos.y);
            qzero(&angles);
            angles.z = fast_atan2(boss_pos.x - hero_pos.x, boss_pos.y - hero_pos.y);
            hero_teleport(&hero_pos, &angles, 0, 1);
            hero.h2884 = 1;
            moby_set_state((s32)(moby_array + (pvars->f0 << 8)), 2, 1);
            if (pvars->f30 == 0) {
                pvars->f30 = (f32 *)camera_volume_add(0, 5);
            }
        }
        hero_ground_carry_hold_kerwan(2);
        if (pvars->f3C == 0) {
            KerwanBossVars *boss_pvars = (KerwanBossVars *)((KerwanFightMoby *)moby_array)[pvars->f0].f68;
            if (boss_pvars->f40 / (f32)boss_pvars->h44 < pvars->f28) {
                f32 *t = (f32 *)((u8 *)((KerwanFightMoby *)(moby_array + (pvars->fC << 8)))->f68 + 0x7C);
                approach_eased(t, pvars->f38, 0.0f, 0.016f, 0.004f, 0.40000004f);
                if (*t < 0.05f) {
                    *t = 0.0f;
                    pvars->f3C = 1;
                    boss_pvars->f1E8 = 1;
                }
            }
        }
        if (pvars->f30 != 0) {
            pvars->f30[2] = D_L16_001DF658;
            pvars->f30[1] = D_L16_001DF660;
            pvars->f30[0] = D_L16_001DF65C;
            func_L16_00402D30(0, pvars->f30);
        }
        hero.b25F3 = 1;
        hero.h214 = 2;
        if (hero.f88 < pvars->f24) {
            if (hero.f25C4 != 0x79) {
                hero_change_state(0x79, 1);
            }
            break;
        }
        if (moby_is_triggered(moby_array + (pvars->f0 << 8)) == 0) break;
        if (hero.f2850 <= 0) break;
        moby_set_state((s32)moby, 4, -1);
        break;
    case 4:
        if (hero.f2850 <= 0) break;
        if (hero.f25C4 == 0x79) break;
        if (moby_state_entered(moby)) {
            kerwan_boss_arena_set_visible(moby, 0, 1);
            if (pvars->f30 != 0) {
                camera_volume_remove(0, pvars->f30);
                pvars->f30 = 0;
            }
            if (moby[0x94] == 3 && !(D_00142C50[0] & 0x10000) && popup_queue_push(D_L16_001E9680, 0xB0)) {
                popup_queue_show_next(D_L16_001E9680);
                scene_start_fade_begin();
            }
            ((KerwanFightMoby *)moby_array)[pvars->f0].h34 |= 0x41;
            ((KerwanFightMoby *)moby_array)[pvars->f0].h34 &= 0xEFFF;
            ((KerwanFightMoby *)moby_array)[pvars->f0].f98 = 0;
            moby_sounds_stop(moby_array + (pvars->f0 << 8), 1);
            break;
        }
        ((KerwanFightMoby *)moby_array)[pvars->f0].h34 |= 0x41;
        ((KerwanFightMoby *)moby_array)[pvars->f0].h34 &= 0xEFFF;
        ((KerwanFightMoby *)moby_array)[pvars->f0].f98 = 0;
        moby_sounds_stop(moby_array + (pvars->f0 << 8), 1);
        group_ids = moby_group_table[pvars->f40];
        while ((pvars->f40 & 0xFF) != 0xFF && pvars->f40 <= moby_group_max_id_kerwan_sda && group_ids != 0 &&
               (group_ids[-1] >= 0 || group_ids == moby_group_table[pvars->f40])) {
            KerwanFightMoby *grouped = (KerwanFightMoby *)(moby_array + ((*(u16 *)group_ids & 0x7FFF) << 8));
            if (grouped == 0) break;
            grouped->h34 = (grouped->h34 | 0x41) & 0xEFFF;
            grouped->f98 = 0;
            moby_sounds_stop(grouped, 1);
            group_ids++;
        }
        progress_flag_set(moby[0xB0]);
        hero_teleport(cuboids + (pvars->f1C << 7) + 0x30, cuboids + (pvars->f1C << 7) + 0x70, 0, 1);
        story_flags[0x28] = 1;
        hero.h2884 = 0;
        hero.b25F3 = 0;
        objectives_refresh_all();
        *(u16 *)(moby + 0x34) |= 2;
        break;
    }
}
/* localdecomp:end func_L16_003E9660 */

/* localdecomp:start func_L16_003E9ED8 */
typedef struct { u8 p0[0x34]; u16 h34; u8 p36[0x32]; void *f68; u8 p6C[0x2C]; s32 f98; u8 p9C[0x64]; } M_003E9ED8;
typedef struct { u8 p0[0x70]; M_003E9ED8 *f70; s32 f74; } KerwanArenaAnchorVars;
typedef struct { u8 p0[0x1F0]; s32 a1F0[6]; } W_003E9ED8;
typedef struct { s32 f0; s32 f4; u8 p8[8]; s32 f10; } P_003E9ED8;
extern s16 *moby_group_table[];
extern u8 *moby_array;
__asm__(".extern D_L16_001E015C, 16");
extern u8 *moby_array_sda;
__asm__(".extern D_001E015C_sda, 4");
extern s32 moby_group_max_id_kerwan_sda;
__asm__(".extern D_001E0198_sda, 4");
extern void moby_sounds_stop(void *, s32);
extern void path_vehicle_set_running(u8 *, s32);

/* Shows or hides the boss arena's anchor mobys and the mobys linked to them. With the last
   argument zero it instead removes them all, together with the arena's moby group and their
   companions. */
void kerwan_boss_arena_set_visible(u8 *moby, s32 visible, s32 toggle_only) {
    P_003E9ED8 *pvars = *(P_003E9ED8 **)(moby + 0x68);
    W_003E9ED8 *boss_pvars;
    s16 *group_ids;
    M_003E9ED8 *m;

    if (pvars->f0 == -1) return;
    boss_pvars = (W_003E9ED8 *)((M_003E9ED8 *)moby_array)[pvars->f0].f68;
    if (boss_pvars->a1F0[2] == -1) return;
    path_vehicle_set_running(moby_array + (boss_pvars->a1F0[2] << 8), visible);
    path_vehicle_set_running(moby_array + (boss_pvars->a1F0[5] << 8), visible);
    if (toggle_only != 0) {
        u8 *mobys = moby_array_sda;
        if (visible != 0) {
            ((M_003E9ED8 *)mobys)[((KerwanArenaAnchorVars *)((M_003E9ED8 *)mobys)[boss_pvars->a1F0[0]].f68)->f74].h34 &= ~2;
            ((M_003E9ED8 *)mobys)[((KerwanArenaAnchorVars *)((M_003E9ED8 *)mobys)[boss_pvars->a1F0[3]].f68)->f74].h34 &= ~2;
            ((M_003E9ED8 *)mobys)[boss_pvars->a1F0[0]].h34 &= ~2;
            ((M_003E9ED8 *)mobys)[boss_pvars->a1F0[1]].h34 &= ~2;
            ((M_003E9ED8 *)mobys)[boss_pvars->a1F0[2]].h34 &= ~2;
            ((M_003E9ED8 *)mobys)[boss_pvars->a1F0[3]].h34 &= ~2;
            ((M_003E9ED8 *)mobys)[boss_pvars->a1F0[4]].h34 &= ~2;
            ((M_003E9ED8 *)mobys)[boss_pvars->a1F0[5]].h34 &= ~2;
        } else {
            ((M_003E9ED8 *)mobys)[((KerwanArenaAnchorVars *)((M_003E9ED8 *)mobys)[boss_pvars->a1F0[0]].f68)->f74].h34 |= 2;
            ((M_003E9ED8 *)mobys)[((KerwanArenaAnchorVars *)((M_003E9ED8 *)mobys)[boss_pvars->a1F0[3]].f68)->f74].h34 |= 2;
            ((M_003E9ED8 *)mobys)[boss_pvars->a1F0[0]].h34 |= 2;
            ((M_003E9ED8 *)mobys)[boss_pvars->a1F0[1]].h34 |= 2;
            ((M_003E9ED8 *)mobys)[boss_pvars->a1F0[2]].h34 |= 2;
            ((M_003E9ED8 *)mobys)[boss_pvars->a1F0[3]].h34 |= 2;
            ((M_003E9ED8 *)mobys)[boss_pvars->a1F0[4]].h34 |= 2;
            ((M_003E9ED8 *)mobys)[boss_pvars->a1F0[5]].h34 |= 2;
        }
        return;
    }
    {
        m = (M_003E9ED8 *)(moby_array + (((KerwanArenaAnchorVars *)((M_003E9ED8 *)moby_array)[boss_pvars->a1F0[0]].f68)->f74 << 8));
        m->h34 = (m->h34 | 0x41) & 0xEFFF;
        m->f98 = 0;
        moby_sounds_stop(m, 1);
        ((KerwanArenaAnchorVars *)m->f68)->f70->h34 |= 0x41;
        ((KerwanArenaAnchorVars *)m->f68)->f70->h34 &= 0xEFFF;
        ((KerwanArenaAnchorVars *)m->f68)->f70->f98 = 0;
        moby_sounds_stop(((KerwanArenaAnchorVars *)m->f68)->f70, 1);
    }
    {
        m = (M_003E9ED8 *)(moby_array + (((KerwanArenaAnchorVars *)((M_003E9ED8 *)moby_array)[boss_pvars->a1F0[3]].f68)->f74 << 8));
        m->h34 = (m->h34 | 0x41) & 0xEFFF;
        m->f98 = 0;
        moby_sounds_stop(m, 1);
        ((KerwanArenaAnchorVars *)m->f68)->f70->h34 |= 0x41;
        ((KerwanArenaAnchorVars *)m->f68)->f70->h34 &= 0xEFFF;
        ((KerwanArenaAnchorVars *)m->f68)->f70->f98 = 0;
        moby_sounds_stop(((KerwanArenaAnchorVars *)m->f68)->f70, 1);
    }
    ((M_003E9ED8 *)moby_array)[boss_pvars->a1F0[0]].h34 |= 0x41;
    ((M_003E9ED8 *)moby_array)[boss_pvars->a1F0[0]].h34 &= 0xEFFF;
    ((M_003E9ED8 *)moby_array)[boss_pvars->a1F0[0]].f98 = 0;
    moby_sounds_stop(((M_003E9ED8 *)(moby_array + (boss_pvars->a1F0[0] << 8))), 1);
    ((M_003E9ED8 *)moby_array)[boss_pvars->a1F0[1]].h34 |= 0x41;
    ((M_003E9ED8 *)moby_array)[boss_pvars->a1F0[1]].h34 &= 0xEFFF;
    ((M_003E9ED8 *)moby_array)[boss_pvars->a1F0[1]].f98 = 0;
    moby_sounds_stop(((M_003E9ED8 *)(moby_array + (boss_pvars->a1F0[1] << 8))), 1);
    ((M_003E9ED8 *)moby_array)[boss_pvars->a1F0[2]].h34 |= 0x41;
    ((M_003E9ED8 *)moby_array)[boss_pvars->a1F0[2]].h34 &= 0xEFFF;
    ((M_003E9ED8 *)moby_array)[boss_pvars->a1F0[2]].f98 = 0;
    moby_sounds_stop(((M_003E9ED8 *)(moby_array + (boss_pvars->a1F0[2] << 8))), 1);
    ((M_003E9ED8 *)moby_array)[boss_pvars->a1F0[3]].h34 |= 0x41;
    ((M_003E9ED8 *)moby_array)[boss_pvars->a1F0[3]].h34 &= 0xEFFF;
    ((M_003E9ED8 *)moby_array)[boss_pvars->a1F0[3]].f98 = 0;
    moby_sounds_stop(((M_003E9ED8 *)(moby_array + (boss_pvars->a1F0[3] << 8))), 1);
    ((M_003E9ED8 *)moby_array)[boss_pvars->a1F0[4]].h34 |= 0x41;
    ((M_003E9ED8 *)moby_array)[boss_pvars->a1F0[4]].h34 &= 0xEFFF;
    ((M_003E9ED8 *)moby_array)[boss_pvars->a1F0[4]].f98 = 0;
    moby_sounds_stop(((M_003E9ED8 *)(moby_array + (boss_pvars->a1F0[4] << 8))), 1);
    ((M_003E9ED8 *)moby_array)[boss_pvars->a1F0[5]].h34 |= 0x41;
    ((M_003E9ED8 *)moby_array)[boss_pvars->a1F0[5]].h34 &= 0xEFFF;
    ((M_003E9ED8 *)moby_array)[boss_pvars->a1F0[5]].f98 = 0;
    moby_sounds_stop(((M_003E9ED8 *)(moby_array + (boss_pvars->a1F0[5] << 8))), 1);
    group_ids = (s16 *)moby_group_table[pvars->f10];
    while ((pvars->f10 & 0xFF) != 0xFF && pvars->f10 <= moby_group_max_id_kerwan_sda && group_ids != 0 && (group_ids[-1] >= 0 || group_ids == moby_group_table[pvars->f10])) {
        P_003E9ED8 *v;
        m = (M_003E9ED8 *)(moby_array + ((*(u16 *)group_ids & 0x7FFF) << 8));
        if (m == 0) return;
        m->h34 = (m->h34 | 0x41) & 0xEFFF;
        m->f98 = 0;
        moby_sounds_stop(m, 1);
        v = (P_003E9ED8 *)m->f68;
        if (v->f0 >= 0) {
            u8 *mobys = moby_array_sda;
            ((M_003E9ED8 *)mobys)[v->f0].h34 |= 0x41;
            ((M_003E9ED8 *)mobys)[v->f0].h34 &= 0xEFFF;
            ((M_003E9ED8 *)mobys)[v->f0].f98 = 0;
            moby_sounds_stop(mobys + (v->f0 << 8), 1);
        }
        if (v->f4 >= 0) {
            u8 *mobys = moby_array_sda;
            ((M_003E9ED8 *)mobys)[v->f4].h34 |= 0x41;
            ((M_003E9ED8 *)mobys)[v->f4].h34 &= 0xEFFF;
            ((M_003E9ED8 *)mobys)[v->f4].f98 = 0;
            moby_sounds_stop(mobys + (v->f4 << 8), 1);
        }
        group_ids++;
    }
}
/* localdecomp:end func_L16_003E9ED8 */
