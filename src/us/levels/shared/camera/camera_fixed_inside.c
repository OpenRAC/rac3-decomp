#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/shared_camera_records.h"
#include "vu0.h"
#include "structs/globals_camera.h"
#include "structs/moby.h"


extern struct CameraTransform camera_transform_us[];
extern char * D_L01_001DF884 __attribute__((section(".sdata")));
extern char *D_L01_001DF884 __attribute__((section(".sdata")));
extern char *D_L01_001DF884;
extern s32 point_in_cylinder(void *, s32);
extern s32 point_in_sphere(void *, s32);
/* localdecomp:start func_L01_003EBE48 */
extern char *level_cuboids_l01_us;
extern f32 vec_distance_xy_us(void *, void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
} CameraFixedInsideRot;

typedef struct {
    /* 0x00 */ u8 pad_00[0x34];
    /* 0x34 */ f32 unk_34;
} CameraFixedInsideMove;


typedef struct {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ u8 *unk_1C;
} CameraFixedInsideDataEntry;


/*
 * Returns 1 when the owner's position lies inside the camera trigger's cuboid, cylinder or sphere
 * volume (point_in_cuboid, point_in_cylinder, point_in_sphere) and its movement and rotation are
 * nearly still, else 0.
 */
s32 camera_fixed_inside_us(struct CameraFixedTrackRecord *a) {
    u8 *owner = (u8 *)&camera_transform_us[a->player];
    struct CameraFixedInsideHeroData *st = owner + 0x150;
    struct CameraFixedInsideOwn *own = *(u8 **)&((struct Moby *)owner)->anim_layer;
    u8 *sub = own->follow_block;
    CameraFixedInsideMove *move = sub + 0x180;
    CameraFixedInsideRot *rot = sub + 0x1E0;
    struct CameraFixedInsideRecord *p;
    u32 mode;
    s32 r;

    p = ((CameraFixedInsideDataEntry *)D_L01_001DF884)[a->unk_84].unk_1C;
    if (own->class != 0) {
        goto out;
    }
    mode = st->unk_12B == 1 || st->unk_12B == 2;
    if (p->unk_4A && !mode) goto out;
    if (p->unk_48 && mode) goto out;
    if (p->unk_34) {
        if (__builtin_fabsf(move->unk_34) > 0.01f) goto out;
        if (__builtin_fabsf(rot->unk_08) > 0.01f) goto out;
    }
    if ((u32)(st->unk_100 - 0x66) >= 2 && st->unk_110 > 0.0166666675f) {
    out:
        return 0;
    }
    {
        if (p->cuboid_index >= 0) {
            if (st->unk_100 == 0x66 && vec_distance_xy_us(&st->point,level_cuboids_l01_us + p->cuboid_index * 128 + 0x30) < 3.0f) return 1;
            if (point_in_cuboid_us(&st->point,p->cuboid_index, 0)) return 1;
        }
        if (p->cuboid_index3 >= 0) {
            if (st->unk_100 == 0x66 && vec_distance_xy_us(&st->point,level_cuboids_l01_us + p->cuboid_index3 * 128 + 0x30) < 3.0f) return 1;
            if (point_in_cylinder(&st->point,p->cuboid_index3)) return 1;
        }
        if (p->cuboid_index2 >= 0) {
            if (st->unk_100 == 0x66 && vec_distance_xy_us(&st->point,level_cuboids_l01_us + p->cuboid_index2 * 128 + 0x30) < 3.0f) return 1;
            if (point_in_sphere(&st->point,p->cuboid_index2)) return 1;
        }
        r = 0;
        p->unk_26 = 1;
        return r;
    }
}
/* localdecomp:end func_L01_003EBE48 */
