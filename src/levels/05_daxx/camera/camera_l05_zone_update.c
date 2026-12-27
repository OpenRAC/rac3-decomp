#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_05.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l05_001e2680.h"
#include "names/variants/levels/05_daxx/camera/camera_l05_zone_update.h"
#include "pvars/daxx.h"
#include "structs/daxx_records.h"
#include "structs/moby.h"
#include "structs/shared_camera_records.h"
#include "structs/camera_types.h"
#include "structs/cuboid.h"

/* localdecomp:start func_L05_00312BD8 */
#include "vu0.h"


extern u8 hero_position[];
extern u8 *cuboids;
__asm__(".extern D_L05_001DFC80, 4");
extern u8 *cuboids_00312BD8;
extern u8 *map_path_table[];
extern u8 view_position[];
extern s32 point_in_cuboid(void *, s32, s32);
extern s32 moby_group_count(s32, s32, s32);
extern void camera_volume_remove(s32, void *);
extern struct CameraZoneNewVolume *camera_volume_add(s32, s32);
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
void camera_l05_zone_update(struct Moby *moby) {
    vu0_v4 loc0;
    vu0_v4 loc10;
    struct CameraZoneVars *pvars;
    struct CameraZoneVolume *volume;
    struct CameraZoneNewVolume *new_volume;
    struct CameraZoneVolume *active_volume;
    s32 hero_inside;
    s32 groups_cleared;
    f32 angle;

    pvars = moby->pvar;
    /* The groups count as cleared when none has a live member; a zone listing no group at all
       never does. */
    groups_cleared = 1;
    hero_inside = point_in_cuboid(hero_position, pvars->cuboid_index, 0);
    if (pvars->group_0 == -1 && pvars->group_4 == -1 && pvars->group_8 == -1) {
        if (pvars->group_C == -1) {
            groups_cleared = 0;
        }
    }
    if (pvars->group_0 != -1 && moby_group_count(pvars->group_0, -1, 0) != 0) {
        groups_cleared = 0;
    }
    if (pvars->group_4 != -1 && moby_group_count(pvars->group_4, -1, 0) != 0) {
        groups_cleared = 0;
    }
    if (pvars->group_8 != -1 && moby_group_count(pvars->group_8, -1, 0) != 0) {
        groups_cleared = 0;
    }
    if (pvars->group_C != -1 && moby_group_count(pvars->group_C, -1, 0) != 0) {
        groups_cleared = 0;
    }
    /* State 0 only initializes; everything else runs from the next frame. */
    if (moby->state != 0) {
        volume = pvars->volume;
        if (volume != 0) {
            if (hero_inside == 0 || groups_cleared != 0) {
                camera_volume_remove(0, volume);
                pvars->volume = 0;
                goto tail;
            }
        } else if (hero_inside == 0) {
            goto l404;
        } else if (groups_cleared == 0 && pvars->map_path_index == -1) {
            new_volume = camera_volume_add(0, pvars->priority);
            pvars->volume = new_volume;
            if (new_volume == 0) {
                return;
            }
            new_volume->unk_00 = pvars->unk_18;
            angle = pvars->angle;
            if (angle != -1.0f) {
                angle = angle * 0.017453292f;
            }
            new_volume->angle = angle;
            new_volume->unk_04 = pvars->unk_20;
            new_volume->unk_08 = pvars->unk_24;
            if (pvars->unk_45 == 0) {
                new_volume->unk_14 = pvars->unk_28;
            } else {
                new_volume->unk_14 = -1.0f;
            }
            angle = pvars->angle2;
            if (angle != -1.0f) {
                angle = angle * 0.017453292f;
            }
            new_volume->angle2 = angle;
            new_volume->unk_1A = pvars->unk_30;
            new_volume->unk_1E = pvars->unk_31;
            new_volume->unk_1F = pvars->unk_32;
            new_volume->unk_18 = pvars->unk_46;
            if (pvars->unk_40 != -1) {
                new_volume->unk_34 = pvars->unk_40;
            }
            if (pvars->unk_34 == -1) {
                goto tail;
            }
            if (pvars->unk_49 != 0) {
                *(vu0_q *)&new_volume->loc = *(vu0_q *)(((pvars->unk_34 << 7) + (s32)cuboids));
                goto tail;
            }
            vec_sub_ba(&loc10, (u8 *)((pvars->unk_34 << 7) + (s32)cuboids) + 0x30, hero_position);
            loc0 = loc10;
            new_volume->loc = loc0;
            goto tail;
        }
        if (hero_inside != 0 && pvars->unk_3C == 0 && pvars->map_path_index != -1) {
            struct CameraZoneRecord *node = map_path_table[pvars->map_path_index];
            u8 *np;
            *(vu0_q *)&loc0 = *(vu0_q *)hero_position;
            loc0.z = loc0.z + 1.25f;
            np = &node->unk_10;
            loc10.z = fast_atan2(loc0.x - node->unk_10, loc0.y - node->unk_14);
            loc10.y = -fast_atan2(vec_distance_xy(np, &loc0), loc0.z - node->unk_18);
            loc10.x = 0.0f;
            camera_scripted_set(0, view_position, view_position + 0x10, 3, 100, 0);
            camera_scripted_set_position(0, np);
            camera_scripted_set_angles(0, &loc10);
            pvars->unk_3C = 1;
            goto tail;
        }
        if (hero_inside != 0) {
            if (pvars->unk_3C == 0) {
                goto l41c;
            }
            if (pvars->unk_3C == 1) {
                if (camera_status_flags(0) & 1) {
                    pvars->unk_3C = 2;
                    camera_request_state(0, 1, 0);
                }
            }
            {
                struct CameraZoneRecord *node = map_path_table[pvars->map_path_index];
                u8 *np;
                *(vu0_q *)&loc0 = *(vu0_q *)hero_position;
                loc0.z = loc0.z + 1.25f;
                np = &node->unk_10;
                loc10.z = fast_atan2(loc0.x - node->unk_10, loc0.y - node->unk_14);
                loc10.y = -fast_atan2(vec_distance_xy(np, &loc0), loc0.z - node->unk_18);
                loc10.x = 0.0f;
                camera_scripted_set_position(0, np);
                camera_scripted_set_angles(0, &loc10);
            }
            goto tail;
        }
    l404:
        if (pvars->unk_3C != 0) {
            camera_end_current(0, 1);
            pvars->unk_3C = 0;
            goto tail;
        }
    l41c:
        if (volume == 0) {
            return;
        }
        if (pvars->unk_34 != -1) {
            if (pvars->unk_49 != 0) {
                *(vu0_q *)&volume->loc = *(vu0_q *)(((pvars->unk_34 << 7) + (s32)cuboids));
            } else {
                vec_sub_ba(&loc10, (u8 *)((pvars->unk_34 << 7) + (s32)cuboids_00312BD8) + 0x30, hero_position);
                loc0 = loc10;
                volume->loc = loc0;
            }
        }
    tail:
        active_volume = pvars->volume;
        if (active_volume != 0) {
            /* Applied once, the first time the sphere at the cuboid's center passes the view
               frustum test. */
            if (pvars->unk_47 == 0) {
                if (pvars->unk_34 != -1) {
                    *(vu0_q *)&loc0 = *(vu0_q *)&((Cuboid *)((pvars->unk_34 << 7) + (s32)cuboids))->position;
                    loc0.w = 1.0f;
                    if (sphere_frustum_classify(&loc0, 255.0f) != -1) {
                        pvars->unk_47 = 1;
                        if (pvars->unk_45 != 0) {
                            ((CameraZoneVarsVolume *)pvars->volume)->unk_14 = pvars->unk_28;
                        }
                        if (pvars->unk_44 != 0) {
                            ((u8 *)pvars->volume)[0x1F] = 0;
                            ((u8 *)pvars->volume)[0x1E] = 0;
                        }
                        if (pvars->unk_48 != 0) {
                            ((u8 *)pvars->volume)[0x18] = 1;
                        }
                    }
                }
            }
            active_volume->unk_10 = pvars->angle2 * 0.017453292f;
        }
    } else {
        pvars->volume = 0;
        pvars->unk_3C = 0;
        pvars->unk_47 = 0;
        moby->state = 1;
        moby->update_dist = 0xFF;
    }
}
/* localdecomp:end func_L05_00312BD8 */
