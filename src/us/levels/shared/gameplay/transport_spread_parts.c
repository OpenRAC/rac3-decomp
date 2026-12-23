#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L03_00399010 (src/levels/shared/L03_00397E90.c). */
#include "common.h"
extern u8 story_flag_08_us[], sound_slots_base_us[], hero_position_us[];
extern s32 D_001A74A4[];
extern s32 func_0039FE80(s32, s32, void *);
extern void func_0039FB08(s32);
extern void moby_set_state(void *, s32, s32);
extern void transport_spread_parts(u8 *, s32, s32);
extern void hero_change_state_us(s32, s32);
extern f32 transport_part_goal_angle(s32, s32);
extern f32 angle_approach(void *, void *, f32, f32, f32, f32, s32);
extern f32 func_00389380(f32, f32);
extern f32 func_003893C8(f32, f32);
extern u8 sound_slots_base_us[];
extern void func_0039FB08(s32);
extern void moby_set_state(void *, s32, s32);


/* localdecomp:start func_L03_00397998 */
typedef struct {
    u8 pad[0x4D0];
    f32 target;
    f32 speed;
    u8 pad4D8[0x10];
    s32 effect;
    s16 state;
} Vars_399010;
extern f32 transport_part_goal_angle(s32, s32);
extern f32 angle_approach(void *, void *, f32, f32, f32, f32, s32);
extern f32 func_00389380(f32, f32);
extern f32 func_003893C8(f32, f32);
extern s32 D_001A74A4[];
__asm__(".extern D_001A74A4, 16");
extern u8 sound_slots_base_us[];
extern void hero_change_state_us(s32, s32);
extern void func_0039FB08(s32);
extern s32 func_0039FE80(s32, s32, void *);
extern void moby_set_state(void *, s32, s32);

void transport_spread_parts(u8 *m, s32 index, s32 state) {
    Vars_399010 *v = *(Vars_399010 **)(m + 0x68);
    f32 *angle;
    f32 step, target;
    s32 i;
    s32 effect;
    u8 *e;
    if (v->state == -1) {
        v->state = 0;
        v->speed = 0.0f;
        v->target = transport_part_goal_angle(0, -1);
    }
    angle = (f32 *)((u8 *)v + 0x3C0 + (index << 7) + v->state * 0x20);
    target = transport_part_goal_angle(3, -1);
    step = angle_approach(angle, &v->speed, target, 0.000484813703f, 0.000484813703f, 45.0f, 0);
    for (i = 3; i > v->state; i--) {
        f32 *p = (f32 *)((index << 7) + (u32)v + (i << 5));
        *(f32 *)((u8 *)p + 0x3C0) = func_00389380(*(f32 *)((u8 *)p + 0x3C0), step);
    }
    if (func_003893C8(*(f32 *)((u8 *)v + ((v->state << 5) + (index << 7)) + 0x3C0), v->target) <= 0.0f) {
        if (v->state < 3) {
            v->state++;
            v->target = transport_part_goal_angle(v->state, -1);
        } else {
            v->speed = 0.0f;
            v->state = -1;
            D_001A74A4[0] = 0;
            hero_change_state_us(0, 1);
            effect = v->effect;
            if (effect != -1) {
                e = sound_slots_base_us + (effect << 7);
                if (*(u8 **)(e + 0xDC) == m && e[0xD0]) {
                    func_0039FB08(effect);
                }
            }
            v->effect = -1;
            v->effect = func_0039FE80(0, 4, m);
            moby_set_state(m, state, -1);
        }
    }
}
/* localdecomp:end func_L03_00397998 */
