#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/shared_camera_records.h"
#include "structs/shared_hero_records.h"
#include "structs/shared_ui_records.h"
#include "structs/camera_types.h"

extern CameraPlaceBehindHeroView mp_game_cameras[];
extern s32 camera_line_coll_flags_mp[] __attribute__((section(".sdata")));

/* localdecomp:start func_L39_0056B940 */
#include "vu0.h"
extern void copy_matrix_rows3(void *, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec_scale(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, s32, s32);
extern f32 vec_length(void *);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern vu0_v4 coll_hit_point_mp;

typedef struct {
    /* 0x00 */ u8 pad_00[0x50];
    /* 0x50 */ u8 *unk_50;
    /* 0x54 */ u8 pad_54[0x3C];
    /* 0x90 */ vu0_q unk_90;
} CameraPlaceBehindHeroMpEnt;


/* Builds the camera's position and axes for a player. With flag set it first places the camera
   behind the hero, pulled in front of any wall between. */
void camera_place_behind_hero_mp(s32 player, s32 snap) {
    CameraPlaceBehindHeroView *ent = &mp_game_cameras[player];
    struct HeroHandItemRestoreSaved *H = &ent->st;
    struct CameraPlaceBehindRecord *P = ((CameraPlaceBehindHeroMpEnt *)ent)->unk_50;
    u8 *st = P->unk_70;
    struct CameraPlaceBehindHeroRecord *e = st + 0x180;
    struct LevelUpEffectHeroPickupPoint *sb = st + 0x60;
    vu0_v4 v00;
    vu0_v4 v10;
    vu0_v4 v20;
    vu0_v4 v30;
    vu0_v4 v40;
    vu0_v4 v50;
    f32 m60[12];
    vu0_v4 v90;
    vu0_v4 vA0;
    vu0_v4 vB0;
    f32 mC0[12];
    vu0_v4 vF0;
    f32 wall_distance;
    f32 len2;

    if (snap != 0) {
        v50.x = -e->unk_2C;
        v50.y = 0.0f;
        v50.z = e->unk_30;
        v50.w = 0.0f;
        copy_matrix_rows3(m60, H);
        vec_rotate_by_matrix(&v40, &v50, ((u8 *)sb->unk_E0) + 0xC0);
        vec_add_ba(&P->unk_30, sb, &v40);
        vec_scale(&v10, ((u8 *)sb->unk_E0) + 0xE0, sb->unk_D0);
        vec_add_ab(&v30, sb, &v10);
        if (coll_line(&v30, &P->unk_30, camera_line_coll_flags_mp[player], H->unk_F0, 0) != 0) {
            vec_sub_ba(&v90, &coll_hit_point_mp, &v30);
            wall_distance = vec_length(&v90);
            if (wall_distance <= 2.5f) {
                vB0.x = e->unk_2C;
                vB0.y = 0.0f;
                vB0.z = e->unk_30;
                vB0.w = 0.0f;
                copy_matrix_rows3(mC0, H);
                vec_rotate_by_matrix(&vA0, &vB0, ((u8 *)sb->unk_E0) + 0xC0);
                vec_add_ba(&P->unk_30, sb, &vA0);
                vec_scale(&v10, ((u8 *)sb->unk_E0) + 0xE0, sb->unk_D0);
                vec_add_ab(&v30, sb, &v10);
                if (coll_line(&v30, &P->unk_30, camera_line_coll_flags_mp[player], H->unk_F0, 0) != 0) {
                    vec_sub_ba(&vF0, &coll_hit_point_mp, &v30);
                    len2 = vec_length(&vF0);
                    if (len2 == 0.0f) {
                        P->unk_30 = v30;
                    } else {
                        vec_scale(&vF0, &vF0, (len2 - 0.5f) / len2);
                        vec_add_ab(&P->unk_30, &v30, &vF0);
                    }
                }
            } else {
                vec_scale(&v90, &v90, (wall_distance - 0.5f) / wall_distance);
                vec_add_ab(&P->unk_30, &v30, &v90);
            }
        }
    }
    {
        f32 *a = &P->unk_30.x;
        f32 *b = (f32 *)&P->unk_50[20];
        b[0] = a[0];
        b[1] = a[1];
        b[2] = a[2];
    }
    *(vu0_q *)&v00 = ((CameraPlaceBehindHeroMpEnt *)ent)->unk_90;
    vec_set_length(&v10, &v00, sb->unk_D0);
    vec_add_ab(&v30, &v10, sb);
    vec_sub_ba(&v20, &v30, &P->unk_30);
    vec_set_length(P, &v20, 1.0f);
    P->unk_20 = v00;
    vec3_cross(&P->unk_10, P, &P->unk_20);
    vec_set_length(&P->unk_10, &P->unk_10, 1.0f);
    vec3_cross(&P->unk_20, &P->unk_10, P);
    P->unk_40 = P->unk_00;
}
/* localdecomp:end func_L39_0056B940 */
