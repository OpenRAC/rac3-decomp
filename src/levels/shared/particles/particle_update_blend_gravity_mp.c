#include "common.h"

/* localdecomp:start func_L39_005D5840 */
#include "vu0.h"

typedef struct V_005D5840 {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_005D5840;

extern s32 func_0038CB00(void *);
extern void func_003CD250(void *);
extern s32 func_0038DBD8(s32, s32, f32);
extern void func_L39_005FFB48(void *, void *);
extern void func_L39_005FF198(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern s32 D_L39_002429BC;
__asm__(".extern D_L39_002429BC, 16");

/* Updates a type 127 particle: blends its color over its life, moves it by its velocity, applies
   gravity, and advances its roll and size. Frees it when its lifetime ends. */
void func_L39_005D5840(u8 *particle) {
    V_005D5840 up;
    u8 *data;
    u8 *position;

    if (func_0038CB00(particle + 0xA)) {
        func_003CD250(particle);
        return;
    }
    data = particle + 0x20;
    position = particle + 0x10;
    *(s32 *)(particle + 4) = func_0038DBD8(*(s32 *)(data + 0x1C), *(s32 *)(data + 0x18), (f32)*(s16 *)(particle + 0xA) * *(f32 *)(data + 0xC));
    vec_add_ab(particle + 0x10, particle + 0x10, particle + 0x20);
    func_L39_005FFB48(position, position);
    if (D_L39_002429BC == 0) {
        *(f32 *)(data + 8) -= (f32)*(s16 *)(data + 0x16) * 0.0078125f * 0.00040000002f;
    } else {
        func_L39_005FF198(0, position, &up);
        func_0038CF68(&up, &up, -((f32)*(s16 *)(data + 0x16) * 0.0078125f * 0.00040000002f));
        vec_add_ab(particle + 0x10, particle + 0x10, &up);
    }
    particle[8] += data[0x14];
    *(f32 *)(particle + 0xC) += *(f32 *)(data + 0x10);
}
/* localdecomp:end func_L39_005D5840 */
