#include "common.h"

/* localdecomp:start func_L39_005F62A0 */
#include "vu0.h"

typedef struct {
    u8 b0;
    u8 pad1[3];
    u8 b4;
    u8 pad5[3];
    u8 b8;
    u8 pad9[3];
    f32 fC;
    u8 pad10[0xD];
    u8 b1D;
    u8 b1E;
    u8 pad1F;
} E_005F62A0;

typedef struct {
    f32 r0[4];
    f32 r1[4];
    f32 r2[4];
    f32 r3[4];
} M_005F62A0;

extern E_005F62A0 *D_L39_0024C9E4;
__asm__(".extern D_L39_0024C9E4, 16");
extern M_005F62A0 *D_L39_0024C9EC;
__asm__(".extern D_L39_0024C9EC, 16");
extern u8 *D_L39_002BA440[];
extern E_005F62A0 *D_L39_0024CA38[];
extern s32 *D_00241120;
__asm__(".extern D_00241120, 16");
extern void func_0038D000(void *, void *, void *);
extern f32 func_0038CEA8(void *);
extern void func_0038CE50(void *, void *, f32);

/* Recomputes an instance's world bounding sphere from its class sphere and matrix, stores the
   inverse axis lengths in the matrix, and copies the sphere to the other split-screen views. */
void func_L39_005F62A0(s32 index, s32 mark)
{
    E_005F62A0 *instance = &D_L39_0024C9E4[index];
    M_005F62A0 *matrix = &D_L39_0024C9EC[index];
    s32 low_bits0 = 0;
    s32 low_bits4 = 0;
    s32 low_bits8 = 0;
    f32 max_scale;
    s32 view;

    if (instance->b1E & 2) {
        low_bits0 = instance->b0 & 0x3F;
        low_bits4 = instance->b4 & 0x3F;
        low_bits8 = instance->b8 & 0x3F;
    }
    func_0038D000(instance, D_L39_002BA440[instance->b1D] + 0x50, matrix);
    max_scale = func_0038CEA8(matrix->r0);
    max_scale = fmax_asm(max_scale, func_0038CEA8(matrix->r1));
    max_scale = fmax_asm(max_scale, func_0038CEA8(matrix->r2));
    instance->fC = *(f32 *)(D_L39_002BA440[instance->b1D] + 0x5C) * max_scale;
    func_0038CE50(instance, instance, matrix->r3[3]);
    vec_add_ba(instance, instance, matrix->r3);
    matrix->r0[3] = 1.0f / func_0038CEA8(matrix->r0);
    matrix->r1[3] = 1.0f / func_0038CEA8(matrix->r1);
    matrix->r2[3] = 1.0f / func_0038CEA8(matrix->r2);
    if (mark) {
        instance->b1E |= 1;
    }
    if (*D_00241120 >= 2) {
        for (view = 1; view < *D_00241120; view++) {
            *(vu0_q *)&D_L39_0024CA38[view][index] = *(vu0_q *)instance;
            D_L39_0024CA38[view][index].b1E = instance->b1E;
        }
    }
    if (instance->b1E & 2) {
        instance->b0 = low_bits0 | (instance->b0 & 0xC0);
        instance->b4 = low_bits4 | (instance->b4 & 0xC0);
        instance->b8 = low_bits8 | (instance->b8 & 0xC0);
    }
}
/* localdecomp:end func_L39_005F62A0 */

/* localdecomp:start func_L39_005F64F8 */
typedef struct {
    u8 pad0[0x14];
    u16 f14;
    s16 f16;
    u8 pad18[7];
    u8 f1F;
} Node_005F64F8;

extern s32 D_L39_0025F680[];
extern s32 D_L39_002BC740[];
extern Node_005F64F8 *D_L39_0024C9E8;
__asm__(".extern D_L39_0024C9E8, 16");
extern s32 D_L39_0024C9F4;
__asm__(".extern D_L39_0024C9F4, 16");
extern s32 *D_L39_0024CA1C;
__asm__(".extern D_L39_0024CA1C, 16");
extern s32 D_L39_0024CA10;
__asm__(".extern D_L39_0024CA10, 16");
extern s32 D_L39_0024CA14;
__asm__(".extern D_L39_0024CA14, 16");
extern s32 D_L39_0024CA18;
extern s32 *D_00241120;
__asm__(".extern D_00241120, 16");
extern Node_005F64F8 *D_L39_0024CA48[];
extern s32 D_L39_0024CA68[];
extern s32 D_L39_0024CA78[];
extern s32 D_L39_0024CA88[];

/* Resets the per-frame draw state: the draw list pointers and counters, and three fields of
   every instance record in every view. */
void func_L39_005F64F8(void)
{
    Node_005F64F8 *instance;
    s32 view;

    D_L39_0024C9F4 = D_L39_0025F680[5];
    D_L39_0024CA1C = D_L39_002BC740;
    D_L39_0024CA10 = 0;
    D_L39_0024CA14 = 0;
    D_L39_0024CA18 = 0;
    for (instance = (Node_005F64F8 *)D_L39_0024C9E4; instance != D_L39_0024C9E8; instance++) {
        instance->f16 = 0;
        instance->f14 = 0xFFFF;
        instance->f1F = 0xFF;
    }
    if (*D_00241120 >= 2) {
        for (view = 0; view < *D_00241120; view++) {
            Node_005F64F8 *view_instance;

            D_L39_0024CA68[view] = 0;
            D_L39_0024CA78[view] = 0;
            D_L39_0024CA88[view] = 0;
            for (view_instance = (Node_005F64F8 *)D_L39_0024CA38[view]; view_instance != D_L39_0024CA48[view]; view_instance++) {
                view_instance->f16 = 0;
                view_instance->f14 = 0xFFFF;
                view_instance->f1F = 0xFF;
            }
        }
    }
}
/* localdecomp:end func_L39_005F64F8 */
