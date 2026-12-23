#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"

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
typedef struct VidcomicControllerMoby {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0x47];
    VidcomicControllerVars *pvars;
    u8 pad6C[0x28];
    u8 mode;
} VidcomicControllerMoby;
typedef struct VidcomicLevelSave {
    u8 pad0[0x60];
    s32 a,b,c,d;
    u16 level_time, checkpoint_time;
    u8 checkpoint_ammo,checkpoint_id,checkpoint_weapon;
} VidcomicLevelSave;
typedef struct VidcomicHeroResults {
    u8 pad0[0x84];
    f32 value;
    u8 pad88[0x1A8C];
    s32 final_tokens, final_time, bolt_reward;
} VidcomicHeroResults;
extern s32 level_current;
extern s32 vidcomic_final_time;
__asm__(".extern D_L30_001E1428, 16");
__asm__(".extern D_L30_001DDAD4, 4");
__asm__(".extern D_L30_001DDAB8, 4");
__asm__(".extern D_L30_001DDADC, 4");
extern s32 D_001A66D8[];
extern u8 story_flags[];
extern VidcomicLevelSave player_bolts;
extern u8 D_001A71D2[];
extern s32 vidcomic_outro_total_frames, vidcomic_outro_iris_frames, D_L30_001DDADC;
#include "vu0.h"
extern u8 camera_position[];
__asm__(".extern D_L30_001E1440, 16");
extern vu0_v4 vidcomic_iris_center __attribute__((section(".sdata")));
extern VidcomicHeroResults hero;
extern s32 D_L30_002E47F4[];
/* Update for the moby that runs a vid-comic level (levels 30-36). It initializes the level, then
   each frame advances the level timer, handles pickups, checkpoints, per-level events and the
   HUD, runs iris transitions and, on completion, records the score and bolt reward. */
