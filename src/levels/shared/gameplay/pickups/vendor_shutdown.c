#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/levels/single/d_l01_001d673c.h"
#include "names/variants/levels/shared/gameplay/pickups/vendor_shutdown.h"

typedef struct {
    s32 id;
    u8 pad4[12];
    u8 b16;
    u8 b17;
    u8 pad18[2];
} VendorPriceSlot;
typedef struct {
    u8 pad0[128];
    s32 cur;
    u8 pad84[188];
    VendorPriceSlot slots[79];
    u8 pad76C[16];
    s32 unk77C;
} VendorScreenState;
typedef struct {
    u8 pad0[124];
    s32 value;
    u8 pad80[112];
} VendorPricedRow;
typedef struct {
    u8 pad0[124];
    s32 value;
    u8 pad80[112];
} VendorPriceRow;
typedef struct {
    u8 active;
    u8 pad[0xEF];
} Ent4B6DF8;
typedef struct {
    s32 id;
    s32 val;
    s32 idx;
    s32 pad;
} ArmorListRow;
typedef struct {
    u8 pad0[320];
    ArmorListRow items[96];
    s32 count;
} ArmorList;
typedef struct {
    s32 v[5];
} ArmorPriceTable;
typedef struct { u8 p0[72]; s32 f72; } VendorSaveFlags;
typedef struct {
    s32 type;
    u8 b4;
    u8 p5[11];
    u8 b16;
    u8 p17[2];
    u8 b19;
} VendorFlagRow;
typedef struct {
    u8 p0[320];
    VendorFlagRow e[76];
    u8 p1[1856 - 320 - 76 * 20];
    s32 count;
    u8 p2[44];
    s32 f1904;
    u8 p3[4];
    s32 f1912;
} VendorFlagScreen;
typedef struct {
    char pad[1916];
    s32 v;
} VendorDiscountScreen;
typedef struct {
    s32 id;
    s32 f4;
    s32 kind;
    s32 color;
    u8 pad[32];
} GuiTableElement;

/* declared by functions of L01_004BA278.c, which this file was cut from */
extern VendorScreenState vendor_screen[];

/* localdecomp:start func_L01_004BBD90 */
#include "vu0.h"

typedef struct {
    u8 p0[0x28];
    u8 *w28;
    u8 p2C[0x50 - 0x2C];
    s32 w50;
    u8 p54[0x58 - 0x54];
    s32 w58;
    s32 w5C;
    s32 w60;
    u8 p64[0x78 - 0x64];
    s32 w78;
    s32 w7C;
    u8 p80[0x89 - 0x80];
    u8 b89;
    u8 p8A[0x758 - 0x8A];
    u8 b758;
    u8 p759[3];
    s32 w75C;
    u8 p760[4];
    u8 b764;
} VendorShutdownState;
typedef struct {
    u8 p0[0x25C0];
    u8 *w25C0;
    u8 p25C4[0x25E5 - 0x25C4];
    u8 b25E5;
} VendorExitHero;
typedef struct {
    u8 p0[0x76];
    u16 h76;
    u8 p78[0x9E - 0x78];
    u16 h9E;
} C_004BBD90;
typedef struct { void (*fn)(s32, s32); } VendorFollowupHandler;

extern VendorShutdownState vendor_screen_004BBD90;
extern VendorExitHero hero;
extern C_004BBD90 sound_stream_state;
extern u8 D_L01_001E2CBD[];
extern s32 game_mode_current;
extern s32 level_custom_gravity;
extern u8 vendor_exit_offset[8];
__asm__(".extern D_L01_001DAC20, 8");
extern s32 vendor_close_argument;
__asm__(".extern D_L01_001DABD8, 4");
extern u8 vendor_followup_had_argument;
__asm__(".extern D_L01_001DABDC, 1");
extern u8 coll_hit_point_l01[];
extern u8 hero_position[];

