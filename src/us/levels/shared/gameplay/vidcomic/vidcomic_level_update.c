#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_30.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "common.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L30_00356468 */
typedef struct VidcomicControllerVars {
    u8 pad0[0xD0];
    f32 ratio;
    s32 waiting;
    s32 timer, timer2;
    s32 e0, score;
    u8 padE8[0x50];
    void *buffer;
    s32 countdown;
} VidcomicControllerVars;
extern s32 level_current_us;
extern s32 D_L30_001E1428_00356468;
__asm__(".extern D_L30_001E1428_00356468, 16");
__asm__(".extern D_L30_001DDB14_00356468, 4");
__asm__(".extern D_L30_001DDAF8, 4");
__asm__(".extern D_L30_001DDB1C_00356468, 4");
extern s32 D_001A66D8[];
extern u8 story_flags_us[];
extern struct PlayerBolts player_bolts_us;
extern u8 D_001A71D2[];
extern s32 D_L30_001DDB14_00356468, vidcomic_outro_iris_frames_us, D_L30_001DDB1C_00356468;
#include "vu0.h"
extern u8 D_L30_001E2240_00356468[];
__asm__(".extern D_L30_001E1440_00356468, 16");
extern vu0_v4 D_L30_001E1440_00356468 __attribute__((section(".sdata")));
extern struct Hero hero_us;
extern s32 D_L30_002E47B4[];
/* Update for the moby that runs a vid-comic level (levels 30-36). It initializes the level, then
   each frame advances the level timer, handles pickups, checkpoints, per-level events and the
   HUD, runs iris transitions and, on completion, records the score and bolt reward. */
