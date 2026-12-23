#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_04.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/weapons/turret_destroy.h"
#include "vu0.h"

/* localdecomp:start func_L04_003D3520 */
typedef void (*Fn_L04_003D3520)(u8 *);

extern u8 sound_slots_base[];
extern void sound_stop(s32);
extern Fn_L04_003D3520 *class_vtable_get_kind0(s32, s32);
extern void vec_scale(void *, void *, f32);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);

/* Destroys the mountable object: stops its sound, spawns an explosion and changes its animation
   and state. In state 2 (hero mounted) it sets a delay of 180 frames at pvar +0x98 unless class
   0x19E1's handler says otherwise. */
void turret_destroy(u8 *moby, u8 *pvars) {
    vu0_v4 blast_pos;
    s32 sound_index;
    u8 *sound_slot;

    sound_index = *(s32 *)(pvars + 0xBC);
    if (sound_index != -1) {
        sound_slot = sound_slots_base + (sound_index << 7);
        if (*(u8 **)(sound_slot + 0xDC) == moby && sound_slot[0xD0] != 0) {
            sound_stop(sound_index);
        }
    }
    *(s32 *)(pvars + 0xBC) = -1;
    if (moby[0x20] == 2) {
        *(s32 *)(pvars + 0x90) = 1;
        if (*(s32 *)(pvars + 0x70) != 0 && ((s32 (*)(u8 *))class_vtable_get_kind0(0x19E1, 0x6C)[18])(moby) != 0) {
            *(s32 *)(pvars + 0x98) = 0;
        } else {
            *(s32 *)(pvars + 0x98) = 0xB4;
        }
        vec_scale(&blast_pos, moby + 0xC0, 5.0f);
        vec_add_ab(&blast_pos, &blast_pos, moby + 0x10);
        explosion_spawn(&blast_pos, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 1.0f, 0.0f, 0.0f, 2.0f,
                          1, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                          0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        moby_anim_blend(moby, 3, 0, 1);
        moby_set_state(moby, 5, -1);
    } else {
        *(s32 *)(pvars + 0x98) = 0;
        explosion_spawn(moby + 0x10, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 1.0f, 0.0f, 0.0f, 2.0f,
                          1, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                          0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        moby_anim_blend(moby, 0, 0, 1);
        moby_set_state(moby, 5, -1);
    }
    if (*(s32 *)(pvars + 0x70) != 0) {
        class_vtable_get_kind0(0x19E1, 0x6C)[1](moby);
    }
}
/* localdecomp:end func_L04_003D3520 */

/* localdecomp:start func_L04_003D37F8 */
typedef int Q_003D37F8 __attribute__((mode(TI)));
typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) V_003D37F8;
extern s32 frame_counter;
extern f32 rand_range_signed(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern void vec_scale(void *, void *, f32);
extern void particle_spawn_growing_puff(void *, void *, s32, s32, s32, f32);

/* Every other frame, emits a smoke puff from a random point around the moby, rising with a small
   random velocity and a random grey tint; the source angle wanders from call to call. */
void turret_wreck_smoke(u8 *moby, u8 *pvars) {
    V_003D37F8 pos, velocity, offset;
    s32 grey, color;
    f32 size;
    V_003D37F8 *velocity_ptr;
    if (!(frame_counter & 1)) {
        *(f32 *)(pvars + 0x9C) = angle_add(*(f32 *)(pvars + 0x9C), rand_range_signed(0.052359879f, 0.104719758f));
        *(Q_003D37F8 *)&pos = *(Q_003D37F8 *)(moby + 0x10);
        pos.z += 1.0f;
        pos.x += fast_cos(*(f32 *)(pvars + 0x9C)) * rand_range_signed(0.5f, 1.0f);
        pos.y += fast_sin(*(f32 *)(pvars + 0x9C)) * rand_range_signed(0.5f, 1.0f);
        if (*(s32 *)(pvars + 0x90)) {
            vec_scale(&offset, moby + 0xC0, 3.0f);
            vec_add_ab(&pos, &offset, &pos);
        }
        velocity.x = fast_cos(*(f32 *)(pvars + 0x9C)) * (rand_range(0.5f, 2.0f) * 0.020000001f);
        velocity.y = fast_sin(*(f32 *)(pvars + 0x9C)) * (rand_range(0.5f, 2.0f) * 0.020000001f);
        velocity.z = 0.0f;
        velocity.z = rand_range(0.040000003f, 0.100000009f);
        grey = rand_int(0x10, 0x20);
        color = (grey << 16) | 0x80000000 | (grey << 8) | grey;
        velocity_ptr = &velocity;
        size = rand_range(3.0f, 5.0f) * 210000.0f;
        particle_spawn_growing_puff(&pos, velocity_ptr, color, 0x101010, (rand_int(0x50, 0x78) * 5 + 2) / 6, size);
    }
}
/* localdecomp:end func_L04_003D37F8 */

/* localdecomp:start func_L04_003D3A30 */
typedef struct {
    u8 pad0[0x1C];
    s32 w1C;
    u8 pad20[0x54 - 0x20];
    u8 b54;
    u8 pad55[0x70 - 0x55];
    s32 w70;
} TurretSpawnSettings;
typedef struct {
    u8 pad0[0x80];
    u8 b80;
    u8 b81;
    u8 b82;
    u8 pad83[0xD0 - 0x83];
    s32 wD0;
    s32 wD4;
} TurretSettingsView;
typedef struct {
    u8 pad0[0x43];
    u8 b43;
    u8 pad44[0x68 - 0x44];
    void *w68;
} TurretSettingsMoby;

/* Copies settings from another moby's pvars into this one's: a byte at +0x54 and, depending on
   the type word at +0x1C, three mode bytes and an id. Restarts animation 0 if a different one is
   playing. */
void turret_apply_spawn_settings(TurretSettingsMoby *moby, TurretSettingsMoby *source) {
    TurretSpawnSettings *source_vars = source->w68;
    TurretSettingsView *vars = moby->w68;
    s32 type;
    vars->b80 = source_vars->b54;
    type = source_vars->w1C;
    if (type == 2) {
        vars->b81 = 1;
        vars->b82 = 1;
        vars->wD0 = -1;
        vars->wD4 = 0;
    } else if (type == 3) {
        vars->b82 = 2;
        vars->wD0 = source_vars->w70;
        vars->wD4 = 0;
    } else {
        vars->b81 = *(u8 *)&source_vars->w1C;
        vars->wD0 = -1;
        vars->b82 = 0;
        vars->wD4 = 0;
    }
    if (moby->b43) {
        moby_anim_blend(moby, 0, 0, 0);
    }
}
/* localdecomp:end func_L04_003D3A30 */

/* localdecomp:start func_L04_003D3AC8 */
typedef void (*Fn_003CF2A0)(u8 *);
extern Fn_003CF2A0 *class_vtable_get_kind0(s32, s32);
typedef struct { u8 pad0[0x10]; s32 w10; } TurretDismountHeroClass;
typedef struct { u8 pad0[0x24]; TurretDismountHeroClass *w24; u8 pad28[0x98 - 0x28]; s32 w98; } TurretDismountHeroMoby;
typedef struct {
    u8 pad0[0x19E0];
    s32 w19E0;
    u8 pad19E4[0x25C0 - 0x19E4];
    TurretDismountHeroMoby *w25C0;
    u8 pad25C4[0x25E5 - 0x25C4];
    u8 b25E5;
} TurretDismountHeroView;
typedef struct { u8 pad0[0x20]; u8 b20; u8 padBC[0xBC - 0x21]; u8 bBC; } TurretDismountMoby;
extern TurretDismountHeroView hero;
__asm__(".extern D_001A4BE0, 16");
extern void camera_end_current(s32, s32);
extern void turret_hud_release(void);
extern void hero_change_state_marcadia(s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_set_triggered(void *, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
/* If the hero is on the mountable object (state 2), takes him off: ends the scripted camera,
   releases its HUD, restores hero state and resets the object to state 1. Always runs class
   0x19E1's handler afterwards. */
void turret_dismount(TurretDismountMoby *moby) {
    u8 state = moby->b20;
    if (state == 2) {
        camera_end_current(0, 0);
        turret_hud_release();
        hero.w25C0->w98 = hero.w25C0->w24->w10;
        hero.b25E5 = 0;
        hero_change_state_marcadia(0, 1);
        hero.w19E0 = 0;
        moby->bBC = state;
        moby_set_state(moby, 1, -1);
        moby_set_triggered(moby, 0);
        moby_anim_blend(moby, 0, 0, 1);
    }
    (*class_vtable_get_kind0(0x19E1, 0x6C))((u8 *)moby);
}
/* localdecomp:end func_L04_003D3AC8 */

/* localdecomp:start func_L04_003D3B90 */
extern f32 D_L04_001DEBDC_003D3B90;
extern f32 D_L04_001DEBE0_003D3B90;
extern f32 D_L04_001DEBE4_003D3B90;
extern f32 D_L04_001DEBE8_003D3B90;
extern f32 D_L04_001DEBEC_003D3B90;
extern f32 D_L04_001DEBF0_003D3B90;
extern f32 D_L04_001DEBF4_003D3B90;
extern f32 turret_hud_bar_height_003D3B90;
extern f32 D_L04_001DEBFC_003D3B90;
extern f32 D_L04_001DEC00_003D3B90;
extern f32 D_L04_001DEC08_003D3B90;
extern s32 D_L04_001DEC0C_003D3B90;
extern s32 D_L04_001DEC10_003D3B90;
__asm__(".extern D_L04_001DEBDC_003D3B90, 4");
__asm__(".extern D_L04_001DEBE0_003D3B90, 4");
__asm__(".extern D_L04_001DEBE4_003D3B90, 4");
__asm__(".extern D_L04_001DEBE8_003D3B90, 4");
__asm__(".extern D_L04_001DEBEC_003D3B90, 4");
__asm__(".extern D_L04_001DEBF0_003D3B90, 4");
__asm__(".extern D_L04_001DEBF4_003D3B90, 4");
__asm__(".extern D_L04_001DEBF8_003D3B90, 4");
__asm__(".extern D_L04_001DEBFC_003D3B90, 4");
__asm__(".extern D_L04_001DEC00_003D3B90, 4");
__asm__(".extern D_L04_001DEC08_003D3B90, 4");
__asm__(".extern D_L04_001DEC0C_003D3B90, 4");
__asm__(".extern D_L04_001DEC10_003D3B90, 4");
extern void placement_delete(s32);
extern s32 gui_container_create(s32);
extern s32 gui_create_sprite(s32);
extern s32 gui_element_set_position(s32, f32, f32);
extern void gui_element_set_size_003D3B90(s32 a0, f32 a1, f32 a2);
extern s32 gui_element_set_colour(s32, s32);
extern void func_L01_00516B90_003D3B90(s32, s32, s32);
extern void gui_outline_add(s32);
extern void gui_frame_set_thickness(s32, f32, f32);
extern void gui_element_set_corner_colours(s32, s32, s32, s32, s32);
extern s32 gui_element_set_sprite(s32, s32);
extern s32 gui_container_add(s32, s32);
extern s32 gui_slot_assign(s32, s32);

/* Builds the mounted object's HUD: a container (GUI id 0x490000) holding six child elements,
   with positions, sizes and colors taken from tuning globals, and assigns it to GUI slot 13. */
void turret_hud_create(void)
{
    placement_delete(1);
    gui_container_create(0x490000);

    gui_create_sprite(0x490001);
    gui_element_set_position(0x490001, D_L04_001DEBDC_003D3B90, D_L04_001DEBF4_003D3B90);
    gui_element_set_size_003D3B90(0x490001, D_L04_001DEBE0_003D3B90, D_L04_001DEBE4_003D3B90);
    gui_element_set_colour(0x490001, 0x331465B7);
    func_L01_00516B90_003D3B90(0x490001, 3, 3);

    gui_outline_add(0x490002);
    gui_element_set_position(0x490002, D_L04_001DEBDC_003D3B90, D_L04_001DEBF4_003D3B90);
    gui_element_set_size_003D3B90(0x490002, D_L04_001DEBE0_003D3B90, D_L04_001DEBE4_003D3B90);
    gui_frame_set_thickness(0x490002, D_L04_001DEBE8_003D3B90, D_L04_001DEBEC_003D3B90);
    gui_element_set_colour(0x490002, 0x332299DE);
    func_L01_00516B90_003D3B90(0x490002, 3, 3);

    gui_outline_add(0x490003);
    gui_element_set_position(0x490003, D_L04_001DEBF0_003D3B90, D_L04_001DEBF4_003D3B90);
    gui_element_set_size_003D3B90(0x490003, D_L04_001DEBFC_003D3B90, turret_hud_bar_height_003D3B90);
    gui_frame_set_thickness(0x490003, D_L04_001DEBE8_003D3B90, D_L04_001DEBEC_003D3B90);
    gui_element_set_colour(0x490003, 0x332299DE);
    func_L01_00516B90_003D3B90(0x490003, 1, 3);

    gui_create_sprite(0x490004);
    gui_element_set_position(0x490004, D_L04_001DEBDC_003D3B90 - D_L04_001DEC00_003D3B90, D_L04_001DEBF4_003D3B90);
    gui_element_set_size_003D3B90(0x490004, 0.0f, turret_hud_bar_height_003D3B90);
    gui_element_set_colour(0x490004, 0x706EC8FF);
    func_L01_00516B90_003D3B90(0x490004, 2, 3);
    gui_element_set_corner_colours(0x490004, D_L04_001DEC10_003D3B90, D_L04_001DEC0C_003D3B90, D_L04_001DEC10_003D3B90, D_L04_001DEC0C_003D3B90);

    gui_create_sprite(0x490005);
    gui_element_set_position(0x490005, D_L04_001DEBDC_003D3B90 + D_L04_001DEC00_003D3B90, D_L04_001DEBF4_003D3B90);
    gui_element_set_size_003D3B90(0x490005, 0.0f, turret_hud_bar_height_003D3B90);
    gui_element_set_colour(0x490005, 0x706EC8FF);
    func_L01_00516B90_003D3B90(0x490005, 1, 3);
    gui_element_set_corner_colours(0x490005, D_L04_001DEC0C_003D3B90, D_L04_001DEC10_003D3B90, D_L04_001DEC0C_003D3B90, D_L04_001DEC10_003D3B90);

    gui_create_sprite(0x490006);
    gui_element_set_position(0x490006, D_L04_001DEBDC_003D3B90, D_L04_001DEBF4_003D3B90);
    gui_element_set_size_003D3B90(0x490006, D_L04_001DEC08_003D3B90, turret_hud_bar_height_003D3B90);
    gui_element_set_colour(0x490006, 0x706EC8FF);
    func_L01_00516B90_003D3B90(0x490006, 3, 3);
    gui_element_set_sprite(0x490006, 0xED42);

    gui_container_add(0x490000, 0x490001);
    gui_container_add(0x490000, 0x490002);
    gui_container_add(0x490000, 0x490003);
    gui_container_add(0x490000, 0x490004);
    gui_container_add(0x490000, 0x490005);
    gui_container_add(0x490000, 0x490006);
    gui_slot_assign(13, 0x490000);
    placement_delete(0);
}
/* localdecomp:end func_L04_003D3B90 */

/* localdecomp:start func_L04_003D3EE0 */
extern void gui_slot_release(s32);
/* Releases GUI slot 13, removing the mounted object's HUD. */
void turret_hud_release(void) {
    gui_slot_release(13);
}
/* localdecomp:end func_L04_003D3EE0 */

/* localdecomp:start func_L04_003D3F00 */
__asm__(".extern D_L04_001DEC04, 4");
extern f32 turret_hud_bar_width;
__asm__(".extern D_L04_001DEBF8, 4");
extern f32 turret_hud_bar_height;
extern void gui_element_set_size(s32 a0, f32 a1, f32 a2);

/* Sets the width of HUD elements 0x490004 and 0x490005 to the remaining health fraction (pvar
   +0x30 over +0x34). */
void turret_hud_health_update(void *unused, u8 *pvars)
{
    f32 health_fraction = *(f32 *)(pvars + 48) / (f32)*(s16 *)(pvars + 52);

    gui_element_set_size(0x490004, turret_hud_bar_width * health_fraction, turret_hud_bar_height);
    gui_element_set_size(0x490005, turret_hud_bar_width * health_fraction, turret_hud_bar_height);
}
/* localdecomp:end func_L04_003D3F00 */

/* localdecomp:start func_L04_003D3F68 */
__asm__(".extern D_L04_001DEBA4, 4");
extern f32 turret_gunner_distance;
__asm__(".extern D_L04_001DEBA8, 4");
extern f32 turret_gunner_height;

/* Places the moby at pvar +0xD4 a fixed distance and height from a point, along the heading of
   the given moby, and gives it the same heading. */
void turret_place_gunner(u8 *moby, u8 *pvars, void *origin) {
    vu0_v4 offset;
    offset.x = fast_cos(*(f32 *)(moby + 0xF8)) * turret_gunner_distance;
    offset.y = fast_sin(*(f32 *)(moby + 0xF8)) * turret_gunner_distance;
    offset.z = 0.0f;
    offset.z += turret_gunner_height;
    vec_add_ab(*(u8 **)(pvars + 0xD4) + 0x10, origin, &offset);
    *(f32 *)(*(u8 **)(pvars + 0xD4) + 0xF8) = *(f32 *)(moby + 0xF8);
}
/* localdecomp:end func_L04_003D3F68 */
