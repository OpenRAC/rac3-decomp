#include "names/us/levels/level_30.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L30_00357570 (src/levels/shared/L30_00357570.c). */
#include "common.h"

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
typedef struct VidcomicControllerMoby {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0x47];
    VidcomicControllerVars *data;
    u8 pad6C[0x28];
    u8 mode;
} VidcomicControllerMoby;
typedef struct VidcomicLevelSave {
    u8 pad0[0x60];
    s32 a,b,c,d;
    u16 time, value;
    u8 e,f,g;
} VidcomicLevelSave;
typedef struct VidcomicHeroResults {
    u8 pad0[0x84];
    f32 value;
    u8 pad88[0x1A8C];
    s32 score, time, code;
} VidcomicHeroResults;
extern s32 level_current_us;
extern s32 D_L30_001E1428_00356468;
__asm__(".extern D_L30_001E1428_00356468, 16");
__asm__(".extern D_L30_001DDB14_00356468, 4");
__asm__(".extern D_L30_001DDAF8, 4");
__asm__(".extern D_L30_001DDB1C_00356468, 4");
extern s32 D_001A66D8[];
extern u8 story_flags_us[];
extern VidcomicLevelSave player_bolts_us;
extern u8 D_001A71D2[];
extern s32 D_L30_001DDB14_00356468, vidcomic_outro_iris_frames_us, D_L30_001DDB1C_00356468;
#include "vu0.h"
extern u8 D_L30_001E2240_00356468[];
__asm__(".extern D_L30_001E1440_00356468, 16");
extern vu0_v4 D_L30_001E1440_00356468 __attribute__((section(".sdata")));
extern VidcomicHeroResults hero_us;
extern s32 D_L30_002E47B4[];
void vidcomic_level_update(VidcomicControllerMoby *m) {
    VidcomicControllerVars *d = m->data;
    u32 v;
    s32 n;
    s32 slot;
    void vidcomic_hud_hide(VidcomicControllerMoby *);
    void vidcomic_iris_amount(VidcomicControllerMoby *);
    void vidcomic_iris_stop(VidcomicControllerMoby *);
    void camera_scripted_check(VidcomicControllerMoby *);
    void camera_fixed_init(VidcomicControllerMoby *);
    void camera_fixed_check(VidcomicControllerMoby *);
    void func_L01_004D4ED8(VidcomicControllerMoby *);
    void vidcomic_level36_iris_update(VidcomicControllerMoby *);
    void vidcomic_level_init(VidcomicControllerMoby *);
    void func_L01_003AF748(VidcomicControllerMoby *);
    void vidcomic_level31_update_stub(VidcomicControllerMoby *);
    void vidcomic_level31_init(VidcomicControllerMoby *);
    void vidcomic_level32_init(VidcomicControllerMoby *);
    void vidcomic_level33_init(VidcomicControllerMoby *);
    void vidcomic_level34_init(VidcomicControllerMoby *);
    s32 vidcomic_level35_init(VidcomicControllerMoby *);
    void vidcomic_level36_init(VidcomicControllerMoby *);
    void vidcomic_level_check_pickups(VidcomicControllerMoby *);
    void vidcomic_hud_update(VidcomicControllerMoby *);
    void vidcomic_level_take_request(VidcomicControllerMoby *);
    void func_L01_003B6CE8(VidcomicControllerMoby *);
    void func_L01_003D31A0(VidcomicControllerMoby *);
    void vidcomic_level32_update_stub(VidcomicControllerMoby *);
    void vidcomic_level31_arena_update(VidcomicControllerMoby *);
    void func_L01_003E8B20(VidcomicControllerMoby *);
    void func_L30_00358310(VidcomicControllerMoby *);
    void camera_flythrough_check(VidcomicControllerMoby *);
    void vidcomic_level33_update(VidcomicControllerMoby *);
    void camera_fixed_update_noop(VidcomicControllerMoby *);
    void vidcomic_level34_update(VidcomicControllerMoby *);
    void func_L01_004D4D90(VidcomicControllerMoby *);
    void vidcomic_level35_update(VidcomicControllerMoby *);
    void func_L01_004DEA00(VidcomicControllerMoby *);
    void vidcomic_level36_check_targets(VidcomicControllerMoby *);
    void vidcomic_iris_draw(VidcomicControllerMoby *);
    void vidcomic_start_iris_draw(VidcomicControllerMoby *);
    s32 moby_state_entered(VidcomicControllerMoby *);
    s32 func_00388398(s32 *);
    void vidcomic_level_finish(s32,s32,s32);
    void func_00385B60(s32);
    s32 vidcomic_level_time(VidcomicControllerMoby *);
    extern void vidcomic_award_time_skill_point(void *);
    s32 hero_change_state_vidcomic_us(s32,s32);
    void func_0039CBA0(void);
    void func_0039C8A8(void *,s32,s32);
    void draw_callback_add(void (*)(VidcomicControllerMoby *), VidcomicControllerMoby *);
    s32 vidcomic_token_bolt_reward(s32);
    void help_box_set_y_offset(s32,s32);
    s32 game_mode_in_cutscene(void);
    void moby_set_state(VidcomicControllerMoby *,s32,s32);
    switch (m->state) {
    case 1:
        moby_state_entered(m);
        vidcomic_hud_hide(m);
        vidcomic_iris_amount(m);
        if (func_00388398(&d->timer2)) vidcomic_iris_stop(m);
        if (level_current_us == 32) camera_scripted_check(m);
        if (level_current_us == 33) camera_fixed_init(m);
        if (level_current_us == 34) camera_fixed_check(m);
        if (level_current_us == 35) func_L01_004D4ED8(m);
        if (level_current_us == 36) vidcomic_level36_iris_update(m);
        break;
    case 2:
        D_001A66D8[0] = 1;
        vidcomic_level_finish(0,d->score,36000);
        break;
    case 0:
        vidcomic_level_init(m);
        if (m->mode != 6) func_L01_003AF748(m);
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
        player_bolts_us.e = 0;
        player_bolts_us.f = 0;
        player_bolts_us.g = 0;
        player_bolts_us.d = 0;
        player_bolts_us.c = 0;
        player_bolts_us.b = 0;
        player_bolts_us.a = 0;
        player_bolts_us.time = 0;
        player_bolts_us.value = 0;
        func_00385B60(16);
        D_001A71D2[0] = 1;
        break;
    case 5:
        if (moby_state_entered(m)) {
            D_L30_001E1428_00356468 = vidcomic_level_time(m);
            vidcomic_award_time_skill_point(m);
            hero_change_state_vidcomic_us(116,1);
            d->timer2 = D_L30_001DDB14_00356468;
            d->timer = vidcomic_outro_iris_frames_us;
            func_0039CBA0();
            func_0039C8A8(d->buffer,0,1024);
        }
        *(vu0_q *)&D_L30_001E1440_00356468 = *(vu0_q *)D_L30_001E2240_00356468;
        D_L30_001E1440_00356468.y = hero_us.value;
        func_00388398(&d->timer2);
        func_00388398(&d->timer);
        d->ratio = 1.0f - (f32)d->timer / (f32)vidcomic_outro_iris_frames_us;
        draw_callback_add(vidcomic_iris_draw,m);
        if (*(long *)&d->timer == 0) {
            if (level_current_us == 31) story_flags_us[11] = 1;
            story_flags_us[0x54] |= 1 << (level_current_us - 30);
            hero_us.time = vidcomic_level_time(m);
            hero_us.score = d->score;
            hero_us.code = vidcomic_token_bolt_reward(d->score);
            v = vidcomic_token_bolt_reward(hero_us.score);
            story_flags_us[0x56] = v >> 8;
            story_flags_us[0x55] = v;
            story_flags_us[0x57] = v >> 16;
            if (hero_us.score >= 100) story_flags_us[0x53] |= 1 << (level_current_us - 30);
            moby_set_state(m,8,-1);
        }
        break;
    case 6:
        moby_state_entered(m);
        if (!D_L30_002E47B4[0]) help_box_set_y_offset(D_L30_001DDB1C_00356468,1000);
        if (!func_00388398(&d->countdown)) draw_callback_add(vidcomic_start_iris_draw,m);
        n = player_bolts_us.time + 1;
        if (n > 35999) n = 35999;
        player_bolts_us.time = n;
        vidcomic_level_check_pickups(m);
        vidcomic_hud_update(m);
        vidcomic_level_take_request(m);
        if (level_current_us == 30) { func_L01_003B6CE8(m); func_L01_003D31A0(m); }
        else if (level_current_us == 31) { vidcomic_level32_update_stub(m); vidcomic_level31_arena_update(m); }
        else if (level_current_us == 32) { func_L01_003E8B20(m); func_L30_00358310(m); }
        else if (level_current_us == 33) { camera_flythrough_check(m); vidcomic_level33_update(m); }
        else if (level_current_us == 34) { camera_fixed_update_noop(m); vidcomic_level34_update(m); }
        else if (level_current_us == 35) { func_L01_004D4D90(m); vidcomic_level35_update(m); }
        else if (level_current_us == 36) { func_L01_004DEA00(m); vidcomic_level36_check_targets(m); }
        player_bolts_us.value = vidcomic_level_time(m);
        break;
    case 7:
        if (!game_mode_in_cutscene()) {
            d->waiting = 0;
            moby_set_state(m,6,-1);
        }
        break;
    case 8:
        v = vidcomic_level_time(m);
        vidcomic_level_finish(1,d->score,v);
        break;
    }
}
/* localdecomp:end func_L30_00356468 */
