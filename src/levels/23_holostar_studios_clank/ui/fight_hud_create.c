#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_23.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_23.h"
#include "names/levels/shared.h"
#include "pvars/holostar_studios_clank.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/veldin_records.h"
#include "structs/ui_types.h"
#include "structs/cuboid.h"
#include "structs/stream.h"
#include "structs/globals_gameplay.h"
typedef struct {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
} CameraOverride;
typedef struct {
    /* 0x000 */ u8 pad0[0xC];
    /* 0x00C */ s32 moby_index;
    /* 0x010 */ u8 pad10[0x1C - 0x10];
    /* 0x01C */ s32 unk_1C;
    /* 0x020 */ f32 hero_health_ratio;
    /* 0x024 */ f32 opponent_health_ratio;
    /* 0x028 */ u8 pad28[0x44 - 0x28];
    /* 0x044 */ s32 cuboid_index;
    /* 0x048 */ u8 pad48[0x50 - 0x48];
    /* 0x050 */ s32 cuboid_index2;
    /* 0x054 */ s32 cuboid_index3;
    /* 0x058 */ s32 cuboid_index4;
    /* 0x05C */ s32 cuboid_index5;
    /* 0x060 */ u8 pad60[0x68 - 0x60];
    /* 0x068 */ s32 idle_line_timer;
    /* 0x06C */ u8 pad6C[4];
    /* 0x070 */ f32 last_hero_position[4];
    /* 0x080 */ u8 pad80[0x90 - 0x80];
    /* 0x090 */ s32 group;
    /* 0x094 */ s32 group2;
    /* 0x098 */ s32 group3;
    /* 0x09C */ u8 pad9C[0xD0 - 0x9C];
    /* 0x0D0 */ s32 line_sounds[36];
    /* 0x160 */ s32 queued_line;
    /* 0x164 */ s32 finished_line;
    /* 0x168 */ s32 current_line;
    /* 0x16C */ s32 unk_16C;
} HolostarFightVoiceVars;
typedef struct {
    /* 0x000 */ u8 pad0[8];
    /* 0x008 */ s32 moby_index;
    /* 0x00C */ s32 boss_moby_index;
    /* 0x010 */ struct Moby *owner;
    /* 0x014 */ s32 flag;
    /* 0x018 */ s32 unk_18;
    /* 0x01C */ u8 pad1C[4];
    /* 0x020 */ f32 hero_health_ratio;
    /* 0x024 */ f32 opponent_health_ratio;
    /* 0x028 */ u8 pad28[0x30 - 0x28];
    /* 0x030 */ s32 unk_30;
    /* 0x034 */ u8 pad34[0x3C - 0x34];
    /* 0x03C */ s32 unk_3C;
    /* 0x040 */ u8 pad40[0x64 - 0x40];
    /* 0x064 */ s32 hold_timer;
    /* 0x068 */ u8 pad68[0x80 - 0x68];
    /* 0x080 */ s32 unk_80;
    /* 0x084 */ s32 moby_index3;
    /* 0x088 */ s32 unk_88;
    /* 0x08C */ s32 cuboid_index;
    /* 0x090 */ s32 unk_90;
    /* 0x094 */ u8 pad94[0xB4 - 0x94];
    /* 0x0B4 */ s32 zone;
    /* 0x0B8 */ s32 unk_B8;
    /* 0x0BC */ u8 padBC[4];
    /* 0x0C0 */ s32 unk_C0;
    /* 0x0C4 */ s32 cuboid_index4;
    /* 0x0C8 */ s32 cuboid_index5;
    /* 0x0CC */ s32 cuboid_index6;
    /* 0x0D0 */ u8 padD0[0x160 - 0xD0];
    /* 0x160 */ s32 queued_line;
    /* 0x164 */ s32 finished_line;
    /* 0x168 */ s32 current_line;
    /* 0x16C */ u8 pad16C[0x17C - 0x16C];
    /* 0x17C */ s32 track;
} HolostarFightVars;

extern s32 holostar_fight_phase1_entries;
__asm__(".extern D_L23_001DDF9C, 4");
extern s32 holostar_fight_phase2_entries;
__asm__(".extern D_L23_001DDFA0, 4");

/* localdecomp:start func_L23_003A2068 */
extern s32 game_mode_current;
__asm__(".extern D_L23_001D6694, 16");
extern s32 game_mode_requested;
__asm__(".extern D_L23_001D6690, 16");
extern s32 level_current;
__asm__(".extern D_001D545C, 16");
extern u8 progress_flags[][16];
extern s32 D_00142C60[];
__asm__(".extern D_00142C60, 16");
extern u8 story_flags[];
extern struct Hero hero;
extern u8 popup_queue[];
extern f32 scene_start_fade_level;
__asm__(".extern D_L23_001D6720, 16");
extern f32 fight_fade_out_level_holostar;
__asm__(".extern D_L23_001DEA50, 16");
extern s32 D_L23_001DEC94;
__asm__(".extern D_L23_001DEC94, 16");
extern Cuboid *cuboid_array_holostar;
__asm__(".extern D_L23_001DF240, 16");

