#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L30_00357570 */
typedef struct VidcomicControllerVars {
    u8 pad0[0xD0];
    f32 iris_amount;
    s32 intro_playing;
    s32 iris_duration, iris_frames_left;
    s32 e0, tokens_collected;
    u8 padE8[0x50];
    void *buffer;
    s32 title_frames_left;
} VidcomicControllerVars;
extern s32 level_current;
extern s32 vidcomic_final_time;
__asm__(".extern D_L30_001E1428, 16");
__asm__(".extern D_L30_001DDAD4, 4");
__asm__(".extern D_L30_001DDAB8, 4");
__asm__(".extern D_L30_001DDADC, 4");
extern s32 D_001A66D8[];
extern u8 story_flags[];
extern struct PlayerBolts player_bolts;
extern u8 D_001A71D2[];
extern s32 vidcomic_outro_total_frames, vidcomic_outro_iris_frames, D_L30_001DDADC;
#include "vu0.h"
extern u8 camera_position[];
__asm__(".extern D_L30_001E1440, 16");
extern vu0_v4 vidcomic_iris_center __attribute__((section(".sdata")));
extern struct Hero hero;
extern s32 D_L30_002E47F4[];
/* Update for the moby that runs a vid-comic level (levels 30-36). It initializes the level, then
   each frame advances the level timer, handles pickups, checkpoints, per-level events and the
   HUD, runs iris transitions and, on completion, records the score and bolt reward. */
