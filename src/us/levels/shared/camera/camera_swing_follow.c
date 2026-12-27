#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/shared_camera_records.h"
#include "common.h"
#include "vu0.h"
#include "structs/moby.h"

/* localdecomp:start func_L01_003EA2F0 */
extern u8 camera_transform_us[];
extern u16 *moby_groups_us[];
extern u8 *moby_array_base_veldin_us;
extern s32 level_current_veldin;
extern f32 approach_float_us(void *, f32, f32);
extern f32 camera_angle_spring_us(f32, f32, f32 *, f32, f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 vec3_dot_us(void *, void *);
extern f32 vec_length_us(void *);
extern f32 fast_atan2_us(f32, f32);
extern void vec_set_length_us(void *, void *, f32);
extern s32 timer_tick_short_us(void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x44];
    /* 0x44 */ u8 *unk_44;
    /* 0x48 */ u8 pad_48[0xB0];
    /* 0xF8 */ f32 unk_F8;
} CameraSwingFollowData;

typedef struct {
    /* 0x00 */ u8 pad_00[0x50];
    /* 0x50 */ u8 *unk_50;
    /* 0x54 */ u8 pad_54[0x1C];
    /* 0x70 */ u8 *unk_70;
} CameraSwingFollowEnt;

typedef struct {
    /* 0x00 */ u8 pad_00[0xF8];
    /* 0xF8 */ f32 unk_F8;
} CameraSwingFollowDataUnk44;

typedef struct {
    /* 0x00 */ u8 pad_00[0x70];
    /* 0x70 */ u8 *unk_70;
} CameraSwingFollowEntUnk50;





/* Places the swing and grapple camera. While swinging (hero state 43) it turns the yaw towards
   the next swing target in the anchor's moby group (in some levels only), otherwise along the
   hero's facing; then it puts the camera behind the hero at the follow distance and height. */
void camera_swing_follow_us(struct CameraSwingRecord *o)
{
    vu0_v4 v0;
    vu0_v4 v10;
    vu0_v4 v20;
    vu0_v4 v30;
    u8 *p;
    struct CameraSwingFollowRecord *q;
    u8 *ent;
    struct CameraSwingFollowHeroData *e;
    f32 *ang;
    f32 *pa;
    struct CameraSwingFollowRecord2 *tgt;
    struct CameraSwingFollowRecord2 *t0;
    u8 *best;
    struct Moby *mob;
    u16 *l;
    f32 d;
    f32 lim;
    f32 dist;
    f32 h;
    f32 bd;
    f32 dot;
    f32 x;

    p = o->unk_70;
    ent = camera_transform_us + o->player * 0x460;
    q = p + 0x40;
    e = ent + 0x150;
    pa = (f32 *)(p + 0xA0);
    ang = (f32 *)(p + 0xB8);
    t0 = e->anchor;
    if (t0 != 0 && e->unk_100 == 0x2B) {
        d = t0->unk_10.z - e->unk_40.z;
        lim = e->lim;
        if (lim < d) {
            d = e->lim;
        } else if (d < 0.0f) {
            d = 0.0f;
        }
        d /= e->lim;
        h = d + d;
        dist = d + 3.65f;
    } else {
        dist = 4.64f;
        h = 2.0f;
    }
    approach_float_us(((CameraSwingFollowEntUnk50 *)((CameraSwingFollowEnt *)ent)->unk_50)->unk_70 + 0xA0, dist, 0.13333334f);
    approach_float_us(((CameraSwingFollowEntUnk50 *)((CameraSwingFollowEnt *)ent)->unk_50)->unk_70 + 0xB0, h, 0.0666666701f);
    approach_float_us(((CameraSwingFollowEntUnk50 *)((CameraSwingFollowEnt *)ent)->unk_50)->unk_70 + 0x8C, h - 0.5f, 0.13333334f);
    if (e->unk_100 == 0x2B) {
        if ((level_current_veldin != 0xE && level_current_veldin != 7 && level_current_veldin != 9)
            || ((tgt = e->anchor) != 0 && tgt->moby_group_index == 0xFF)) {
            *ang = camera_angle_spring_us(*ang, e->angle, ang + 1, 0.00125f, 0.175f, 0.0f);
        } else {
            best = 0;
            bd = 1000.0f;
            l = moby_groups_us[tgt->moby_group_index];
            if (l != 0) {
                do {
                    mob = (struct Moby *)(moby_array_base_veldin_us + ((*l & 0x7FFF) << 8));
                    if (mob != tgt) {
                        if (mob->oclass == 0x323 || mob->oclass == 0x2F6 || mob->oclass == 0x19C4) {
                            vec_sub_ab(&v10, &mob->position, &tgt->unk_10);
                            vec_set_length_us(&v20, &v10, 1.0f);
                            v30.x = fast_cos_us(e->angle);
                            v30.y = fast_sin_us(e->angle);
                            v30.z = 0.0f;
                            dot = vec3_dot_us(&v20, &v30);
                            if (0.0f < dot) {
                                x = vec_length_us(&v10) - dot * 10.0f;
                                if (x < bd) {
                                    best = (u8 *)mob;
                                    bd = x;
                                }
                            }
                        }
                    }
                } while (*(s16 *)l++ >= 0);
            }
            if (best != 0) {
                vec_sub_ab(&v10, best + 0x10, &tgt->unk_10);
                *ang = camera_angle_spring_us(*ang, fast_atan2_us(v10.x, v10.y), ang + 1, 0.00125f, 0.175f, 0.0f);
            } else if (q->unk_40 == 1) {
                *ang = camera_angle_spring_us(*ang, ((CameraSwingFollowDataUnk44 *)((CameraSwingFollowData *)q)->unk_44)->unk_F8, ang + 1, 0.00125f, 0.175f, 0.0f);
            } else {
                *ang = camera_angle_spring_us(*ang, e->angle, ang + 1, 0.00125f, 0.175f, 0.0f);
            }
        }
    } else if (e->unk_100 == 0x24) {
        if (q->unk_40 == 1) {
            *ang = camera_angle_spring_us(*ang, ((CameraSwingFollowDataUnk44 *)((CameraSwingFollowData *)q)->unk_44)->unk_F8, ang + 1, 0.00125f, 0.175f, 0.0f);
        } else {
            *ang = camera_angle_spring_us(*ang, e->angle, ang + 1, 0.00125f, 0.175f, 0.0f);
        }
    }
    q->unk_30.x = fast_cos_us(*ang);
    q->unk_30.y = fast_sin_us(*ang);
    *(s32 *)&q->unk_30.z = 0;
    q->unk_30.w = q->unk_30.z;
    vec_set_length_us(&v0, &q->unk_30, -*pa);
    v0.z = v0.z + pa[4];
    vec_add_ba(&v0, &v0, &e->unk_40);
    /* BUG: both branches do the same. */
    if (timer_tick_short_us(p + 0x1E) != 0) {
        o->position = v0;
    } else {
        o->position = v0;
    }
}
/* localdecomp:end func_L01_003EA2F0 */
