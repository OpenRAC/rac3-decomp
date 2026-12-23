#include "common.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L24_0035ACB0 (src/levels/24_insomniac_museum/L24_0035ACB0.c) */
s32 museum_enemy_set_state_us(void *, s32, s32);

/* localdecomp:start func_L24_00359B80 */
#include "vu0.h"
extern u8 sound_slots_base_us[];
extern f32 D_L24_001DD618_00359B80, D_L24_001DD61C_00359B80, D_L24_001DD620_00359B80, D_L24_001DD624_00359B80, D_L24_001DD628_00359B80;
extern f32 D_L24_001DD630_00359B80[] __attribute__((section(".sdata")));
extern f32 D_L24_001DD634_00359B80, hover_enemy_state4_top_speed_us, hover_enemy_state4_turn_accel_us, hover_enemy_state4_turn_decel_us, hover_enemy_state4_turn_speed_us;
extern f32 hover_enemy_state6_top_speed_us, hover_enemy_state6_accel_us, hover_enemy_state6_decel_us, hover_enemy_state6_turn_speed_us, hover_enemy_state6_turn_accel_us, hover_enemy_state6_turn_decel_us;
extern f32 hover_enemy_charge_top_speed_us, hover_enemy_charge_accel_us;
__asm__(".extern D_L24_001DD618_00359B80, 4");
__asm__(".extern D_L24_001DD61C_00359B80, 4");
__asm__(".extern D_L24_001DD620_00359B80, 4");
__asm__(".extern D_L24_001DD624_00359B80, 4");
__asm__(".extern D_L24_001DD628_00359B80, 4");
__asm__(".extern D_L24_001DD630_00359B80, 4");
__asm__(".extern D_L24_001DD634_00359B80, 4");
__asm__(".extern D_L24_001DD638, 4");
__asm__(".extern D_L24_001DD63C, 4");
__asm__(".extern D_L24_001DD640, 4");
__asm__(".extern D_L24_001DD644, 4");
__asm__(".extern D_L24_001DD650, 4");
__asm__(".extern D_L24_001DD654, 4");
__asm__(".extern D_L24_001DD658, 4");
__asm__(".extern D_L24_001DD65C, 4");
__asm__(".extern D_L24_001DD660, 4");
__asm__(".extern D_L24_001DD664, 4");
__asm__(".extern D_L24_001DD668, 4");
__asm__(".extern D_L24_001DD66C, 4");
extern void mover_set_limits(void *, f32, f32, f32, f32, f32, f32);
extern void func_003BF6A8(void *, f32);
extern s32 func_0039FE80(s32, s32, void *);
extern void func_0039FB08(s32);
extern void hover_enemy_shift_height(void *, f32);
extern void func_003BE4F0(void *, s32, s32, s32);

typedef struct {
    u8 pad0[0x150];
    vu0_v4 v150;
    vu0_v4 v160;
    vu0_v4 v170;
    u8 pad180[0x198 - 0x180];
    u8 b198;
    u8 pad199[0x1BC - 0x199];
    f32 f1BC;
    u8 spring[0x228 - 0x1C0];
    s32 sound;
} HoverEnemyStatePvars;

