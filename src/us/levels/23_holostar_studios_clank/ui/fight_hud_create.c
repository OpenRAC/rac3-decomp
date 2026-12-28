#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"
#include "pvars/holostar_studios_clank.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/veldin_records.h"
#include "structs/ui_types.h"
#include "structs/cuboid.h"
#include "structs/stream.h"
#include "structs/globals_gameplay.h"

/*
 * NTSC-U version of `holostar_fight_update`: 60 Hz timers (600, 360) and other float args (20.0f,
 * 15.0f).
 */
/* localdecomp:start func_L23_003A08B0 */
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
    /* 0x0C4 */ s32 unk_C4;
    /* 0x0C8 */ s32 unk_C8;
    /* 0x0CC */ s32 unk_CC;
    /* 0x0D0 */ u8 padD0[0x160 - 0xD0];
    /* 0x160 */ s32 queued_line;
    /* 0x164 */ s32 finished_line;
    /* 0x168 */ s32 current_line;
    /* 0x16C */ u8 pad16C[0x17C - 0x16C];
    /* 0x17C */ s32 track;
} HolostarFightVars;
extern s32 game_mode_current_holostar_us;
__asm__(".extern D_L23_001D6694, 16");
extern s32 game_mode_requested_holostar_us;
__asm__(".extern D_L23_001D6690, 16");
extern s32 level_current_us;
__asm__(".extern D_001D545C, 16");
extern u8 progress_flags_us[][16];
extern s32 D_00142C60[];
__asm__(".extern D_00142C60, 16");
extern u8 story_flags_us[];
extern struct Hero hero_us;
extern u8 popup_queue_holostar_us[];
extern f32 scene_start_fade_level_holostar_us;
__asm__(".extern D_L23_001D6720, 16");
extern f32 fight_fade_out_level_holostar_us;
__asm__(".extern D_L23_001DEAD0, 16");
extern s32 D_L23_001DED14;
__asm__(".extern D_L23_001DED14, 16");
extern s32 D_L23_001DDFDC_003A08B0;
__asm__(".extern D_L23_001DDFDC_003A08B0, 4");
extern s32 D_L23_001DDFE0_003A08B0;
__asm__(".extern D_L23_001DDFE0_003A08B0, 4");
extern Cuboid *cuboid_array_holostar_us;
__asm__(".extern D_L23_001DF2C0, 16");

extern s32 moby_substate_entered(void *);
extern s32 moby_state_entered(void *);
extern s32 moby_is_triggered(void *);
extern s32 point_in_shape_group(void *, s32);
extern void holostar_fight_setup(struct Moby *);
extern void fight_hud_update_us(struct Moby *);
extern void fight_moby_set_destination(u8 *, vu0_v4);
extern void fx_frame_reset_thunk(void *);
extern void holostar_boss_reset_stage(void *);
extern void enemy_1be3_group_release(s32);
extern void screen_fade_in_start(s32, f32);
extern void camera_timed_blend_start(s32, s32, f32);
extern s32 popup_queue_push_us(void *, s32);
extern s32 popup_queue_show_next_us(void *);
extern void request_level_change_us(s32, s32);
extern void autosave_request_us(s32, s32);
extern s32 objectives_refresh_all_us(void);
extern void progress_flag_set(s32);
extern u8 *moby_damage_record_us(void *);
extern void moby_group_set_triggered(s32, s32);
extern f32 approach_float_us(f32 *, f32, f32);
extern void music_request_track(s32, s32);
extern s32 hud_health_resume(void);
extern void checkpoint_save(u8 *, u8 *);
extern void moby_sounds_stop(void *, s32);
extern s32 game_mode_in_cutscene(void);
extern void hero_death_done_us(void);
extern void moby_set_state(void *, s32, s32);
void holostar_fight_timer_update(void *);
void holostar_fight_enter_body1(struct Moby *);
void holostar_fight_enter_body2(struct Moby *);
void holostar_fight_hold_hero(void *, s32);
void holostar_fight_release_hero(void *);
void holostar_fight_camera_update(struct Moby *, u8 *);
void holostar_fight_voice_update_us(struct Moby *);
void fight_hud_show(struct Moby *, s32);
extern u8 *moby_array_holostar_us;
__asm__(".extern D_L23_001DF1DC, 16");
extern u8 hero_position_us[];
extern StreamState sound_stream_state_us;
extern s32 point_in_cuboid_us(void *, s32, s32);
extern s32 rand_int_us(s32, s32);