void vidcomic_level_update_us(struct Moby *m) {
    VidcomicControllerVars *d = m->pvar;
    u32 v;
    s32 n;
    s32 slot;
    void vidcomic_hud_hide(struct Moby *);
    void vidcomic_iris_amount(struct Moby *);
    void vidcomic_iris_stop(struct Moby *);
    void camera_scripted_check(struct Moby *);
    void camera_fixed_init(struct Moby *);
    void camera_fixed_check(struct Moby *);
    void moby_empty_update_17(struct Moby *);
    void vidcomic_level36_iris_update(struct Moby *);
    void vidcomic_level_init(struct Moby *);
    void carrier_glows_draw(struct Moby *);
    void vidcomic_level31_update_stub(struct Moby *);
    void vidcomic_level31_init(struct Moby *);
    void vidcomic_level32_init(struct Moby *);
    void vidcomic_level33_init(struct Moby *);
    void vidcomic_level34_init(struct Moby *);
    s32 vidcomic_level35_init(struct Moby *);
    void vidcomic_level36_init(struct Moby *);
    void vidcomic_level_check_pickups(struct Moby *);
    void vidcomic_hud_update_us(struct Moby *);
    void vidcomic_level_take_request(struct Moby *);
    void moby_empty_update_12(struct Moby *);
    void moby_empty_update_13(struct Moby *);
    void vidcomic_level32_update_stub(struct Moby *);
    void vidcomic_level31_arena_update(struct Moby *);
    void func_L01_003E8B20(struct Moby *);
    void vidcomic_level32_update_us(struct Moby *);
    void camera_flythrough_check(struct Moby *);
    void vidcomic_level33_update(struct Moby *);
    void camera_fixed_update_noop(struct Moby *);
    void vidcomic_level34_update(struct Moby *);
    void moby_empty_update_16(struct Moby *);
    void vidcomic_level35_update(struct Moby *);
    void moby_empty_update_18(struct Moby *);
    void vidcomic_level36_check_targets(struct Moby *);
    void vidcomic_iris_draw(struct Moby *);
    void vidcomic_start_iris_draw(struct Moby *);
    s32 moby_state_entered(struct Moby *);
    s32 timer_tick_us(s32 *);
    void vidcomic_level_finish_us(s32,s32,s32);
    void fade_to_black_us(s32);
    s32 vidcomic_level_time(struct Moby *);
    extern void vidcomic_award_time_skill_point_us(void *);
    s32 hero_change_state_vidcomic_us(s32,s32);
    void stream_stop_all_us(void);
    void music_restart_track_us(void *,s32,s32);
    void draw_callback_add(void (*)(struct Moby *), struct Moby *);
    s32 vidcomic_token_bolt_reward(s32);
    void help_box_set_y_offset(s32,s32);
    s32 game_mode_in_cutscene(void);
    void moby_set_state(struct Moby *,s32,s32);
    switch (m->state) {
    case 1:
        moby_state_entered(m);
        vidcomic_hud_hide(m);
        vidcomic_iris_amount(m);
        if (timer_tick_us(&d->timer2)) vidcomic_iris_stop(m);
        if (level_current_us == 32) camera_scripted_check(m);
        if (level_current_us == 33) camera_fixed_init(m);
        if (level_current_us == 34) camera_fixed_check(m);
        if (level_current_us == 35) moby_empty_update_17(m);
        if (level_current_us == 36) vidcomic_level36_iris_update(m);
        break;
    case 2:
        D_001A66D8[0] = 1;
        vidcomic_level_finish_us(0,d->score,36000);
        break;
    case 0:
        vidcomic_level_init(m);
        if (m->prev_state != 6) carrier_glows_draw(m);
        if (level_current_us == 30) vidcomic_level31_update_stub(m);
        if (level_current_us == 31) vidcomic_level31_init(m);
        if (level_current_us == 32) vidcomic_level32_init(m);
        if (level_current_us == 33) vidcomic_level33_init(m);
        if (level_current_us == 34) vidcomic_level34_init(m);
        if (level_current_us == 35) vidcomic_level35_init(m);
        if (level_current_us == 36) vidcomic_level36_init(m);
        if (d->waiting) moby_set_state(m,7,-1);
        else moby_set_state(m,6,-1);
        break;
    case 4:
        slot = level_current_us + 44;
        if ((u32)(level_current_us - 30) < 6) {
            if (story_flags_us[slot] < d->score)
                story_flags_us[slot] = d->score;
        }
        player_bolts_us.checkpoint_ammo = 0;
        player_bolts_us.checkpoint_id = 0;
        player_bolts_us.checkpoint_weapon = 0;
        player_bolts_us.unk_6C = 0;
        player_bolts_us.unk_68 = 0;
        player_bolts_us.unk_64 = 0;
        player_bolts_us.unk_60 = 0;
        player_bolts_us.level_time = 0;
        player_bolts_us.checkpoint_time = 0;
        fade_to_black_us(16);
        D_001A71D2[0] = 1;
        break;
    case 5:
        if (moby_state_entered(m)) {
            D_L30_001E1428_00356468 = vidcomic_level_time(m);
            vidcomic_award_time_skill_point_us(m);
            hero_change_state_vidcomic_us(116,1);
            d->timer2 = D_L30_001DDB14_00356468;
            d->timer = vidcomic_outro_iris_frames_us;
            stream_stop_all_us();
            music_restart_track_us(d->buffer,0,1024);
        }
        *(vu0_q *)&D_L30_001E1440_00356468 = *(vu0_q *)D_L30_001E2240_00356468;
        D_L30_001E1440_00356468.y = (*(struct Hero *)&(*(struct Hero *)&hero_us)).pos.y;
        timer_tick_us(&d->timer2);
        timer_tick_us(&d->timer);
        d->ratio = 1.0f - (f32)d->timer / (f32)vidcomic_outro_iris_frames_us;
        draw_callback_add(vidcomic_iris_draw,m);
        if (*(long *)&d->timer == 0) {
            if (level_current_us == 31) story_flags_us[11] = 1;
            story_flags_us[0x54] |= 1 << (level_current_us - 30);
            (*(struct Hero *)&(*(struct Hero *)&hero_us)).unk_1B18 = vidcomic_level_time(m);
            (*(struct Hero *)&(*(struct Hero *)&hero_us)).unk_1B14 = d->score;
            (*(struct Hero *)&(*(struct Hero *)&hero_us)).unk_1B1C = vidcomic_token_bolt_reward(d->score);
            v = vidcomic_token_bolt_reward((*(struct Hero *)&(*(struct Hero *)&hero_us)).unk_1B14);
            story_flags_us[0x56] = v >> 8;
            story_flags_us[0x55] = v;
            story_flags_us[0x57] = v >> 16;
            if ((*(struct Hero *)&(*(struct Hero *)&hero_us)).unk_1B14 >= 100) story_flags_us[0x53] |= 1 << (level_current_us - 30);
            moby_set_state(m,8,-1);
        }
        break;
    case 6:
        moby_state_entered(m);
        if (!D_L30_002E47B4[0]) help_box_set_y_offset(D_L30_001DDB1C_00356468,1000);
        if (!timer_tick_us(&d->countdown)) draw_callback_add(vidcomic_start_iris_draw,m);
        n = player_bolts_us.level_time + 1;
        if (n > 35999) n = 35999;
        player_bolts_us.level_time = n;
        vidcomic_level_check_pickups(m);
        vidcomic_hud_update_us(m);
        vidcomic_level_take_request(m);
        if (level_current_us == 30) { moby_empty_update_12(m); moby_empty_update_13(m); }
        else if (level_current_us == 31) { vidcomic_level32_update_stub(m); vidcomic_level31_arena_update(m); }
        else if (level_current_us == 32) { func_L01_003E8B20(m); vidcomic_level32_update_us(m); }
        else if (level_current_us == 33) { camera_flythrough_check(m); vidcomic_level33_update(m); }
        else if (level_current_us == 34) { camera_fixed_update_noop(m); vidcomic_level34_update(m); }
        else if (level_current_us == 35) { moby_empty_update_16(m); vidcomic_level35_update(m); }
        else if (level_current_us == 36) { moby_empty_update_18(m); vidcomic_level36_check_targets(m); }
        player_bolts_us.checkpoint_time = vidcomic_level_time(m);
        break;
    case 7:
        if (!game_mode_in_cutscene()) {
            d->waiting = 0;
            moby_set_state(m,6,-1);
        }
        break;
    case 8:
        v = vidcomic_level_time(m);
        vidcomic_level_finish_us(1,d->score,v);
        break;
    }
}
/* localdecomp:end func_L30_00356468 */
