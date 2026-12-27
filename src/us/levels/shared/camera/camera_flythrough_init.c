#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/shared_camera_records.h"
#include "vu0.h"
#include "structs/globals_camera.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_ui.h"
#include "structs/camera_types.h"

/*
 * NTSC-U version of `camera_flythrough_init` in src/levels/shared/camera/camera_scripted_init.c:
 * camera-path measuring init: the three path loops are written as the retail compiles them (i << 4
 * byte offsets keep `path` the first addu operand, no `if (n > 0)` wrapper: the for pre-test is
 * the only test, p->a60[cnt] and p->a80[cnt] let gcc reduce only the a60 pointer, one store of t
 * in the h3A arm keeps q in $s4).
 */

/* localdecomp:start func_L01_003EAF20 */
typedef struct {
    u8 pad0[0x20];
    s32 path_index;
    s32 path_index2;
    u8 pad28[0x38 - 0x28];
    u8 unk_38;
    u8 pad39;
    s16 duration;
    f32 unk_3C;
    u8 pad40[1];
    u8 unk_41;
    u8 pad42[2];
    u8 unk_44;
    u8 pad45;
    s16 unk_46;
    s32 unk_48;
    u8 pad4C[0x60 - 0x4C];
    f32 fov_keys[8];
    s32 fov_key_points[8];
} CameraFlythroughRecord;
typedef struct {
    vu0_v4 unk_00;
    vu0_v4 unk_10;
    vu0_v4 unk_20;
    vu0_v4 position;
    u8 pad_40[0x30];
    u8 *unk_70;
    u8 pad74[0x84 - 0x74];
    s16 unk_84;
    u8 pad86[0x94 - 0x86];
    s32 camera_transform_index;
} CameraFlythroughCamera;

extern char *D_L01_001DF884;
extern struct MapPathTable *map_path_table_veldin_us[];
extern struct CameraTransform camera_transform_us[];
extern struct FogFlashViewSettings fog_flash_view_settings_us;
extern u8 D_L01_001D667B_003EAF20;
extern f32 fast_atan2_us(f32, f32);
extern f32 vec_distance_us(void *, void *);
extern void hero_change_state_us(s32, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ f32 unk_30;
} CameraFlythroughInitData;

typedef struct {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ void *unk_1C;
} CameraFlythroughInitDataEntry;

typedef struct {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ f32 unk_1C;
} CameraFlythroughInitPath;

typedef struct {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ f32 unk_1C;
} CameraFlythroughInitPath2;





/* Probably initialises a camera path: measures the segment lengths of two paths, totals them,
 * clears the camera state vectors, copies the entity's matrix and changes hero state 0x74 unless a
 * flag is set. */
void camera_flythrough_init_us(CameraFlythroughCamera *obj)
{
    CameraFlythroughRecord *p;
    CameraFlythroughMotion *q;
    struct MapPathTable *path;
    struct MapPathTable *path2;
    s32 i;
    s32 j;
    s32 k;
    s32 cnt;
    u16 t;
    u16 x;
    s32 v;
    f32 d;
    f32 f;
    CameraFlythroughInitData *b;

    p = ((CameraFlythroughInitDataEntry *)D_L01_001DF884)[obj->unk_84].unk_1C;
    p->unk_38 = 1;
    q = (CameraFlythroughMotion *)(obj->unk_70 + 0x40);
    q->unk_00 = 0;
    q->unk_04 = 0;
    q->unk_08 = 0;
    q->unk_0C = 0;
    q->unk_10 = 0;
    q->unk_14 = 0;
    if (p->unk_48 != 0 || p->unk_46 != -1) {
        x = p->unk_46;
        if (p->unk_46 == -1 || p->unk_48 < p->unk_46) {
            t = p->unk_48;
        } else {
            t = x;
        }
        q->unk_16 = t;
    } else {
        t = p->duration;
        q->unk_16 = t;
    }
    b = obj->unk_70 + 0x58;
    for (j = 0; j < 8; j++) {
        p->fov_keys[j] = 0;
        p->fov_key_points[j] = -1;
    }
    cnt = 0;
    f = fast_atan2_us(1.0f, fog_flash_view_settings_us.unk_B0);
    b->unk_30 = f + f;
    if (p->unk_44 == 0) {
        if (p->path_index >= 0) {
            path = map_path_table_veldin_us[p->path_index];
            for (i = 0; i < path->count; i++) {
                f = ((CameraFlythroughInitPath *)((u8 *)path + (i << 4)))->unk_1C;
                if (f > 0.0f) {
                    p->fov_keys[cnt] = f;
                    if (f > 180.0f) {
                        p->fov_keys[cnt] = b->unk_30 * 57.295776f;
                    }
                    p->fov_key_points[cnt] = i;
                    cnt++;
                }
                d = vec_distance_us(&((struct MapPathTablePts *)&path->pts)[i], &((struct MapPathTablePts *)&path->pts)[(i + 1) % path->count]);
                ((CameraFlythroughInitPath *)((u8 *)path + (i << 4)))->unk_1C = d;
                if (i < path->count - 1) {
                    q->unk_08 += d;
                }
            }
        }
        D_L01_001D667B_003EAF20 = 1;
    }
    v = p->duration;
    if (v > 0) {
        p->unk_3C = q->unk_08 / (f32)v * 60.0f;
    }
    if (p->path_index2 >= 0) {
        path2 = map_path_table_veldin_us[p->path_index2];
        for (k = 0; k < path2->count; k++) {
            d = vec_distance_us(&((struct MapPathTablePts *)&path2->pts)[k], &((struct MapPathTablePts *)&path2->pts)[(k + 1) % path2->count]);
            ((CameraFlythroughInitPath2 *)((u8 *)path2 + (k << 4)))->unk_1C = d;
            if (k < path2->count - 1) {
                q->unk_0C += d;
            }
        }
    }
    {
        struct ClassL01_003eaf20Record *s = obj->unk_70;

        qzero(&s->unk_10);
        s->unk_00 = 0.03f;
        s->unk_04 = 0.2f;
    }
    {
        struct ClassL01_003eaf20Record *s = obj->unk_70;

        qzero(&s->unk_30);
        s->unk_24 = 0.2f;
        s->unk_20 = 0.03f;
    }
    {
        struct CameraTransform *e = &camera_transform_us[obj->camera_transform_index];

        *(vu0_q *)&obj->position = e->unk_54->position;
        *(vu0_q *)&obj->unk_00 = *(vu0_q *)&e->unk_54->pos;
        *(vu0_q *)&obj->unk_10 = e->unk_54->unk_10;
        *(vu0_q *)&obj->unk_20 = e->unk_54->unk_20;
    }
    if (p->unk_41 == 0) {
        hero_change_state_us(0x74, 1);
    }
    p->unk_44 = 1;
}
/* localdecomp:end func_L01_003EAF20 */
