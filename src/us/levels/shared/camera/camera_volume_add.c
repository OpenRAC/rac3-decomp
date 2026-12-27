#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/camera_types.h"


/* localdecomp:start func_L01_003F08D8 */
extern u8 camera_volume_slots_us[];

/*
 * Claims the first free slot (b29 == 0) of 32 in the camera volume table for group a0, fills it
 * with -1 bounds and defaults, and returns it, or 0 when full.
 */
CameraVolumeAddView *camera_volume_add_us(s32 a0, s32 a1) {
    CameraVolumeAddView *p = (CameraVolumeAddView *)(camera_volume_slots_us + (a0 << 11));
    s32 i;

    for (i = 0; i < 32; i++) {
        if (p->b29 == 0) {
            p->unk_00 = -1.0f;
            p->unk_04 = -1.0f;
            p->unk_08 = -1.0f;
            p->f12 = -1.0f;
            p->f16 = -1.0f;
            p->f20 = -1.0f;
            p->priority = a1;
            p->w52 = 6;
            p->h50 = 120;
            p->b29 = 1;
            p->w56 = -1;
            p->b24 = 0;
            p->b25 = 0;
            p->h26 = 0;
            p->b30 = 0;
            p->b31 = 0;
            p->w60 = 0;
            p->h48 = 0;
            return p;
        }
        p++;
    }
    return 0;
}
/* localdecomp:end func_L01_003F08D8 */