s32 museum_enemy_set_state_us(void *arg0, s32 arg1, s32 arg2) {
    u8 *a = arg0;
    HoverEnemyStatePvars *s = *(HoverEnemyStatePvars **)(a + 0x68);
    s32 anim = -1;
    s32 mode = 0;
    s32 idx;
    u8 *e;

    switch (arg1) {
    case 1:
        mover_set_limits(s->spring, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
        anim = 1;
        break;
    case 2:
    case 5:
        mover_set_limits(s->spring, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
        anim = 2;
        break;
    case 3:
        anim = 10;
        mover_set_limits(s->spring, D_L24_001DD61C_00359B80 * 0.01666666753590107f, D_L24_001DD618_00359B80 * 0.00027777778450399637f, D_L24_001DD618_00359B80 * 0.00027777778450399637f,
                      D_L24_001DD628_00359B80 * 0.017453292f * 0.01666666753590107f, D_L24_001DD620_00359B80 * 0.017453292f * 0.00027777778450399637f, D_L24_001DD624_00359B80 * 0.017453292f * 0.00027777778450399637f);
        s->v160 = s->v150;
        func_003BF6A8(&s->v160, D_L24_001DD630_00359B80[0]);
        s->v160.z = s->v150.z;
        break;
    case 4:
        anim = 11;
        mover_set_limits(s->spring, hover_enemy_state4_top_speed_us * 0.01666666753590107f, D_L24_001DD634_00359B80 * 0.00027777778450399637f, D_L24_001DD634_00359B80 * 0.00027777778450399637f,
                      hover_enemy_state4_turn_speed_us * 0.017453292f * 0.01666666753590107f, hover_enemy_state4_turn_accel_us * 0.017453292f * 0.00027777778450399637f, hover_enemy_state4_turn_decel_us * 0.017453292f * 0.00027777778450399637f);
        s->v160 = s->v150;
        func_003BF6A8(&s->v160, D_L24_001DD630_00359B80[0]);
        s->v160.z = s->v150.z;
        break;
    case 6:
    case 7:
        mover_set_limits(s->spring, hover_enemy_state6_top_speed_us * 0.01666666753590107f, hover_enemy_state6_accel_us * 0.00027777778450399637f, hover_enemy_state6_decel_us * 0.00027777778450399637f,
                      hover_enemy_state6_turn_speed_us * 0.017453292f * 0.01666666753590107f, hover_enemy_state6_turn_accel_us * 0.017453292f * 0.00027777778450399637f, hover_enemy_state6_turn_decel_us * 0.017453292f * 0.00027777778450399637f);
        anim = 3;
        break;
    case 8:
        mover_set_limits(s->spring, 0.0f, 0.0f, 0.0f,
                      hover_enemy_state6_turn_speed_us * 0.017453292f * 0.01666666753590107f, hover_enemy_state6_turn_accel_us * 0.017453292f * 0.00027777778450399637f, hover_enemy_state6_turn_decel_us * 0.017453292f * 0.00027777778450399637f);
        anim = 9;
        break;
    case 9:
        if (s->sound == -1 || (e = sound_slots_base_us + (s->sound << 7), *(void **)(e + 0xDC) != a) || e[0xD0] == 0) {
            s->sound = func_0039FE80(1, 4, a);
        }
        qzero(&s->v170);
        anim = 5;
        hover_enemy_shift_height(a, -s->f1BC);
        mover_set_limits(s->spring, hover_enemy_charge_top_speed_us * 0.01666666753590107f, hover_enemy_charge_accel_us * 0.00027777778450399637f, hover_enemy_charge_accel_us * 0.00027777778450399637f, 0.0f, 0.0f, 0.0f);
        break;
    case 10:
        anim = 5;
        mover_set_limits(s->spring, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
        break;
    case 11:
        idx = s->sound;
        if (idx != -1) {
            e = sound_slots_base_us + (idx << 7);
            if (*(void **)(e + 0xDC) == a && e[0xD0] != 0) {
                func_0039FB08(idx);
            }
        }
        anim = 6;
        mode = 2;
        s->sound = -1;
        mover_set_limits(s->spring, 0.0f, 0.0f, 0.0f,
                      hover_enemy_state6_turn_speed_us * 0.017453292f * 0.01666666753590107f, hover_enemy_state6_turn_accel_us * 0.017453292f * 0.00027777778450399637f, hover_enemy_state6_turn_decel_us * 0.017453292f * 0.00027777778450399637f);
        break;
    }
    if (anim != -1 && a[0x43] != anim) {
        func_003BE4F0(a, anim, mode, 3);
    }
    a[0x20] = arg1;
    if (arg2 != -1 && a[0x95] != 5) {
        a[0x95] = arg2;
        a[0xBE] &= ~2;
        s->b198 = arg2;
    }
}
/* localdecomp:end func_L24_00359B80 */
