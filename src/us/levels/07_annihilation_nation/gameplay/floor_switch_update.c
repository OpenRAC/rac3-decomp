#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L07_003C0458 (src/levels/07_annihilation_nation/L07_003C0458.c) */
/* localdecomp:start func_L07_003BEB08 */
typedef struct HeroGroundContact {
    u8 pad0[0x35C];
    void *w35C;
    s32 w360;
} HeroGroundContact;
typedef struct FloorSwitchVars {
    s32 w0;
    s32 w4;
    f32 f8;
    u8 padC[4];
    s32 w10;
    s32 w14;
} FloorSwitchVars;
extern HeroGroundContact hero_us;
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
extern s32 func_00388398(void *);
extern f32 func_00388978(f32);
extern s32 color_modulate(s32, u32);
extern s32 func_003894A0(s32, f32, s32);

/* Steps a pickup-like moby: on spawn stores its height, then waits for the hero to grab it, lowers
 * it, plays a class sound and marks entries in a table, while pulsing its colour with colour_lerp. */
void floor_switch_update_us(void *arg0) {
    u8 *obj = (u8 *)arg0;
    FloorSwitchVars *vars = *(FloorSwitchVars **)(obj + 0x68);
    f32 pulse;
    f32 t;
    f32 u;
    s32 c;
    u8 *e;

    if (obj[0x20] == 0) {
        vars->f8 = *(f32 *)(obj + 0x18);
        *(u16 *)(obj + 0x34) = *(u16 *)(obj + 0x34) | 0x10;
        moby_set_state(obj, 1, -1);
    }
    switch (obj[0x20]) {
    case 1:
        vars->w10 = D_001DE578_sda;
        break;
    case 2:
        if (hero_us.w360 != 0 && hero_us.w35C == obj) {
            vars->w10 = D_001DE57C_sda;
            u = vars->f8;
            t = D_001DE580_sda;
            *(f32 *)(obj + 0x18) = u - t;
            moby_set_state(obj, 3, -1);
        }
        break;
    case 3:
        class_sound_play(0, 0, obj, 0x1ACF);
        e = D_L07_001DF41C_003BEB08 + (vars->w0 << 8);
        e[0xBE] |= 4;
        if (vars->w4 != -1) {
            e = D_L07_001DF41C_003BEB08 + (vars->w4 << 8);
            e[0xBE] |= 4;
        }
        moby_set_state(obj, 4, -1);
        break;
    }
    if (func_00388398(&vars->w14) != 0) {
        vars->w14 = 0x3C;
    }
    pulse = func_00388978((f32)vars->w14 * 6.2831855f / 60.0f) * 0.5f + 0.5f;
    c = color_modulate(vars->w10, 0x80B0B0B0);
    *(s32 *)(obj + 0x78) = func_003894A0(c, pulse, color_modulate(vars->w10, 0x80505050));
}
/* localdecomp:end func_L07_003BEB08 */
