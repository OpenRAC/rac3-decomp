#include "common.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4;
typedef int u128_t __attribute__((mode(TI)));

/* NTSC-U counterpart of func_L23_003AAA58. */
/* localdecomp:start func_L23_003A91E8 */
#include "vu0.h"
#include "structs/hero.h"
extern struct Hero hero_us;
extern f32 dist2_xy(void *, void *);
extern void moby_set_state(void *, s32, s32);
void homing_shooter_check_destroy(u8 *self);
void homing_shooter_init(u8 *a0);
void homing_shooter_fire(u8 *self);
void homing_shooter_explode(u8 *a0);
extern s32 frame_counter_holostar;
__asm__(".extern D_L23_001DECC0, 16");
extern struct Moby *coll_hit_moby_holostar[];
extern s32 func_003CE740(void *, void *, s32, void *, s32);
extern void walker_step_in_place();
extern f32 func_00388A28(f32, f32);
extern void angle_approach(void *a0, f32 f12, f32 f13, f32 f14, f32 f15, void *a1, s32 a2);
extern f32 func_00389468(f32, f32);
extern s32 moby_state_entered(u8 *);
extern void draw_callback3_add(void *, u8 *);
extern s32 func_00388398(void *);
void homing_shooter_mark_draw(u8 *self);

void homing_shooter_update(u8 *self)
{
    u8 *v = *(u8 **)(self + 0x68);
    V4 p;
    f32 ang;
    u8 *pos;

    if (self[0x20] != 4)
        homing_shooter_check_destroy(self);
    switch (self[0x20]) {
    case 0:
        homing_shooter_init(self);
        break;
    case 1:
        if ((frame_counter_holostar & 0xF) == (((s32)self >> 8) & 0xF) &&
            dist2_xy(self + 0x10, &hero_us.pos) < 800.0f) {
            p = *(V4 *)(self + 0x10);
            p.z += 1.5f;
            if (func_003CE740(&p, &hero_us.pickup_point, 0, self, 0) == 0 || coll_hit_moby_holostar[0] == hero_us.body_moby)
                moby_set_state(self, 2, -1);
        }
        walker_step_in_place(self);
        break;
    case 2:
        ang = func_00388A28(hero_us.pos.x - *(f32 *)(self + 0x10), hero_us.pos.y - *(f32 *)(self + 0x14));
        angle_approach(self + 0xF8, ang, 0.00174532935f, 0.00174532935f, 0.104719765f, v + 4, 0);
        *(u128_t *)(self + 0x10) = *(u128_t *)(v + 0x10);
        if (dist2_xy(self + 0x10, &hero_us.pos) > 800.0f)
            moby_set_state(self, 1, -1);
        if (func_00389468(*(f32 *)(self + 0xF8), ang) < 0.08726646f) {
            if (fabs_asm(*(f32 *)(v + 4)) < 0.000727220555f) {
                *(f32 *)(v + 4) = 0.0f;
                moby_set_state(self, 3, -1);
            }
        }
        break;
    case 3:
        if (moby_state_entered(self) != 0)
            homing_shooter_fire(self);
        pos = self + 0x10;
        *(u128_t *)pos = *(u128_t *)(v + 0x10);
        if (*(s32 *)v <= 0) {
            if (func_003CE740(pos, hero_us.pad_A0 + 0x30, 0, self, 0) != 0 && coll_hit_moby_holostar[0] != hero_us.body_moby)
                moby_set_state(self, 1, -1);
            else
                moby_set_state(self, 2, -1);
        }
        break;
    case 4:
        if (moby_state_entered(self) != 0) {
            homing_shooter_explode(self);
            *(s32 *)(self + 0x98) = 0;
            *(u16 *)(self + 0x34) |= 0x41;
        }
        draw_callback3_add(homing_shooter_mark_draw, self);
        return;
    }
    *(u16 *)(self + 0x96) += 1;
    func_00388398(v);
}
/* localdecomp:end func_L23_003A91E8 */
