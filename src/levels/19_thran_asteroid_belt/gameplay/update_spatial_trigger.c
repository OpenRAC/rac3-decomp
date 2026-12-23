#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_19.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L19_00302998 */
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    s32 path;
    f32 radius;
    s32 cuboids[6];
    s32 groups[12];
    s32 mobys[11];
    s8 switches[4];
} SpatialTriggerSettings_L19;

extern u128_t camera_position;
extern u128_t hero_position;
extern u8 *map_path_table[];
extern f32 vec_distance(void *, void *);
extern s32 point_in_cuboid(void *, s32, s32);
extern s32 point_in_polygon_xy(void *, void *, s32);
extern void area_switch_apply_group(u8 *, void *, s32, s32);
extern void func_L19_00302700(s32, void *, s32);

/* Update of a spatial trigger. It is on when forced by its sub-state (1 on, other nonzero values
   off), or when the hero (or, if switches[2] is set, another point) is within its radius, inside
   its polygon or inside one of six cuboids. On a change it applies its actions to up to 12
   groups and 11 mobys. */
void func_L19_00302998(u8 *moby)
{
    SpatialTriggerSettings_L19 *settings;
    u128_t test_point;
    s32 active = 0;
    s32 i;
    s32 j;
    s32 k;
    s32 *mobys;
    s32 forced;
    u8 *path;

    settings = *(SpatialTriggerSettings_L19 **)(moby + 0x68);
    moby[0x30] = 0xFF;
    if (settings->switches[2])
        test_point = camera_position;
    else
        test_point = hero_position;
    forced = moby[0x95];
    if (forced == 0) {
        if (settings->radius > 0.0f && vec_distance(moby + 0x10, &test_point) < settings->radius)
            do { do { active = 1; } while (0); } while (0);
        if (!active) {
            if (settings->path != -1) {
                path = map_path_table[settings->path];
                active = point_in_polygon_xy(&test_point, path + 0x10, *(s32 *)path) != 0;
            }
        }
        if (!active) {
            for (i = 0; ; i++) {
                if (i >= 6)
                    goto done;
                if (settings->cuboids[i] == -1)
                    continue;
                if (point_in_cuboid(&test_point, settings->cuboids[i], 0))
                    break;
            }
            goto set;
        }
    } else {
        if (forced == 1) {
set:
            active = 1;
        } else {
            active = 0;
        }
    }
done:
    if ((active && !moby[0xBC]) || (!active && moby[0xBC]) || !moby[0x20]) {
        if (active)
            moby[0xBC] = 1;
        else
            moby[0xBC] = 0;
        moby[0x20] = moby[0xBC] + 1;
        mobys = settings->mobys;
        for (j = 0; j < 12; j++) {
            if (settings->groups[j] != -1)
                area_switch_apply_group(moby, settings, settings->groups[j], active);
        }
        for (k = 0; k < 11; k++) {
            if (mobys[k] != -1)
                func_L19_00302700(mobys[k], settings, active);
        }
    }
}
/* localdecomp:end func_L19_00302998 */
