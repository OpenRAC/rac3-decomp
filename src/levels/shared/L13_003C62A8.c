#include "common.h"

/* localdecomp:start func_L13_003C62A8 */
typedef struct { f32 x; f32 y; f32 z; f32 w; } __attribute__((aligned(16))) Q_003C62A8;
extern u8 *func_003C24B0(s32, s32);
extern void func_L01_00456160(u8 *, u8 *);
extern void func_L01_0044A7D0(u8 *);
extern f32 func_L01_00443A18(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038CED8(void *);
extern f32 func_0038D160(f32, f32);

/* Spawns a projectile (class 0x1EA5) from parent at pos, flying along velocity rot with a random
   extra pitch of 2 to 25 degrees. Returns the moby, or 0 if it could not be spawned. */
u8 *func_L13_003C62A8(u8 *parent, Q_003C62A8 *pos, Q_003C62A8 *direction) {
    Q_003C62A8 spawn_pos;
    Q_003C62A8 velocity;
    u8 *moby;
    u8 *pvars;
    Q_003C62A8 *velocity_ptr = &velocity;

    spawn_pos = *pos;
    velocity = *direction;
    moby = func_003C24B0(0x1EA5, 0x70);
    if (moby != 0) {
        func_L01_00456160(moby, parent);
        *(Q_003C62A8 *)(moby + 0x10) = spawn_pos;
        func_L01_0044A7D0(moby);
        pvars = *(u8 **)(moby + 0x68);
        *(Q_003C62A8 *)(pvars + 0x0) = velocity;
        *(Q_003C62A8 *)(pvars + 0x10) = velocity;
        *(f32 *)(pvars + 8) = func_0038DAB8(*(f32 *)(pvars + 8), func_L01_00443A18(2.0f, 25.0f) * 0.017453292f);
        *(f32 *)(moby + 0xF4) = -func_0038D160(func_0038CED8(velocity_ptr), velocity_ptr->z);
        *(f32 *)(moby + 0xF8) = func_0038D160(velocity.x, velocity_ptr->y);
        *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 1.75f;
    }
    return moby;
}
/* localdecomp:end func_L13_003C62A8 */

/* localdecomp:start func_L13_003C63A8 */
#include "vu0.h"
typedef int u128_t_3C63A8 __attribute__((mode(TI)));
extern u8 D_L13_001D66B0;
__asm__(".extern D_L13_001DEBA8, 4");
__asm__(".extern D_L13_001DEBAC, 4");
__asm__(".extern D_L13_001DEBB0, 4");
extern f32 D_L13_001DEBA8;
extern f32 D_L13_001DEBAC;
extern f32 D_L13_001DEBB0;
extern s32 func_L01_00447490(void *, s32, s32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, u8 *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void func_L02_003E2E38(void *, void *, f32, void *, s32, s32, f32, f32, f32, f32, s32);
extern s32 func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038D000(void *, void *, void *);
extern void func_L01_00451E78(void *, s32, f32);
extern void func_003C2880(void *);

/* Update of a breakable object: any damage plays its break sound, throws debris, particles and
   an explosion, drops bolts and removes it. */
void func_L13_003C63A8(u8 *moby) {
    vu0_v4 spray_dir;
    vu0_v4 spray_gravity;
    f32 inverse_scale;

    if (func_L01_00447490(moby, -1, 0) != 0) {
        func_003A52A0(0, 0, moby);
        func_L01_00451FE0(moby, 0x3F, &D_L13_001D66B0, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        inverse_scale = 1.0f / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
        *(u128_t_3C63A8 *)&spray_gravity = 0;
        spray_gravity.z = D_L13_001DEBA8;
        spray_dir = spray_gravity;
        func_0038CE20(&spray_dir, &spray_dir, inverse_scale);
        *(u128_t_3C63A8 *)&spray_gravity = 0;
        spray_gravity.z = -0.14000002f;
        func_L02_003E2E38(moby, &spray_dir, 0.1f, &spray_gravity, 0x14, 0, 0.18f, D_L13_001DEBB0 * inverse_scale * *(f32 *)(moby + 0x2C), 20.0f, 1.0f, 0);
        func_0038CE20(&spray_dir, &spray_dir, *(f32 *)(moby + 0x2C));
        func_0038D000(&spray_dir, &spray_dir, moby + 0xC0);
        vec_add_ab(&spray_dir, &spray_dir, moby + 0x10);
        func_L01_003303B8(&spray_dir, 0, 0, 0, 0, 2, 5, 0, D_L13_001DEBAC * inverse_scale * *(f32 *)(moby + 0x2C), 0.0f, 0.0f, 0.0f,
                          0, 1, 0, 0, 0, 0, 0x1000000, 0, 0xFFA939, 0xFFD092, 0, 0, 0, 0, 0x7FFFA939, 0x28FFD092, 0, 0);
        func_L01_00451E78(moby, 1, 0.0f);
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L13_003C63A8 */
