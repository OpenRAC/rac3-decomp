#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/pickups/vendor_close.h"
#include "structs/shared_effects_records.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L01_004BD170 */
typedef struct {
    s32 unk_00;
    u8 unk_04[0x24];
    struct Moby *moby;
    u8 unk_2C[0x24];
    s32 unk_50;
    u8 unk_54[0xC];
    s32 unk_60;
    u8 unk_64[4];
    s32 unk_68;
    u8 unk_6C[0x20];
    s32 unk_8C;
    s32 unk_90;
    u8 unk_94[0x4C];
    vu0_q unk_E0;
    u8 unk_F0[0x678];
    s32 unk_768;
    s32 unk_76C;
} VendorCloseScreen;
typedef struct {
    /* 0x00 */ vu0_q unk_00;
    /* 0x10 */ vu0_q q1;
    /* 0x20 */ vu0_q q2;
} CameraAxes;
typedef struct {
    /* 0x00 */ vu0_q q;
    /* 0x10 */ CameraAxes rest;
} CameraRotationAndAxes;
typedef struct {
    /* 0x00 */ s32 v[5];
} VendorArmorTextIds;
typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 collision;
} LoadedShipMobyClass;
typedef struct {
    /* 0x00 */ struct Moby *unk_00;
    /* 0x04 */ u8 unk_04[0x14];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 unk_1C[0x14];
    /* 0x30 */ s32 unk_30;
} LoadedShipState;
extern VendorCloseScreen vendor_screen;
extern u8 vendor_saved_mirror_mode;
extern u8 mirror_mode_active;
extern s32 vendor_is_fading;
extern s32 vendor_fade_frame;
extern u8 vendor_saved_camera_axes[8];
extern CameraRotationAndAxes camera_rotation;
extern s32 D_L01_001E0FD4;
extern s32 D_L01_001E0FD8;
extern s32 D_L01_001E0FDC;
extern s32 D_L01_001E0FE0;
extern s32 D_L01_001E0FE4;
extern s32 D_L01_001E0FE8;
extern f32 D_L01_001DAC54;
extern f32 D_L01_001DAC58;
extern s32 vendor_transition_progress;
extern s32 challenge_current_index;
extern s32 vendor_saved_challenge_index;
extern s32 vendor_skin_worn;
extern u8 vendor_purchase_made;
extern s32 vendor_armor_entry_chosen;
extern s32 vendor_armor_worn_at_open;
extern VendorArmorTextIds vendor_armor_message_ids;
extern u8 player_bolts[];
extern s16 armor_worn[];
extern LoadedShipState D_L01_0016C580;
extern union { u32 w; struct { u16 h0; u16 h2; } h; } ship_config;
extern void vendor_preview(void);
extern void hud_bolts_resume(void);
extern s32 hud_health_resume(void);
extern void hud_weapon_resume(void);
extern void packet_buffers_set_size(void);
extern s32 moby_play_sound(s32, s32, void *);
extern s32 skin_set(s32);
extern void armor_change(s32);
extern s32 text_get(s32);
extern void hud_label_show(s32, s32, s32);
extern void ship_load(s32);
extern void texture_slot_load(s32);
extern void create_ship_parts(s32);
extern void autosave_request(s32, s32);
__asm__(".extern D_L01_001DABA4, 1");
__asm__(".extern D_L01_001DAC54, 4");
__asm__(".extern D_L01_001DAC58, 4");
__asm__(".extern D_L01_001DAC50, 4");
__asm__(".extern D_L01_001D7BE0, 4");
__asm__(".extern D_L01_001DABA8, 4");
__asm__(".extern D_L01_001DABCC, 4");
__asm__(".extern D_L01_001DABC8, 1");
__asm__(".extern D_L01_001DABD0, 4");
__asm__(".extern D_L01_001DABD4, 4");
__asm__(".extern D_L01_001E0FE8, 4");