extern s32 moby_substate_entered(void *);
extern s32 moby_state_entered(void *);
extern s32 moby_is_triggered(void *);
extern s32 point_in_shape_group(void *, s32);
extern void holostar_fight_setup(struct Moby *);
extern void fight_hud_update(u8 *);
extern void fight_moby_set_destination(u8 *, vu0_v4);
extern void fx_frame_reset_thunk(void *);
extern void holostar_boss_reset_stage(void *);
extern void enemy_1be3_group_release(s32);
extern void screen_fade_in_start(s32, f32);
extern void camera_timed_blend_start(s32, s32, f32);
extern s32 popup_queue_push(void *, s32);
extern s32 popup_queue_show_next(void *);
extern void request_level_change(s32, s32);
extern void autosave_request(s32, s32);
extern s32 objectives_refresh_all(void);
extern void progress_flag_set(s32);
extern u8 *moby_damage_record(void *);
extern void moby_group_set_triggered(s32, s32);
extern f32 approach_float(f32 *, f32, f32);
extern void music_request_track(s32, s32);
extern s32 hud_health_resume(void);
extern void checkpoint_save(u8 *, u8 *);
extern void moby_sounds_stop(void *, s32);
extern s32 game_mode_in_cutscene(void);
extern void hero_death_done(void);
extern void moby_set_state(void *, s32, s32);
void holostar_fight_timer_update(struct Moby *);
void holostar_fight_enter_body1(struct Moby *);
void holostar_fight_enter_body2(struct Moby *);
void holostar_fight_hold_hero(struct Moby *, s32);
void holostar_fight_release_hero(struct Moby *);
void holostar_fight_camera_update(struct Moby *, struct Moby *);
void holostar_fight_voice_update(struct Moby *);
void fight_hud_show(u8 *, s32);
extern u8 *moby_array;
__asm__(".extern D_L23_001DF15C, 16");
extern u8 hero_position[];
extern StreamState sound_stream_state;
extern s32 point_in_cuboid(void *, s32, s32);
extern s32 rand_int(s32, s32);


typedef struct {
    /* 0x000 */ u8 pad_00[0xC];
    /* 0x00C */ s32 unk_0C;
    /* 0x010 */ u8 pad_10[0x380];
    /* 0x390 */ s32 unk_390;
} FightHudCreateMobyArray;


/* Update of the fight controller moby (probably a boss fight): runs the intro, the two phases
   with their voice lines, health bars and arena events, and the ending that sets the progress
   flags and changes level. */
