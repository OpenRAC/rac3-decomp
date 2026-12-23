#include "common.h"

typedef int u128_t __attribute__((mode(TI)));

typedef int Q __attribute__((mode(TI)));
typedef struct {u8 pad[0x30]; Q pos; u8 tail[0x40];} Rec;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    u8 pad14[0xC];
    s32 ids[8];
    u8 quads[0x80];
} P_003AD358;

/* declared by functions of L19_003ADE70.c, which this file was cut from */
extern u8 *D_L19_001DF71C_003AD358;

/* localdecomp:start func_L19_003AF080 */
#include "vu0.h"
typedef int Q_003AF080 __attribute__((mode(TI)));
typedef struct {
    s32 done;
    s32 progress;
    s32 duration;
    s32 count;
    s32 sound_slot;
    u8 pad14[0xC];
    s32 ids[8];
    Q_003AF080 positions[8];
} P_003AF080;
extern u8 *D_L19_001DF71C;
extern void func_0038CE20(void *, void *, f32);

/* Places each segment moby according to the extension progress: they slide back along the line
   of the first two positions, and the ones not yet out are hidden and lose their collision. */
void func_L19_003AF080(u8 *moby) {
    P_003AF080 *pvars = *(P_003AF080 **)(moby + 0x68);
    f32 extent = (f32)pvars->progress / (f32)pvars->duration;
    Q_003AF080 work[3];
    s32 i;
    work[0] = *(Q_003AF080 *)(D_L19_001DF71C + 0x10 + pvars->ids[0] * 256);
    vec_sub_ab(&work[1], &pvars->positions[1], &pvars->positions[0]);
    func_0038CE20(&work[2], &work[1], (1.0f - extent) * (f32)pvars->count);
    for (i = 0; i < pvars->count; i++) {
        u8 *segment = D_L19_001DF71C + (pvars->ids[i] << 8);
        vec_sub_ab(segment + 0x10, &pvars->positions[i], &work[2]);
        if ((f32)(i + 1) / (f32)pvars->count <= 1.0f - extent) {
            *(u16 *)(segment + 0x34) |= 0x41;
            *(s32 *)(segment + 0x98) = 0;
        } else {
            *(u16 *)(segment + 0x34) &= 0xFFBE;
            *(s32 *)(segment + 0x98) = *(s32 *)(*(u8 **)(segment + 0x24) + 0x10);
        }
    }
}
/* localdecomp:end func_L19_003AF080 */
