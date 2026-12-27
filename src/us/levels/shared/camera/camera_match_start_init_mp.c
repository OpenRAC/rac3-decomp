#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/shared_collision_records.h"
#include "structs/globals_camera.h"
#include "structs/camera_types.h"

/*
 * NTSC-U version of `camera_match_start_init_mp`. Constants changed from PAL to NTSC-U: 25 -> 30.
 */
/* localdecomp:start func_L39_005725B8 */


extern struct LevelCamerasMp *level_cameras_mp_us;
extern u8 *level_cuboids_mp_us;
extern s32 rand_int_mp_us(s32 a, s32 b);
extern void func_0038CC88_005725B8(void *, void *, s32);


/*
 * Picks a random valid entry from a nine-slot list of the object's table entry, copies its data
 * blocks into the object and continues setting it up; returns early while a counter is above 0.
 */
void camera_match_start_init_mp_us(CameraMatchStartInitView *self) {
    CameraMatchStartVars *o;
    s32 *arr;
    CameraMatchStartInitMpData *q;
    struct LevelLoadGameplayRecord6 *src;
    s32 cnt;
    s32 i;
    if (self->unk_94 > 0) return;
    o = (CameraMatchStartVars *)level_cameras_mp_us[self->level_camera_index].info;
    arr = o->arr;
    cnt = 0;
    q = self->unk_74;
    for (i = 0; i < 9; i++) {
        if (arr[i] != -1) cnt++;
    }
    if (cnt == 1) {
        i = 0;
    } else {
        i = rand_int_mp_us(0, cnt - 1);
    }
    if (*(s32 *)((u8 *)arr + (i << 2)) == -1) i = 0;
    if (*(s32 *)((u8 *)arr + (i << 2)) != -1) {
        src = level_cuboids_mp_us + (*(s32 *)((u8 *)arr + (i << 2)) << 7);
        self->unk_30 = src->unk_30;
        self->unk_40 = src->unk_70;
        func_0038CC88_005725B8(self, src, 0x30);
    }
    q->unk_0A = 0;
    o->unk_44 = 0x1E;
    o->unk_48 = 0;
    o->unk_46 = 0;
}
/* localdecomp:end func_L39_005725B8 */