void holostar_fight_update(struct Moby *moby)
{
    struct HolostarFightVars *vars = moby->pvar;
    s32 talk_count;
    u8 *p;
    f32 ratio;
    unsigned long flags;
    vu0_v4 pos;

    if (game_mode_current == 1 || game_mode_current == 2 || game_mode_requested == 1 || game_mode_requested == 2)
        return;
    if (moby->behavior == 0 && moby_substate_entered(moby)) {
        holostar_fight_setup(moby);
        fight_hud_show(moby, 0);
    }
    if (moby->state == 0) {
        if (progress_flags[level_current][vars->flag] & 0x80)
            moby_set_state(moby, 5, 2);
        else
            moby_set_state(moby, 1, 1);
    }
    switch (moby->behavior) {
    case 2:
        if (moby_substate_entered(moby)) {
            holostar_fight_enter_body2(moby);
            fight_hud_show(moby, 1);
        }
        fight_hud_update(moby);
        break;
    case 1:
        if (moby_substate_entered(moby)) {
            holostar_fight_enter_body1(moby);
            fight_hud_show(moby, 0);
        }
        break;
    }
    switch (moby->state) {
    case 1:
        flags = D_00142C60[0];
        if (!((flags >> 2) & 1) && popup_queue_push(popup_queue, 0xC2)) {
            popup_queue_show_next(popup_queue);
            scene_start_fade_level = 2.0f;
            vars->unk_30 = 1;
            break;
        }
        holostar_fight_hold_hero(moby, 500);
        moby_set_state(moby, 2, -1);
        break;
    case 2:
        if (moby_state_entered(moby)) {
            talk_count = holostar_fight_phase1_entries++;
            switch (talk_count) {
            case 0: if (0x12 != vars->current_line && 0x12 != vars->finished_line) vars->queued_line = 0x12; break;
            case 2: if (0x1F != vars->current_line && 0x1F != vars->finished_line) vars->queued_line = 0x1F; break;
            case 4: if (0x20 != vars->current_line && 0x20 != vars->finished_line) vars->queued_line = 0x20; break;
            case 6: if (0x21 != vars->current_line && 0x21 != vars->finished_line) vars->queued_line = 0x21; break;
            case 11: if (0x1E != vars->current_line && 0x1E != vars->finished_line) vars->queued_line = 0x1E; break;
            default: if (0x1D != vars->current_line && 0x1D != vars->finished_line) vars->queued_line = 0x1D; break;
            }
        }
        if (point_in_cuboid(hero_position, vars->cuboid_index2, 0))
            ((struct HeroPosition *)hero_position)->unk_19DC = 0.61086524f;
        else
            ((struct HeroPosition *)hero_position)->unk_19DC = 0.0f;
        ((FightHudCreateMobyArray *)(((struct Moby *)moby_array)[vars->moby_index2].pvar))->unk_0C =
            moby_is_triggered(moby_array + vars->moby_index3 * 0x100);
        if (vars->finished_line == 0 || vars->finished_line == 1 || (vars->hold_timer >= 2 && vars->hold_timer < 10)) {
            holostar_fight_release_hero(moby);
            enemy_1be3_group_release(vars->group_90);
            vars->finished_line = -1;
            vars->current_line = -1;
        }
        if (__builtin_fabsf(hero.pos.z - cuboid_array_holostar[vars->cuboid_index5].position.z) < 1.0f &&
            __builtin_fabsf(((struct Moby *)moby_array)[vars->moby_index].position.z - cuboid_array_holostar[vars->cuboid_index4].position.z) < 1.0f) {
            if (point_in_cuboid(&hero.pos, vars->cuboid_index3, 0)) {
                p = moby_array + (vars->moby_index << 8);
                pos = cuboid_array_holostar[vars->cuboid_index4].position;
                fight_moby_set_destination(p, pos);
            } else {
                p = moby_array + (vars->moby_index << 8);
                pos = cuboid_array_holostar[vars->cuboid_index6].position;
                fight_moby_set_destination(p, pos);
            }
        }
        if (vars->cuboid_index >= 0 && point_in_cuboid(hero_position, vars->cuboid_index, 0)) {
            moby_group_set_triggered(vars->group_88, 1);
            vars->cuboid_index = -1;
        }
        if (vars->finished_line == 0x17)
            moby_set_state(moby, 4, -1);
        if (point_in_shape_group(hero_position, vars->zone))
            moby_set_state(moby, 3, -1);
        break;
    case 3:
        holostar_fight_hold_hero(moby, 2);
        if (fight_fade_out_level_holostar < 1.0f) {
            approach_float(&fight_fade_out_level_holostar, 1.0f, 0.05f);
        } else {
            hero.unk_22A = 0;
            if (moby_state_entered(moby)) {
                s32 k;

                if (sound_stream_state.channels[1].state != 6 && sound_stream_state.channels[1].state != 7) sound_stream_state.channels[1].state = 5;
                if (sound_stream_state.channels[2].state != 6 && sound_stream_state.channels[2].state != 7) sound_stream_state.channels[2].state = 5;
                k = rand_int(8, 0xC);
                if (k != vars->current_line && k != vars->finished_line) vars->queued_line = k;
            }
            if (vars->queued_line == -1 && vars->current_line == -1)
                hero_death_done();
        }
        break;
    case 4:
        if (moby_state_entered(moby))
            camera_timed_blend_start(0, 1, 17.0f);
        if (1.0f <= fight_fade_out_level_holostar) {
            progress_flag_set(vars->flag);
            moby_set_state(moby, 5, 2);
            story_flags[0xC2] = 1;
            checkpoint_save(hero_position, hero_position + 0x10);
            autosave_request(0, -1);
        }
        break;
    case 5:
        if (moby_state_entered(moby)) {
            screen_fade_in_start(0, 12.0f);
            music_request_track(vars->track, -1);
            vars->owner->mode_flags |= 0x41;
            vars->owner->mode_flags &= ~0x1000;
            vars->owner->collision = 0;
            moby_sounds_stop(vars->owner, 1);
            holostar_fight_hold_hero(moby, 500);
        }
        moby_set_state(moby, 6, -1);
        break;
    case 6:
        p = moby_damage_record(moby_array + (vars->boss_moby_index << 8));
        if (p != 0 && ((FightHudCreateData *)p)->unk_04 != 0) {
            ratio = *(f32 *)p / (f32)((FightHudCreateData *)p)->unk_04;
            if (ratio < 0.0f) ratio = 0.0f;
        } else {
            ratio = 1.0f;
        }
        vars->opponent_health_ratio = ratio;
        ratio = (f32)hero.vehicle_health / 1500.0f;
        if (ratio < 0.0f) ratio = 0.0f;
        vars->hero_health_ratio = ratio;
        if (moby_state_entered(moby)) {
            talk_count = holostar_fight_phase2_entries++;
            switch (talk_count) {
            case 0: if (0x10 != vars->current_line && 0x10 != vars->finished_line) vars->queued_line = 0x10; break;
            case 2: if (0x1F != vars->current_line && 0x1F != vars->finished_line) vars->queued_line = 0x1F; break;
            case 4: if (0x20 != vars->current_line && 0x20 != vars->finished_line) vars->queued_line = 0x20; break;
            case 6: if (0x21 != vars->current_line && 0x21 != vars->finished_line) vars->queued_line = 0x21; break;
            case 11: if (0x1E != vars->current_line && 0x1E != vars->finished_line) vars->queued_line = 0x1E; break;
            default: if (0x1D != vars->current_line && 0x1D != vars->finished_line) vars->queued_line = 0x1D; break;
            }
        }
        if (vars->finished_line == 0 || vars->finished_line == 1 || (vars->hold_timer >= 2 && vars->hold_timer < 10)) {
            holostar_fight_release_hero(moby);
            holostar_boss_reset_stage(moby_array + (vars->boss_moby_index << 8));
            vars->finished_line = -1;
            vars->current_line = -1;
        }
        if (vars->hero_health_ratio < 0.0f)
            moby_set_state(moby, 7, -1);
        if (vars->finished_line == 0x1B)
            moby_set_state(moby, 8, -1);
        holostar_fight_camera_update(moby, moby_array + (vars->boss_moby_index << 8));
        break;
    case 7:
        holostar_fight_hold_hero(moby, 2);
        if (fight_fade_out_level_holostar < 1.0f) {
            approach_float(&fight_fade_out_level_holostar, 1.0f, 0.05f);
        } else {
            hero.unk_22A = 0;
            if (moby_state_entered(moby)) {
                s32 k;

                if (sound_stream_state.channels[1].state != 6 && sound_stream_state.channels[1].state != 7) sound_stream_state.channels[1].state = 5;
                if (sound_stream_state.channels[2].state != 6 && sound_stream_state.channels[2].state != 7) sound_stream_state.channels[2].state = 5;
                k = rand_int(8, 0xC);
                if (k != vars->current_line && k != vars->finished_line) vars->queued_line = k;
            }
            if (vars->queued_line == -1 && vars->current_line == -1)
                hero_death_done();
        }
        break;
    case 8:
        if (moby_state_entered(moby))
            fx_frame_reset_thunk(moby);
        if (moby->state_time > 300) {
            if (!(D_00142C60[0] & 1) && popup_queue_push(popup_queue, 0xC0)) {
                popup_queue_push(popup_queue, 0xC1);
                popup_queue_show_next(popup_queue);
                D_L23_001DEC94 = 0;
                vars->unk_3C = 1;
            } else if (!game_mode_in_cutscene()) {
                D_L23_001DEC94 = 2;
                story_flags[0x32] = 1;
                objectives_refresh_all();
                progress_flag_set(vars->flag2);
                hud_health_resume();
                request_level_change(0xD, 1);
                moby_set_state(moby, 9, -1);
            }
        }
        break;
    }
    holostar_fight_voice_update(moby);
    holostar_fight_timer_update(moby);
}
/* localdecomp:end func_L23_003A2068 */

