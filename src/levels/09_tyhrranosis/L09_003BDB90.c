#include "common.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

/* declared by functions of L09_003BD360.c, which this file was cut from */
extern u8 *D_L09_0021E640[];

/* localdecomp:start func_L09_003BDB90 */
typedef struct {
    s8 b[8];
} S_003BDB90;

typedef struct {
    s8 n0[4];
    u8 f0[4];
    s8 n1[4];
    u8 f1[4];
} H_003BDB90;

typedef struct {
    s32 n;
    s32 pad[3];
    vu0_v4 p[1];
} P_003BDB90;

extern u8 D_001A4C60[];
__asm__(".extern D_001A4C60, 16");
extern f32 func_0038CF38(void *, void *);
extern f32 func_0038CE68(void *, void *);
extern void func_L09_003BC7F0(u8 *, S_003BDB90 *, S_003BDB90 *, s32 *, s32, H_003BDB90 *, s32 *, void *);
extern void func_L01_0045C150(void *, void *, s32, s32);

/* Turns the boss's walker towards the hero mid-route: searches from its position and either
   crosses to the linked path at a path end or walks the current path in the direction of the
   first search entry. */
void func_L09_003BDB90(u8 *boss, s32 *path_ids, s32 path_count, H_003BDB90 *links) {
    S_003BDB90 goal;
    S_003BDB90 open[10];
    vu0_v4 v;
    s32 next_id;
    u8 *pvars = *(u8 **)(boss + 0x68);
    P_003BDB90 *path;
    s32 point;

    next_id = 0;
    func_L09_003BC7F0(boss, &goal, open, path_ids, path_count, links, &next_id, D_001A4C60);
    path = (P_003BDB90 *)D_L09_0021E640[path_ids[goal.b[0]]];
    point = *(s16 *)(pvars + 0x25A);
    if ((point == 0 || point == path->n - 1) &&
        func_0038CF38(boss + 0x10, &path->p[point]) <= *(f32 *)(pvars + 0x1C4)) {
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
        k = func_0038CE68(boss + 0xC0, &v) < 0.0f;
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
        path = (P_003BDB90 *)D_L09_0021E640[path_ids[n]];
        func_L01_0045C150(boss, path, fl ? path->n - 1 : 0, fl ? 0 : path->n - 1);
    } else {
        vec_sub_ba(&v, &((P_003BDB90 *)D_L09_0021E640[path_ids[goal.b[0]]])->p[open[0].b[3]], boss + 0x10);
        v.z = 0.0f;
        if (func_0038CE68(boss + 0xC0, &v) > 0.0f) {
            P_003BDB90 *q = (P_003BDB90 *)D_L09_0021E640[path_ids[goal.b[0]]];
            s32 m;
            if (open[0].b[3] < open[1].b[3]) {
                m = 0;
            } else {
                m = q->n - 1;
            }
            func_L01_0045C150(boss, q, m, *(s16 *)(pvars + 0x258));
        } else {
            P_003BDB90 *q = (P_003BDB90 *)D_L09_0021E640[path_ids[goal.b[0]]];
            s32 m;
            if (open[1].b[3] < open[0].b[3]) {
                m = 0;
            } else {
                m = q->n - 1;
            }
            func_L01_0045C150(boss, q, m, *(s16 *)(pvars + 0x258));
        }
    }
}
/* localdecomp:end func_L09_003BDB90 */

/* localdecomp:start func_L09_003BDED0 */
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038D160(f32, f32);
extern void func_003C2F58(void *, s32, void *);
extern void func_L01_00446760(void *, void *, s32, f32, void *);
extern s32 func_003D4D00(f32, void *, s32, void *, void *);

/* Damages what is around ten of the boss's joints, pushing outwards, and a larger sphere just
   ahead of it. */
void func_L09_003BDED0(u8 *boss) {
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
            func_003C2F58(boss, i * 5 + 0x28 + j, &position);
            angle = func_0038D160(position.x - *(f32 *)(boss + 0x10), position.y - *(f32 *)(boss + 0x14));
            offset.x = func_0038D098(angle) * 3.0f;
            angle = func_0038D160(position.x - *(f32 *)(boss + 0x10), position.y - *(f32 *)(boss + 0x14));
            offset.y = func_0038D0B0(angle) * 3.0f;
            offset.z = 0.5f;
            offset.w = 5627.9248f;
            func_L01_00446760(damage_info, boss, 0x10001, (f32)pvars[0x44], &offset);
            func_003D4D00(1.5f - (f32)j * 0.2f, &position, 0, boss, damage_info);
        }
    }
    position = *(vu0_v4 *)(boss + 0x10);
    offset.x = func_0038D098(*(f32 *)(boss + 0xF8)) * 1.3f;
    offset.y = func_0038D0B0(*(f32 *)(boss + 0xF8)) * 1.3f;
    offset.z = 1.5f;
    vec_add_ab(&position, &position, &offset);
    damage_info[0].x = func_0038D098(*(f32 *)(boss + 0xF8)) * 3.0f;
    damage_info[0].y = func_0038D0B0(*(f32 *)(boss + 0xF8)) * 3.0f;
    damage_info[0].z = 0.5f;
    damage_info[0].w = 5627.9248f;
    func_L01_00446760(&damage_info[3], boss, 0x10001, (f32)pvars[0x44], damage_info);
    func_003D4D00(3.0f, &position, 0, boss, &damage_info[3]);
}
/* localdecomp:end func_L09_003BDED0 */

/* localdecomp:start func_L09_003BE168 */
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_L01_00446748(void *, void *, s32, f32);
extern s32 func_003D4D00(f32, void *, s32, void *, void *);

/* Damages whatever is in a radius 3 sphere 2 units ahead of the boss, without a push. */
void func_L09_003BE168(u8 *boss) {
    vu0_v4 position;
    vu0_v4 offset;
    vu0_v4 damage_info[3];
    u8 *pvars;

    position = *(vu0_v4 *)(boss + 0x10);
    pvars = *(u8 **)(boss + 0x68);
    offset.x = func_0038D098(*(f32 *)(boss + 0xF8)) * 2.0f;
    offset.y = func_0038D0B0(*(f32 *)(boss + 0xF8)) * 2.0f;
    offset.z = 1.5f;
    vec_add_ab(&position, &position, &offset);
    func_L01_00446748(damage_info, boss, 0x10001, (f32)pvars[0x44]);
    func_003D4D00(3.0f, &position, 0, boss, damage_info);
}
/* localdecomp:end func_L09_003BE168 */
