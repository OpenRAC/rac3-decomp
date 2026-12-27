#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/hero.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_003BEB08 */
typedef struct FloorSwitchVarsLocal {
    s32 unk_00;
    s32 unk_04;
    f32 unk_08;
    u8 padC[4];
    s32 unk_10;
    s32 unk_14;
} FloorSwitchVars;
extern struct Hero hero_us;
extern s32 D_001DE578_sda;
__asm__(".extern D_001DE578_sda, 4");
extern s32 D_001DE57C_sda;
__asm__(".extern D_001DE57C_sda, 4");
extern f32 D_001DE580_sda;
__asm__(".extern D_001DE580_sda, 4");
extern u8 *D_L07_001DF41C_003BEB08;
__asm__(".extern D_L07_001DF41C_003BEB08, 16");
extern void moby_set_state(void *, s32, s32);
extern void class_sound_play(s32, s32, void *, s32);
extern s32 timer_tick_us(void *);
extern f32 fast_sin_us(f32);
extern s32 color_modulate(s32, u32);
extern s32 colour_lerp_us(s32, f32, s32);

/* Steps a pickup-like moby: on spawn stores its height, then waits for the hero to grab it, lowers
 * it, plays a class sound and marks entries in a table, while pulsing its colour with colour_lerp. */
void floor_switch_update_us(struct Moby *moby) {
    struct Moby *obj = moby;
    struct FloorSwitchVars *vars = obj->pvar;
    f32 pulse;
    f32 t;
    f32 u;
    s32 c;
    u8 *e;

    if (obj->state == 0) {
        vars->position_z = obj->position.z;
        obj->mode_flags = obj->mode_flags | 0x10;
        moby_set_state(obj, 1, -1);
    }
    switch (obj->state) {
    case 1:
        vars->unk_10 = D_001DE578_sda;
        break;
    case 2:
        if (hero_us.ground_frames != 0 && hero_us.ground_moby == obj) {
            vars->unk_10 = D_001DE57C_sda;
            u = vars->position_z;
            t = D_001DE580_sda;
            obj->position.z = u - t;
            moby_set_state(obj, 3, -1);
        }
        break;
    case 3:
        class_sound_play(0, 0, obj, 0x1ACF);
        e = D_L07_001DF41C_003BEB08 + (vars->unk_00 << 8);
        e[0xBE] |= 4;
        if (vars->unk_04 != -1) {
            e = D_L07_001DF41C_003BEB08 + (vars->unk_04 << 8);
            e[0xBE] |= 4;
        }
        moby_set_state(obj, 4, -1);
        break;
    }
    if (timer_tick_us(&vars->unk_14) != 0) {
        vars->unk_14 = 0x3C;
    }
    pulse = fast_sin_us((f32)vars->unk_14 * 6.2831855f / 60.0f) * 0.5f + 0.5f;
    c = color_modulate(vars->unk_10, 0x80B0B0B0);
    obj->glow_color = colour_lerp_us(c, pulse, color_modulate(vars->unk_10, 0x80505050));
}
/* localdecomp:end func_L07_003BEB08 */