void vidcomic_level_update(VidcomicControllerMoby *moby) {
    VidcomicControllerVars *vars = moby->pvars;
    u32 value;
    s32 level_time;
    s32 best_index;
    void vidcomic_hud_hide(VidcomicControllerMoby *);
    void vidcomic_iris_amount(VidcomicControllerMoby *);
    void vidcomic_iris_stop(VidcomicControllerMoby *);
    void func_L01_003EA9B8(VidcomicControllerMoby *);
    void camera_flythrough_check(VidcomicControllerMoby *);
    void camera_fixed_update_noop(VidcomicControllerMoby *);
    void func_L01_004D8BB0(VidcomicControllerMoby *);
    void vidcomic_level36_iris_update(VidcomicControllerMoby *);
    void vidcomic_level_init(VidcomicControllerMoby *);
    void func_L01_003B0F18(VidcomicControllerMoby *);
    void func_L01_004D8A68(VidcomicControllerMoby *);
    void vidcomic_level31_init(VidcomicControllerMoby *);
    void vidcomic_level32_init(VidcomicControllerMoby *);
    void vidcomic_level33_init(VidcomicControllerMoby *);
    void vidcomic_level34_init(VidcomicControllerMoby *);
    s32 vidcomic_level35_init(VidcomicControllerMoby *);
    void vidcomic_level36_init(VidcomicControllerMoby *);
    void vidcomic_level_check_pickups(VidcomicControllerMoby *);
    void vidcomic_hud_update(VidcomicControllerMoby *);
    void vidcomic_level_take_request(VidcomicControllerMoby *);
    void func_L01_003B84E8(VidcomicControllerMoby *);
    void func_L01_003D4C00(VidcomicControllerMoby *);
    void vidcomic_level31_update_stub(VidcomicControllerMoby *);
    void vidcomic_level31_arena_update(VidcomicControllerMoby *);
    void vidcomic_level32_update_stub(VidcomicControllerMoby *);
    void vidcomic_level32_update(VidcomicControllerMoby *);
    void camera_scripted_check(VidcomicControllerMoby *);
    void vidcomic_level33_update(VidcomicControllerMoby *);
    void camera_fixed_init(VidcomicControllerMoby *);
    void vidcomic_level34_update(VidcomicControllerMoby *);
    void camera_fixed_check(VidcomicControllerMoby *);
    void vidcomic_level35_update(VidcomicControllerMoby *);
    void func_L01_004E27A0(VidcomicControllerMoby *);
    void vidcomic_level36_check_targets(VidcomicControllerMoby *);
    void vidcomic_iris_draw(VidcomicControllerMoby *);
    void vidcomic_start_iris_draw(VidcomicControllerMoby *);
    s32 moby_state_entered(VidcomicControllerMoby *);
    s32 timer_tick(s32 *);
    void vidcomic_level_finish(s32,s32,s32);
    void fade_to_black(s32);
    s32 vidcomic_level_time(VidcomicControllerMoby *);
    extern void vidcomic_award_time_skill_point(void *);
    s32 hero_change_state_vidcomic(s32,s32);
    void stream_stop_all(void);
    void music_restart_track(void *,s32,s32);
    void draw_callback_add(void (*)(VidcomicControllerMoby *), VidcomicControllerMoby *);
    s32 vidcomic_token_bolt_reward(s32);
    void help_box_set_y_offset(s32,s32);
    s32 game_mode_in_cutscene(void);
    void moby_set_state(VidcomicControllerMoby *,s32,s32);
    switch (moby->state) {
    case 1:
        moby_state_entered(moby);
        vidcomic_hud_hide(moby);
        vidcomic_iris_amount(moby);
        if (timer_tick(&vars->iris_frames_left)) vidcomic_iris_stop(moby);
        if (level_current == 32) func_L01_003EA9B8(moby);
        if (level_current == 33) camera_flythrough_check(moby);
        if (level_current == 34) camera_fixed_update_noop(moby);
        if (level_current == 35) func_L01_004D8BB0(moby);
        if (level_current == 36) vidcomic_level36_iris_update(moby);
        break;
    case 2:
        D_001A66D8[0] = 1;
        vidcomic_level_finish(0,vars->tokens_collected,36000);
        break;
    case 0:
        vidcomic_level_init(moby);
        if (moby->mode != 6) func_L01_003B0F18(moby);
        if (level_current == 30) func_L01_004D8A68(moby);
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
        player_bolts.d = 0;
        player_bolts.c = 0;
        player_bolts.b = 0;
        player_bolts.a = 0;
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
        vidcomic_iris_center.y = hero.value;
        timer_tick(&vars->iris_frames_left);
        timer_tick(&vars->iris_duration);
        vars->iris_amount = 1.0f - (f32)vars->iris_duration / (f32)vidcomic_outro_iris_frames;
        draw_callback_add(vidcomic_iris_draw,moby);
        if (*(long *)&vars->iris_duration == 0) {
            if (level_current == 31) story_flags[11] = 1;
            story_flags[0x54] |= 1 << (level_current - 30);
            hero.final_time = vidcomic_level_time(moby);
            hero.final_tokens = vars->tokens_collected;
            hero.bolt_reward = vidcomic_token_bolt_reward(vars->tokens_collected);
            value = vidcomic_token_bolt_reward(hero.final_tokens);
            story_flags[0x56] = value >> 8;
            story_flags[0x55] = value;
            story_flags[0x57] = value >> 16;
            if (hero.final_tokens >= 100) story_flags[0x53] |= 1 << (level_current - 30);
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
        if (level_current == 30) { func_L01_003B84E8(moby); func_L01_003D4C00(moby); }
        else if (level_current == 31) { vidcomic_level31_update_stub(moby); vidcomic_level31_arena_update(moby); }
        else if (level_current == 32) { vidcomic_level32_update_stub(moby); vidcomic_level32_update(moby); }
        else if (level_current == 33) { camera_scripted_check(moby); vidcomic_level33_update(moby); }
        else if (level_current == 34) { camera_fixed_init(moby); vidcomic_level34_update(moby); }
        else if (level_current == 35) { camera_fixed_check(moby); vidcomic_level35_update(moby); }
        else if (level_current == 36) { func_L01_004E27A0(moby); vidcomic_level36_check_targets(moby); }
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
