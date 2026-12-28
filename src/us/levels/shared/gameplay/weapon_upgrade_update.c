#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"


#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern f32 fast_sin_us(f32);
extern f32 fast_cos_us(f32);
extern struct WeaponRow weapon_table_l01_us[];
extern void camera_fov_set_us(s32, s32, s32, f32, f32, f32, f32);
extern void zoom_scaled_distances_set(s32);
#include "vu0.h"
#include "vu0.h"
extern s32 fe_func_003A0EC0(s32, s32, s32, s32, u8 *);
extern s32 upgrade_fade_frames_us;
extern s32 D_L01_001DB028_004C5E38;
extern s32 D_L01_001DB024_004C5E38;
extern u8 item_weapon_rows_us[];
#include "vu0.h"
#include "structs/hero.h"
#include "structs/globals_gameplay.h"
#include "structs/weapon.h"
#include "structs/gameplay_types.h"
#include "structs/stream.h"
#include "structs/moby.h"

/* localdecomp:start func_L01_004C5E38 */

extern struct WeaponUpgradeState weapon_upgrade_state_us __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DB024_004C5E38, 4");
__asm__(".extern D_L01_001DB028_004C5E38, 4");
__asm__(".extern D_L01_001DB044, 4");
extern s32 upgrade_fly_in_frames_us;
__asm__(".extern D_L01_001DB048, 4");
extern s32 upgrade_charge_frames_us;
__asm__(".extern D_L01_001DB04C, 4");
extern s32 upgrade_hold_frames_us;
__asm__(".extern D_L01_001DB050, 4");
extern s32 D_L01_001D7B88;
__asm__(".extern D_L01_001D7B88, 4");
extern UpgradeCameraPose game_camera_us;
extern f32 camera_half_fov_tangent_us[];
extern StreamState sound_stream_state_us;
extern s16 D_001A4DC0[];

extern s32 timer_tick_short_us(void *);
extern void frame_draw_callback_add(void *, s32);
extern void upgrade_screen_darken(void);
extern void upgrade_screen_flash(void);
extern void stream_voice_play_preloaded_us(void);
extern void mat3_identity_us(void *);
extern f32 angle_add_us(f32, f32);
extern void view_projection_setup_us(void);
extern void func_L01_004CA088_004C99F8(void *);
extern void func_L01_004CA478_004C99F8(void *);
extern u8 *upgrade_model_swap(u8 *);
extern void weapon_model_state_set(u8 *, s32, s32);
extern void display_moby_hide(void);
extern void weapon_level_up(s32, s32);
extern void weapon_level_message(s32);
extern s32 hero_item_request(s32);

/* Runs the weapon upgrade sequence, one state per stage: fade out, fly the weapon in front of the
   camera, charge it, flash, swap in the upgraded model, hold, then restore play and announce the
   new weapon. */
