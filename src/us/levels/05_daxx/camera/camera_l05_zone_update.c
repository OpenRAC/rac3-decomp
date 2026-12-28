#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"
#include "pvars/daxx.h"
#include "structs/daxx_records.h"
#include "structs/moby.h"
#include "structs/shared_camera_records.h"
#include "structs/camera_types.h"
#include "structs/cuboid.h"

/* NTSC-U version of `camera_l05_zone_update`: 120 in place of 100 for `camera_scripted_set`. */
/* localdecomp:start func_L05_003128A0 */
#include "vu0.h"


extern u8 hero_position_us[];
extern u8 *D_001DFD00_sda;
__asm__(".extern D_001DFD00_sda, 4");
extern u8 *D_001DFD00_sda_003128A0;
extern u8 *map_path_table_daxx_us[];
extern u8 D_L05_001E2700_003128A0[];
extern s32 point_in_cuboid_us(void *, s32, s32);
extern s32 moby_group_count(s32, s32, s32);
extern void camera_volume_remove(s32, void *);
extern struct CameraZoneNewVolume *camera_volume_add_us(s32, s32);
extern f32 fast_atan2_us(f32, f32);
extern f32 vec_distance_xy_us(void *, void *);
extern void camera_scripted_set(s32, void *, void *, s32, s32, s32);
extern void camera_scripted_set_position(s32, void *);
extern void camera_scripted_set_angles(s32, void *);
extern s32 camera_status_flags(s32);
extern void camera_request_state(s32, s32, s32);
extern void camera_end_current(s32, s32);
extern s32 sphere_frustum_classify_us(void *, f32);


/* Update of a camera zone moby. While the hero is inside the cuboid at pvars+0x10, it either
   keeps a camera volume added (only while the moby groups listed at pvars+0..0xC are not all
   cleared) or, if pvars+0x38 names a spline, puts the scripted camera on the spline's first
   point, looking at the hero. Otherwise it removes the volume or ends the scripted camera. */