extern s32 moby_group_count_holostar;
__asm__(".extern D_L23_001DF198, 16");
extern u16 *moby_groups[];
extern u8 *scenery_matrices_holostar;
__asm__(".extern D_L23_001E001C, 16");
extern u16 **scenery_groups_holostar;
__asm__(".extern D_L23_001D6764, 16");
extern s32 D_L23_001D6768;
__asm__(".extern D_L23_001D6768, 16");
extern s32 tie_group_has_prop(s32);
extern s32 group_has_class_1ccc(s32);
extern void breakable_scenery_spawn(s32);
extern s32 group_has_class_1cf8(s32);
extern void breakable_prop_b_spawn(s32);
extern s32 group_has_class_1d21(s32);
extern s32 group_has_class_1cce(s32);
extern s32 group_has_class_1ccf(s32);
extern s32 group_has_class_1d51(s32);
extern void breakable_prop_spawn(s32);
extern void fight_hud_create(u8 *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ vu0_q unk_30;
} SceneryMatricesHolostarEntry;


/* localdecomp:start func_L23_003A2A08 */
/* Sets the fight up: moves the mobys of four groups to the points chosen by the level's
   condition checks, empties the first group, resets the controller's variables and creates the
   HUD. */
void holostar_fight_setup(struct Moby *moby)
{
    struct HolostarFightVars *vars = moby->pvar;
    u16 *p0;
    u16 *p1;
    u16 *p2;
    u16 *p3;
    u16 *p;
    struct Moby *member;
    s32 i;
    s32 ff;

    if (vars->unk_48 >= 0 && vars->unk_48 <= moby_group_count_holostar) {
        p0 = moby_groups[vars->unk_48];
        p1 = moby_groups[vars->unk_4C];
        p2 = moby_groups[vars->unk_28];
        p3 = moby_groups[vars->unk_2C];
        for (i = 0; i < D_L23_001D6768; i++) {
            if (tie_group_has_prop(i)) {
                if (p0 == 0)
                    continue;
{
                struct Moby *m0 = moby_array + ((*p0 & 0x7FFF) << 8);
                *(vu0_q *)&m0->position = ((SceneryMatricesHolostarEntry *)scenery_matrices_holostar)[*scenery_groups_holostar[i] & 0x7FFF].unk_30;
                *(s32 *)m0->pvar = i;
                if ((s16)*p0 < 0)
                    p0 = 0;
                else
                    p0++;
                }
            }
            if (group_has_class_1ccc(i))
                breakable_scenery_spawn(i);
            if (group_has_class_1cf8(i))
                breakable_prop_b_spawn(i);
            if (group_has_class_1d21(i)) {
                if (p1 == 0)
                    continue;
{
                struct Moby *m1 = moby_array + ((*p1 & 0x7FFF) << 8);
                *(vu0_q *)&m1->position = ((SceneryMatricesHolostarEntry *)scenery_matrices_holostar)[*scenery_groups_holostar[i] & 0x7FFF].unk_30;
                *(s32 *)m1->pvar = i;
                if ((s16)*p1 < 0)
                    p1 = 0;
                else
                    p1++;
                }
            } else if (group_has_class_1cce(i)) {
                if (p2 == 0)
                    continue;
{
                struct Moby *m2 = moby_array + ((*p2 & 0x7FFF) << 8);
                *(vu0_q *)&m2->position = ((SceneryMatricesHolostarEntry *)scenery_matrices_holostar)[*scenery_groups_holostar[i] & 0x7FFF].unk_30;
                *(s32 *)m2->pvar = i;
                if ((s16)*p2 < 0)
                    p2 = 0;
                else
                    p2++;
                }
            } else if (group_has_class_1ccf(i)) {
                if (p3 == 0)
                    continue;
{
                struct Moby *m3 = moby_array + ((*p3 & 0x7FFF) << 8);
                *(vu0_q *)&m3->position = ((SceneryMatricesHolostarEntry *)scenery_matrices_holostar)[*scenery_groups_holostar[i] & 0x7FFF].unk_30;
                *(s32 *)m3->pvar = i;
                if ((s16)*p3 < 0)
                    p3 = 0;
                else
                    p3++;
                }
            }
            if (group_has_class_1d51(i))
                breakable_prop_spawn(i);
        }
        ff = 0xFF;
        p = moby_groups[vars->unk_48];
        while ((vars->unk_48 & 0xFF) != ff && vars->unk_48 <= moby_group_count_holostar && p != 0 &&
               ((s16)p[-1] >= 0 || p == moby_groups[vars->unk_48])) {
            member = moby_array + ((*p & 0x7FFF) << 8);
            if (member == 0)
                break;
            member->group = 0xFF;
            p++;
        }
        moby_groups[vars->unk_48] = 0;
    }
    vars->owner = 0;
    vars->unk_30 = holostar_fight_phase1_entries > 0;
    vars->unk_A4 = -1;
    vars->unk_A8 = -1;
    vars->queued_line = -1;
    vars->finished_line = -1;
    vars->current_line = -1;
    vars->unk_38 = holostar_fight_phase2_entries > 0;
    vars->unk_34 = 0;
    vars->unk_3C = 0;
    vars->unk_A0 = 0;
    vars->unk_AC = 0;
    vars->idle_line_timer = 0;
    vars->hold_timer = 0;
    *(s32 *)&vars->owner = (s32)hero.body_moby;
    vars->unk_1C = 0;
    vars->target = 0;
    vars->unk_170 = 0;
    vars->unk_16C = -1;
    vars->opponent_health_ratio = 1.0f;
    vars->hero_health_ratio = 1.0f;
    vars->unk_174 = 1.0f;
    qzero(&vars->last_hero_position);
    fight_hud_create(moby);
}
/* localdecomp:end func_L23_003A2A08 */