/* Closes the vendor. Does nothing further while a screen transition is running; otherwise stops
   the menu widgets, plays the closing sound, starts the closing state, and keeps the bought
   armor or skin or reloads the chosen ship hull and paint. */
void vendor_close(void) {
    VendorArmorTextIds armor_text_ids;
    s32 ship_config_word;
    s32 paint_job;

    mirror_mode_active = vendor_saved_mirror_mode;
    vendor_screen.unk_8C = 0;
    vendor_screen.unk_90 = 0;
    vendor_preview();
    if (vendor_is_fading != 0) {
        return;
    }
    hud_bolts_resume();
    hud_health_resume();
    hud_weapon_resume();
    packet_buffers_set_size();
    vendor_fade_frame = 0;
    moby_play_sound(5, 0x11, vendor_screen.moby);
    if (vendor_screen.unk_60 != 0) {
        camera_rotation.q = vendor_screen.unk_E0;
        *(CameraAxes *)&(&camera_rotation.q)[1] = *(CameraAxes *)vendor_saved_camera_axes;
    }
    vendor_screen.moby->mode_flags |= 0x100;
    vendor_screen.unk_00 = 2;
    D_L01_001DAC54 = 1.0f;
    D_L01_001DAC58 = 1.1f;
    D_L01_001E0FD4 = 0x41;
    D_L01_001E0FD8 = 0x60;
    D_L01_001E0FDC = 0x46;
    vendor_transition_progress = 0;
    D_L01_001E0FE0 = 0;
    D_L01_001E0FE4 = 0;
    D_L01_001E0FE8 = 0;
    if (vendor_screen.unk_50 == 5) {
        challenge_current_index = vendor_saved_challenge_index;
        skin_set(vendor_skin_worn);
        armor_change(armor_worn[0]);
    } else if (vendor_screen.unk_50 == 3) {
        {
            struct PlayerBolt *p1 = player_bolts;
            p1->unk_40 = vendor_purchase_made ? *(u16 *)&vendor_armor_entry_chosen : *(u16 *)&vendor_armor_worn_at_open;
        }
        {
            struct PlayerBolt *p2 = player_bolts;
            p2->unk_78 = vendor_purchase_made ? vendor_armor_entry_chosen : vendor_armor_worn_at_open;
        }
        vendor_screen.unk_768 = vendor_purchase_made ? vendor_armor_entry_chosen : 0;
        armor_change(vendor_armor_worn_at_open);
        armor_text_ids = vendor_armor_message_ids;
        if (vendor_purchase_made != 0) {
            {
                struct PlayerBolt *p3 = player_bolts;
                hud_label_show(text_get(armor_text_ids.v[p3->unk_40]), -1, 0);
            }
        }
    }
    if (vendor_screen.unk_50 == 2) {
        ship_config_word = ship_config.w;
        if (D_L01_0016C580.unk_18 != ship_config_word) {
            ship_load(ship_config_word & 3);
        }
        paint_job = ship_config.h.h2 & 0x1F;
        if (D_L01_0016C580.unk_30 != paint_job) {
            texture_slot_load(paint_job);
        }
        if (D_L01_0016C580.unk_00 != 0 && D_L01_0016C580.unk_00->collision != 0) {
            D_L01_0016C580.unk_00->collision = ((LoadedShipMobyClass *)D_L01_0016C580.unk_00->pclass)->collision;
        }
        create_ship_parts(0);
    }
    if ((vendor_screen.unk_50 == 2 && vendor_screen.unk_76C > 0) || (vendor_screen.unk_50 == 3 && vendor_screen.unk_768 > 0) || (vendor_screen.unk_50 == 0 && vendor_screen.unk_68 > 0) || (vendor_screen.unk_50 == 5 && vendor_purchase_made != 0)) {
        autosave_request(0, -1);
    }
}
/* localdecomp:end func_L01_004BD170 */
