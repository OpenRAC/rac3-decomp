#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_24.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L24_0034E250 */
typedef int u128_t __attribute__((mode(TI)));
extern u8 *moby_spawn(s32, s32);
extern void moby_update_bounds(u8 *);
extern s32 moby_set_class(u8 *, s32);
extern u8 *hero_moby[];

/* Spawns a thrown object for the owner with the given velocity, position, rotation, class,
   gravity and damage. Returns the moby, or 0 if none was free. */
u8 *thrown_object_spawn(s32 owner, void *velocity, void *position, void *rotation, s32 moby_class, f32 gravity, f32 damage) {
    u8 *moby = moby_spawn(0x15AF, 0x80);
    u8 *pvars;

    if (moby != 0) {
        moby[0x30] = 0xFF;
        *(s16 *)(moby + 0x32) = 0xFF;
        moby[0x31] = 1;
        moby[0x20] = 0;
        pvars = *(u8 **)(moby + 0x68);
        *(long *)(moby + 0x38) = *(long *)(hero_moby[0] + 0x38);
        *(u128_t *)(moby + 0x10) = *(u128_t *)position;
        *(u128_t *)(moby + 0xF0) = *(u128_t *)rotation;
        *(u128_t *)pvars = *(u128_t *)velocity;
        *(s32 *)(pvars + 0x10) = owner;
        *(f32 *)(pvars + 0xC) = gravity;
        *(f32 *)(pvars + 0x14) = damage;
        *(f32 *)(pvars + 0x20) = 0.15f;
        *(s32 *)(pvars + 0x2C) = 0x10001;
        *(s32 *)(pvars + 0x24) = 0;
        moby_update_bounds(moby);
    }
    moby_set_class(moby, moby_class);
    moby_update_bounds(moby);
    *(s32 *)(moby + 0x98) = 0;
    return moby;
}
/* localdecomp:end func_L24_0034E250 */

/* localdecomp:start func_L24_0034E370 */
typedef struct { s32 a, b; } HealthBarColors;
typedef struct { u8 pad[0x19E0]; u8 *vehicle; u8 pad2[8]; f32 health; f32 max_health; } HeroVehicleHealth;
extern HeroVehicleHealth hero;
__asm__(".extern D_L24_001DD4E8, 4");
__asm__(".extern D_L24_001DD4EC, 4");
__asm__(".extern D_L24_001DD4F0, 4");
__asm__(".extern D_L24_001DD4F4, 4");
__asm__(".extern D_L24_001DD4F8, 4");
__asm__(".extern D_L24_001DD4FC, 4");
extern f32 vehicle_health_bar_x;
extern f32 vehicle_health_bar_y;
extern f32 vehicle_health_bar_width;
extern f32 vehicle_health_bar_height;
extern s32 vehicle_health_bar_empty_color;
extern s32 vehicle_health_bar_full_color;
extern HealthBarColors vehicle_health_bar_back_colors[];
extern s32 gui_aspect_mode_museum;
extern f32 screen_scale_y;
extern s32 screen_height;
extern s32 hud_draw_callback_set(s32, s32, s32);
extern s32 view_fov_save(void);
extern void view_fov_reset(void);
extern int view_fov_restore(void);
extern s32 colour_lerp(s32, s32, f32);
extern void draw_gradient_rect(s32, s32, s32, s32, s32, void *);

/* Scales a vertical screen measure by `screen_scale_y` and rounds it, adding the offset o when
   `gui_aspect_mode_museum` is 1 (probably the video mode). */
static inline s32 sy_34E370(f32 value, f32 offset) {
    return (s32)(value * screen_scale_y + 0.5f + (gui_aspect_mode_museum == 1 ? offset : 0.0f));
}

/* HUD callback drawing the health bar of the vehicle the hero is riding; the shown value eases
   toward the real one. Removes itself and returns 0 when there is no vehicle, else returns 1. */
s32 vehicle_health_bar_draw(void) {
    HeroVehicleHealth *ratchet = &hero;
    u8 *pvars;
    f32 step;
    f32 fraction;
    s32 empty_color;
    s32 full_color;

    if (ratchet->vehicle == 0) {
        hud_draw_callback_set(0, 0, 1);
        return 0;
    }
    pvars = *(u8 **)(ratchet->vehicle + 0x68);
    view_fov_save();
    view_fov_reset();
    step = (ratchet->health - *(f32 *)(pvars + 0x16C)) * 0.2f;
    if (__builtin_fabsf(step) > 1.0f) {
        step = step / __builtin_fabsf(step);
    }
    empty_color = vehicle_health_bar_empty_color;
    full_color = vehicle_health_bar_full_color;
    *(f32 *)(pvars + 0x16C) += step;
    fraction = *(f32 *)(pvars + 0x16C) / ratchet->max_health;
    {
    HealthBarColors col;
    HealthBarColors c0 = { empty_color, full_color };
    col = c0;
    c0 = vehicle_health_bar_back_colors[0];
    col.b = colour_lerp(empty_color, full_color, fraction);
    draw_gradient_rect((s32)vehicle_health_bar_x, screen_height - sy_34E370(vehicle_health_bar_y, -4.0f),
                  (s32)(vehicle_health_bar_x + vehicle_health_bar_width),
                  screen_height - sy_34E370(vehicle_health_bar_y, -4.0f) + sy_34E370(vehicle_health_bar_height, 0.0f),
                  0xFFFFF1, &c0);
    draw_gradient_rect((s32)vehicle_health_bar_x, screen_height - sy_34E370(vehicle_health_bar_y, -4.0f),
                  (s32)(vehicle_health_bar_x + vehicle_health_bar_width * fraction),
                  screen_height - sy_34E370(vehicle_health_bar_y, -4.0f) + sy_34E370(vehicle_health_bar_height, 0.0f),
                  0xFFFFF1, &col);
    }
    view_fov_restore();
    return 1;
}
/* localdecomp:end func_L24_0034E370 */

/* localdecomp:start func_L24_0034E6B0 */
extern void landing_marker_draw(char *, char *, unsigned int *, float, int);
/* Draw callback of the hover vehicle: draws the green landing marker while a landing point for
   its lobbed shot is known. */
void vehicle_aim_marker_draw(char *moby)
{
    char *pvars = *(char **)(moby + 0x68);
    unsigned int color;
    if (((unsigned char *)pvars)[0x1A4] != 0) {
        color = 0x80008000;
        landing_marker_draw(pvars + 0x170, pvars + 0x180, &color, 1.0f, 1);
    }
}
/* localdecomp:end func_L24_0034E6B0 */