void weapon_upgrade_update_us(void) {
    struct Moby *m;
    StreamState *s;
    f32 t;

    switch (weapon_upgrade_state_us.state) {
    case 0:
        if (timer_tick_short_us(&weapon_upgrade_state_us.timer)) {
            if (D_L01_001DB024_004C5E38 != 0) {
                s = &sound_stream_state_us;
                if (!(s->channels[1].state == 0 && s->channels[2].state == 3 && s->channels[2].track < 7000)) {
                    if (D_L01_001DB028_004C5E38++ < 19) goto wait;
                }
            }
            s = &sound_stream_state_us;
            if (s->channels[1].state == 0 && s->channels[2].state == 3 && s->channels[2].track < 7000 && D_L01_001DB024_004C5E38 != 0) {
                stream_voice_play_preloaded_us();
                D_L01_001DB024_004C5E38 = 0;
            }
            D_L01_001DB028_004C5E38 = 0;
            game_camera_us.position[0] = 25.0f;
            game_camera_us.position[1] = 25.0f;
            game_camera_us.position[2] = 900.0f;
            mat3_identity_us(game_camera_us.forward);
            weapon_upgrade_state_us.state = 1;
            weapon_upgrade_state_us.timer = upgrade_fly_in_frames_us;
            weapon_upgrade_state_us.flag0_e = 0;
            m = (struct Moby *)weapon_upgrade_state_us.moby;
            game_camera_us.rotation[0] = game_camera_us.rotation[1] = game_camera_us.rotation[2] = 0.0f;
            *(vu0_q *)(u8 *)&m->rotation = *(vu0_q *)game_camera_us.rotation;
            if (weapon_upgrade_state_us.flag35) {
                m->rotation.y = angle_add_us(m->rotation.y, -DEG_TO_RAD(90.0f));
            }
            t = fast_sin_us(DEG_TO_RAD(31.8f));
            camera_half_fov_tangent_us[0] = t / fast_cos_us(DEG_TO_RAD(31.8f));
            view_projection_setup_us();
            m->mode_flags &= 0xFFBE;
            break;
        }
    wait:
        frame_draw_callback_add(upgrade_screen_darken, 0);
        break;
    case 1:
        func_L01_004CA088_004C99F8(weapon_upgrade_state_us.moby);
        if (timer_tick_short_us(&weapon_upgrade_state_us.timer)) {
            weapon_upgrade_state_us.state = 2;
            weapon_upgrade_state_us.timer = upgrade_charge_frames_us;
            weapon_upgrade_state_us.flag34 = 0;
            weapon_upgrade_state_us.step = 1.0f / weapon_upgrade_state_us.timer;
        }
        break;
    case 2: {
        u8 *m2 = weapon_upgrade_state_us.moby;
        func_L01_004CA088_004C99F8(m2);
        func_L01_004CA478_004C99F8(m2);
        if (timer_tick_short_us(&weapon_upgrade_state_us.timer)) {
            weapon_upgrade_state_us.timer = 2;
            weapon_upgrade_state_us.state = 3;
            weapon_upgrade_state_us.unk_36 = 0x80;
            frame_draw_callback_add(upgrade_screen_flash, 0);
        }
        break;
    }
    case 3: {
        u8 *m3 = weapon_upgrade_state_us.moby;
        frame_draw_callback_add(upgrade_screen_flash, 0);
        if (timer_tick_short_us(&weapon_upgrade_state_us.timer)) {
            weapon_upgrade_state_us.timer = 12;
            weapon_upgrade_state_us.state = 4;
            weapon_upgrade_state_us.moby = upgrade_model_swap(m3);
            weapon_model_state_set(weapon_upgrade_state_us.moby, weapon_upgrade_state_us.item, (item_weapon_rows_us[weapon_upgrade_state_us.item] + weapon_table_l01_us)->level + 1);
        }
        break;
    }
    case 4:
        if (weapon_upgrade_state_us.moby) func_L01_004CA088_004C99F8(weapon_upgrade_state_us.moby);
        frame_draw_callback_add(upgrade_screen_flash, 0);
        {
            f32 part = (f32)weapon_upgrade_state_us.timer / 12.0f;
            weapon_upgrade_state_us.unk_36 = part * 128.0f;
        }
        if (timer_tick_short_us(&weapon_upgrade_state_us.timer)) {
            weapon_upgrade_state_us.unk_36 = 0;
            weapon_upgrade_state_us.state = 5;
            weapon_upgrade_state_us.timer = upgrade_hold_frames_us;
        }
        break;
    case 5:
        if (weapon_upgrade_state_us.moby) func_L01_004CA088_004C99F8(weapon_upgrade_state_us.moby);
        if (timer_tick_short_us(&weapon_upgrade_state_us.timer)) {
            weapon_upgrade_state_us.timer = 3;
            weapon_upgrade_state_us.state = 6;
        }
        break;
    case 6:
        if (weapon_upgrade_state_us.moby) func_L01_004CA088_004C99F8(weapon_upgrade_state_us.moby);
        frame_draw_callback_add(upgrade_screen_darken, 0);
        if (timer_tick_short_us(&weapon_upgrade_state_us.timer)) {
            StreamState *s6;
            weapon_upgrade_state_us.timer = 0;
            weapon_upgrade_state_us.step = 1.0f / (upgrade_fade_frames_us);
            D_001A4DC0[0] = (upgrade_fade_frames_us + 5);
            weapon_upgrade_state_us.flag0_d = weapon_upgrade_state_us.flag0_e = 1;
            display_moby_hide();
            weapon_upgrade_state_us.moby = 0;
            weapon_level_up(weapon_upgrade_state_us.item, 0);
            s6 = &sound_stream_state_us;
            if (s6->channels[1].state != 6 && s6->channels[1].state != 7) s6->channels[1].state = 5;
            if (s6->channels[2].state != 6 && s6->channels[2].state != 7) s6->channels[2].state = 5;
            weapon_level_message(weapon_upgrade_state_us.item);
            hero_item_request(weapon_upgrade_state_us.item);
            weapon_upgrade_state_us.state = 7;
        }
        break;
    case 7:
        if (weapon_upgrade_state_us.timer++ >= upgrade_fade_frames_us) {
            fe_func_003A0EC0(0, 2, 0, 0, 0);
            camera_fov_set_us(0, 0, 3, DEG_TO_RAD(63.6f), 0.00499999989f, 0.200000003f, 0.0f);
            D_L01_001D7B88 = 0xE0;
            zoom_scaled_distances_set(1);
        } else {
            frame_draw_callback_add(upgrade_screen_darken, 0);
        }
        break;
    }
}
/* localdecomp:end func_L01_004C5E38 */
