#include "common.h"

/* localdecomp:start func_L20_00388080 */
#include "vu0.h"
typedef struct {
    u8 pad0[0xA];
    u8 radius;
    u8 padB[0xE - 0xB];
    u8 xE;
    u8 padF;
    f32 aim_height;
} S_388080r;

typedef struct {
    u8 pad0[0x10];
    void *x10;
    u8 pad14[0x46 - 0x14];
    u8 x46;
} S_388080c;

typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 pad21[0x24 - 0x21];
    S_388080c *class_data;
    u8 pad28[0x68 - 0x28];
    void *pvars;
    u8 pad6C[0x98 - 0x6C];
    void *collision;
    u8 pad9C[0xAA - 0x9C];
    s16 class_id;
    u8 padAC[0xC0 - 0xAC];
    vu0_v4 forward;
    vu0_v4 xD0;
    vu0_v4 up;
    f32 xF0;
    f32 xF4;
    f32 yaw;
} S_388080m;

__asm__(".extern D_L20_001DDAC4, 4");
__asm__(".extern D_L20_001DDAC0, 4");
extern u8 D_001A4BE0[];
extern f32 D_L20_001DDAC4;
extern f32 D_L20_001DDAC0;
extern s32 D_L20_001D673C;
extern s32 D_L20_001D6740;
extern S_388080m *D_L20_0021DA20[];
extern S_388080m *D_L20_001E9BD8[];
extern vu0_v4 D_L20_001E9BE0[];
extern void func_0038CE20(void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern S_388080r *func_00382348(void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038CF38(void *, void *);
extern f32 func_0038DBA0(f32, f32);
extern f32 func_0038CF00(void *, void *);
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038CEA8(void *);
extern f32 func_0038D0C8(f32);
extern void func_00382760(void *, f32, f32, f32);

/* from its matched twin func_L35_0037CAB8 (level 35) */
/* Picks an auto-aim target as seen from origin, updates yaw and pitch toward it and returns it,
   or 0. An enemy within 2.5 units in front of the hero wins at once if it is in line of sight;
   otherwise the nearest visible one in range and inside the aim cone is taken, and the current
   target (pvar +0x10) is preferred. Returns 0 at once if a wall separates the hero from origin. */
S_388080m *func_L20_00388080(S_388080m *moby, vu0_v4 *origin, f32 *yaw, f32 *pitch) {
    vu0_v4 pos;
    vu0_v4 eye_offset;
    vu0_v4 hero_eye;
    S_388080m *see_through[0x80];
    vu0_v4 target_pos;
    vu0_v4 aim_point;
    vu0_v4 delta;
    vu0_v4 vertical_part;
    f32 best_distance;
    void *pvars;
    S_388080m *found;
    S_388080m *candidate;
    S_388080m *blocker;
    S_388080r *record;
    s32 see_through_count;
    s32 i;
    s32 j;
    s32 k;
    s32 usable;
    f32 target_yaw;
    f32 target_pitch;
    f32 yaw_diff;
    f32 distance;
    f32 height_diff;
    f32 len;
    f32 aim_angle;
    f32 w;
    f32 radius_angle;
    vu0_v4 *origin_copy;
    u8 *h1;
    u8 *h2;
    u8 *h3;
    u8 *h4;
    u8 *h5;

    origin_copy = &pos;
    h1 = D_001A4BE0;
    *origin_copy = *origin;
    best_distance = D_L20_001DDAC4;
    pvars = moby->pvars;
    found = 0;
    func_0038CE20(&eye_offset, &(*(S_388080m **)(h1 + 0x25C0))->up, 0.5f);
    vec_add_ba(&hero_eye, &(*(S_388080m **)(h1 + 0x25C0))->pos, &eye_offset);
    if (func_003D3CB0(&hero_eye, origin_copy, 6, *(S_388080m **)(h1 + 0x25C0), 0) != 0) {
        *origin_copy = D_L20_001E9BE0[0];
        return 0;
    }
    see_through_count = 0;
    for (i = 0; (candidate = D_L20_0021DA20[i]) != 0; i++) {
        vu0_v4 *hit = D_L20_001E9BE0;

        if (candidate->state == 0xFE) {
            continue;
        }
        if (candidate->state == 0xFD) {
            continue;
        }
        if (candidate->class_id == 0x1BC3 || candidate->class_id == 0x189B || candidate->class_id == 0x1D3E || candidate->class_id == 0x1A90) {
            continue;
        }
        target_pos = candidate->pos;
        record = func_00382348(candidate);
        if (record == 0 || record->xE == 3) {
            continue;
        }
        func_0038CE20(&aim_point, &candidate->up, record->aim_height);
        vec_add_ab(&target_pos, &target_pos, &aim_point);
        if (candidate == 0 || candidate->class_data == 0 || candidate->class_data->x46 != 5) {
            continue;
        }
        usable = 0;
        target_yaw = func_0038D160(target_pos.x - origin_copy->x, target_pos.y - origin_copy->y);
        target_pitch = func_0038D160(func_0038CF38(origin_copy, &target_pos), target_pos.z - origin_copy->z);
        yaw_diff = func_0038DBA0(*yaw, target_yaw);
        distance = func_0038CF00(origin_copy, &target_pos);
        if (D_L20_001D673C != 0 || (h2 = D_001A4BE0, *(s16 *)(h2 + 0x368) != 0) || D_L20_001D6740 != 0) {
            if (distance < 2.5f) {
                h3 = D_001A4BE0;
                vec_sub_ab(&delta, &candidate->pos, &(*(S_388080m **)(h3 + 0x25C0))->pos);
                height_diff = func_0038CE68(&delta, &(*(S_388080m **)(h3 + 0x25C0))->up);
                if (__builtin_fabsf(height_diff) < 2.0f) {
                    func_0038CE20(&vertical_part, &(*(S_388080m **)(h3 + 0x25C0))->up, height_diff);
                    vec_sub_ab(&delta, &delta, &vertical_part);
                    w = func_0038CE68(&delta, &(*(S_388080m **)(h3 + 0x25C0))->forward);
                    len = func_0038CEA8(&delta);
                    if (len != 0.0f) {
                        if (1.5707964f - func_0038D0C8(w / len) < 1.0471976f) {
                            usable = 1;
                        }
                    }
                }
            }
        } else {
            if (distance < 2.5f) {
                if (func_0038DBA0((*(S_388080m **)(h2 + 0x25C0))->yaw,
                                  func_0038D160(candidate->pos.x - *(f32 *)(h2 + 0x80),
                                                candidate->pos.y - *(f32 *)(h2 + 0x84))) < 1.0471976f) {
                    if (__builtin_fabsf(origin_copy->z - target_pos.z) < 2.0f) {
                        usable = 1;
                    }
                }
            }
        }
        if (usable != 0 && (h4 = D_001A4BE0, func_003D3CB0(origin_copy, &target_pos, 6, *(S_388080m **)(h4 + 0x25C0), 0) == 0)) {
            *pitch = -target_pitch;
            found = candidate;
            *yaw = target_yaw;
            break;
        }
        if (best_distance < distance && candidate != ((S_388080m **)pvars)[4]) {
            continue;
        }
        if (D_L20_001DDAC4 < distance) {
            continue;
        }
        h5 = D_001A4BE0;
        func_00382760(&aim_point, distance, *yaw, *pitch + *(f32 *)(h5 + 0x344) * 0.5f);
        vec_add_ab(&aim_point, &aim_point, origin_copy);
        aim_angle = func_0038D0C8(func_0038CF00(&aim_point, &target_pos) / (distance + distance));
        aim_angle = aim_angle + aim_angle;
        if (D_L20_001DDAC0 * 0.017453292f < aim_angle) {
            record = func_00382348(candidate);
            if (record != 0) {
                w = record->radius;
                w *= 0.125f;
                radius_angle = func_0038D0C8(w / distance);
                if (w < distance) {
                    aim_angle -= radius_angle;
                    if (aim_angle < 0.0f) {
                        aim_angle = 0.0f;
                    }
                }
            }
        }
        if (!(aim_angle < D_L20_001DDAC0 * 0.017453292f)) {
            continue;
        }
        usable = 1;
        delta = *origin_copy;
        j = 0;
        while (func_003D3CB0(&delta, &target_pos, 6, moby, 0) != 0 && ++j < 7) {
            blocker = D_L20_001E9BD8[0];
            if (blocker != 0) {
                if (blocker->class_id == 0x1BC3 || blocker->class_id == 0x189B || blocker->class_id == 0x1D3E) {
                    see_through[see_through_count++] = blocker;
                    blocker->collision = 0;
                    if (see_through_count >= 0x80) {
                        break;
                    }
                    delta = *hit;
                    continue;
                }
                if (blocker == candidate) {
                    break;
                }
            }
            usable = 0;
            break;
        }
        if (usable != 0) {
            *pitch = -target_pitch;
            best_distance = distance;
            if (yaw_diff < 0.17453292f) {
                *yaw = target_yaw;
            }
            found = candidate;
            if (candidate == ((S_388080m **)pvars)[4]) {
                return found;
            }
        }
    }
    /* Give back the collision taken from see-through mobys; the early return for the current
       target skips this. */
    for (k = 0; k < see_through_count; k++) {
        see_through[k]->collision = see_through[k]->class_data->x10;
    }
    return found;
}
/* localdecomp:end func_L20_00388080 */