void vidcomic_level_update(struct Moby *moby) {
    VidcomicControllerVars *vars = moby->pvar;
    u32 value;
    s32 level_time;
    s32 best_index;
    void vidcomic_hud_hide(struct Moby *);
    void vidcomic_iris_amount(struct Moby *);
    void vidcomic_iris_stop(struct Moby *);
    void func_L01_003EA9B8(struct Moby *);
    void camera_flythrough_check(struct Moby *);
    void camera_fixed_update_noop(struct Moby *);
    void moby_empty_update_17(struct Moby *);
    void vidcomic_level36_iris_update(struct Moby *);
    void vidcomic_level_init(struct Moby *);
    void carrier_glows_draw(struct Moby *);
    void moby_empty_update_16(struct Moby *);
    void vidcomic_level31_init(struct Moby *);
    void vidcomic_level32_init(struct Moby *);
    void vidcomic_level33_init(struct Moby *);
    void vidcomic_level34_init(struct Moby *);
    s32 vidcomic_level35_init(struct Moby *);
    void vidcomic_level36_init(struct Moby *);
    void vidcomic_level_check_pickups(struct Moby *);
    void vidcomic_hud_update(struct Moby *);
    void vidcomic_level_take_request(struct Moby *);
    void moby_empty_update_12(struct Moby *);
    void moby_empty_update_13(struct Moby *);
    void vidcomic_level31_update_stub(struct Moby *);
    void vidcomic_level31_arena_update(struct Moby *);
    void vidcomic_level32_update_stub(struct Moby *);
    void vidcomic_level32_update(struct Moby *);
    void camera_scripted_check(struct Moby *);
    void vidcomic_level33_update(struct Moby *);
    void camera_fixed_init(struct Moby *);
    void vidcomic_level34_update(struct Moby *);
    void camera_fixed_check(struct Moby *);
    void vidcomic_level35_update(struct Moby *);
    void moby_empty_update_18(struct Moby *);
    void vidcomic_level36_check_targets(struct Moby *);
    void vidcomic_iris_draw(struct Moby *);
    void vidcomic_start_iris_draw(struct Moby *);
    s32 moby_state_entered(struct Moby *);
    s32 timer_tick(s32 *);
    void vidcomic_level_finish(s32,s32,s32);
    void fade_to_black(s32);
    s32 vidcomic_level_time(struct Moby *);
    extern void vidcomic_award_time_skill_point(void *);
    s32 hero_change_state_vidcomic(s32,s32);
    void stream_stop_all(void);
    void music_restart_track(void *,s32,s32);
    void draw_callback_add(void (*)(struct Moby *), struct Moby *);
    s32 vidcomic_token_bolt_reward(s32);
    void help_box_set_y_offset(s32,s32);
    s32 game_mode_in_cutscene(void);
    void moby_set_state(struct Moby *,s32,s32);
    switch (moby->state) {
    case 1:
        moby_state_entered(moby);
        vidcomic_hud_hide(moby);
        vidcomic_iris_amount(moby);
        if (timer_tick(&vars->iris_frames_left)) vidcomic_iris_stop(moby);
        if (level_current == 32) func_L01_003EA9B8(moby);
        if (level_current == 33) camera_flythrough_check(moby);
        if (level_current == 34) camera_fixed_update_noop(moby);
        if (level_current == 35) moby_empty_update_17(moby);
        if (level_current == 36) vidcomic_level36_iris_update(moby);
        break;
    case 2:
        D_001A66D8[0] = 1;
        vidcomic_level_finish(0,vars->tokens_collected,36000);
        break;
    case 0:
        vidcomic_level_init(moby);
        if (moby->prev_state != 6) carrier_glows_draw(moby);
        if (level_current == 30) moby_empty_update_16(moby);
        if (level_current == 31) vidcomic_level31_init(moby);
        if (level_current == 32) vidcomic_level32_init(moby);
        if (level_current == 33) vidcomic_level33_init(moby);
        if (level_current == 34) vidcomic_level34_init(moby);
        if (level_current == 35) vidcomic_level35_init(moby);
        if (level_current == 36) vidcomic_level36_init(moby);
        if (vars->intro_playing) moby_set_state(moby,7,-1);
        else moby_set_state(moby,6,-1);
        break;
    case 4:
        best_index = level_current + 44;
        if ((u32)(level_current - 30) < 6) {
            if (story_flags[best_index] < vars->tokens_collected)
                story_flags[best_index] = vars->tokens_collected;
        }
        player_bolts.checkpoint_ammo = 0;
        player_bolts.checkpoint_id = 0;
        player_bolts.checkpoint_weapon = 0;
        player_bolts.unk_6C = 0;
        player_bolts.unk_68 = 0;
        player_bolts.unk_64 = 0;
        player_bolts.unk_60 = 0;
        player_bolts.level_time = 0;
        player_bolts.checkpoint_time = 0;
        fade_to_black(13);
        D_001A71D2[0] = 1;
        break;
    /* State 5 is level completion. */
    case 5:
        if (moby_state_entered(moby)) {
            vidcomic_final_time = vidcomic_level_time(moby);
            vidcomic_award_time_skill_point(moby);
            hero_change_state_vidcomic(116,1);
            vars->iris_frames_left = vidcomic_outro_total_frames;
            vars->iris_duration = vidcomic_outro_iris_frames;
            stream_stop_all();
            music_restart_track(vars->buffer,0,1024);
        }
        *(vu0_q *)&vidcomic_iris_center = *(vu0_q *)camera_position;
        vidcomic_iris_center.y = (*(struct Hero *)&(*(struct Hero *)&hero)).pos.y;
        timer_tick(&vars->iris_frames_left);
        timer_tick(&vars->iris_duration);
        vars->iris_amount = 1.0f - (f32)vars->iris_duration / (f32)vidcomic_outro_iris_frames;
        draw_callback_add(vidcomic_iris_draw,moby);
        if (*(long *)&vars->iris_duration == 0) {
            if (level_current == 31) story_flags[11] = 1;
            story_flags[0x54] |= 1 << (level_current - 30);
            (*(struct Hero *)&(*(struct Hero *)&hero)).unk_1B18 = vidcomic_level_time(moby);
            (*(struct Hero *)&(*(struct Hero *)&hero)).unk_1B14 = vars->tokens_collected;
            (*(struct Hero *)&(*(struct Hero *)&hero)).unk_1B1C = vidcomic_token_bolt_reward(vars->tokens_collected);
            value = vidcomic_token_bolt_reward((*(struct Hero *)&(*(struct Hero *)&hero)).unk_1B14);
            story_flags[0x56] = value >> 8;
            story_flags[0x55] = value;
            story_flags[0x57] = value >> 16;
            if ((*(struct Hero *)&(*(struct Hero *)&hero)).unk_1B14 >= 100) story_flags[0x53] |= 1 << (level_current - 30);
            moby_set_state(moby,8,-1);
        }
        break;
    /* State 6 is normal play. */
    case 6:
        moby_state_entered(moby);
        if (!D_L30_002E47F4[0]) help_box_set_y_offset(D_L30_001DDADC,0x341);
        if (!timer_tick(&vars->title_frames_left)) draw_callback_add(vidcomic_start_iris_draw,moby);
        level_time = player_bolts.level_time + 1;
        if (level_time > 35999) level_time = 35999;
        player_bolts.level_time = level_time;
        vidcomic_level_check_pickups(moby);
        vidcomic_hud_update(moby);
        vidcomic_level_take_request(moby);
        if (level_current == 30) { moby_empty_update_12(moby); moby_empty_update_13(moby); }
        else if (level_current == 31) { vidcomic_level31_update_stub(moby); vidcomic_level31_arena_update(moby); }
        else if (level_current == 32) { vidcomic_level32_update_stub(moby); vidcomic_level32_update(moby); }
        else if (level_current == 33) { camera_scripted_check(moby); vidcomic_level33_update(moby); }
        else if (level_current == 34) { camera_fixed_init(moby); vidcomic_level34_update(moby); }
        else if (level_current == 35) { camera_fixed_check(moby); vidcomic_level35_update(moby); }
        else if (level_current == 36) { moby_empty_update_18(moby); vidcomic_level36_check_targets(moby); }
        player_bolts.checkpoint_time = vidcomic_level_time(moby);
        break;
    case 7:
        if (!game_mode_in_cutscene()) {
            vars->intro_playing = 0;
            moby_set_state(moby,6,-1);
        }
        break;
    case 8:
        value = vidcomic_level_time(moby);
        vidcomic_level_finish(1,vars->tokens_collected,value);
        break;
    }
}
/* localdecomp:end func_L30_00357570 */
