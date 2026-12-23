#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

typedef struct {
    u8 pad0[0x460];
} CameraVolumeViewSlotMp;
typedef struct {
    u8 pad0[0x30];
    u8 pos[0x50];
} CameraVolumeCuboidMp;
typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 xC;
    s32 x10;
    u8 pad14[0x26 - 0x14];
    s16 x26;
    u8 pad28[0x34 - 0x28];
    s32 x34;
    u8 pad38[0x4A - 0x38];
    s16 x4A;
} CameraVolumeSettingsMp;
typedef struct {
    u8 pad0[0x1C];
    CameraVolumeSettingsMp *info;
} CameraVolumeRecordMp;

/* localdecomp:start func_L39_00570BA8 */
extern CameraVolumeViewSlotMp mp_game_cameras_us[];
extern CameraVolumeRecordMp *level_cameras_mp_us;
extern CameraVolumeCuboidMp *level_cuboids_mp_us;
extern f32 func_00388800(void *, void *);
extern s32 func_0037E0F0(void *, s32, s32);
extern s32 point_in_cylinder(void *, s32);
extern s32 point_in_sphere(void *, s32);

/* Returns 1 when the entity's owner is idle and the entity is at one of up to three listed points
 * (by cuboid, sphere or cylinder test), else 0 and sets a mark byte. */
s32 camera_volume_hero_inside_mp_us(u8 *a)
{
    CameraVolumeSettingsMp *p = level_cameras_mp_us[*(s16 *)(a + 0x84)].info;
    u8 *ent = (u8 *)((s32)mp_game_cameras_us + *(s32 *)(a + 0x94) * 0x460);
    u8 *owner = *(u8 **)(ent + 0x50);
    u8 *sub = *(u8 **)(owner + 0x70);
    u8 *move = sub + 0x180;
    u8 *rot = sub + 0x1E0;
    u8 *st = ent + 0x150;
    s32 mode;

    if (*(s16 *)(owner + 0x86) != 0) return 0;
    if (p->x4A != 0) return 0;
    if (p->x34 != 0) {
        if (__builtin_fabsf(*(f32 *)(move + 0x34)) > 0.01f) return 0;
        if (__builtin_fabsf(*(f32 *)(rot + 8)) > 0.01f) return 0;
    }
    mode = *(s32 *)(st + 0x100);
    if ((u32)(mode - 0x64) >= 2 && *(f32 *)(st + 0x110) > 0.0166666675f) return 0;
    if (p->xC >= 0) {
        if (*(s32 *)(st + 0x100) == 0x64 && func_00388800(st + 0x40, &level_cuboids_mp_us[p->xC].pos) < 3.0f) return 1;
        if (func_0037E0F0(st + 0x40, p->xC, 0)) return 1;
    }
    if (p->x10 >= 0) {
        if (*(s32 *)(st + 0x100) == 0x64 && func_00388800(st + 0x40, &level_cuboids_mp_us[p->x10].pos) < 3.0f) return 1;
        if (point_in_cylinder(st + 0x40, p->x10)) return 1;
    }
    if (p->x8 >= 0) {
        if (*(s32 *)(st + 0x100) == 0x64 && func_00388800(st + 0x40, &level_cuboids_mp_us[p->x8].pos) < 3.0f) return 1;
        if (point_in_sphere(st + 0x40, p->x8)) return 1;
    }
    p->x26 = 1;
    return 0;
}
/* localdecomp:end func_L39_00570BA8 */
