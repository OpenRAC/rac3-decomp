#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_004ACDB0 (src/levels/shared/L01_004ACDB0.c) */
/* localdecomp:start func_L01_004A93C0 */
typedef int u128_t __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_004ACDB0;
typedef struct {
    u8 pad0[0x2A];
    s16 h2A;
    u8 pad2C[0x70 - 0x2C];
    u8 b70[0x10];
    V4_004ACDB0 v80;
} ShipSequenceState;
typedef struct {
    u8 pad0[0x25E5];
    u8 b25E5;
} Hero_004ACDB0;

extern Hero_004ACDB0 hero_us;
extern ShipSequenceState D_0016C580;
extern s32 D_L01_001D673C_004A93C0_b;
extern s32 D_L01_001D673C_004A93C0;
__asm__(".extern D_L01_001D673C_004A93C0, 4");
extern u8 camera_setting_us[];

extern void func_0039CC78(void);
extern void hero_update_item_visibility(void);
extern void hero_change_to_idle(s32);
extern void hero_walk_in_from_behind(void);
extern void screen_fade_in_start(s32, f32);
extern void pad_history_clear(s32);
extern f32 func_00389380(f32, f32);
extern void hero_teleport(void *, void *, s32, s32);

void ship_sequence_hero_restore_us(void) {
    V4_004ACDB0 pos;
    u8 *a;
    ShipSequenceState *s;
    u8 m;

    func_0039CC78();
    hero_us.b25E5 = 0;
    hero_update_item_visibility();
    s = &D_0016C580;
    if (s->h2A != 0) {
        hero_change_to_idle(1);
        hero_us.b25E5 = 0;
        hero_update_item_visibility();
        if (D_L01_001D673C_004A93C0_b == 0) {
            hero_walk_in_from_behind();
        }
        screen_fade_in_start(0, 8.0f);
        pad_history_clear(0);
        return;
    }
    if (D_L01_001D673C_004A93C0 == 0) {
        *(u128_t *)&pos = *(u128_t *)&s->v80;
        m = camera_setting_us[0];
        if (m == 0) {
            a = s->b70;
            pos.z = func_00389380(s->v80.z, -1.08f);
            hero_teleport(a, &pos, 0, 1);
            pos.z = func_00389380(s->v80.z, 1.22f);
            hero_teleport(a, &pos, 0, 0);
        } else {
            if (m == 2) {
                pos.z = func_00389380(s->v80.z, -0.15f);
                hero_teleport(s->b70, &pos, 0, 1);
            } else {
                pos.z = func_00389380(s->v80.z, -0.95f);
                hero_teleport(s->b70, &pos, 0, 1);
            }
        }
    } else {
        hero_teleport(s->b70, &s->v80, 0, 1);
    }
    screen_fade_in_start(0, 8.0f);
    pad_history_clear(0);
}
/* localdecomp:end func_L01_004A93C0 */
