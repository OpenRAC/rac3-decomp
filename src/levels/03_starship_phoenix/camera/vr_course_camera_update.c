#include "common.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"

typedef struct VrCourseFinishVars {
    u8 pad0[0xF2];
    u16 f2;
    u8 f4;
    u8 pad1[0x108 - 0xF5];
    s32 f108;
} VrCourseFinishVars;

typedef struct EnemyGroupTokenVars {
    u8 pad[0xB4];
    s32 cnt[16];
} EnemyGroupTokenVars;

typedef struct { u8 pad0[0x30]; u8 b30[0x40]; u8 b70[0x10]; } VrCourseCuboid;
typedef struct { u8 pad0[0x68]; struct { u8 pad[0xD0]; s32 idx; } *p68; } Obj_32CF78;


/* localdecomp:start func_L03_0032CE38 */
/* m2c3 */
void *camera_volume_add(s32, s32);              /* extern */
void camera_volume_remove(s32, void *);             /* extern */

/* Keeps a camera volume claimed, with its three settings, while the course is in states 5 to 8,
   and frees it otherwise. */
void vr_course_camera_update(void *moby) {
    void *vars;
    void *volume;
    void *old_volume;

    vars = (*(void **)((u8 *)(moby) + 0x68));
    if ((u32) ((*(u8 *)((u8 *)(moby) + 0x20)) - 5) < 4U) {
        volume = (*(void **)((u8 *)(vars) + 0xE8));
        if (volume == 0) {
            (*(void **)((u8 *)(vars) + 0xE8)) = camera_volume_add(0, 5);
            return;
        }
        (*(f32 *)((u8 *)(volume) + 0)) = 8.0f;
        (*(f32 *)((u8 *)((*(void **)((u8 *)(vars) + 0xE8))) + 4)) = 4.0f;
        (*(f32 *)((u8 *)((*(void **)((u8 *)(vars) + 0xE8))) + 8)) = 1.0f;
        return;
    }
    old_volume = (*(void **)((u8 *)(vars) + 0xE8));
    if (old_volume != 0) {
        camera_volume_remove(0, old_volume);
        (*(void **)((u8 *)(vars) + 0xE8)) = 0;
    }
}
/* localdecomp:end func_L03_0032CE38 */
