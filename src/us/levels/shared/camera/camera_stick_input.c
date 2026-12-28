#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/shared_camera_records.h"
#include "vu0.h"
#include "structs/camera_types.h"
#include "structs/vehicles_types.h"


typedef struct {
    u8 pad00[0x134];
    f32 *unk_134;
} CameraStickHeroView;
typedef struct {
    u8 pad00[0x60];
    u16 count;
    u8 pad62[2];
    u32 best;
    u32 flags;
} CameraStickStats;


/* localdecomp:start func_L01_003E7478 */
extern u8 D_L01_001E2C10[];
extern f32 camera_stick_turn_speeds[2];
extern VehicleCameraMoveView D_143A70[];
extern s32 D_143A10[][8];
extern u8 D_1439F4[];
extern s32 play_time_ticks_us;
extern s32 level_current_us;
extern CameraStickStats D_1A7C10;
__asm__(".extern D_L01_001DF6B4, 4");
__asm__(".extern D_L01_001DF6B8, 4");
extern s32 camera_stick_held_frames_us;
extern s32 camera_stick_use_counted_us;

/*
 * Reads the player's stick input for the camera: writes the horizontal axis to *x (sign flipped by
 * a setting, 0 when disabled) and the vertical axis to *y, falling back to stored values. Also
 * counts sustained pushes in a stats counter.
 */
void camera_stick_input_us(struct CameraObj *obj, f32 *x, f32 *y)
{
    CameraStickInputCameraStickState *t = (CameraStickInputCameraStickState *)((u8 *)obj->follow + 0x1E0);
    CameraStickHeroView *e = (CameraStickHeroView *)(D_L01_001E2C10 + obj->player * 0x460);
    CameraStickStats *c;
    u32 n;
    s32 cnt;
    s32 k = 0;

    if (t->flags & 1) {
        *x = 0.0f;
    } else {
        *x = e->unk_134[0x100 / 4];
        if (D_143A70[D_1439F4[0]].v == 0)
            *x = -*x;
    }
    if (*x == 0.0f) {
        camera_stick_held_frames_us = 0;
        camera_stick_use_counted_us = 0;
        if (t->unk_1C != 0.0f)
            *x = t->unk_1C;
    } else {
        cnt = camera_stick_held_frames_us + 1;
        t->unk_14 = camera_stick_turn_speeds[obj->player];
        camera_stick_held_frames_us = cnt;
        if (camera_stick_use_counted_us == 0 && cnt > 0xF) {
            c = &D_1A7C10;
            if (c->count < 0xFFFF)
                c->count++;
            n = play_time_ticks_us;
            if (c->best < n)
                c->best = n;
            c->flags = (c->flags | (1 << level_current_us)) | 0x80000000;
            camera_stick_use_counted_us = 1;
        }
    }
    if (t->flags & 2) {
        *y = 0.0f;
        *y = t->unk_24 / DEG_TO_RAD(40.0f);
    } else {
        f32 v = e->unk_134[0x104 / 4];
        *y = -v;
        if (D_143A10[D_1439F4[0]][k] == 0)
            *y = v;
        if (*y == 0.0f)
            *y = t->unk_24 / DEG_TO_RAD(40.0f);
    }
}
/* localdecomp:end func_L01_003E7478 */