/* localdecomp:start func_L23_003A2E78 */
__asm__(".extern D_L23_001DF15C, 16");
extern s32 holostar_fight_body1_active;
__asm__(".extern D_001DBD14, 16");
extern void hero_enter_body(s32, s32, void *);
extern void hero_teleport(void *a, void *b, s32 c, s32 d);

/* Gives the player control of the first linked moby (body kind 1, action 0x3F) and teleports the
   hero to it. */
void holostar_fight_enter_body1(struct Moby *controller) {
    struct HolostarFightVars *vars = controller->pvar;
    u8 *body;

    hero_enter_body(1, 0x3F, moby_array + (vars->unk_00 << 8));
    body = moby_array + (vars->unk_00 << 8);
    hero_teleport(body + 0x10, body + 0xF0, -1, 1);
    holostar_fight_body1_active = 1;
}
/* localdecomp:end func_L23_003A2E78 */

/* localdecomp:start func_L23_003A2EF0 */
extern s32 hud_health_dismiss(void);
extern void func_L01_004D8820(u8);
extern void hero_teleport(void *, void *, s32, s32);
__asm__(".extern D_L23_001DF15C, 16");

/* Gives the player control of the second linked moby (body kind 2, action 0x5A) and teleports
   the hero to it. */
void holostar_fight_enter_body2(struct Moby *controller)
{
    struct HolostarFightVars *vars = controller->pvar;
    u8 *body;

    hud_health_dismiss();
    func_L01_004D8820(1);
    hero_enter_body(2, 0x5A, moby_array + (vars->unk_04 << 8));
    body = moby_array + (vars->unk_04 << 8);
    hero_teleport(body + 0x10, body + 0xF0, -1, 1);
}
/* localdecomp:end func_L23_003A2EF0 */

/* localdecomp:start func_L23_003A2F68 */
void hero_change_state_holostar_clank(s32, s32);
extern s32 hero_state[];

/* Puts the player into action 0x74 (probably a held, no-control state) and sets the controller's
   hold timer to the given number of frames. */
void holostar_fight_hold_hero(struct Moby *controller, s32 frames) {
    struct HolostarFightVars *vars;

    vars = controller->pvar;
    if (hero_state[0] != 0x74) {
        hero_change_state_holostar_clank(0x74, 1);
    }
    vars->hold_timer = frames;
}
/* localdecomp:end func_L23_003A2F68 */

/* localdecomp:start func_L23_003A2FB8 */
/* Ends the hold: if the player is in action 0x74, returns them to action 0x3F or 0x5A by the
   controller's phase, and clears the timer. */
void holostar_fight_release_hero(struct Moby *controller) {
    struct HolostarFightVars *vars;

    vars = controller->pvar;
    if (hero_state[0] == 0x74) {
        if (controller->behavior == 1) {
            hero_change_state_holostar_clank(0x3F, 1);
        } else {
            hero_change_state_holostar_clank(0x5A, 1);
        }
    }
    vars->hold_timer = 0;
}
/* localdecomp:end func_L23_003A2FB8 */

/* localdecomp:start func_L23_003A3020 */
extern f32 D_L23_001DDFA4;
__asm__(".extern D_L23_001DDFA4, 4");
extern f32 D_L23_001DDFA8;
__asm__(".extern D_L23_001DDFA8, 4");
extern f32 D_L23_001DDFAC;
__asm__(".extern D_L23_001DDFAC, 4");
extern f32 D_L23_001DDFB0;
__asm__(".extern D_L23_001DDFB0, 4");
extern s32 camera_volume_add(s32, s32);
extern void func_L16_00402D30(s32, s32);
extern void camera_volume_remove(s32, s32);

/* Maintains the fight's camera override: creates it while the hero is in state 0x5F or the
   opponent is in its mode 3, fades its settings to -1 otherwise, and removes it once unused. */
void holostar_fight_camera_update(struct Moby *controller, struct Moby *opponent)
{
    struct HolostarFightVars *vars = controller->pvar;
    struct HolostarFightCameraVars *opponent_vars = opponent->pvar;
    CameraOverride *camera;

    if (hero_state[0] == 0x5F) {
        if (vars->target == 0) {
            vars->target = camera_volume_add(0, 5);
            if (vars->target == 0)
                goto next;
        }
        ((CameraOverride *)vars->target)->unk_0C = D_L23_001DDFB0;
        func_L16_00402D30(0, vars->target);
    } else if (vars->target != 0) {
        ((CameraOverride *)vars->target)->unk_0C = -1.0f;
    }
next:
    if (opponent_vars->unk_300 == 3 && opponent->behavior != 2 && controller->state == 6 && opponent != 0 &&
        opponent->state != 0xFE && opponent->state != 0xFD) {
        if (vars->target == 0) {
            vars->target = camera_volume_add(0, 5);
            if (vars->target == 0)
                return;
        }
        ((CameraOverride *)vars->target)->unk_04 = D_L23_001DDFAC;
        ((CameraOverride *)vars->target)->unk_08 = D_L23_001DDFA4;
        ((CameraOverride *)vars->target)->unk_00 = D_L23_001DDFA8;
        func_L16_00402D30(0, vars->target);
    } else {
        if (vars->target == 0)
            return;
        ((CameraOverride *)vars->target)->unk_04 = -1.0f;
        ((CameraOverride *)vars->target)->unk_08 = -1.0f;
        ((CameraOverride *)vars->target)->unk_00 = -1.0f;
    }
    camera = (CameraOverride *)vars->target;
    if (camera != 0 && camera->unk_0C < 0.0f && camera->unk_04 < 0.0f) {
        camera_volume_remove(0, (s32)camera);
        vars->target = 0;
    }
}
/* localdecomp:end func_L23_003A3020 */

