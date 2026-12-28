#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/levels/single/d_l01_001d673c.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "names/variants/levels/shared/gameplay/pickups/vendor_open.h"
#include "structs/hero.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/weapon.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L01_004BB4E0 */
#include "vu0.h"
typedef struct {
    s32 unk_00;
    u8 pad4[4];
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
    s32 unk_14;
    u8 pad18[4];
    s32 unk_1C;
    u8 pad20[8];
    u8 *obj;
    u8 pad2C[0x38 - 0x2C];
    s32 unk_38;
    u8 pad3C[8];
    s32 unk_44;
    u8 pad48[4];
    s32 unk_4C;
    s32 mode;
    u8 pad54[8];
    s32 unk_5C;
    s32 unk_60;
    s32 unk_64;
    s32 unk_68;
    u8 pad6C[0x78 - 0x6C];
    s32 unk_78;
    s32 unk_7C;
    s32 cur;
    s32 unk_84;
    u8 unk_88;
    u8 unk_89;
    u8 pad8A[0x9C - 0x8A];
    s32 unk_9C;
    s32 unk_A0;
    u8 padA4[0xB0 - 0xA4];
    s32 unk_B0;
    s32 unk_B4;
    f32 unk_B8;
    u8 padBC[0xD0 - 0xBC];
    vu0_v4 pos;
    vu0_v4 rot;
    u8 padF0[0x140 - 0xF0];
    struct VendorScreenSlots slots[76];
    u8 pad730[0x10];
    s32 count;
    s32 unk_744;
    u8 pad748[0x758 - 0x748];
    u8 unk_758;
    u8 pad759[7];
    s32 unk_760;
    s32 unk_764;
    u8 pad768[0x790 - 0x768];
} VendorOpenState;
extern VendorOpenState vendor_screen;
extern u32 ship_config;
__asm__(".extern D_001D54D0, 16");
extern void vendor_ship_list(void);
extern u8 display_is_50hz[];
extern s16 armor_worn[];
extern u8 cheat_big_clank[8];
extern s32 screen_width[2];
extern s16 gadget_buffer_area[];
extern u8 story_flags[];
extern u8 item_owned[];
extern s32 item_ammo[];
extern u8 item_weapon_rows[];
extern u8 weapon_table_l01[][240];
extern f32 vendor_y_scale;
extern s32 D_L01_001E0FE0;
extern s32 D_L01_001E0FE4;
extern s32 D_L01_001E0FE8;
extern s32 D_L01_001E0F84;
extern s32 vendor_prev_pressed_buttons;
extern s32 vendor_round_count;
extern s32 D_L01_001E0FD4;
extern s32 D_L01_001E0FD8;
extern s32 D_L01_001E0FDC;
extern s32 vendor_transition_progress;
extern f32 D_L01_001DAC54;
extern f32 D_L01_001DAC58;
extern s32 vendor_saved_mirror_mode;
extern s32 vendor_saved_challenge_index;
extern s32 vendor_armor_worn_at_open;
extern s32 vendor_forced_mode;
extern s32 challenge_current_index;
extern s32 level_custom_gravity;
extern s32 game_mode_current;
extern s32 screen_fade_level;
extern s32 D_L01_001DF958;
__asm__(".extern D_L01_001E0FDC, 4");
__asm__(".extern D_L01_001DAC50, 4");
__asm__(".extern D_L01_001DAC54, 4");
__asm__(".extern D_L01_001DAC58, 4");
__asm__(".extern D_L01_001DABA4, 4");
__asm__(".extern D_L01_001DABA8, 4");
__asm__(".extern D_L01_001DABD4, 4");
__asm__(".extern D_L01_001DABE0, 4");
__asm__(".extern D_L01_001DF958, 4");
extern u8 vendor_camera_offset[] __attribute__((section(".sdata")));
extern u8 vendor_camera_offset_widescreen[] __attribute__((section(".sdata")));
extern u8 D_L01_001DAC30[] __attribute__((section(".sdata")));
extern u8 D_L01_001DAC40[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DAC00, 8");
__asm__(".extern D_L01_001DAC10, 8");
__asm__(".extern D_L01_001DAC30, 8");
__asm__(".extern D_L01_001DAC40, 8");
extern vu0_v4 camera_position;
extern u8 camera_transform[];
extern s32 level_load_context[];
extern u8 D_L01_001F1AC0[0x40];
extern struct Hero hero;
extern void fill_words(void *, s32, s32);
extern u8 *moby_spawn(s32, s32);
extern void moby_update_bounds(u8 *);
extern void vendor_weapons_screen_open(void);
extern void vendor_ship_screen_open(void);
extern void vendor_armor_screen_open(void);
extern void vendor_skin_screen_open(void);
extern void snd_queue_command_16(s32);
extern void music_Pause(s32);
extern void snd_Pump(void);
extern void vendor_weapon_list(s32);
extern void armor_vendor_list(void);
extern void skin_list(void);
extern void hud_reset_begin(void);
extern void hud_bolts_show(s32);
extern void hud_weapon_icon_set(s32, s32);
extern void hud_weapon_ammo_text(s32, s32);
extern void hud_weapon_xp_update(s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void help_reset(void);
extern void set_hero_item_moby_flag_bit0(s32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 angle_add(f32, f32);
extern void gravity_direction(void *, void *, s32);
extern void matrix_align_to_down(void *, void *, s32);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void matrix_to_angles(void *, void *);
extern void camera_scripted_set(s32, void *, void *, s32, s32, s32);
extern void camera_scripted_set_position(s32, void *);
extern void camera_scripted_set_angles(s32, void *);
extern void camera_manager_update(void);

typedef struct {
    /* 0x00 */ u8 pad_00[0xF8];
    /* 0xF8 */ f32 angle;
} VendorOpenStateObj;

typedef struct {
    /* 0x00 */ u8 pad_00[0x94];
    /* 0x94 */ s32 unk_94;
} VendorOpenVars;



/* Opens the vendor menu. The argument is either a menu kind below 7, for which a temporary
   vendor is spawned, or the vendor moby that was used; sets the screen mode (0 weapons, 2 Ship
   Upgrades, 3 armor, 5 skins), builds that list, restores the selection when reopening, and
   places the hero and scripted camera in front of the vendor. */
void vendor_open(s32 kind_or_moby) {
    vu0_v4 vec;
    vu0_v4 mtx_forward;
    vu0_v4 mtx_side;
    vu0_v4 mtx_up;
    struct VendorOpenRecord *vendor;
    struct VendorOpenWeaponRow *weapon_row;
    u8 was_reopen;
    s32 reopen_item;
    s32 sel;
    s32 mode;
    s32 row_count;
    s32 vis;
    VendorOpenState *menu;
    s32 buffer_base;
    s32 i;
    s32 id;
    s32 v;
    s32 level_index;
    vu0_q q;

    was_reopen = vendor_screen.unk_758;
    reopen_item = vendor_screen.unk_760;
    fill_words(&vendor_screen, 0, 0x790);
    if (*(s32 *)display_is_50hz != 0) {
        vendor_y_scale = 1.0769230f;
    } else {
        vendor_y_scale = 1.0f;
    }
    vendor_saved_mirror_mode = cheat_big_clank[7];
    vendor_armor_worn_at_open = armor_worn[0];
    vendor_screen.unk_60 = 0;
    cheat_big_clank[7] = 0;
    sel = kind_or_moby;
    if ((u32)kind_or_moby < 7) {
        vendor_screen.unk_60 = 1;
        if (kind_or_moby == 4) {
            vendor_screen.unk_5C = 1;
            sel = 0;
        }
        kind_or_moby = (s32)moby_spawn(0xB, 0x80);
        ((struct Moby *)kind_or_moby)->draw_dist = 0x40;
        ((struct Moby *)kind_or_moby)->mode_flags |= 0x80;
        if (display_is_50hz[0xAD] != 0) {
            *(vu0_q *)&vec = *(vu0_q *)vendor_camera_offset_widescreen;
        } else {
            *(vu0_q *)&vec = *(vu0_q *)vendor_camera_offset;
        }
        vec.z = -vec.z;
        vec_add_ab(&((struct Moby *) kind_or_moby)->position, &camera_position, &vec);
        qzero(((u8 *)kind_or_moby) + 0xF0);
        ((struct Moby *)kind_or_moby)->rotation.z = 3.1415927f;
        moby_update_bounds(((u8 *)kind_or_moby));
        vendor_screen.unk_60 = 1;
        vendor_screen.unk_744 = 0;
        ((struct Moby *) kind_or_moby)->state = 3;
        switch (sel) {
        case 0:
            vendor_screen.unk_744 = 0;
            vendor_screen.mode = 0;
            vendor_weapons_screen_open();
            break;
        case 2:
            vendor_screen.mode = 2;
            vendor_screen.unk_B8 = -1.5707964f;
            vendor_screen.unk_B0 = 0;
            vendor_screen.unk_B4 = 0;
            vendor_screen.unk_A0 = 0;
            vendor_ship_screen_open();
            break;
        case 3:
            vendor_screen.mode = 3;
            vendor_armor_screen_open();
            break;
        case 5:
            vendor_screen.mode = 5;
            vendor_saved_challenge_index = challenge_current_index;
            vendor_skin_screen_open();
            break;
        case 6:
            vendor_screen.unk_744 = 1;
            vendor_screen.mode = 0;
            vendor_weapons_screen_open();
            break;
        }
    } else {
        if (((struct Moby *)kind_or_moby)->oclass == 0xB) {
            v = ((VendorOpenVars *)((struct Moby *)kind_or_moby)->pvar)->unk_94;
            if (v == 0) {
                vendor_screen.mode = 0;
                vendor_weapons_screen_open();
            } else if (v == 4) {
                vendor_screen.mode = 2;
                vendor_ship_screen_open();
            } else if (v == 2) {
                vendor_screen.mode = 3;
                vendor_armor_screen_open();
            } else if (v == 5) {
                vendor_screen.mode = 5;
                vendor_skin_screen_open();
            } else if (v == 3) {
                vendor_screen.mode = 0;
                vendor_screen.unk_744 = 1;
                vendor_weapons_screen_open();
            }
        } else if (((struct Moby *)kind_or_moby)->oclass == 0x1D99) {
            vendor_screen.obj = ((u8 *)kind_or_moby);
            vendor_screen.mode = 2;
            vendor_ship_screen_open();
        }
    }
    if (vendor_forced_mode != -1) {
        vendor_screen.mode = vendor_forced_mode;
    }
    level_index = display_is_50hz[0xB7] - 1;
    vendor_screen.unk_88 = 0;
    vendor_screen.unk_89 = 0;
    vendor_screen.unk_38 = (vendor_screen.mode == 0) ? 2 : 6;
    vendor_screen.unk_44 = level_index;
    if (level_index < 0) {
        vendor_screen.unk_44 = 0;
    }
    vendor_screen.unk_78 = -1;
    vendor_screen.unk_7C = -1;
    vendor_screen.unk_68 = -1;
    D_L01_001DAC54 = 0.8f;
    D_L01_001DAC58 = 1.0f;
    D_L01_001E0FE0 = 0x41;
    D_L01_001E0FE4 = 0x60;
    D_L01_001E0FE8 = 0x46;
    vendor_screen.unk_64 = 0;
    vendor_screen.cur = 0;
    vendor_prev_pressed_buttons = 0;
    vendor_screen.unk_84 = 0;
    vendor_round_count = 0;
    D_L01_001E0F84 = 0;
    vendor_transition_progress = 0;
    D_L01_001E0FD4 = 0;
    D_L01_001E0FD8 = 0;
    D_L01_001E0FDC = 0;
    snd_queue_command_16(0x4D);
    music_Pause(0);
    snd_Pump();
    mode = vendor_screen.mode;
    if (mode == 0) {
        vendor_weapon_list(0);
    } else if (mode == 3) {
        armor_vendor_list();
        story_flags[0x75] |= story_flags[0x3E];
    } else if (mode == 2) {
        vendor_ship_list();
    } else if (mode == 5) {
        skin_list();
    }
    row_count = vendor_screen.count;
    /* RAC2 OpenVendorMenu computes this visible-row limit before selecting the cursor
       and uses it for scrolling (src/game/002F5220-open-g8.c). RAC3 retains the calculation. */
    vis = row_count / 2;
    if (row_count < 3) vis = 1;
    if (was_reopen != 0) {
        vendor_screen.cur = 0;
        for (i = 0; i < vendor_screen.count; i++) {
            if (vendor_screen.slots[i].item_weapon_row_index == reopen_item) {
                vendor_screen.cur = i;
                break;
            }
        }
    } else {
        mode = vendor_screen.mode;
        if (mode == 3 || mode == 5) {
            vendor_screen.cur = 0;
        } else if (vendor_screen.unk_744 == 0) {
            s32 k = 0;
            while (k < row_count && vendor_screen.slots[k].ammo == 0) {
                vendor_screen.cur = k;
                k++;
            }
        } else {
            vendor_screen.cur = row_count / 2;
        }
    }
    menu = &vendor_screen;
    hud_reset_begin();
    hud_bolts_show(0);
    if (menu->mode == 0) {
        if (menu->slots[menu->cur].ammo == 1) {
            id = menu->slots[menu->cur].item_weapon_row_index;
            weapon_row = weapon_table_l01[item_weapon_rows[id]];
            if (weapon_row->unk_00 != 0 && item_owned[id] != 0) {
                hud_weapon_icon_set(weapon_row->sprite, 0);
                hud_weapon_ammo_text(item_ammo[id], ((struct WeaponRow *)weapon_table_l01[item_weapon_rows[id]])->max_ammo);
                hud_weapon_xp_update(id);
            }
        }
    }
    buffer_base = level_load_context[4] + 0x60000;
    vendor_screen.unk_764 = camera_transform[0x27D];
    vendor_screen.unk_00 = 0;
    vendor_screen.unk_08 = 0;
    vendor_screen.unk_0C = 1;
    vendor_screen.unk_10 = buffer_base;
    vendor_screen.obj = ((u8 *)kind_or_moby);
    vendor_screen.unk_14 = level_load_context[3] + 0x60000;
    vendor_screen.unk_1C = buffer_base + screen_width[0] * screen_width[1] * 4;
    moby_play_sound(3, 0x11, ((u8 *)kind_or_moby));
    vendor_screen.unk_4C = ship_config;
    vendor_screen.unk_9C = gadget_buffer_area[10];
    help_reset();
    game_mode_current = 5;
    screen_fade_level = 0;
    D_L01_001DF958 = 0;
    if (vendor_screen.unk_5C == 0) {
        if (vendor_screen.unk_60 == 0) {
            hero.no_firing = 1;
            hero.look_cam_ready = 1;
            set_hero_item_moby_flag_bit0(0);
        }
    }
    if (vendor_screen.unk_60 == 0) {
        if (display_is_50hz[0xAD] != 0) {
            vec_rotate_by_matrix(&vendor_screen.pos, vendor_camera_offset_widescreen, vendor_screen.obj + 0xC0);
        } else {
            vec_rotate_by_matrix(&vendor_screen.pos, vendor_camera_offset, vendor_screen.obj + 0xC0);
        }
        vec_add_ab(&vendor_screen.pos, &vendor_screen.pos, vendor_screen.obj + 0x10);
        vendor_screen.rot.z = angle_add(((VendorOpenStateObj *)vendor_screen.obj)->angle, 3.1415927f);
        if (level_custom_gravity != 0) {
            vendor = vendor_screen.obj;
            mtx_forward = vendor->mtx_forward;
            mtx_side = vendor->mtx_side;
            mtx_up = vendor->mtx_up;
            gravity_direction(&vendor_screen.pos, &vec, 1);
            matrix_align_to_down(&mtx_forward, &vec, 0);
            vec_rotate_axis(&mtx_forward, &mtx_forward, &mtx_up, DEG_TO_RAD(180.0f));
            vec_rotate_axis(&mtx_side, &mtx_side, &mtx_up, DEG_TO_RAD(180.0f));
            matrix_to_angles(&mtx_forward, &vendor_screen.rot);
        }
        camera_scripted_set(0, &vendor_screen.pos, &vendor_screen.rot, 1, 0, 0);
        vec = vendor_screen.pos;
        if (vendor_screen.mode == 2) {
            vec.y += 5.0f;
        }
        camera_scripted_set_position(0, &vec);
        camera_scripted_set_angles(0, &vendor_screen.rot);
        camera_transform[0x27D] = 0;
        camera_manager_update();
    }
    vec_rotate_by_matrix((D_L01_001F1AC0 + 0x10), D_L01_001DAC30, vendor_screen.obj + 0xC0);
    q = *(vu0_q *)D_L01_001DAC40;
    qzero((D_L01_001F1AC0 + 0x10) + 0x10);
    qzero((D_L01_001F1AC0 + 0x10) + 0x20);
    *(vu0_q *)(D_L01_001F1AC0) = q;
}
/* localdecomp:end func_L01_004BB4E0 */
