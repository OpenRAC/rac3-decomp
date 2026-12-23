#include "common.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"

/* NTSC-U counterpart of func_L23_003A2068 (src/levels/23_holostar_studios_clank/L23_003A2068.c): 60 Hz timers (600, 360) and other float args (20.0f, 15.0f) */
/* localdecomp:start func_L23_003A08B0 */
typedef struct { u8 pad[0x24]; s32 i24; u8 pad28[0x6C - 0x28]; s32 i6C; u8 pad70[6]; s16 h76; u8 pad78[0x94 - 0x78]; s32 i94; s16 h98; u8 pad9A[4]; s16 h9E; } HolostarFightStreamView;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4;
typedef struct { u8 pad0[0x30]; V4 pos; u8 pad40[0x40]; } HolostarFightCuboid;
typedef struct { u8 pad0[0x34]; u16 h34; u8 pad36[0x98 - 0x36]; s32 i98; } HolostarFightLinkedMoby;
typedef struct {
    u8 pad0[8]; s32 i8; s32 iC; HolostarFightLinkedMoby *p10; s32 i14; s32 i18; u8 pad1C[4]; f32 f20; f32 f24;
    u8 pad28[0x30 - 0x28]; s32 i30; u8 pad34[0x3C - 0x34]; s32 i3C; u8 pad40[0x64 - 0x40]; s32 i64;
    u8 pad68[0x80 - 0x68]; s32 i80; s32 i84; s32 i88; s32 i8C; s32 i90; u8 pad94[0xB4 - 0x94];
    s32 iB4; s32 iB8; u8 padBC[4]; s32 iC0; s32 iC4; s32 iC8; s32 iCC; u8 padD0[0x160 - 0xD0];
    s32 i160; s32 i164; s32 i168; u8 pad16C[0x17C - 0x16C]; s32 i17C;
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
extern HolostarFightCuboid *cuboid_array_holostar_us;
__asm__(".extern D_L23_001DF2C0, 16");

extern s32 moby_substate_entered(void *);
extern s32 moby_state_entered(void *);
extern s32 moby_is_triggered(void *);
extern s32 point_in_shape_group(void *, s32);
extern void holostar_fight_setup(u8 *);
extern void fight_hud_update_us(u8 *);
extern void fight_moby_set_destination(u8 *, V4);
extern void fx_frame_reset_thunk(void *);
extern void holostar_boss_reset_stage(void *);
extern void enemy_1be3_group_release(s32);
extern void screen_fade_in_start(s32, f32);
extern void camera_timed_blend_start(s32, s32, f32);
extern s32 func_0038E2E8(void *, s32);
extern s32 func_0038E440(void *);
extern void func_0038E5B8(s32, s32);
extern void func_00399C90(s32, s32);
extern s32 func_00399F90(void);
extern void progress_flag_set(s32);
extern u8 *func_0037E0B8(void *);
extern void moby_group_set_triggered(s32, s32);
extern f32 func_003BEBF8(f32 *, f32, f32);
extern void music_request_track(s32, s32);
extern s32 hud_health_resume(void);
extern void checkpoint_save(u8 *, u8 *);
extern void moby_sounds_stop(void *, s32);
extern s32 game_mode_in_cutscene(void);
extern void hero_death_done_us(void);
extern void moby_set_state(void *, s32, s32);
void holostar_fight_timer_update(void *);
void holostar_fight_enter_body1(u8 *);
void holostar_fight_enter_body2(u8 *);
void holostar_fight_hold_hero(void *, s32);
void holostar_fight_release_hero(void *);
void holostar_fight_camera_update(u8 *, u8 *);
void holostar_fight_voice_update_us(u8 *);
void fight_hud_show(u8 *, s32);
extern u8 *moby_array_holostar_us;
__asm__(".extern D_L23_001DF1DC, 16");
extern u8 hero_position_us[];
extern HolostarFightStreamView sound_stream_state_us;
extern s32 func_0037E0F0(void *, s32, s32);
extern s32 func_0037E208(s32, s32);

void holostar_fight_update_us(u8 *o)
{
    HolostarFightVars *v = *(HolostarFightVars **)(o + 0x68);
    s32 r;
    u8 *p;
    f32 f;
    unsigned long t;
    V4 pos;

    if (game_mode_current_holostar_us == 1 || game_mode_current_holostar_us == 2 || game_mode_requested_holostar_us == 1 || game_mode_requested_holostar_us == 2)
        return;
    if (o[0x95] == 0 && moby_substate_entered(o)) {
        holostar_fight_setup(o);
        fight_hud_show(o, 0);
    }
    if (o[0x20] == 0) {
        if (progress_flags_us[level_current_us][v->i14] & 0x80)
            moby_set_state(o, 5, 2);
        else
            moby_set_state(o, 1, 1);
    }
    switch (o[0x95]) {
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
    switch (o[0x20]) {
    case 1:
        t = D_00142C60[0];
        if (!((t >> 2) & 1) && func_0038E2E8(popup_queue_holostar_us, 0xC2)) {
            func_0038E440(popup_queue_holostar_us);
            scene_start_fade_level_holostar_us = 2.0f;
            v->i30 = 1;
            break;
        }
        holostar_fight_hold_hero(o, 600);
        moby_set_state(o, 2, -1);
        break;
    case 2:
        if (moby_state_entered(o)) {
            r = D_L23_001DDFDC_003A08B0++;
            switch (r) {
            case 0: if (0x12 != v->i168 && 0x12 != v->i164) v->i160 = 0x12; break;
            case 2: if (0x1F != v->i168 && 0x1F != v->i164) v->i160 = 0x1F; break;
            case 4: if (0x20 != v->i168 && 0x20 != v->i164) v->i160 = 0x20; break;
            case 6: if (0x21 != v->i168 && 0x21 != v->i164) v->i160 = 0x21; break;
            case 11: if (0x1E != v->i168 && 0x1E != v->i164) v->i160 = 0x1E; break;
            default: if (0x1D != v->i168 && 0x1D != v->i164) v->i160 = 0x1D; break;
            }
        }
        if (func_0037E0F0(hero_position_us, v->iB8, 0))
            *(f32 *)(hero_position_us + 0x19DC) = 0.61086524f;
        else
            *(f32 *)(hero_position_us + 0x19DC) = 0.0f;
        *(s32 *)(*(u8 **)(moby_array_holostar_us + v->i80 * 0x100 + 0x68) + 0xC) =
            moby_is_triggered(moby_array_holostar_us + v->i84 * 0x100);
        if (v->i164 == 0 || v->i164 == 1 || (v->i64 >= 2 && v->i64 < 10)) {
            holostar_fight_release_hero(o);
            enemy_1be3_group_release(v->i90);
            v->i164 = -1;
            v->i168 = -1;
        }
        if (__builtin_fabsf(hero_us.pos.z - cuboid_array_holostar_us[v->iC8].pos.z) < 1.0f &&
            __builtin_fabsf(*(f32 *)(moby_array_holostar_us + v->i8 * 0x100 + 0x18) - cuboid_array_holostar_us[v->iC4].pos.z) < 1.0f) {
            if (func_0037E0F0(&hero_us.pos, v->iC0, 0)) {
                p = moby_array_holostar_us + (v->i8 << 8);
                pos = cuboid_array_holostar_us[v->iC4].pos;
                fight_moby_set_destination(p, pos);
            } else {
                p = moby_array_holostar_us + (v->i8 << 8);
                pos = cuboid_array_holostar_us[v->iCC].pos;
                fight_moby_set_destination(p, pos);
            }
        }
        if (v->i8C >= 0 && func_0037E0F0(hero_position_us, v->i8C, 0)) {
            moby_group_set_triggered(v->i88, 1);
            v->i8C = -1;
        }
        if (v->i164 == 0x17)
            moby_set_state(o, 4, -1);
        if (point_in_shape_group(hero_position_us, v->iB4))
            moby_set_state(o, 3, -1);
        break;
    case 3:
        holostar_fight_hold_hero(o, 2);
        if (fight_fade_out_level_holostar_us < 1.0f) {
            func_003BEBF8(&fight_fade_out_level_holostar_us, 1.0f, 0.05f);
        } else {
            *(s16 *)((u8 *)&hero_us + 0x22A) = 0;
            if (moby_state_entered(o)) {
                s32 k;

                if (sound_stream_state_us.h76 != 6 && sound_stream_state_us.h76 != 7) sound_stream_state_us.h76 = 5;
                if (sound_stream_state_us.h9E != 6 && sound_stream_state_us.h9E != 7) sound_stream_state_us.h9E = 5;
                k = func_0037E208(8, 0xC);
                if (k != v->i168 && k != v->i164) v->i160 = k;
            }
            if (v->i160 == -1 && v->i168 == -1)
                hero_death_done_us();
        }
        break;
    case 4:
        if (moby_state_entered(o))
            camera_timed_blend_start(0, 1, 20.0f);
        if (1.0f <= fight_fade_out_level_holostar_us) {
            progress_flag_set(v->i14);
            moby_set_state(o, 5, 2);
            story_flags_us[0xC2] = 1;
            checkpoint_save(hero_position_us, hero_position_us + 0x10);
            func_00399C90(0, -1);
        }
        break;
    case 5:
        if (moby_state_entered(o)) {
            screen_fade_in_start(0, 15.0f);
            music_request_track(v->i17C, -1);
            v->p10->h34 |= 0x41;
            v->p10->h34 &= ~0x1000;
            v->p10->i98 = 0;
            moby_sounds_stop(v->p10, 1);
            holostar_fight_hold_hero(o, 600);
        }
        moby_set_state(o, 6, -1);
        break;
    case 6:
        p = func_0037E0B8(moby_array_holostar_us + (v->iC << 8));
        if (p != 0 && *(s16 *)(p + 4) != 0) {
            f = *(f32 *)p / (f32)*(s16 *)(p + 4);
            if (f < 0.0f) f = 0.0f;
        } else {
            f = 1.0f;
        }
        v->f24 = f;
        f = (f32)*(s32 *)((u8 *)&hero_us + 0x1A84) / 1500.0f;
        if (f < 0.0f) f = 0.0f;
        v->f20 = f;
        if (moby_state_entered(o)) {
            r = D_L23_001DDFE0_003A08B0++;
            switch (r) {
            case 0: if (0x10 != v->i168 && 0x10 != v->i164) v->i160 = 0x10; break;
            case 2: if (0x1F != v->i168 && 0x1F != v->i164) v->i160 = 0x1F; break;
            case 4: if (0x20 != v->i168 && 0x20 != v->i164) v->i160 = 0x20; break;
            case 6: if (0x21 != v->i168 && 0x21 != v->i164) v->i160 = 0x21; break;
            case 11: if (0x1E != v->i168 && 0x1E != v->i164) v->i160 = 0x1E; break;
            default: if (0x1D != v->i168 && 0x1D != v->i164) v->i160 = 0x1D; break;
            }
        }
        if (v->i164 == 0 || v->i164 == 1 || (v->i64 >= 2 && v->i64 < 10)) {
            holostar_fight_release_hero(o);
            holostar_boss_reset_stage(moby_array_holostar_us + (v->iC << 8));
            v->i164 = -1;
            v->i168 = -1;
        }
        if (v->f20 < 0.0f)
            moby_set_state(o, 7, -1);
        if (v->i164 == 0x1B)
            moby_set_state(o, 8, -1);
        holostar_fight_camera_update(o, moby_array_holostar_us + (v->iC << 8));
        break;
    case 7:
        holostar_fight_hold_hero(o, 2);
        if (fight_fade_out_level_holostar_us < 1.0f) {
            func_003BEBF8(&fight_fade_out_level_holostar_us, 1.0f, 0.05f);
        } else {
            *(s16 *)((u8 *)&hero_us + 0x22A) = 0;
            if (moby_state_entered(o)) {
                s32 k;

                if (sound_stream_state_us.h76 != 6 && sound_stream_state_us.h76 != 7) sound_stream_state_us.h76 = 5;
                if (sound_stream_state_us.h9E != 6 && sound_stream_state_us.h9E != 7) sound_stream_state_us.h9E = 5;
                k = func_0037E208(8, 0xC);
                if (k != v->i168 && k != v->i164) v->i160 = k;
            }
            if (v->i160 == -1 && v->i168 == -1)
                hero_death_done_us();
        }
        break;
    case 8:
        if (moby_state_entered(o))
            fx_frame_reset_thunk(o);
        if (*(u16 *)(o + 0x96) > 360) {
            if (!(D_00142C60[0] & 1) && func_0038E2E8(popup_queue_holostar_us, 0xC0)) {
                func_0038E2E8(popup_queue_holostar_us, 0xC1);
                func_0038E440(popup_queue_holostar_us);
                D_L23_001DED14 = 0;
                v->i3C = 1;
            } else if (!game_mode_in_cutscene()) {
                D_L23_001DED14 = 2;
                story_flags_us[0x32] = 1;
                func_00399F90();
                progress_flag_set(v->i18);
                hud_health_resume();
                func_0038E5B8(0xD, 1);
                moby_set_state(o, 9, -1);
            }
        }
        break;
    }
    holostar_fight_voice_update_us(o);
    holostar_fight_timer_update(o);
}
/* localdecomp:end func_L23_003A08B0 */
