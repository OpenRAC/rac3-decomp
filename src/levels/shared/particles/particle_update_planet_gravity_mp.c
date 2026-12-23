#include "common.h"

/* localdecomp:start func_L39_005D2720 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_005D2720;
typedef struct {
    f32 vx;
    f32 vy;
    f32 vz;
    f32 gravity;
    f32 size_step;
    u8 alpha_step;
    u8 spin;
} T_005D2720;
extern s32 func_0038CB00(u8 *);
extern void func_003CD250(u8 *);
extern void func_0038CF68(void *, void *, f32);
extern void func_L39_005FFB48(void *, void *);
extern void func_L39_005FF198(s32, void *, void *);
extern s32 D_L39_002429BC;
__asm__(".extern D_L39_002429BC, 16");

/* Updates a type 97 particle: steps its alpha, moves it by its velocity, pulls that velocity
   down (along the planet's up where gravity is not along z), and advances its roll and size.
   Frees it when its lifetime ends. */
void func_L39_005D2720(u8 *particle) {
    T_005D2720 *data;
    V4_005D2720 velocity;
    V4_005D2720 up;
    s32 color;
    if (func_0038CB00(particle + 10) != 0) {
        func_003CD250(particle);
        return;
    }
    data = (T_005D2720 *)(particle + 32);
    color = *(s32 *)(particle + 4);
    *(s32 *)(particle + 4) = (color & 0xFFFFFF) | (((color >> 24) + data->alpha_step) << 24);
    velocity.x = data->vx;
    velocity.w = 0.0f;
    velocity.y = data->vy;
    velocity.z = data->vz;
    vec_add_ab(particle + 0x10, particle + 0x10, &velocity);
    func_L39_005FFB48(particle + 0x10, particle + 0x10);
    if (D_L39_002429BC == 0) {
        data->vz = data->vz - data->gravity;
    } else {
        func_L39_005FF198(0, particle + 0x10, &up);
        func_0038CF68(&up, &up, -data->gravity);
        vec_add_ab(particle + 0x10, particle + 0x10, &up);
    }
    particle[8] += data->spin;
    *(f32 *)(particle + 12) += data->size_step;
}
/* localdecomp:end func_L39_005D2720 */
