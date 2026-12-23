#include "common.h"

/* localdecomp:start func_L39_005CF720 */
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

extern void *func_003CD108(s32);
extern s32 func_0019D510();
extern void func_0038D5B0(void *, void *);
extern void func_0038D028(void *, void *, void *);
extern u8 *D_L39_00296940[];

/* Spawns a type 74 particle with color and lifetime taken from a descriptor. With an owner moby
   it also records its position in the owner's local frame. */
void *func_L39_005CF720(u8 *owner, u128_t *position, f32 *velocity, u8 *desc, s32 additive) {
    u8 *particle = func_003CD108(0x4A);
    u8 *data;
    vu0_v4 local_pos;
    vu0_v4 inverse[4];

    if (particle != 0) {
        particle[9] = 0xA0;
        particle[3] = additive ? 0x48 : 0x44;
        particle[1] = 0;
        particle[2] = D_L39_00296940[0][0];
        particle[8] = func_0019D510();
        *(s32 *)(particle + 0xC) = 0;
        *(u128_t *)(particle + 0x10) = *position;
        data = particle + 0x20;
        *(f32 *)(particle + 0x20) = velocity[0];
        *(f32 *)(data + 4) = velocity[1];
        *(f32 *)(data + 8) = velocity[2];
        if (owner != 0) {
            vec_sub_ab(&local_pos, position, owner + 0x10);
            qzero(&inverse[0]);
            qzero(&inverse[1]);
            qzero(&inverse[2]);
            qzero(&inverse[3]);
            func_0038D5B0(inverse, owner + 0xC0);
            func_0038D028(&local_pos, &local_pos, inverse);
            *(f32 *)(data + 0x10) = local_pos.x;
            *(f32 *)(data + 0x14) = local_pos.y;
            *(f32 *)(data + 0x18) = local_pos.z;
        }
        *(u8 **)(data + 0xC) = owner;
        *(u8 **)(data + 0x1C) = desc;
        *(u16 *)(particle + 0xA) = *(u16 *)(desc + 0xC);
        *(s32 *)(particle + 4) = *(s32 *)desc;
    }
    return particle;
}
/* localdecomp:end func_L39_005CF720 */