void camera_l05_zone_update_us(struct Moby *o) {
    vu0_v4 loc0;
    vu0_v4 loc10;
    struct CameraZoneVars *st;
    struct CameraZoneVolume *p0;
    struct CameraZoneNewVolume *q;
    struct CameraZoneVolume *pt;
    s32 near;
    s32 ok;
    f32 f;

    st = o->pvar;
    ok = 1;
    near = point_in_cuboid_us(hero_position_us, st->cuboid_index, 0);
    if (st->group_0 == -1 && st->group_4 == -1 && st->group_8 == -1) {
        if (st->group_C == -1) {
            ok = 0;
        }
    }
    if (st->group_0 != -1 && moby_group_count(st->group_0, -1, 0) != 0) {
        ok = 0;
    }
    if (st->group_4 != -1 && moby_group_count(st->group_4, -1, 0) != 0) {
        ok = 0;
    }
    if (st->group_8 != -1 && moby_group_count(st->group_8, -1, 0) != 0) {
        ok = 0;
    }
    if (st->group_C != -1 && moby_group_count(st->group_C, -1, 0) != 0) {
        ok = 0;
    }
    if (o->state != 0) {
        p0 = st->volume;
        if (p0 != 0) {
            if (near == 0 || ok != 0) {
                camera_volume_remove(0, p0);
                st->volume = 0;
                goto tail;
            }
        } else if (near == 0) {
            goto l404;
        } else if (ok == 0 && st->map_path_index == -1) {
            q = camera_volume_add_us(0, st->priority);
            st->volume = q;
            if (q == 0) {
                return;
            }
            q->unk_00 = st->unk_18;
            f = st->angle;
            if (f != -1.0f) {
                f = f * DEG_TO_RAD(1.0f);
            }
            q->angle = f;
            q->unk_04 = st->unk_20;
            q->unk_08 = st->unk_24;
            if (st->unk_45 == 0) {
                q->unk_14 = st->unk_28;
            } else {
                q->unk_14 = -1.0f;
            }
            f = st->angle2;
            if (f != -1.0f) {
                f = f * DEG_TO_RAD(1.0f);
            }
            q->angle2 = f;
            q->unk_1A = st->unk_30;
            q->unk_1E = st->unk_31;
            q->unk_1F = st->unk_32;
            q->unk_18 = st->unk_46;
            if (st->unk_40 != -1) {
                q->unk_34 = st->unk_40;
            }
            if (st->unk_34 == -1) {
                goto tail;
            }
            if (st->unk_49 != 0) {
                *(vu0_q *)&q->loc = *(vu0_q *)(((st->unk_34 << 7) + (s32)D_001DFD00_sda));
                goto tail;
            }
            vec_sub_ba(&loc10, (u8 *)((st->unk_34 << 7) + (s32)D_001DFD00_sda) + 0x30, hero_position_us);
            loc0 = loc10;
            q->loc = loc0;
            goto tail;
        }
        if (near != 0 && st->unk_3C == 0 && st->map_path_index != -1) {
            struct CameraZoneRecord *node = map_path_table_daxx_us[st->map_path_index];
            u8 *np;
            *(vu0_q *)&loc0 = *(vu0_q *)hero_position_us;
            loc0.z = loc0.z + 1.25f;
            np = &node->unk_10;
            loc10.z = fast_atan2_us(loc0.x - node->unk_10, loc0.y - node->unk_14);
            loc10.y = -fast_atan2_us(vec_distance_xy_us(np, &loc0), loc0.z - node->unk_18);
            loc10.x = 0.0f;
            camera_scripted_set(0, D_L05_001E2700_003128A0, D_L05_001E2700_003128A0 + 0x10, 3, 120, 0);
            camera_scripted_set_position(0, np);
            camera_scripted_set_angles(0, &loc10);
            st->unk_3C = 1;
            goto tail;
        }
        if (near != 0) {
            if (st->unk_3C == 0) {
                goto l41c;
            }
            if (st->unk_3C == 1) {
                if (camera_status_flags(0) & 1) {
                    st->unk_3C = 2;
                    camera_request_state(0, 1, 0);
                }
            }
            {
                struct CameraZoneRecord *node = map_path_table_daxx_us[st->map_path_index];
                u8 *np;
                *(vu0_q *)&loc0 = *(vu0_q *)hero_position_us;
                loc0.z = loc0.z + 1.25f;
                np = &node->unk_10;
                loc10.z = fast_atan2_us(loc0.x - node->unk_10, loc0.y - node->unk_14);
                loc10.y = -fast_atan2_us(vec_distance_xy_us(np, &loc0), loc0.z - node->unk_18);
                loc10.x = 0.0f;
                camera_scripted_set_position(0, np);
                camera_scripted_set_angles(0, &loc10);
            }
            goto tail;
        }
    l404:
        if (st->unk_3C != 0) {
            camera_end_current(0, 1);
            st->unk_3C = 0;
            goto tail;
        }
    l41c:
        if (p0 == 0) {
            return;
        }
        if (st->unk_34 != -1) {
            if (st->unk_49 != 0) {
                *(vu0_q *)&p0->loc = *(vu0_q *)(((st->unk_34 << 7) + (s32)D_001DFD00_sda));
            } else {
                vec_sub_ba(&loc10, (u8 *)((st->unk_34 << 7) + (s32)D_001DFD00_sda_003128A0) + 0x30, hero_position_us);
                loc0 = loc10;
                p0->loc = loc0;
            }
        }
    tail:
        pt = st->volume;
        if (pt != 0) {
            if (st->unk_47 == 0) {
                if (st->unk_34 != -1) {
                    *(vu0_q *)&loc0 = *(vu0_q *)&((Cuboid *)((st->unk_34 << 7) + (s32)D_001DFD00_sda))->position;
                    loc0.w = 1.0f;
                    if (sphere_frustum_classify_us(&loc0, 255.0f) != -1) {
                        st->unk_47 = 1;
                        if (st->unk_45 != 0) {
                            ((CameraZoneVarsVolume *)st->volume)->unk_14 = st->unk_28;
                        }
                        if (st->unk_44 != 0) {
                            ((u8 *)st->volume)[0x1F] = 0;
                            ((u8 *)st->volume)[0x1E] = 0;
                        }
                        if (st->unk_48 != 0) {
                            ((u8 *)st->volume)[0x18] = 1;
                        }
                    }
                }
            }
            pt->unk_10 = st->angle2 * DEG_TO_RAD(1.0f);
        }
    } else {
        st->volume = 0;
        st->unk_3C = 0;
        st->unk_47 = 0;
        o->state = 1;
        o->update_dist = 0xFF;
    }
}
/* localdecomp:end func_L05_003128A0 */