typedef struct {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ s32 unk_0C;
} FightHudCreateMobyArrayHolostar;


/* Update of the fight controller moby (probably a boss fight): runs the intro, the two phases
   with their voice lines, health bars and arena events, and the ending that sets the progress
   flags and changes level. */
void holostar_fight_update_us(struct Moby *o)
{
    struct HolostarFightVars *v = o->pvar;
    s32 r;
    u8 *p;
    f32 f;
    unsigned long t;
    vu0_v4 pos;

    if (game_mode_current_holostar_us == 1 || game_mode_current_holostar_us == 2 || game_mode_requested_holostar_us == 1 || game_mode_requested_holostar_us == 2)
        return;
    if (o->behavior == 0 && moby_substate_entered(o)) {
        holostar_fight_setup(o);
        fight_hud_show(o, 0);
    }
    if (o->state == 0) {
        if (progress_flags_us[level_current_us][v->flag] & 0x80)
            moby_set_state(o, 5, 2);
        else
            moby_set_state(o, 1, 1);
    }
    switch (o->behavior) {
    case 2:
        if (moby_substate_entered(o)) {
            holostar_fight_enter_body2(o);
            fight_hud_show(o, 1);
        }
        fight_hud_update_us(o);
        break;
    case 1:
        if (moby_substate_entered(o)) {
            holostar_fight_enter_body1(o);
            fight_hud_show(o, 0);
        }
        break;
    }
    switch (o->state) {
    case 1:
        t = D_00142C60[0];
        if (!((t >> 2) & 1) && popup_queue_push_us(popup_queue_holostar_us, 0xC2)) {
            popup_queue_show_next_us(popup_queue_holostar_us);
            scene_start_fade_level_holostar_us = 2.0f;
            v->unk_30 = 1;
            break;
        }
        holostar_fight_hold_hero(o, 600);
        moby_set_state(o, 2, -1);
        break;
    case 2:
        if (moby_state_entered(o)) {
            r = D_L23_001DDFDC_003A08B0++;
            switch (r) {
            case 0: if (0x12 != v->current_line && 0x12 != v->finished_line) v->queued_line = 0x12; break;
            case 2: if (0x1F != v->current_line && 0x1F != v->finished_line) v->queued_line = 0x1F; break;
            case 4: if (0x20 != v->current_line && 0x20 != v->finished_line) v->queued_line = 0x20; break;
            case 6: if (0x21 != v->current_line && 0x21 != v->finished_line) v->queued_line = 0x21; break;
            case 11: if (0x1E != v->current_line && 0x1E != v->finished_line) v->queued_line = 0x1E; break;
            default: if (0x1D != v->current_line && 0x1D != v->finished_line) v->queued_line = 0x1D; break;
            }
        }
        if (point_in_cuboid_us(hero_position_us, v->cuboid_index2, 0))
            ((struct HeroPosition *)hero_position_us)->unk_19DC = DEG_TO_RAD(35.0f);
        else
            ((struct HeroPosition *)hero_position_us)->unk_19DC = 0.0f;
        ((FightHudCreateMobyArrayHolostar *)(((struct Moby *)moby_array_holostar_us)[v->moby_index2].pvar))->unk_0C =
            moby_is_triggered(moby_array_holostar_us + v->moby_index3 * 0x100);
        if (v->finished_line == 0 || v->finished_line == 1 || (v->hold_timer >= 2 && v->hold_timer < 10)) {
            holostar_fight_release_hero(o);
            enemy_1be3_group_release(v->group_90);
            v->finished_line = -1;
            v->current_line = -1;
        }
        if (__builtin_fabsf(hero_us.pos.z - cuboid_array_holostar_us[v->cuboid_index5].position.z) < 1.0f &&
            __builtin_fabsf(((struct Moby *)moby_array_holostar_us)[v->moby_index].position.z - cuboid_array_holostar_us[v->cuboid_index4].position.z) < 1.0f) {
            if (point_in_cuboid_us(&hero_us.pos, v->cuboid_index3, 0)) {
                p = moby_array_holostar_us + (v->moby_index << 8);
                pos = cuboid_array_holostar_us[v->cuboid_index4].position;
                fight_moby_set_destination(p, pos);
            } else {
                p = moby_array_holostar_us + (v->moby_index << 8);
                pos = cuboid_array_holostar_us[v->cuboid_index6].position;
                fight_moby_set_destination(p, pos);
            }
        }
        if (v->cuboid_index >= 0 && point_in_cuboid_us(hero_position_us, v->cuboid_index, 0)) {
            moby_group_set_triggered(v->group_88, 1);
            v->cuboid_index = -1;
        }
        if (v->finished_line == 0x17)
            moby_set_state(o, 4, -1);
        if (point_in_shape_group(hero_position_us, v->zone))
            moby_set_state(o, 3, -1);
        break;
    case 3:
        holostar_fight_hold_hero(o, 2);
        if (fight_fade_out_level_holostar_us < 1.0f) {
            approach_float_us(&fight_fade_out_level_holostar_us, 1.0f, 0.05f);
        } else {
            hero_us.unk_22A = 0;
            if (moby_state_entered(o)) {
                s32 k;

                if (sound_stream_state_us.channels[1].state != 6 && sound_stream_state_us.channels[1].state != 7) sound_stream_state_us.channels[1].state = 5;
                if (sound_stream_state_us.channels[2].state != 6 && sound_stream_state_us.channels[2].state != 7) sound_stream_state_us.channels[2].state = 5;
                k = rand_int_us(8, 0xC);
                if (k != v->current_line && k != v->finished_line) v->queued_line = k;
            }
            if (v->queued_line == -1 && v->current_line == -1)
                hero_death_done_us();
        }
        break;
    case 4:
        if (moby_state_entered(o))
            camera_timed_blend_start(0, 1, 20.0f);
        if (1.0f <= fight_fade_out_level_holostar_us) {
            progress_flag_set(v->flag);
            moby_set_state(o, 5, 2);
            story_flags_us[0xC2] = 1;
            checkpoint_save(hero_position_us, hero_position_us + 0x10);
            autosave_request_us(0, -1);
        }
        break;
    case 5:
        if (moby_state_entered(o)) {
            screen_fade_in_start(0, 15.0f);
            music_request_track(v->track, -1);
            v->owner->mode_flags |= 0x41;
            v->owner->mode_flags &= ~0x1000;
            v->owner->collision = 0;
            moby_sounds_stop(&v->owner->bsphere, 1);
            holostar_fight_hold_hero(o, 600);
        }
        moby_set_state(o, 6, -1);
        break;
    case 6:
        p = moby_damage_record_us(moby_array_holostar_us + (v->boss_moby_index << 8));
        if (p != 0 && ((FightHudCreateData *)p)->unk_04 != 0) {
#ifdef VERSION_KR
            f32 ratio = *(f32 *)p / (f32)((FightHudCreateData *)p)->unk_04;
            ratio = ratio > 0.0f ? ratio : 0.0f;
            v->opponent_health_ratio = ratio;
        } else {
            v->opponent_health_ratio = 1.0f;
        }
#else
            f = *(f32 *)p / (f32)((FightHudCreateData *)p)->unk_04;
            if (f < 0.0f) f = 0.0f;
        } else {
            f = 1.0f;
        }
        v->opponent_health_ratio = f;
#endif
        f = (f32)hero_us.vehicle_health / 1500.0f;
#ifdef VERSION_KR
        f = f > 0.0f ? f : 0.0f;
        v->hero_health_ratio = f;
#else
        if (f < 0.0f) f = 0.0f;
        v->hero_health_ratio = f;
#endif
        if (moby_state_entered(o)) {
            r = D_L23_001DDFE0_003A08B0++;
            switch (r) {
            case 0: if (0x10 != v->current_line && 0x10 != v->finished_line) v->queued_line = 0x10; break;
            case 2: if (0x1F != v->current_line && 0x1F != v->finished_line) v->queued_line = 0x1F; break;
            case 4: if (0x20 != v->current_line && 0x20 != v->finished_line) v->queued_line = 0x20; break;
            case 6: if (0x21 != v->current_line && 0x21 != v->finished_line) v->queued_line = 0x21; break;
            case 11: if (0x1E != v->current_line && 0x1E != v->finished_line) v->queued_line = 0x1E; break;
            default: if (0x1D != v->current_line && 0x1D != v->finished_line) v->queued_line = 0x1D; break;
            }
        }
        if (v->finished_line == 0 || v->finished_line == 1 || (v->hold_timer >= 2 && v->hold_timer < 10)) {
            holostar_fight_release_hero(o);
            holostar_boss_reset_stage(moby_array_holostar_us + (v->boss_moby_index << 8));
            v->finished_line = -1;
            v->current_line = -1;
        }
        if (v->hero_health_ratio < 0.0f)
            moby_set_state(o, 7, -1);
        if (v->finished_line == 0x1B)
            moby_set_state(o, 8, -1);
        holostar_fight_camera_update(o, moby_array_holostar_us + (v->boss_moby_index << 8));
        break;
    case 7:
        holostar_fight_hold_hero(o, 2);
        if (fight_fade_out_level_holostar_us < 1.0f) {
            approach_float_us(&fight_fade_out_level_holostar_us, 1.0f, 0.05f);
        } else {
            hero_us.unk_22A = 0;
            if (moby_state_entered(o)) {
                s32 k;

                if (sound_stream_state_us.channels[1].state != 6 && sound_stream_state_us.channels[1].state != 7) sound_stream_state_us.channels[1].state = 5;
                if (sound_stream_state_us.channels[2].state != 6 && sound_stream_state_us.channels[2].state != 7) sound_stream_state_us.channels[2].state = 5;
                k = rand_int_us(8, 0xC);
                if (k != v->current_line && k != v->finished_line) v->queued_line = k;
            }
            if (v->queued_line == -1 && v->current_line == -1)
                hero_death_done_us();
        }
        break;
    case 8:
        if (moby_state_entered(o))
            fx_frame_reset_thunk(o);
        if (o->state_time > 360) {
            if (!(D_00142C60[0] & 1) && popup_queue_push_us(popup_queue_holostar_us, 0xC0)) {
                popup_queue_push_us(popup_queue_holostar_us, 0xC1);
                popup_queue_show_next_us(popup_queue_holostar_us);
                D_L23_001DED14 = 0;
                v->unk_3C = 1;
            } else if (!game_mode_in_cutscene()) {
                D_L23_001DED14 = 2;
                story_flags_us[0x32] = 1;
                objectives_refresh_all_us();
                progress_flag_set(v->flag2);
                hud_health_resume();
                request_level_change_us(0xD, 1);
                moby_set_state(o, 9, -1);
            }
        }
        break;
    }
    holostar_fight_voice_update_us(o);
    holostar_fight_timer_update(o);
}
/* localdecomp:end func_L23_003A08B0 */
