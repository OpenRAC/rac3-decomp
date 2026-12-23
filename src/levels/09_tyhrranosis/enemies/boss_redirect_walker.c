#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_09.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

/* declared by functions of L09_003BD360.c, which this file was cut from */
extern u8 *map_path_table[];

/* localdecomp:start func_L09_003BDB90 */
typedef struct {
    s8 b[8];
} BossRouteEntry;

typedef struct {
    s8 n0[4];
    u8 f0[4];
    s8 n1[4];
    u8 f1[4];
} BossPathLinks;

typedef struct {
    s32 n;
    s32 pad[3];
    vu0_v4 p[1];
} BossRoutePath;

extern u8 hero_position[];
__asm__(".extern D_001A4C60, 16");
extern f32 vec_distance_xy(void *, void *);
extern f32 vec3_dot(void *, void *);
extern void route_seed_open_list(u8 *, BossRouteEntry *, BossRouteEntry *, s32 *, s32, BossPathLinks *, s32 *, void *);
extern void walker_set_path(void *, void *, s32, s32);

/* Turns the boss's walker towards the hero mid-route: searches from its position and either
   crosses to the linked path at a path end or walks the current path in the direction of the
   first search entry. */
void boss_redirect_walker(u8 *boss, s32 *path_ids, s32 path_count, BossPathLinks *links) {
    BossRouteEntry goal;
    BossRouteEntry open[10];
    vu0_v4 v;
    s32 next_id;
    u8 *pvars = *(u8 **)(boss + 0x68);
    BossRoutePath *path;
    s32 point;

    next_id = 0;
    route_seed_open_list(boss, &goal, open, path_ids, path_count, links, &next_id, hero_position);
    path = (BossRoutePath *)map_path_table[path_ids[goal.b[0]]];
    point = *(s16 *)(pvars + 0x25A);
    if ((point == 0 || point == path->n - 1) &&
        vec_distance_xy(boss + 0x10, &path->p[point]) <= *(f32 *)(pvars + 0x1C4)) {
        s8 *nb;
        u8 *fb;
        s32 k;
        s32 i;
        s32 j;
        s32 fl;
        s32 n;
        s32 c;
        s8 e;

        vec_sub_ba(&v, &path->p[open[0].b[3]], boss + 0x10);
        v.z = 0.0f;
        k = vec3_dot(boss + 0xC0, &v) < 0.0f;
        e = open[k].b[3];
        j = -1;
        c = open[k ^ 1].b[3] > e;
        nb = c ? links[goal.b[0]].n0 : links[goal.b[0]].n1;
        if (c) {
            fb = links[goal.b[0]].f0;
        } else {
            fb = links[goal.b[0]].f1;
        }
        for (i = 0; i < 4; i++) {
            if (nb[i] == goal.b[0]) {
                j = i + 2 > 3 ? i - 2 : i + 2;
                fl = fb[i + 2 > 3 ? i - 2 : i + 2] != 0;
                break;
            }
        }
        n = nb[j];
        if (n == -1) {
            return;
        }
        path = (BossRoutePath *)map_path_table[path_ids[n]];
        walker_set_path(boss, path, fl ? path->n - 1 : 0, fl ? 0 : path->n - 1);
    } else {
        vec_sub_ba(&v, &((BossRoutePath *)map_path_table[path_ids[goal.b[0]]])->p[open[0].b[3]], boss + 0x10);
        v.z = 0.0f;
        if (vec3_dot(boss + 0xC0, &v) > 0.0f) {
            BossRoutePath *q = (BossRoutePath *)map_path_table[path_ids[goal.b[0]]];
            s32 m;
            if (open[0].b[3] < open[1].b[3]) {
                m = 0;
            } else {
                m = q->n - 1;
            }
            walker_set_path(boss, q, m, *(s16 *)(pvars + 0x258));
        } else {
            BossRoutePath *q = (BossRoutePath *)map_path_table[path_ids[goal.b[0]]];
            s32 m;
            if (open[1].b[3] < open[0].b[3]) {
                m = 0;
            } else {
                m = q->n - 1;
            }
            walker_set_path(boss, q, m, *(s16 *)(pvars + 0x258));
        }
    }
}
/* localdecomp:end func_L09_003BDB90 */

/* localdecomp:start func_L09_003BDED0 */
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 fast_atan2(f32, f32);
extern void moby_point_position(void *, s32, void *);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern s32 ball_damage(f32, void *, s32, void *, void *);

/* Damages what is around ten of the boss's joints, pushing outwards, and a larger sphere just
   ahead of it. */
void boss_stomp_damage(u8 *boss) {
    vu0_v4 position;
    vu0_v4 offset;
    vu0_v4 damage_info[6];
    u8 *pvars;
    s32 i;
    s32 j;
    f32 angle;

    pvars = *(u8 **)(boss + 0x68);
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 5; j++) {
            moby_point_position(boss, i * 5 + 0x28 + j, &position);
            angle = fast_atan2(position.x - *(f32 *)(boss + 0x10), position.y - *(f32 *)(boss + 0x14));
            offset.x = fast_cos(angle) * 3.0f;
            angle = fast_atan2(position.x - *(f32 *)(boss + 0x10), position.y - *(f32 *)(boss + 0x14));
            offset.y = fast_sin(angle) * 3.0f;
            offset.z = 0.5f;
            offset.w = 5627.9248f;
            damage_info_fill(damage_info, boss, 0x10001, (f32)pvars[0x44], &offset);
            ball_damage(1.5f - (f32)j * 0.2f, &position, 0, boss, damage_info);
        }
    }
    position = *(vu0_v4 *)(boss + 0x10);
    offset.x = fast_cos(*(f32 *)(boss + 0xF8)) * 1.3f;
    offset.y = fast_sin(*(f32 *)(boss + 0xF8)) * 1.3f;
    offset.z = 1.5f;
    vec_add_ab(&position, &position, &offset);
    damage_info[0].x = fast_cos(*(f32 *)(boss + 0xF8)) * 3.0f;
    damage_info[0].y = fast_sin(*(f32 *)(boss + 0xF8)) * 3.0f;
    damage_info[0].z = 0.5f;
    damage_info[0].w = 5627.9248f;
    damage_info_fill(&damage_info[3], boss, 0x10001, (f32)pvars[0x44], damage_info);
    ball_damage(3.0f, &position, 0, boss, &damage_info[3]);
}
/* localdecomp:end func_L09_003BDED0 */

/* localdecomp:start func_L09_003BE168 */
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void damage_info_fill_unpushed(void *, void *, s32, f32);
extern s32 ball_damage(f32, void *, s32, void *, void *);

/* Damages whatever is in a radius 3 sphere 2 units ahead of the boss, without a push. */
void boss_front_damage(u8 *boss) {
    vu0_v4 position;
    vu0_v4 offset;
    vu0_v4 damage_info[3];
    u8 *pvars;

    position = *(vu0_v4 *)(boss + 0x10);
    pvars = *(u8 **)(boss + 0x68);
    offset.x = fast_cos(*(f32 *)(boss + 0xF8)) * 2.0f;
    offset.y = fast_sin(*(f32 *)(boss + 0xF8)) * 2.0f;
    offset.z = 1.5f;
    vec_add_ab(&position, &position, &offset);
    damage_info_fill_unpushed(damage_info, boss, 0x10001, (f32)pvars[0x44]);
    ball_damage(3.0f, &position, 0, boss, damage_info);
}
/* localdecomp:end func_L09_003BE168 */
