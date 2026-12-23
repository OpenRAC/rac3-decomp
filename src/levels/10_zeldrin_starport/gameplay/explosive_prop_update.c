#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_10.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L10_003C67C0 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3C67C0;
typedef struct {
    V4_3C67C0 v;
    void *owner;
    s32 flags;
    s32 pad28;
    f32 f2c;
    s32 f30;
} ExplosivePropBlast;

extern u8 zero_vector_zeldrin[8];
extern s32 damage_queue_get(void *, s32, s32);
extern void ball_damage(void *, s32, void *, ExplosivePropBlast *, f32);
extern void moby_play_sound(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32,
                          f32, f32, f32, f32, f32, f32, f32, f32);
extern void func_L01_00451E78(void *, s32, f32);
extern void moby_remove(void *);

/* Update for an explosive prop: on damage it throws debris, damages everything within 1.4 units,
   drops bolts and removes itself. */
void explosive_prop_update(u8 *moby) {
    ExplosivePropBlast blast;

    if (damage_queue_get(moby, -1, 0) != 0) {
        moby_play_sound(0, 0, moby);
        func_L01_00451FE0(moby, 0x1F, zero_vector_zeldrin, 0xFF, 0xB4, 0, 0, 0x23, 0, 3, 3.0f, 6.0f,
                          3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
        blast.owner = moby;
        blast.f2c = 2.0f;
        blast.v = *(V4_3C67C0 *)(moby + 0xC0);
        blast.flags = 0x8000000;
        blast.f30 = 0;
        ball_damage(moby + 0x10, 0x10, moby, &blast, 1.4f);
        func_L01_00451E78(moby, 1, 0.0f);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L10_003C67C0 */