/* localdecomp:start func_L23_003A31D8 */
__asm__(".extern D_L23_001DF15C, 16");
extern s32 moby_group_count(s32, s32, s32);
extern f32 dist2_xy(void *, void *);
extern s32 timer_tick(void *);
extern void stream_voice_request(s32, s32);
extern void stream_voice_play_preloaded(void);

typedef struct {
    /* 0x000 */ u8 pad_00[0x390];
    /* 0x390 */ s32 unk_390;
} FightHudCreateMobyArrayView;


/* Chooses the fight's voice lines from the hero's position, group progress, the opponent's state
   and the health difference, then starts the queued line when the voice stream is idle. */
void holostar_fight_voice_update(struct Moby *controller)
{
    HolostarFightVoiceVars *vars = controller->pvar;
    s32 line;
    s32 t;
    f32 health_lead;

    if (controller->behavior == 1) {
        if (vars->finished_line == 0x12) {
            if (vars->current_line != 1 && vars->finished_line != 1) vars->queued_line = 1;
            vars->finished_line = -1;
        }
        if ((u32)(vars->finished_line - 0x1D) < 5) {
            if (vars->current_line != 0 && vars->finished_line != 0) vars->queued_line = 0;
            vars->finished_line = -1;
        }
        if (vars->cuboid_index2 >= 0 && point_in_cuboid(hero_position, vars->cuboid_index2, 0) != 0) {
            if (vars->current_line != 2 && vars->finished_line != 2) vars->queued_line = 2;
            vars->cuboid_index2 = -1;
        }
        if (vars->cuboid_index3 >= 0 && point_in_cuboid(hero_position, vars->cuboid_index3, 0) != 0) {
            if (vars->current_line != 3 && vars->finished_line != 3) vars->queued_line = 3;
            vars->cuboid_index3 = -1;
        }
        if (vars->cuboid_index4 >= 0 && point_in_cuboid(hero_position, vars->cuboid_index4, 0) != 0 && moby_group_count(vars->group2, -1, 0) == 0) {
            if (vars->current_line != 7 && vars->finished_line != 7) vars->queued_line = 7;
            vars->cuboid_index4 = -1;
        }
        if (vars->cuboid_index5 >= 0 && point_in_cuboid(hero_position, vars->cuboid_index5, 0) != 0) {
            if (vars->current_line != 0x14 && vars->finished_line != 0x14) vars->queued_line = 0x14;
            vars->cuboid_index5 = -1;
        }
        if (vars->group3 >= 0 && moby_group_count(vars->group3, -1, 0) == 0) {
            if (vars->current_line != 6 && vars->finished_line != 6) vars->queued_line = 6;
            vars->group3 = -1;
        }
        if (vars->group >= 0 && moby_group_count(vars->group, -1, 0) == 0) {
            if (vars->current_line != 0x1C && vars->finished_line != 0x1C) vars->queued_line = 0x1C;
            vars->group = -1;
        }
        if (dist2_xy(hero_position, vars->last_hero_position) > 2.0f) {
            *(vu0_q *)vars->last_hero_position = *(vu0_q *)hero_position;
            vars->idle_line_timer = rand_int(500, 1000);
        } else if (timer_tick(&vars->idle_line_timer) != 0) {
            line = rand_int(0xE, 0xF);
            if (line != vars->current_line && line != vars->finished_line) vars->queued_line = line;
            vars->idle_line_timer = 1500;
        }
        if (vars->cuboid_index >= 0 && point_in_cuboid(hero_position, vars->cuboid_index, 0) != 0) {
            if (vars->current_line != 0x17 && vars->finished_line != 0x17) vars->queued_line = 0x17;
            vars->cuboid_index = -1;
        }
    } else if (controller->behavior == 2) {
        if (vars->finished_line == 0x10) {
            if (vars->current_line != 1 && vars->finished_line != 1) vars->queued_line = 1;
            vars->finished_line = -1;
        }
        if ((u32)(vars->finished_line - 0x1D) < 5) {
            if (vars->current_line != 0 && vars->finished_line != 0) vars->queued_line = 0;
            vars->finished_line = -1;
        }
        t = ((FightHudCreateMobyArrayView *)(((struct Moby *)moby_array)[vars->moby_index].pvar))->unk_390;
        if (t != vars->unk_16C) {
            if (t == 2) {
                if (vars->current_line != 4 && vars->finished_line != 4) vars->queued_line = 4;
            }
            if (t == 3) {
                if (vars->current_line != 0x11 && vars->finished_line != 0x11) vars->queued_line = 0x11;
            }
            if (t == 5) {
                if (vars->current_line != 5 && vars->finished_line != 5) vars->queued_line = 5;
            }
            if (t == 7) {
                if (vars->current_line != 0x13 && vars->finished_line != 0x13) vars->queued_line = 0x13;
            }
            vars->unk_16C = t;
        }
        if (vars->opponent_health_ratio <= 0.0f) {
            if (vars->current_line != 0x1B && vars->finished_line != 0x1B) vars->queued_line = 0x1B;
        } else {
            health_lead = vars->opponent_health_ratio - vars->hero_health_ratio;
            if (health_lead > 0.5f && vars->unk_1C < 5) {
                if (vars->current_line != 0x1A && vars->finished_line != 0x1A) vars->queued_line = 0x1A;
                vars->unk_1C = 5;
            } else if (health_lead > 0.4f && vars->unk_1C < 4) {
                if (vars->current_line != 0x16 && vars->finished_line != 0x16) vars->queued_line = 0x16;
                vars->unk_1C = 4;
            } else if (health_lead > 0.3f && vars->unk_1C < 3) {
                if (vars->current_line != 0x15 && vars->finished_line != 0x15) vars->queued_line = 0x15;
                vars->unk_1C = 3;
            } else if (health_lead > 0.2f && vars->unk_1C < 2) {
                if (vars->current_line != 0x19 && vars->finished_line != 0x19) vars->queued_line = 0x19;
                vars->unk_1C = 4;
            } else if (health_lead > 0.4f && vars->unk_1C < 1) {
                if (vars->current_line != 0x18 && vars->finished_line != 0x18) vars->queued_line = 0x18;
                vars->unk_1C = 1;
            }
        }
    }
    if (sound_stream_state.channels[1].handle == 0 && sound_stream_state.voice_request == -1 && sound_stream_state.channels[2].handle == 0) {
        if (vars->current_line >= 0) {
            vars->finished_line = vars->current_line;
            vars->current_line = -1;
        }
        t = vars->queued_line;
        if (t >= 0) {
            vars->queued_line = -1;
            vars->current_line = t;
            stream_voice_request((vars->line_sounds[t] & 0x3FFF) + 6000, 0);
        }
    }
    if (sound_stream_state.channels[1].state == 0 && sound_stream_state.channels[2].state == 3 && sound_stream_state.channels[2].track < 0x1B58) {
        stream_voice_play_preloaded();
    }
}
/* localdecomp:end func_L23_003A31D8 */

