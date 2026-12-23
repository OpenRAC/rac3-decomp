#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_003A9CA8(u8);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003A9CA8 */
extern u8 D_001D8064;
/* Sets the flag that makes 3D widgets scale themselves by the aspect correction factors (1.18
   horizontally, 1.126 vertically). */
void func_003A9CA8(u8 enabled) { D_001D8064 = enabled; }
/* localdecomp:end func_003A9CA8 */

/* localdecomp:start func_003A9CB0 */
extern u8 D_001D8064;
/* Returns the 3D widget aspect correction flag. */
u8 func_003A9CB0(void) {
    return D_001D8064;
}
/* localdecomp:end func_003A9CB0 */

/* localdecomp:start func_003A9CB8 */
#include "vu0.h"

typedef struct {
    unsigned long x0;
    s16 x8;
    s16 xA;
    s16 xC;
    s16 xE;
} R_003A9CB8;

typedef struct {
    s32 w[4];
} W_003A9CB8;

typedef struct {
    u8 p0[6];
    s16 texture_count;
    u8 p8[4];
    f32 fC;
    u32 x10;
    u32 x14;
    u32 textures;
    u32 x1C;
    u32 x20;
} H_003A9CB8;

/* from rac2-decomp's func_00300618 */
/* Prepares a loaded 3D widget model in place: turns its offsets into pointers, rescales it, and
   rewrites each texture entry as integer position and log2 width and height. Returns the model. */
H_003A9CB8 *func_003A9CB8(H_003A9CB8 *model) {
    u32 base = (u32)model;
    W_003A9CB8 *source;
    s32 i;
    model->x10 += base;
    model->x14 += base;
    model->textures += base;
    model->x1C += base;
    if (model->x20 != 0) model->x20 += base;
    i = 0;
    source = (W_003A9CB8 *)model->textures;
    model->fC *= 0.0032116016f;
    if (model->texture_count > 0) {
        do {
            s32 a = source->w[0];
            s32 b = source->w[1];
            s32 c = source->w[2];
            s32 d = source->w[3];
            ((R_003A9CB8 *)model->textures)[i].xA = a >> 4;
            source++;
            ((R_003A9CB8 *)model->textures)[i].x8 = b >> 4;
            ((R_003A9CB8 *)model->textures)[i].xC = 30 - plzcw_asm(c);
            ((R_003A9CB8 *)model->textures)[i].xE = 30 - plzcw_asm(d);
            ((R_003A9CB8 *)model->textures)[i].x0 = 0;
            i++;
        } while (i < model->texture_count);
    }
    return model;
}
/* localdecomp:end func_003A9CB8 */

typedef struct { u8 p0[0x16]; s16 parent; } F_3A4860;
typedef struct { u8 p0[4]; s16 bone_count; u8 p6[2]; s16 frame_count; s16 frame_size; u8 pC[0x14]; u8 *frames; } A_3A4860;
typedef struct { f32 m[16]; } M_3A4860;
extern void func_0038DA10();
extern void func_0038DA68(void *, void *, void *, f32);
extern void func_0038D978();
extern void func_0038D640();
/* localdecomp:start func_003A9DB0 */
/* Builds the bone matrices of a widget model at animation time `time` (in frames), blending
   towards the following frame and then composing each bone with its parent. */
void func_003A9DB0(A_3A4860 *model, M_3A4860 *bones, f32 time) {
    f32 tmp[12];
    s32 i;
    s32 frame = (s32)time;
    f32 blend;
    u8 *key = model->frames + frame * model->frame_size;
    for (i = 0; i < model->bone_count; i++, key += 0x18) {
        func_0038DA10(key, &bones[i]);
    }
    blend = time - cvtsw_asm(cvtws_asm(time));
    if (0.001f < blend) {
        s32 next_frame = frame + 1;
        if (!(next_frame < model->frame_count)) next_frame = 0;
        key = model->frames + next_frame * model->frame_size;
        for (i = 0; i < model->bone_count; i++, key += 0x18) {
            func_0038DA10(key, tmp);
            func_0038DA68(&bones[i], &bones[i], tmp, blend);
        }
    }
    {
        F_3A4860 *joint = (F_3A4860 *)(model->frames + (s32)time * model->frame_size);
        s32 j;
        for (j = 0; j < model->bone_count; j++, joint++) {
            func_0038D978(&bones[j], &bones[j].m[4], &bones[j].m[8], &bones[j]);
            if (joint->parent >= 0) func_0038D640(&bones[j], &bones[joint->parent], &bones[j]);
        }
    }
}
/* localdecomp:end func_003A9DB0 */
