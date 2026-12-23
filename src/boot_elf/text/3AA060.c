#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_003AA060(u8);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003AA060 */
extern u8 D_001D8064;
/* Sets the flag that makes 3D widgets scale themselves by the aspect correction factors (1.18
   horizontally, 1.126 vertically). */
void func_003AA060(u8 enabled) { D_001D8064 = enabled; }
/* localdecomp:end func_003AA060 */

/* localdecomp:start func_003AA068 */
extern u8 D_001D8064;
/* Returns the 3D widget aspect correction flag. */
u8 func_003AA068(void) {
    return D_001D8064;
}
/* localdecomp:end func_003AA068 */

/* localdecomp:start func_003AA070 */
#include "vu0.h"
typedef struct { s32 x, y, w, h; } In_003AA070;
typedef struct { long z; s16 y, x, w, h; } Out_003AA070;
typedef struct {
    u8 p0[6]; s16 texture_count; u8 p8[4]; f32 scale;
    u8 *p10; u8 *p14; Out_003AA070 *textures; u8 *p1C; u8 *p20;
} H_003AA070;
/* Prepares a loaded 3D widget model in place: turns its offsets into pointers, rescales it, and
   rewrites each texture entry as integer position and log2 width and height. Returns the model. */
H_003AA070 *func_003AA070(H_003AA070 *model) {
    In_003AA070 *source;
    s32 i;
    model->p10 += (s32)model;
    model->p14 += (s32)model;
    model->textures = (Out_003AA070 *)((u8 *)model->textures + (s32)model);
    model->p1C += (s32)model;
    if (model->p20 != 0) model->p20 += (s32)model;
    model->scale *= 0.0032116016f;
    source = (In_003AA070 *)model->textures;
    for (i = 0; i < model->texture_count; i++, source++) {
        s32 x = source->x >> 4;
        s32 y = source->y >> 4;
        s32 log2_w = 30 - plzcw_asm(source->w);
        s32 log2_h = 30 - plzcw_asm(source->h);
        model->textures[i].x = x;
        model->textures[i].y = y;
        model->textures[i].w = log2_w;
        model->textures[i].h = log2_h;
        model->textures[i].z = 0;
    }
    return model;
}
/* localdecomp:end func_003AA070 */

typedef struct { u8 p0[0x16]; s16 parent; } F_3A4860;
typedef struct { u8 p0[4]; s16 bone_count; u8 p6[2]; s16 frame_count; s16 frame_size; u8 pC[0x14]; u8 *frames; } A_3A4860;
typedef struct { f32 m[16]; } M_3A4860;
extern void func_0038DDF0();
extern void func_0038DE48(void *, void *, void *, f32);
extern void func_0038DD58();
extern void func_0038DA20();
/* localdecomp:start func_003AA168 */
/* Builds the bone matrices of a widget model at animation time `time` (in frames), blending
   towards the following frame and then composing each bone with its parent. */
void func_003AA168(A_3A4860 *model, M_3A4860 *bones, f32 time) {
    f32 tmp[12];
    s32 i;
    s32 frame = (s32)time;
    f32 blend;
    u8 *key = model->frames + frame * model->frame_size;
    for (i = 0; i < model->bone_count; i++, key += 0x18) {
        func_0038DDF0(key, &bones[i]);
    }
    blend = time - cvtsw_asm(cvtws_asm(time));
    if (0.001f < blend) {
        s32 next_frame = frame + 1;
        if (!(next_frame < model->frame_count)) next_frame = 0;
        key = model->frames + next_frame * model->frame_size;
        for (i = 0; i < model->bone_count; i++, key += 0x18) {
            func_0038DDF0(key, tmp);
            func_0038DE48(&bones[i], &bones[i], tmp, blend);
        }
    }
    {
        F_3A4860 *joint = (F_3A4860 *)(model->frames + (s32)time * model->frame_size);
        s32 j;
        for (j = 0; j < model->bone_count; j++, joint++) {
            func_0038DD58(&bones[j], &bones[j].m[4], &bones[j].m[8], &bones[j]);
            if (joint->parent >= 0) func_0038DA20(&bones[j], &bones[joint->parent], &bones[j]);
        }
    }
}
/* localdecomp:end func_003AA168 */
