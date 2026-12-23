#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_05.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l05_001e2680.h"
#include "names/variants/levels/05_daxx/camera/camera_l05_zone_update.h"

/* localdecomp:start func_L05_00312BD8 */
#include "vu0.h"

typedef int u128_00312BD8 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_00312BD8;

extern u8 hero_position[];
extern u8 *cuboids;
__asm__(".extern D_L05_001DFC80, 4");
extern u8 *cuboids_00312BD8;
extern u8 *map_path_table[];
extern u8 view_position[];
extern s32 point_in_cuboid(void *, s32, s32);
extern s32 moby_group_count(s32, s32, s32);
extern void camera_volume_remove(s32, void *);
extern u8 *camera_volume_add(s32, s32);
extern f32 fast_atan2(f32, f32);
extern f32 vec_distance_xy(void *, void *);
extern void camera_scripted_set(s32, void *, void *, s32, s32, s32);
extern void camera_scripted_set_position(s32, void *);
extern void camera_scripted_set_angles(s32, void *);
extern s32 camera_status_flags(s32);
extern void camera_request_state(s32, s32, s32);
extern void camera_end_current(s32, s32);
extern s32 sphere_frustum_classify(void *, f32);

/* Update of a camera zone moby. While the hero is inside the cuboid at pvars+0x10, it either
   keeps a camera volume added (only while the moby groups listed at pvars+0..0xC are not all
   cleared) or, if pvars+0x38 names a spline, puts the scripted camera on the spline's first
   point, looking at the hero. Otherwise it removes the volume or ends the scripted camera. */
