#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* declared by functions of L39_0056B080.c, which this file was cut from */
typedef struct {
    u8 pad0[0x100];
    f32 f100;
    f32 f104;
    u8 pad108[0x1A0 - 0x108];
    s32 w1A0;
} CameraPadInput;
typedef struct {
    u8 pad0[0x40];
    u8 pos[0x10];
    u8 pad50[0xF0 - 0x50];
    u8 *wF0;
    s32 wF4;
    s32 wF8;
    s32 wFC;
    s32 w100;
    s32 w104;
    u8 pad108[0x11C - 0x108];
    s32 w11C;
    u8 pad120[0x126 - 0x120];
    s16 h126;
    u8 pad128[0x12C - 0x128];
    u8 b12C;
    u8 pad12D[0x133 - 0x12D];
    u8 b133;
    CameraPadInput *p134;
    u8 pad138[0x144 - 0x138];
    s32 w144;
    f32 f148;
    u8 pad14C[0x2B0 - 0x14C];
} MpCameraHeroState;
typedef struct {
    u8 pad0[0x108];
    f32 f108[6];
    u8 pad120[0x144 - 0x120];
    struct {
        u8 *w144;
        s32 w148;
    } s144;
    u8 pad14C[4];
    MpCameraHeroState st;
    void (*fn400)(s32);
    u8 pad404[0x460 - 0x404];
} Ent_0056B080;
extern Ent_0056B080 mp_game_cameras[];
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

/* Builds the camera's position and axes for a player. With flag set it first places the camera
   behind the hero, pulled in front of any wall between. */
void camera_place_behind_hero_mp(s32 player, s32 snap) {
    Ent_0056B080 *ent = &mp_game_cameras[player];
    u8 *H = (u8 *)&ent->st;
    u8 *P = *(u8 **)((u8 *)ent + 0x50);
    u8 *st = *(u8 **)(P + 0x70);
    u8 *e = st + 0x180;
    u8 *sb = st + 0x60;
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
        v50.x = -*(f32 *)(e + 0x2C);
        v50.y = 0.0f;
        v50.z = *(f32 *)(e + 0x30);
        v50.w = 0.0f;
        copy_matrix_rows3(m60, H);
        vec_rotate_by_matrix(&v40, &v50, *(u8 **)(sb + 0xE0) + 0xC0);
        vec_add_ba(P + 0x30, sb, &v40);
        vec_scale(&v10, *(u8 **)(sb + 0xE0) + 0xE0, *(f32 *)(sb + 0xD0));
        vec_add_ab(&v30, sb, &v10);
        if (coll_line(&v30, P + 0x30, camera_line_coll_flags_mp[player], *(s32 *)(H + 0xF0), 0) != 0) {
            vec_sub_ba(&v90, &coll_hit_point_mp, &v30);
            wall_distance = vec_length(&v90);
            if (wall_distance <= 2.5f) {
                vB0.x = *(f32 *)(e + 0x2C);
                vB0.y = 0.0f;
                vB0.z = *(f32 *)(e + 0x30);
                vB0.w = 0.0f;
                copy_matrix_rows3(mC0, H);
                vec_rotate_by_matrix(&vA0, &vB0, *(u8 **)(sb + 0xE0) + 0xC0);
                vec_add_ba(P + 0x30, sb, &vA0);
                vec_scale(&v10, *(u8 **)(sb + 0xE0) + 0xE0, *(f32 *)(sb + 0xD0));
                vec_add_ab(&v30, sb, &v10);
                if (coll_line(&v30, P + 0x30, camera_line_coll_flags_mp[player], *(s32 *)(H + 0xF0), 0) != 0) {
                    vec_sub_ba(&vF0, &coll_hit_point_mp, &v30);
                    len2 = vec_length(&vF0);
                    if (len2 == 0.0f) {
                        *(vu0_q *)(P + 0x30) = *(vu0_q *)&v30;
                    } else {
                        vec_scale(&vF0, &vF0, (len2 - 0.5f) / len2);
                        vec_add_ab(P + 0x30, &v30, &vF0);
                    }
                }
            } else {
                vec_scale(&v90, &v90, (wall_distance - 0.5f) / wall_distance);
                vec_add_ab(P + 0x30, &v30, &v90);
            }
        }
    }
    {
        f32 *a = (f32 *)(P + 0x30);
        f32 *b = (f32 *)(P + 0x64);
        b[0] = a[0];
        b[1] = a[1];
        b[2] = a[2];
    }
    *(vu0_q *)&v00 = *(vu0_q *)((u8 *)ent + 0x90);
    vec_set_length(&v10, &v00, *(f32 *)(sb + 0xD0));
    vec_add_ab(&v30, &v10, sb);
    vec_sub_ba(&v20, &v30, P + 0x30);
    vec_set_length(P, &v20, 1.0f);
    *(vu0_q *)(P + 0x20) = *(vu0_q *)&v00;
    vec3_cross(P + 0x10, P, P + 0x20);
    vec_set_length(P + 0x10, P + 0x10, 1.0f);
    vec3_cross(P + 0x20, P + 0x10, P);
    *(vu0_q *)(P + 0x40) = *(vu0_q *)P;
}
/* localdecomp:end func_L39_0056B940 */
