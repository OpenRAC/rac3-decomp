#include "common.h"
#include "names/us/levels/level_08.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L08_003C39B0 (src/levels/08_aquatos/L08_003C39B0.c) */
/* localdecomp:start func_L08_003C17D8 */
typedef struct {
    u8 pad0[0x35C];
    void *f35C;
    s32 f360;
} HeroGroundView;
extern HeroGroundView hero_us;
__asm__(".extern D_001A4BE0, 16");
extern s32 D_L08_001DEDC0_003C17D8;
extern u8 *cuboids_aquatos_us;
extern void func_003BE418(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered(void *);
extern s32 func_00388398(void *);
extern void moby_set_triggered(void *, s32);
extern void camera_flythrough_reset(s32);
extern void camera_flythrough_start(s32);
extern s32 camera_flythrough_ending(s32);
extern s32 moby_substate_entered(void *);
extern void hero_teleport(void *, void *, s32, s32);
extern s32 PulseColor(s32, s32, f32);

void aquatos_teleport_switch_update_us(u8 *self)
{
    u8 *s = *(u8 **)(self + 0x68);
    s32 a, b;
    u8 *p;
    f32 ang;

    switch (self[0x20]) {
    case 0:
        func_003BE418(self, 1, 4);
        *(s32 *)(self + 0x48) = 0;
        moby_set_state(self, 1, -1);
        break;
    case 1:
        break;
    case 2:
        if (moby_state_entered(self)) {
            *(s32 *)(s + 0xC4) = (s32)((f32)*(s32 *)(s + 0xC0) * 60.0f);
        }
        if (func_00388398(s + 0xC4)) {
            moby_set_state(self, 3, -1);
        }
        break;
    case 3:
        if (moby_state_entered(self)) {
            moby_set_triggered(self, 1);
            if (*(s32 *)(s + 0xC8) != -1) {
                camera_flythrough_reset(*(s32 *)(s + 0xC8));
                camera_flythrough_start(*(s32 *)(s + 0xC8));
            }
        } else if (*(s32 *)(s + 0xC8) != -1 && camera_flythrough_ending(*(s32 *)(s + 0xC8)) && moby_substate_entered(self)) {
            p = cuboids_aquatos_us + (*(s32 *)(s + 0xCC) << 7);
            hero_teleport(p + 0x30, p + 0x70, 0x74, 0);
        }
        break;
    }
    if (self[0x31]) {
        s32 n = 120;
        ang = (f32)(D_L08_001DEDC0_003C17D8 % n) * 6.2831855f / (f32)n - 3.1415927f;
        if (hero_us.f35C == self && hero_us.f360) {
            a = 0x40;
            b = 0x20;
        } else {
            a = 0x404040;
            b = 0x202020;
        }
        *(s32 *)(self + 0x78) = PulseColor(a, b, ang);
    }
}
/* localdecomp:end func_L08_003C17D8 */