void camera_l05_zone_update(u8 *moby) {
    V4_00312BD8 loc0;
    V4_00312BD8 loc10;
    u8 *pvars;
    u8 *volume;
    u8 *new_volume;
    u8 *active_volume;
    s32 hero_inside;
    s32 groups_cleared;
    f32 angle;

    pvars = *(u8 **)(moby + 0x68);
    /* The groups count as cleared when none has a live member; a zone listing no group at all
       never does. */
    groups_cleared = 1;
    hero_inside = point_in_cuboid(hero_position, *(s32 *)(pvars + 0x10), 0);
    if (*(s32 *)pvars == -1 && *(s32 *)(pvars + 4) == -1 && *(s32 *)(pvars + 8) == -1) {
        if (*(s32 *)(pvars + 0xC) == -1) {
            groups_cleared = 0;
        }
    }
    if (*(s32 *)pvars != -1 && moby_group_count(*(s32 *)pvars, -1, 0) != 0) {
        groups_cleared = 0;
    }
    if (*(s32 *)(pvars + 4) != -1 && moby_group_count(*(s32 *)(pvars + 4), -1, 0) != 0) {
        groups_cleared = 0;
    }
    if (*(s32 *)(pvars + 8) != -1 && moby_group_count(*(s32 *)(pvars + 8), -1, 0) != 0) {
        groups_cleared = 0;
    }
    if (*(s32 *)(pvars + 0xC) != -1 && moby_group_count(*(s32 *)(pvars + 0xC), -1, 0) != 0) {
        groups_cleared = 0;
    }
    /* State 0 only initializes; everything else runs from the next frame. */
    if (moby[0x20] != 0) {
        volume = *(u8 **)(pvars + 0x14);
        if (volume != 0) {
            if (hero_inside == 0 || groups_cleared != 0) {
                camera_volume_remove(0, volume);
                *(s32 *)(pvars + 0x14) = 0;
                goto tail;
            }
        } else if (hero_inside == 0) {
            goto l404;
        } else if (groups_cleared == 0 && *(s32 *)(pvars + 0x38) == -1) {
            new_volume = camera_volume_add(0, pvars[0x33]);
            *(u8 **)(pvars + 0x14) = new_volume;
            if (new_volume == 0) {
                return;
            }
            *(f32 *)new_volume = *(f32 *)(pvars + 0x18);
            angle = *(f32 *)(pvars + 0x1C);
            if (angle != -1.0f) {
                angle = angle * 0.017453292f;
            }
            *(f32 *)(new_volume + 0xC) = angle;
            *(f32 *)(new_volume + 4) = *(f32 *)(pvars + 0x20);
            *(f32 *)(new_volume + 8) = *(f32 *)(pvars + 0x24);
            if (pvars[0x45] == 0) {
                *(f32 *)(new_volume + 0x14) = *(f32 *)(pvars + 0x28);
            } else {
                *(f32 *)(new_volume + 0x14) = -1.0f;
            }
            angle = *(f32 *)(pvars + 0x2C);
            if (angle != -1.0f) {
                angle = angle * 0.017453292f;
            }
            *(f32 *)(new_volume + 0x10) = angle;
            *(u16 *)(new_volume + 0x1A) = pvars[0x30];
            new_volume[0x1E] = pvars[0x31];
            new_volume[0x1F] = pvars[0x32];
            new_volume[0x18] = pvars[0x46];
            if (*(s32 *)(pvars + 0x40) != -1) {
                *(s32 *)(new_volume + 0x34) = *(s32 *)(pvars + 0x40);
            }
            if (*(s32 *)(pvars + 0x34) == -1) {
                goto tail;
            }
            if (pvars[0x49] != 0) {
                *(u128_00312BD8 *)(new_volume + 0x20) = *(u128_00312BD8 *)((u8 *)((*(s32 *)(pvars + 0x34) << 7) + (s32)cuboids));
                goto tail;
            }
            vec_sub_ba(&loc10, (u8 *)((*(s32 *)(pvars + 0x34) << 7) + (s32)cuboids) + 0x30, hero_position);
            *(u128_00312BD8 *)&loc0 = *(u128_00312BD8 *)&loc10;
            *(u128_00312BD8 *)(new_volume + 0x20) = *(u128_00312BD8 *)&loc0;
            goto tail;
        }
        if (hero_inside != 0 && *(s32 *)(pvars + 0x3C) == 0 && *(s32 *)(pvars + 0x38) != -1) {
            u8 *node = map_path_table[*(s32 *)(pvars + 0x38)];
            u8 *np;
            *(u128_00312BD8 *)&loc0 = *(u128_00312BD8 *)hero_position;
            loc0.z = loc0.z + 1.25f;
            np = node + 0x10;
            loc10.z = fast_atan2(loc0.x - *(f32 *)(node + 0x10), loc0.y - *(f32 *)(node + 0x14));
            loc10.y = -fast_atan2(vec_distance_xy(np, &loc0), loc0.z - *(f32 *)(node + 0x18));
            loc10.x = 0.0f;
            camera_scripted_set(0, view_position, view_position + 0x10, 3, 100, 0);
            camera_scripted_set_position(0, np);
            camera_scripted_set_angles(0, &loc10);
            *(s32 *)(pvars + 0x3C) = 1;
            goto tail;
        }
        if (hero_inside != 0) {
            if (*(s32 *)(pvars + 0x3C) == 0) {
                goto l41c;
            }
            if (*(s32 *)(pvars + 0x3C) == 1) {
                if (camera_status_flags(0) & 1) {
                    *(s32 *)(pvars + 0x3C) = 2;
                    camera_request_state(0, 1, 0);
                }
            }
            {
                u8 *node = map_path_table[*(s32 *)(pvars + 0x38)];
                u8 *np;
                *(u128_00312BD8 *)&loc0 = *(u128_00312BD8 *)hero_position;
                loc0.z = loc0.z + 1.25f;
                np = node + 0x10;
                loc10.z = fast_atan2(loc0.x - *(f32 *)(node + 0x10), loc0.y - *(f32 *)(node + 0x14));
                loc10.y = -fast_atan2(vec_distance_xy(np, &loc0), loc0.z - *(f32 *)(node + 0x18));
                loc10.x = 0.0f;
                camera_scripted_set_position(0, np);
                camera_scripted_set_angles(0, &loc10);
            }
            goto tail;
        }
    l404:
        if (*(s32 *)(pvars + 0x3C) != 0) {
            camera_end_current(0, 1);
            *(s32 *)(pvars + 0x3C) = 0;
            goto tail;
        }
    l41c:
        if (volume == 0) {
            return;
        }
        if (*(s32 *)(pvars + 0x34) != -1) {
            if (pvars[0x49] != 0) {
                *(u128_00312BD8 *)(volume + 0x20) = *(u128_00312BD8 *)((u8 *)((*(s32 *)(pvars + 0x34) << 7) + (s32)cuboids));
            } else {
                vec_sub_ba(&loc10, (u8 *)((*(s32 *)(pvars + 0x34) << 7) + (s32)cuboids_00312BD8) + 0x30, hero_position);
                *(u128_00312BD8 *)&loc0 = *(u128_00312BD8 *)&loc10;
                *(u128_00312BD8 *)(volume + 0x20) = *(u128_00312BD8 *)&loc0;
            }
        }
    tail:
        active_volume = *(u8 **)(pvars + 0x14);
        if (active_volume != 0) {
            /* Applied once, the first time the sphere at the cuboid's center passes the view
               frustum test. */
            if (pvars[0x47] == 0) {
                if (*(s32 *)(pvars + 0x34) != -1) {
                    *(u128_00312BD8 *)&loc0 = *(u128_00312BD8 *)((u8 *)((*(s32 *)(pvars + 0x34) << 7) + (s32)cuboids) + 0x30);
                    loc0.w = 1.0f;
                    if (sphere_frustum_classify(&loc0, 255.0f) != -1) {
                        pvars[0x47] = 1;
                        if (pvars[0x45] != 0) {
                            *(f32 *)(*(u8 **)(pvars + 0x14) + 0x14) = *(f32 *)(pvars + 0x28);
                        }
                        if (pvars[0x44] != 0) {
                            (*(u8 **)(pvars + 0x14))[0x1F] = 0;
                            (*(u8 **)(pvars + 0x14))[0x1E] = 0;
                        }
                        if (pvars[0x48] != 0) {
                            (*(u8 **)(pvars + 0x14))[0x18] = 1;
                        }
                    }
                }
            }
            *(f32 *)(active_volume + 0x10) = *(f32 *)(pvars + 0x2C) * 0.017453292f;
        }
    } else {
        *(s32 *)(pvars + 0x14) = 0;
        *(s32 *)(pvars + 0x3C) = 0;
        pvars[0x47] = 0;
        moby[0x20] = 1;
        moby[0x30] = 0xFF;
    }
}
/* localdecomp:end func_L05_00312BD8 */
