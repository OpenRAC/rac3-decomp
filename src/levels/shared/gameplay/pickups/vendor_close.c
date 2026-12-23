#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/pickups/vendor_close.h"

/* localdecomp:start func_L01_004BD170 */
typedef int u128_004BD170 __attribute__((mode(TI)));
typedef struct { u8 pad0[0x34]; u16 h34; } VendorModelMoby;
typedef struct {
    s32 f0;
    u8 p4[0x24];
    VendorModelMoby *f28;
    u8 p2C[0x24];
    s32 f50;
    u8 p54[0xC];
    s32 f60;
    u8 p64[4];
    s32 f68;
    u8 p6C[0x20];
    s32 f8C;
    s32 f90;
    u8 p94[0x4C];
    u128_004BD170 qE0;
    u8 pF0[0x678];
    s32 f768;
    s32 f76C;
} VendorCloseScreen;
typedef struct { u128_004BD170 q0; u128_004BD170 q1; u128_004BD170 q2; } CameraAxes;
typedef struct { u128_004BD170 q; CameraAxes rest; } CameraRotationAndAxes;
typedef struct { s32 v[5]; } VendorArmorTextIds;
typedef struct { u8 p0[0x10]; s32 f10; } LoadedShipMobyClass;
typedef struct { u8 p0[0x24]; LoadedShipMobyClass *f24; u8 p28[0x70]; s32 f98; } LoadedShipMoby;
typedef struct { LoadedShipMoby *f0; u8 p4[0x14]; s32 f18; u8 p1C[0x14]; s32 f30; } LoadedShipState;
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
    vendor_screen.f8C = 0;
    vendor_screen.f90 = 0;
    vendor_preview();
    if (vendor_is_fading != 0) {
        return;
    }
    hud_bolts_resume();
    hud_health_resume();
    hud_weapon_resume();
    packet_buffers_set_size();
    vendor_fade_frame = 0;
    moby_play_sound(5, 0x11, vendor_screen.f28);
    if (vendor_screen.f60 != 0) {
        camera_rotation.q = vendor_screen.qE0;
        *(CameraAxes *)(&camera_rotation.q + 1) = *(CameraAxes *)vendor_saved_camera_axes;
    }
    vendor_screen.f28->h34 |= 0x100;
    vendor_screen.f0 = 2;
    D_L01_001DAC54 = 1.0f;
    D_L01_001DAC58 = 1.1f;
    D_L01_001E0FD4 = 0x41;
    D_L01_001E0FD8 = 0x60;
    D_L01_001E0FDC = 0x46;
    vendor_transition_progress = 0;
    D_L01_001E0FE0 = 0;
    D_L01_001E0FE4 = 0;
    D_L01_001E0FE8 = 0;
    if (vendor_screen.f50 == 5) {
        challenge_current_index = vendor_saved_challenge_index;
        skin_set(vendor_skin_worn);
        armor_change(armor_worn[0]);
    } else if (vendor_screen.f50 == 3) {
        {
            u8 *p1 = player_bolts;
            *(u16 *)(p1 + 0x40) = vendor_purchase_made ? *(u16 *)&vendor_armor_entry_chosen : *(u16 *)&vendor_armor_worn_at_open;
        }
        {
            u8 *p2 = player_bolts;
            *(s32 *)(p2 + 0x78) = vendor_purchase_made ? vendor_armor_entry_chosen : vendor_armor_worn_at_open;
        }
        vendor_screen.f768 = vendor_purchase_made ? vendor_armor_entry_chosen : 0;
        armor_change(vendor_armor_worn_at_open);
        armor_text_ids = vendor_armor_message_ids;
        if (vendor_purchase_made != 0) {
            {
                u8 *p3 = player_bolts;
                hud_label_show(text_get(armor_text_ids.v[*(s16 *)(p3 + 0x40)]), -1, 0);
            }
        }
    }
    if (vendor_screen.f50 == 2) {
        ship_config_word = ship_config.w;
        if (D_L01_0016C580.f18 != ship_config_word) {
            ship_load(ship_config_word & 3);
        }
        paint_job = ship_config.h.h2 & 0x1F;
        if (D_L01_0016C580.f30 != paint_job) {
            texture_slot_load(paint_job);
        }
        if (D_L01_0016C580.f0 != 0 && D_L01_0016C580.f0->f98 != 0) {
            D_L01_0016C580.f0->f98 = D_L01_0016C580.f0->f24->f10;
        }
        create_ship_parts(0);
    }
    if ((vendor_screen.f50 == 2 && vendor_screen.f76C > 0) || (vendor_screen.f50 == 3 && vendor_screen.f768 > 0) || (vendor_screen.f50 == 0 && vendor_screen.f68 > 0) || (vendor_screen.f50 == 5 && vendor_purchase_made != 0)) {
        autosave_request(0, -1);
    }
}
/* localdecomp:end func_L01_004BD170 */