extern s32 list_widget_get(s32);
extern void list_widget_release(s32);
extern void set_animation_parameter_copy(s32, s32);
extern void hud_reset_countdown_tick(void);
extern void hero_update_item_visibility(void);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 angle_add(f32, f32);
extern void gravity_direction(void *, void *, s32);
extern void matrix_align_to_down(void *, void *, s32);
extern void matrix_to_angles(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void hero_teleport(void *, void *, s32, s32);
extern void camera_end_current(s32, s32);
extern VendorFollowupHandler *class_vtable_get_kind0(s32, s32);
extern void checkpoint_save(void *, void *);
extern void vendor_preview_clear(void);
extern void moby_remove(void *);
extern void snd_queue_command_17(s32);
extern void stream_resume(void);
extern s32 snd_Pump(void);

/* Shuts the vendor menu down: stops its sounds, restores the camera and hero, moves the hero to
   a spot in front of the vendor (or removes a temporary vendor), and resumes normal play. */
void vendor_shutdown(void) {
    vu0_v4 exit_position;
    vu0_v4 exit_angles;
    vu0_v4 exit_offset;
    vu0_v4 up;
    vu0_v4 line_start;
    vu0_v4 line_end;
    f32 one;
    s32 hit;
    VendorFollowupHandler *handler;
    u8 *w;

    if (vendor_screen_004BBD90.w50 == 5) {
        list_widget_release(list_widget_get(0));
    }
    if (vendor_screen_004BBD90.w7C != -1) {
        set_animation_parameter_copy(vendor_screen_004BBD90.w7C, 0);
    }
    if (vendor_screen_004BBD90.w78 != -1) {
        set_animation_parameter_copy(vendor_screen_004BBD90.w78, 0);
    }
    vendor_screen_004BBD90.w7C = -1;
    vendor_screen_004BBD90.w78 = -1;
    hud_reset_countdown_tick();
    D_L01_001E2CBD[0] = vendor_screen_004BBD90.b764;
    game_mode_current = 0;
    hero.b25E5 = 0;
    hero_update_item_visibility();
    if (vendor_screen_004BBD90.w60 == 0) {
        exit_offset = *(vu0_v4 *)vendor_exit_offset;
        vec_rotate_by_matrix(&exit_position, &exit_offset, vendor_screen_004BBD90.w28 + 0xC0);
        vec_add_ab(&exit_position, &exit_position, vendor_screen_004BBD90.w28 + 0x10);
        exit_angles.x = 0.0f;
        exit_angles.y = 0.0f;
        exit_angles.z = angle_add(*(f32 *)(vendor_screen_004BBD90.w28 + 0xF8), 3.1415927f);
        if (level_custom_gravity != 0) {
            gravity_direction(&exit_position, &up, 1);
            one = 1.0f;
            matrix_align_to_down(hero.w25C0 + 0xC0, &up, 0);
            matrix_to_angles(hero.w25C0 + 0xC0, &exit_angles);
            vec_set_length(&line_start, hero.w25C0 + 0xE0, one);
            vec_set_length(&line_end, hero.w25C0 + 0xE0, one);
            vec_add_ba(&line_start, &line_start, &exit_position);
            vec_add_ab(&line_end, &line_end, &exit_position);
            hit = coll_line(&line_start, &line_end, 0, hero.w25C0, 0);
            if (hit != 0) {
                exit_position = *(vu0_v4 *)coll_hit_point_l01;
                gravity_direction(&exit_position, &up, 1);
                matrix_align_to_down(hero.w25C0 + 0xC0, &up, 0);
                matrix_to_angles(hero.w25C0 + 0xC0, &exit_angles);
            }
        }
        hero_teleport(&exit_position, &exit_angles, 0, 0);
        camera_end_current(0, 2);
    }
    if (vendor_screen_004BBD90.b758 != 0) {
        handler = class_vtable_get_kind0(0x1936, 0x10);
        checkpoint_save(hero_position, hero_position + 0x10);
        handler->fn(vendor_screen_004BBD90.w75C, vendor_followup_had_argument);
        vendor_followup_had_argument = 0;
    }
    vendor_screen_004BBD90.w28[0x20] = 1;
    if ((u16)(sound_stream_state.h76 - 6) >= 2) {
        sound_stream_state.h76 = 5;
    }
    if ((u16)(sound_stream_state.h9E - 6) >= 2) {
        sound_stream_state.h9E = 5;
    }
    if (vendor_screen_004BBD90.b89 != 0) {
        vendor_preview_clear();
    }
    if (vendor_screen_004BBD90.w60 != 0) {
        moby_remove(vendor_screen_004BBD90.w28);
    }
    if (vendor_close_argument == 0) {
        snd_queue_command_17(0x4D);
        stream_resume();
    } else {
        vendor_close_argument = 0;
    }
    snd_Pump();
}
/* localdecomp:end func_L01_004BBD90 */