/* localdecomp:start func_L23_003A3860 */
void holostar_fight_release_hero(struct Moby *);

/* Counts the controller's frame counter and hold timer, and ends the hold when the timer runs
   out. */
void holostar_fight_timer_update(struct Moby *controller) {
    struct HolostarFightVars *vars;

    vars = controller->pvar;
    controller->state_time += 1;
    timer_tick(&vars->hold_timer);
    if (hero_state[0] == 0x74 && vars->hold_timer <= 0) {
        holostar_fight_release_hero(controller);
    }
}
/* localdecomp:end func_L23_003A3860 */

/* localdecomp:start func_L23_003A38C8 */
extern f32 fight_hud_panel_y;
__asm__(".extern D_L23_001DDFCC, 4");
extern f32 fight_hud_mirrored_panel_x;
__asm__(".extern D_L23_001DDFD0, 4");
extern f32 fight_hud_panel_x;
__asm__(".extern D_L23_001DDFD4, 4");
extern f32 fight_hud_counter_x;
__asm__(".extern D_L23_001DDFD8, 4");
extern f32 fight_hud_counter_y;
__asm__(".extern D_L23_001DDFDC, 4");
extern f32 fight_hud_text_scale;
__asm__(".extern D_L23_001DDFE0, 4");
extern f32 fight_hud_name_offset_x;
__asm__(".extern D_L23_001DDFE4, 4");
extern f32 fight_hud_name_offset_y;
__asm__(".extern D_L23_001DDFE8, 4");
extern f32 fight_hud_counter_name_offset_x;
__asm__(".extern D_L23_001DDFEC, 4");
extern f32 fight_hud_counter_name_offset_y;
__asm__(".extern D_L23_001DDFF0, 4");
extern f32 fight_hud_counter_value_offset_x;
__asm__(".extern D_L23_001DDFF4, 4");
extern f32 fight_hud_counter_value_offset_y;
__asm__(".extern D_L23_001DDFF8, 4");
extern f32 D_L23_001DDFFC;
__asm__(".extern D_L23_001DDFFC, 4");
extern f32 fight_hud_bar_offset_x;
__asm__(".extern D_L23_001DE004, 4");
extern f32 fight_hud_bar_offset_y;
__asm__(".extern D_L23_001DE008, 4");
extern f32 fight_hud_bar_scale_x;
__asm__(".extern D_L23_001DE00C, 4");
extern f32 fight_hud_bar_scale_y;
__asm__(".extern D_L23_001DE010, 4");
extern char fight_hud_number_text[];
extern void camera_flythrough_check(s32);
extern s32 gui_container_create(s32);
extern s32 gui_container_add(s32, s32);
extern s32 gui_model_create(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 gui_create_sprite(s32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 gui_element_set_colour(s32, s32);
extern s32 gui_element_set_flags_level(s32, s32, s32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_sprite(s32, s32);
extern s32 gui_text_box_add(s32);
extern s32 gui_element_set_text(s32, s32);
extern s32 gui_container_set_flags_l01(s32, s32, s32);
extern s32 gui_slot_assign(s32, s32);

/* Creates the fight HUD: container 0x730000 with the two health panels and a third counter
   panel, with their models, sprites and number texts. */
void fight_hud_create(u8 *controller)
{
    camera_flythrough_check(0);
    gui_container_create(0x730000);
    gui_container_create(0x73000F);
    gui_container_add(0x730000, 0x73000F);
    gui_model_create(0x730010, 0x74, 0x331465B7, fight_hud_panel_x + fight_hud_bar_offset_x, fight_hud_panel_y + fight_hud_bar_offset_y, fight_hud_bar_scale_x, fight_hud_bar_scale_y, 0.0f);
    gui_container_add(0x73000F, 0x730010);
    gui_model_create(0x730011, 0x73, 0x332299DE, fight_hud_panel_x + fight_hud_bar_offset_x, fight_hud_panel_y + fight_hud_bar_offset_y, fight_hud_bar_scale_x, fight_hud_bar_scale_y, 0.0f);
    gui_container_add(0x73000F, 0x730011);
    gui_model_create(0x730012, 0x75, 0x8066CCFF, fight_hud_panel_x + fight_hud_bar_offset_x, fight_hud_panel_y + fight_hud_bar_offset_y, fight_hud_bar_scale_x, fight_hud_bar_scale_y, 0.0f);
    gui_container_add(0x73000F, 0x730012);
    gui_model_create(0x730001, 0x71, 0x331465B7, fight_hud_panel_x, fight_hud_panel_y, 1.0f, 1.0f, 0.0f);
    gui_container_add(0x730000, 0x730001);
    gui_model_create(0x730002, 0x72, 0x8066CCFF, fight_hud_panel_x, fight_hud_panel_y, 1.0f, 1.0f, 1.0f);
    gui_container_add(0x730000, 0x730002);
    gui_model_create(0x730003, 0x70, 0x332299DE, fight_hud_panel_x, fight_hud_panel_y, 1.0f, 1.0f, 0.0f);
    gui_container_add(0x730000, 0x730003);
    gui_create_sprite(0x730004);
    gui_element_set_size(0x730004, fight_hud_text_scale, fight_hud_text_scale);
    gui_element_set_colour(0x730004, 0x8066CCFF);
    gui_element_set_flags_level(0x730004, 3, 3);
    gui_element_set_position(0x730004, fight_hud_panel_x + fight_hud_name_offset_x, fight_hud_panel_y + fight_hud_name_offset_y);
    gui_element_set_sprite(0x730004, 0xED47);
    gui_container_add(0x730000, 0x730004);
    gui_text_box_add(0x730005);
    gui_element_set_colour(0x730005, 0x8066CCFF);
    gui_element_set_size(0x730005, 0.5f, 0.1f);
    gui_element_set_position(0x730005, fight_hud_panel_x, fight_hud_panel_y + 0.05f);
    gui_element_set_flags_level(0x730005, 3, 3);
    gui_element_set_text(0x730005, (s32)fight_hud_number_text);
    gui_container_set_flags_l01(0x730005, 1, 1);
    gui_model_create(0x730006, 0x71, 0x331465B7, fight_hud_mirrored_panel_x, fight_hud_panel_y, -1.0f, 1.0f, 0.0f);
    gui_container_add(0x730000, 0x730006);
    gui_model_create(0x730007, 0x72, 0x8066CCFF, fight_hud_mirrored_panel_x, fight_hud_panel_y, -1.0f, 1.0f, 1.0f);
    gui_container_add(0x730000, 0x730007);
    gui_model_create(0x730008, 0x70, 0x332299DE, fight_hud_mirrored_panel_x, fight_hud_panel_y, -1.0f, 1.0f, 0.0f);
    gui_container_add(0x730000, 0x730008);
    gui_create_sprite(0x730009);
    gui_element_set_size(0x730009, fight_hud_text_scale, fight_hud_text_scale);
    gui_element_set_colour(0x730009, 0x8066CCFF);
    gui_element_set_flags_level(0x730009, 3, 3);
    gui_element_set_position(0x730009, fight_hud_mirrored_panel_x - fight_hud_name_offset_x + 0.004f, fight_hud_panel_y + fight_hud_name_offset_y + 0.004f);
    gui_element_set_sprite(0x730009, 0xED46);
    gui_container_add(0x730000, 0x730009);
    gui_text_box_add(0x73000A);
    gui_element_set_colour(0x73000A, 0x8066CCFF);
    gui_element_set_size(0x73000A, 0.5f, 0.1f);
    gui_element_set_position(0x73000A, fight_hud_mirrored_panel_x, fight_hud_panel_y + 0.05f);
    gui_element_set_flags_level(0x73000A, 3, 3);
    gui_element_set_text(0x73000A, (s32)fight_hud_number_text);
    gui_container_set_flags_l01(0x73000A, 1, 1);
    gui_model_create(0x73000B, 0x77, 0x331465B7, fight_hud_counter_x, fight_hud_counter_y, 1.0f, 1.0f, D_L23_001DDFFC);
    gui_container_add(0x730000, 0x73000B);
    gui_model_create(0x73000C, 0x76, 0x332299DE, fight_hud_counter_x, fight_hud_counter_y, 1.0f, 1.0f, D_L23_001DDFFC);
    gui_container_add(0x730000, 0x73000C);
    gui_create_sprite(0x73000D);
    gui_element_set_size(0x73000D, fight_hud_text_scale, fight_hud_text_scale);
    gui_element_set_colour(0x73000D, 0x8066CCFF);
    gui_element_set_flags_level(0x73000D, 3, 3);
    gui_element_set_position(0x73000D, fight_hud_counter_x + fight_hud_counter_name_offset_x, fight_hud_counter_y + fight_hud_counter_name_offset_y);
    gui_element_set_sprite(0x73000D, 0xED48);
    gui_container_add(0x730000, 0x73000D);
    gui_text_box_add(0x73000E);
    gui_element_set_colour(0x73000E, 0x8066CCFF);
    gui_element_set_size(0x73000E, fight_hud_text_scale * 5.0f, fight_hud_text_scale);
    gui_element_set_position(0x73000E, fight_hud_counter_x + fight_hud_counter_value_offset_x, fight_hud_counter_y + fight_hud_counter_value_offset_y);
    gui_element_set_flags_level(0x73000E, 1, 3);
    gui_element_set_text(0x73000E, (s32)fight_hud_number_text);
    gui_container_set_flags_l01(0x73000E, 1, 1);
    gui_container_add(0x730000, 0x73000E);
    gui_slot_assign(0, 0x730000);
}
/* localdecomp:end func_L23_003A38C8 */

/* localdecomp:start func_L23_003A3FC8 */
s32 gui_element_set_flags(s32, s32, s32);

/* Shows or hides the fight HUD. */
void fight_hud_show(u8 *controller, s32 visible) {
    if (visible != 0) {
        gui_element_set_flags(0x730000, 1, 1);
        return;
    }
    gui_element_set_flags(0x730000, 1, 0);
}
/* localdecomp:end func_L23_003A3FC8 */
