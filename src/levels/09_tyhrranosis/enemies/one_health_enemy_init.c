#include "common.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L09_003C5DB0 */
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern u8 camera_transform_tyhrranosis[];

/* Sets up the enemy data of a moby with 1 health and, when it is drawn and near the camera,
   probes the ground under it. */
void one_health_enemy_init(void *moby) {
    void *pvars;

    pvars = *(void **)((u8 *)moby + 0x68);
    *(s8 *)((u8 *)pvars + 0x3E) = 3;
    *(f32 *)((u8 *)pvars + 0x30) = 1.0f;
    *(s16 *)((u8 *)pvars + 0x34) = 1;
    *(s32 *)((u8 *)pvars + 0x40) = 0;
    *(s8 *)((u8 *)pvars + 0x3F) = 0;
    *(s8 *)((u8 *)pvars + 0x64) = 0;
    if (*(u8 *)((u8 *)moby + 0x31) != 0) {
        if (vec_distance_squared(camera_transform_tyhrranosis, (u8 *)moby + 0x10) < 1024.0f) {
            moby_ground_probe(moby);
            *(s8 *)((u8 *)moby + 0x6F) = 0x1E;
        }
    }
    *(s8 *)((u8 *)pvars + 0x58) = 0x28;
    *(s8 *)((u8 *)pvars + 0x5A) = 0x60;
}
/* localdecomp:end func_L09_003C5DB0 */
