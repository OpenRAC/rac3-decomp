#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L33_003534E0 */
extern f32 func_0038DB00(f32 a, f32 b);
extern f32 D_L33_001DD97C;
__asm__(".extern D_L33_001DD97C, 4");
extern f32 D_L33_001DD980;
__asm__(".extern D_L33_001DD980, 4");

/* Returns 1 if the moby's yaw is nearer the angle for facing -x (left) than the one for facing
   +x. */
s32 func_L33_003534E0(u8 *moby) {
    f32 left_gap = fabs_asm(func_0038DB00(*(f32 *)(moby + 0xF8), D_L33_001DD97C));
    f32 right_gap = fabs_asm(func_0038DB00(D_L33_001DD980, *(f32 *)(moby + 0xF8)));
    return left_gap < right_gap;
}
/* localdecomp:end func_L33_003534E0 */

/* localdecomp:start func_L33_00353540 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00353540;
extern f32 D_L33_001DDBF4;
__asm__(".extern D_L33_001DDBF4, 4");
extern f32 D_L33_001DDBF8;
__asm__(".extern D_L33_001DDBF8, 4");
extern f32 D_L33_001DDBFC;
__asm__(".extern D_L33_001DDBFC, 4");
extern f32 D_L33_001DDC00;
__asm__(".extern D_L33_001DDC00, 4");
extern f32 D_L33_001DDC08;
__asm__(".extern D_L33_001DDC08, 4");
extern f32 D_L33_001DDC10;
__asm__(".extern D_L33_001DDC10, 4");
extern f32 D_L33_001DDBE4;
__asm__(".extern D_L33_001DDBE4, 4");
extern f32 D_L33_001DDBD0;
__asm__(".extern D_L33_001DDBD0, 4");
extern s32 D_L33_001DDBE0;
__asm__(".extern D_L33_001DDBE0, 4");
extern s32 D_L33_001DDBDC;
__asm__(".extern D_L33_001DDBDC, 4");
extern s32 D_L33_001DDBD8;
__asm__(".extern D_L33_001DDBD8, 4");
extern s32 D_L33_001DDBD4;
__asm__(".extern D_L33_001DDBD4, 4");

typedef struct { s32 f0, color; s8 roll; u8 pad9; s16 frames_left; f32 size, f10, f14, f18, f1C; } Output_353540;
typedef struct { u8 *owner; s32 f4; s16 lifetime; u16 flags; u8 fC, padD; u16 roll_params; s32 f10; f32 velocity_z; s32 start_color, end_color; } Input_353540;
/* Particle update for a rising particle around the owner (used by the effect a blob shows after
   a class 0x173F hit): starts on a random point of a disc, accelerates along z and animates
   size, color, alpha and roll. */
void func_L33_00353540(Output_353540 *particle, Input_353540 *data) {
    extern f32 func_003824E0(f32, f32);
    extern f32 func_0038DB48(f32);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern s32 func_0038DBD8(s32, s32, f32);
    extern f32 func_003C4088(f32, f32, f32);
    extern f32 func_L03_0034B148(f32, s32, s32);
    u8 *owner;
    s32 active;
    u16 roll_params;
    f32 one, roll_range, base_roll, end_size, end_roll, progress, angle, radius;
    V_00353540 offset;

    if (data == 0) {
        return;
    }
    owner = data->owner;
    active = data->f4;
    if (owner != 0 && active != 0) {
        roll_params = data->roll_params;
        roll_range = D_L33_001DDBF4 * (f32)data->lifetime * (f32)(roll_params >> 8) * 0.00390625f;
        base_roll = (f32)(roll_params & 0xFF);
        end_size = func_003C4088(D_L33_001DDBFC, D_L33_001DDBF8, (f32)data->fC * 0.00390625f);
        if (data->flags & 1) {
            one = 1.0f;
            angle = func_0038DB48(func_003824E0(0.0f, 6.2831855f));
            radius = func_003824E0(0.0f, *(f32 *)(owner + 0xC) * 0.00048828125f);
            offset.x = func_0038D098(angle) * radius;
            offset.z = func_0038D0B0(angle) * radius;
            offset.y = 0.0f;
            vec_add_ba(&particle->f10, owner + 0x10, &offset);
            particle->f14 += func_003824E0(-D_L33_001DDC10, D_L33_001DDC10);
            data->velocity_z = func_003824E0(0.0f, D_L33_001DDC08);
            data->start_color = func_0038DBD8(D_L33_001DDBE0, D_L33_001DDBDC, func_003824E0(0.0f, one));
            data->end_color = func_0038DBD8(D_L33_001DDBD8, D_L33_001DDBD4, func_003824E0(0.0f, one));
        }
        data->velocity_z += D_L33_001DDBE4;
        end_roll = base_roll + roll_range;
        particle->f18 += data->velocity_z;
        progress = func_L03_0034B148(0.0f, particle->frames_left, data->lifetime);
        particle->size = func_003C4088(D_L33_001DDC00, end_size, progress);
        progress = func_L03_0034B148(0.0f, particle->frames_left, data->lifetime);
        particle->color = func_0038DBD8(data->start_color, data->end_color, progress);
        progress = func_L03_0034B148(D_L33_001DDBD0, data->lifetime - particle->frames_left, data->lifetime);
        particle->color = (particle->color & 0xFFFFFF) + ((s32)(progress * 128.0f) << 24);
        progress = func_L03_0034B148(0.0f, particle->frames_left, data->lifetime);
        particle->roll = (s32)func_003C4088(base_roll, end_roll, progress) % 256;
    }
}
/* localdecomp:end func_L33_00353540 */
