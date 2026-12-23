#include "common.h"

/* localdecomp:start func_L01_004EF3A8 */
#include "vu0.h"
typedef struct { f32 v[4]; } Vec4_3A8;
typedef struct { u8 p0[0x1C]; s32 count; u8 p20[0x20]; vu0_v4 normal; } Hit_3A8;
extern Hit_3A8 D_L01_001EAA00_3A8[] __asm__("D_L01_001EAA00");
extern u8 D_001A4CD0[];
extern s32 D_L01_001EAA1C[];
typedef struct {
    u8 p0[0xF0]; vu0_v4 velocity;
    u8 p100[0x290 - 0x100]; s32 ground;
    u8 p294[0x25C0 - 0x294]; void *moby;
} Hero_004EF3A8;
extern Hero_004EF3A8 D_001A4BE0_004EF3A8;
/* Probes along the direction of the hero's intended velocity and, against a surface steeper than
   50 degrees or of material 8 or 12, removes the part of the velocity that points into it. A
   nonzero force probes straight ahead even when he is barely moving. */
void func_L01_004EF3A8(s32 force) {
    extern f32 func_L01_00511408(void *);
    extern void func_L01_005110E8(void *, s32, f32, f32, f32);
    extern void func_L01_005110E8_3A8b(void *, f32, f32, s32, f32) __asm__("func_L01_005110E8");
    extern f32 func_0038CED8(void *);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_L01_00511508(void *, void *, f32);
    extern void func_0038CE20(Vec4_3A8 *, Vec4_3A8 *, f32);
    extern s32 func_003D3CB0(void *, void *, s32, void *, void *);
    extern s32 func_003D5630(void);
    extern f32 func_L01_00511848(void *);
    extern f32 func_0038CE68(void *, void *);
    vu0_v4 probe_start, probe_end, low_start, low_probe_end;
    Hero_004EF3A8 *hero;
    u8 *hero_base;
    f32 probe_height, reach;
    f32 wall_angle;
    f32 zero = 0.0f;
    s32 low_material;
    if (func_L01_00511408(D_001A4CD0) < 0.002f) return;
    hero_base = D_001A4CD0 - 0xF0;
    probe_height = 0.395f;
    reach = 0.5f;
    if ((u32)(*(s32 *)(hero_base + 0x25CC) - 17) < 2) {
        probe_height = 0.0f;
        reach = 0.7f;
    } else if (hero_base[0x25E4] == 1) {
        probe_height = 0.35f;
        reach = 0.27f;
    }
    func_L01_005110E8(&probe_start, 1, 0.0f, 0.0f, probe_height);
    func_L01_005110E8_3A8b(&low_start, zero, zero, 1, probe_height * 0.3f);
    if (force || func_0038CED8(D_001A4CD0) < 0.01f) {
        func_0038CF68(&probe_end, &D_001A4BE0_004EF3A8, reach);
        func_0038CF68(&low_probe_end, &D_001A4BE0_004EF3A8, reach * 1.4f);
    } else {
        func_L01_00511508(&probe_end, D_001A4CD0, 0.0f);
        func_0038CF68(&probe_end, &probe_end, reach);
        func_0038CE20((Vec4_3A8 *)&low_probe_end, (Vec4_3A8 *)&probe_end, 1.4f);
    }
    vec_add_ba(&probe_end, &probe_end, &probe_start);
    vec_add_ab(&low_probe_end, &low_probe_end, &low_start);
    low_material = -1;
    if (func_003D3CB0(&low_start, &low_probe_end, 2, D_001A4BE0_004EF3A8.moby, 0) && D_L01_001EAA1C[0] > 0)
        low_material = func_003D5630();
    wall_angle = 0.0f;
    if (func_003D3CB0(&probe_start, &probe_end, 2, D_001A4BE0_004EF3A8.moby, 0) && D_L01_001EAA00_3A8[0].count > 0)
        wall_angle = func_L01_00511848(&D_L01_001EAA00_3A8[0].normal);
    if (wall_angle >= 0.87266463f || low_material == 8 || low_material == 12) {
        f32 into_wall;
        u8 *hit = (u8 *)D_L01_001EAA00_3A8;
        hero = &D_001A4BE0_004EF3A8;
        hero->ground = *(s32 *)(hit + 0x18);
        func_L01_00511508(hit + 0x40, hit + 0x40, 0.0f);
        func_0038CF68(hit + 0x40, hit + 0x40, 1.0f);
        into_wall = func_0038CE68(hit + 0x40, &hero->velocity);
        if (into_wall < 0.0f) {
            func_0038CE20((Vec4_3A8 *)(hit + 0x40), (Vec4_3A8 *)(hit + 0x40), -into_wall);
            vec_add_ba(&hero->velocity, &hero->velocity, hit + 0x40);
        }
    }
}
/* localdecomp:end func_L01_004EF3A8 */

/* localdecomp:start func_L01_004EF6F0 */
#include "vu0.h"
extern s32 D_L01_001D673C;
extern vu0_q D_001A4C60[];
extern u8 D_001A4EC0[];
extern s32 D_001A71A0[];
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_0044A850(void *, void *);
/* Builds the two ends of a vertical probe around the hero: top is height above and bottom is
   depth from his position (depth is usually negative). With along_hero_up set the offsets follow
   his up axis or the level's gravity; otherwise they are along world z and bottom is kept at z
   >= 0. */
void func_L01_004EF6F0(vu0_v4 *top, vu0_v4 *bottom, s32 along_hero_up, f32 height, f32 depth) {
    vu0_v4 offset, copy;
    if (along_hero_up) {
        if (D_L01_001D673C) func_0038CF68(&offset, D_001A4EC0, -depth);
        else func_0038CF68(&offset, (u8 *)D_001A71A0[0] + 0xE0, depth);
        vec_add_ba(bottom, D_001A4C60, &offset);
        if (D_L01_001D673C)
            func_0038CF68(&offset, (u8 *)D_001A4C60 + 0x260, -height);
        else
            func_0038CF68(&offset, *(u8 **)((u8 *)D_001A4C60 + 0x2540) + 0xE0, height);
        vec_add_ba(top, D_001A4C60, &offset);
        *(vu0_q *)&copy = *(vu0_q *)top;
        func_L01_0044A850(&copy, bottom);
    } else {
        *(vu0_q *)bottom = D_001A4C60[0];
        *(vu0_q *)&offset = *(vu0_q *)bottom;
        bottom->z += depth;
        if (bottom->z < 0.0f) bottom->z = 0.0f;
        *(vu0_q *)top = *(vu0_q *)&offset;
        top->z += height;
    }
}
/* localdecomp:end func_L01_004EF6F0 */

/* localdecomp:start func_L01_004EF840 */
typedef struct {
    u8 p0[0x18]; u8 *moby;
    s32 count;
    vu0_v4 pos;
    u8 p30[0x10];
    vu0_v4 normal;
} Hit_004EF840;
typedef struct {
    u8 p0[0x80]; vu0_v4 position;
    u8 p90[0xB0 - 0x90]; vu0_v4 vB0;
    u8 pC0[0x284 - 0xC0]; f32 f284;
    u8 p288[0x2C0 - 0x288]; vu0_v4 ground_normal;
    vu0_v4 v2D0;
    vu0_v4 gravity_down;
    vu0_v4 ground_point;
    vu0_v4 v300;
    vu0_v4 v310;
    f32 f320[2];
    f32 f328[2];
    f32 f330[2];
    f32 ground_height, height_above_ground, ground_slope, f344, f348, f34C, f350, f354;
    s32 f358;
    u8 *f35C;
    s32 f360;
    u8 p364[0x36A - 0x364]; s16 h36A, h36C, airborne_frames;
    u8 p370[0x46C - 0x370]; u8 b46C;
    u8 p46D[0xBF0 - 0x46D]; u8 *fBF0;
    u8 pBF4[0x1470 - 0xBF4]; s16 ground_material;
    u8 p1472[0x147F - 0x1472]; u8 footstep_set;
    u8 p1480[0x1B70 - 0x1480]; s32 f1B70;
    u8 p1B74[0x25C0 - 0x1B74]; void *moby;
    s32 state;
    u8 p25C8[4]; s32 state_type;
    u8 p25D0[0x25F4 - 0x25D0]; u8 b25F4;
} Hero_004EF840;
extern s32 D_001D545C;
static __inline__ void vec_sub_ba_004EF840(void *d, void *a, void *b) {
    vu0_q qa, qb;
    __asm__("lqc2 %1, %3\n\tlqc2 %0, %2\n\tvsub.xyz %0, %0, %1"
            : "=&j"(qa), "=&j"(qb)
            : "m"(*(vu0_v4 *)a), "m"(*(vu0_v4 *)b));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)d) : "j"(qa));
}
/* Casts down for the ground under the hero and records what it finds: the ground point, height
   above it, normal and slope, material, the moby stood on and the footstep sound set. Then
   updates the gravity-down vector and, when close to the ground, probes either side to get each
   foot's height and tilt. */
void func_L01_004EF840(void) {
    extern s32 func_L01_004E9308(void);
    extern void func_L01_004EF6F0(vu0_v4 *, vu0_v4 *, s32, f32, f32);
    extern s32 func_003D3CB0(void *, void *, s32, void *, void *);
    extern s32 func_L01_003FE908(void);
    extern s32 func_003D5630(void);
    extern f32 func_003C3EC8(void *, void *);
    extern s32 func_003C4B50(void *);
    extern void *func_00382348(void *);
    extern void *func_003C4D58(void *);
    extern f32 func_L01_00451580(void *);
    extern f32 func_0038CF00(void *, void *);
    extern void func_0012FE98(void *, void *);
    extern f32 func_L01_00511848(void *);
    extern f32 func_0038D160(f32, f32);
    extern f32 func_0038CE68(void *, void *);
    extern s32 func_L01_00500240(s32, s32);
    extern void func_003C4138(f32 *, f32, f32);
    extern void func_0038CE20(Vec4_3A8 *, Vec4_3A8 *, f32);
    extern void func_L01_004F40A8(vu0_v4 *, f32 *);
    extern void func_L01_00511038(void *, f32, f32, f32, s32);
    vu0_v4 probe_bottom, probe_top, scratch, side_top, side_bottom, side_angles, side_normal;
    f32 probe_height;
    ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->airborne_frames++;
    ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->h36C++;
    qzero(&((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->ground_point);
    ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->ground_normal.x = 0.0f;
    ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->ground_normal.y = 0.0f;
    ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->ground_normal.z = 1.0f;
    ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->ground_slope = 0.0f;
    ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->ground_height = 0.0f;
    ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->height_above_ground = 32.0f;
    ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->h36A = 0;
    ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->f35C = 0;
    if (((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->f358 != 0)
        ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->f358++;
    probe_height = ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->f284 * 2.2f;
    if (((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->state_type == 2)
        probe_height = ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->f284 * 2.9f;
    if (func_L01_004E9308()) probe_height = 0.0f;
    func_L01_004EF6F0(&probe_top, &probe_bottom, 1, probe_height, -48.0f);
    if (func_003D3CB0(&probe_top, &probe_bottom, 2, ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->moby, 0)) {
        ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->footstep_set = func_L01_003FE908();
        if (((Hit_004EF840 *)D_L01_001EAA00_3A8)->moby != 0) {
            ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->footstep_set = 0;
            if (D_001D545C == 2) {
                if (*(s16 *)(((Hit_004EF840 *)D_L01_001EAA00_3A8)->moby + 0xAA) == 0x18C6)
                    ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->footstep_set = 2;
                if (*(s16 *)(((Hit_004EF840 *)D_L01_001EAA00_3A8)->moby + 0xAA) == 0x18AF)
                    ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->footstep_set = 2;
            }
            if (D_001D545C == 5) {
                if (*(s16 *)(((Hit_004EF840 *)D_L01_001EAA00_3A8)->moby + 0xAA) == 0x1607)
                    ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->footstep_set = 2;
                if (*(s16 *)(((Hit_004EF840 *)D_L01_001EAA00_3A8)->moby + 0xAA) == 0x1681)
                    ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->footstep_set = 2;
                if (*(s16 *)(((Hit_004EF840 *)D_L01_001EAA00_3A8)->moby + 0xAA) == 0x15F7)
                    ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->footstep_set = 2;
                if (*(s16 *)(((Hit_004EF840 *)D_L01_001EAA00_3A8)->moby + 0xAA) == 0x16BB)
                    ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->footstep_set = 3;
            }
            if (D_001D545C == 8) {
                if (*(s16 *)(((Hit_004EF840 *)D_L01_001EAA00_3A8)->moby + 0xAA) == 0x1A44)
                    ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->footstep_set = 2;
            }
            if (D_001D545C == 10) {
                if (*(s16 *)(((Hit_004EF840 *)D_L01_001EAA00_3A8)->moby + 0xAA) == 0x1645)
                    ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->footstep_set = 3;
                if (*(s16 *)(((Hit_004EF840 *)D_L01_001EAA00_3A8)->moby + 0xAA) == 0x162E)
                    ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->footstep_set = 1;
            }
            if (D_001D545C == 21) {
                if (*(s16 *)(((Hit_004EF840 *)D_L01_001EAA00_3A8)->moby + 0xAA) == 0x1BA9)
                    ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->footstep_set = 3;
            }
        }
        ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->ground_material = func_003D5630();
        if (((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->ground_material == 0) {
            ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->f350 = func_003C3EC8(&((Hit_004EF840 *)D_L01_001EAA00_3A8)->pos, &((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->v2D0);
            if (((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->position.z < ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->f350 && ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->f358 <= 0)
                ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->f358 = 1;
            if (!func_003D3CB0(&probe_top, &probe_bottom, 0x24, ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->moby, 0))
                goto after_hit;
            ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->footstep_set = func_L01_003FE908();
        }
        if (((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->ground_material == 13) {
            ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->f350 = ((Hit_004EF840 *)D_L01_001EAA00_3A8)->pos.z;
            probe_top.z = ((Hit_004EF840 *)D_L01_001EAA00_3A8)->pos.z - 0.01f;
            if (!func_003D3CB0(&probe_top, &probe_bottom, 4, ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->moby, 0))
                goto after_hit;
        }
        if (((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->ground_material == 3) {
            ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->f354 = ((Hit_004EF840 *)D_L01_001EAA00_3A8)->pos.z;
            probe_top.z = ((Hit_004EF840 *)D_L01_001EAA00_3A8)->pos.z - 0.01f;
            if (!func_003D3CB0(&probe_top, &probe_bottom, 4, ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->moby, 0))
                goto after_hit;
        }
        if (((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->ground_material == 11) {
            ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->f354 = ((Hit_004EF840 *)D_L01_001EAA00_3A8)->pos.z;
            goto after_hit;
        }
        if (((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->ground_material == 1) {
            if (((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->state == 126 || ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->state == 127)
                goto after_hit;
        }
        if (((Hit_004EF840 *)D_L01_001EAA00_3A8)->moby != 0) {
            void *p;
            if (func_003C4B50(((Hit_004EF840 *)D_L01_001EAA00_3A8)->moby))
                ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->h36A = 1;
            p = func_00382348(((Hit_004EF840 *)D_L01_001EAA00_3A8)->moby);
            if (p != 0 && (*(u16 *)((u8 *)p + 0x1E) & 8))
                ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->h36A = 1;
            p = func_003C4D58(((Hit_004EF840 *)D_L01_001EAA00_3A8)->moby);
            if (p != 0 && (*(u32 *)((u8 *)p + 0x3C) & 8))
                ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->h36A = 1;
        }
        if (((Hit_004EF840 *)D_L01_001EAA00_3A8)->count > 0) {
            *(vu0_q *)&((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->ground_point = *(vu0_q *)&((Hit_004EF840 *)D_L01_001EAA00_3A8)->pos;
            ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->ground_height = ((Hit_004EF840 *)D_L01_001EAA00_3A8)->pos.z;
            if (D_L01_001D673C)
                ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->ground_height = func_L01_00451580(&((Hit_004EF840 *)D_L01_001EAA00_3A8)->pos);
            ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->height_above_ground = func_0038CF00(&((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->position, &((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->ground_point);
            ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->f35C = ((Hit_004EF840 *)D_L01_001EAA00_3A8)->moby;
            func_0012FE98(&((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->ground_normal, &((Hit_004EF840 *)D_L01_001EAA00_3A8)->normal);
            ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->ground_slope = func_L01_00511848(&((Hit_004EF840 *)D_L01_001EAA00_3A8)->normal);
            ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->f34C = func_0038D160(((Hit_004EF840 *)D_L01_001EAA00_3A8)->normal.x, ((Hit_004EF840 *)D_L01_001EAA00_3A8)->normal.y);
            vec_sub_ba(&scratch, &((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->ground_point, &((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->position);
            if (func_0038CE68(&scratch, &((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->ground_normal) > 0.0f)
                ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->height_above_ground = -((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->height_above_ground;
            if (((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->height_above_ground < 0.02f) {
                ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->h36C = 0;
                if (((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->ground_slope <= 0.87266463f || ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->b25F4 != 0) {
                    ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->airborne_frames = 0;
                    ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->fBF0 = ((Hit_004EF840 *)D_L01_001EAA00_3A8)->moby;
                }
            }
        }
    }
/* Reached with or without a hit: age the ground record and set up gravity and the feet. */
after_hit:
    if (((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->position.z > ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->f350)
        ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->f358 = 0;
    if (((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->airborne_frames != 0) {
        ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->f360 = 0;
    } else {
        ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->f360++;
        *(vu0_q *)&((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->v300 = *(vu0_q *)&((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->ground_point;
        if (!func_L01_00500240(0x38, 100))
            ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->f1B70 = 0;
    }
    qzero(&((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->gravity_down);
    switch (((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->b25F4) {
    case 0:
        ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->gravity_down.z = -1.0f;
        break;
    case 1:
        if (((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->v310.w != 0.0f) {
            func_003C4138(&((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->v310.w, 0.0f, 1.0f);
            *(vu0_q *)&((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->gravity_down = *(vu0_q *)&((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->v310;
            func_0038CE20((Vec4_3A8 *)&((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->ground_normal, (Vec4_3A8 *)&((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->gravity_down, -1.0f);
        } else {
            *(vu0_q *)&((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->gravity_down = *(vu0_q *)&((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->ground_normal;
            func_0038CE20((Vec4_3A8 *)&((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->gravity_down, (Vec4_3A8 *)&((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->gravity_down, -1.0f);
        }
        break;
    case 2:
        {
            f32 side_sign = (((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->vB0.w > 0.0f) ? 1.0f : -1.0f;
            vec_sub_ba_004EF840(&((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->gravity_down, &((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->vB0, &((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->position);
            func_0038CF68(&((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->gravity_down, &((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->gravity_down, side_sign);
        }
        break;
    }
    ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->f344 = 0.0f;
    ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->f348 = 0.0f;
    ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->f330[0] = 0.0f;
    ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->f330[1] = 0.0f;
    ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->f328[0] = 0.0f;
    ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->f328[1] = 0.0f;
    ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->f320[0] = 0.0f;
    ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->f320[1] = 0.0f;
    if (((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->height_above_ground < 0.25f) {
        s32 stype = ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->state_type;
        if (stype == 0 || stype == 12 || stype == 9 || stype == 7 || (stype == 4 && ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->b46C != 0) || stype == 1) {
            s32 i;
            func_L01_004F40A8(&((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->ground_normal, (f32 *)&scratch);
            if (scratch.y > -0.7853981852531433f && scratch.y < 0.7853981852531433f)
                ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->f344 = scratch.y;
            if (scratch.x > -0.7853981852531433f && scratch.x < 0.7853981852531433f)
                ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->f348 = scratch.x;
            /* One probe 0.2 u to each side of him, a quarter turn from his facing. */
            for (i = 0; i < 2; i++) {
                f32 yaw = 1.5707963705062866f;
                if (i == 1) yaw = -yaw;
                func_L01_00511038(&side_top, 0.2f, yaw, 0.45f, 1);
                func_L01_00511038(&side_bottom, 0.2f, yaw, -0.45f, 1);
                if (func_003D3CB0(&side_top, &side_bottom, 0x22, ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->moby, 0)) {
                    if (D_L01_001D673C)
                        ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->f320[i] = func_L01_00451580(&((Hit_004EF840 *)D_L01_001EAA00_3A8)->pos) - func_L01_00451580(&((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->ground_point);
                    else
                        ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->f320[i] = ((Hit_004EF840 *)D_L01_001EAA00_3A8)->pos.z - ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->ground_height;
                    if (fabs_asm(((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->f320[i]) > 0.4f)
                        ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->f320[i] = 0.0f;
                    func_0012FE98(&side_normal, &((Hit_004EF840 *)D_L01_001EAA00_3A8)->normal);
                    func_L01_004F40A8(&side_normal, (f32 *)&side_angles);
                    if (side_angles.y > -0.7853981852531433f && side_angles.y < 0.7853981852531433f)
                        ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->f328[i] = side_angles.y;
                    if (side_angles.x > -0.7853981852531433f && side_angles.x < 0.7853981852531433f)
                        ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->f330[i] = side_angles.x;
                } else {
                    ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->f320[i] = 0.0f;
                    ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->f328[i] = ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->f344;
                    ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->f330[i] = ((Hero_004EF840 *)&D_001A4BE0_004EF3A8)->f348;
                }
            }
        }
    }
}
/* localdecomp:end func_L01_004EF840 */

/* localdecomp:start func_L01_004F02D8 */
#include "vu0.h"
extern u8 D_001A4BE0_004F0558[];
typedef struct { u8 pad[0x364]; s32 value; } Clear_004F02D8;
extern f32 D_001A4C68[];
extern f32 func_L01_005114B0(void *);
extern f32 func_0038CF38(void *, void *);
extern void func_L01_00448340(void *, void *, void *, f32, f32, f32);
extern void func_L01_004482A0(void *, f32, void *, f32, f32, f32);
/* Eases the hero's position onto the ground point while he counts as standing: a vector spring
   toward the point in the other gravity modes, otherwise a spring on z alone. Clears the
   spring's rate when he is not on the ground or above it. */
void func_L01_004F02D8(void) {
    u8 *hero = D_001A4BE0_004F0558;
    if (hero[0x25F4]) {
        if (*(s16 *)(D_001A4BE0_004F0558 + 0x36E) != 0) goto clear;
        if (*(f32 *)(hero + 0x33C) < 0.0f) {
            if (fabs_asm(*(f32 *)(hero + 0x33C)) < fabs_asm(func_L01_005114B0(hero + 0xF0)) + 0.01f) {
                if (!hero[0x2A7] || func_0038CF38(hero + 0x260, hero + 0x80) > *(f32 *)(hero + 0x284) * 0.5f) {
                    *(vu0_q *)(hero + 0x80) = *(vu0_q *)(hero + 0x2F0);
                } else {
                    func_L01_00448340(hero + 0x80, hero + 0x2F0, &((Clear_004F02D8 *)hero)->value, 0.07200000435113907f, 0.3024f, 0.10000001f);
                }
            } else {
                func_L01_00448340(hero + 0x80, hero + 0x2F0, &((Clear_004F02D8 *)hero)->value, 0.07200000435113907f, 0.3024f, 0.10000001f);
            }
        } else {
            goto clear;
        }
    } else {
        if (*(s16 *)(D_001A4BE0_004F0558 + 0x36E) != 0) goto clear;
        if (*(f32 *)(hero + 0x88) < *(f32 *)(hero + 0x338)) {
            if (fabs_asm(*(f32 *)(hero + 0x88) - *(f32 *)(hero + 0x338)) < fabs_asm(*(f32 *)(hero + 0xF8)) + 0.01f) {
                if (!hero[0x2A7] || func_0038CF38(hero + 0x260, hero + 0x80) > *(f32 *)(hero + 0x284) * 0.5f) {
                    *(f32 *)(hero + 0x88) = *(f32 *)(hero + 0x338);
                } else {
                    func_L01_004482A0(hero + 0x88, *(f32 *)(D_001A4BE0_004F0558 + 0x338), &((Clear_004F02D8 *)hero)->value, 0.07200000435113907f, 0.24480001628398895f, 0.10000001f);
                }
            } else {
                if (*(f32 *)(hero + 0x128) < 0.0f) {
                    *(f32 *)(hero + 0x88) -= *(f32 *)(hero + 0x128);
                    if (*(f32 *)(hero + 0x88) > *(f32 *)(hero + 0x338)) *(f32 *)(hero + 0x88) = *(f32 *)(hero + 0x338);
                }
                func_L01_004482A0(D_001A4C68, *(f32 *)((u8 *)D_001A4C68 + 0x2B0), (u8 *)D_001A4C68 + 0x2DC, 0.07200000435113907f, 0.24480001628398895f, 0.10000001f);
            }
        } else {
            goto clear;
        }
    }
    return;
clear:
    ((Clear_004F02D8 *)D_001A4BE0_004F0558)->value = 0;
}
/* localdecomp:end func_L01_004F02D8 */

/* localdecomp:start func_L01_004F0558 */
#include "vu0.h"
extern u8 D_001A4BE0_004F0558[];
extern void func_00382760(void *, f32, f32, f32);
extern void func_0038CE20_004F0558(void *, void *, f32);
extern f32 func_0038CEA8(void *);
extern void func_0038CF68(void *, void *, f32);

/* Rebuilds the hero's push vector from its stored length, yaw and pitch, scales it by a, then
   shortens it by b, zeroing it if it is no longer than b. */
void func_L01_004F0558(f32 scale, f32 drag) {
    u8 *push = D_001A4BE0_004F0558 + 0x9E0;
    u8 *hero = D_001A4BE0_004F0558;
    f32 length;

    func_00382760(push, *(f32 *)(hero + 0x9F0), *(f32 *)(hero + 0x9F8), *(f32 *)(hero + 0x9F4));
    func_0038CE20_004F0558(push, push, scale);
    length = func_0038CEA8(push);
    if (length <= drag) {
        qzero(push);
    } else {
        func_0038CF68(push, push, length - drag);
    }
}
/* localdecomp:end func_L01_004F0558 */

/* localdecomp:start func_L01_004F05F0 */
typedef int Q_004F05F0 __attribute__((mode(TI)));
extern void func_L01_00511178(void *, void *, f32);
extern f32 func_0038CE68(void *, void *);

/* Returns the dot product of the vector with the unit vector of the hero's facing, that is, how
   much of it points forward. */
f32 func_L01_004F05F0(Q_004F05F0 *vector) {
    Q_004F05F0 v[2];

    v[0] = *vector;
    qzero(&v[1]);
    func_L01_00511178(&v[1], &v[1], 1.0f);
    return func_0038CE68(&v[0], &v[1]);
}
/* localdecomp:end func_L01_004F05F0 */

/* localdecomp:start func_L01_004F0640 */
extern u8 D_001A4BE0_004F0640[];
extern vu0_q D_L01_001EAA30_004F0640[];
__asm__(".extern D_L01_001D673C, 4");
extern s32 D_L01_001D673C;
extern void func_L01_00512490(void);
extern f32 func_0038CE68(void *, void *);
extern void func_0038D000(void *, void *, void *);
extern void func_L01_00511280(void *, void *, f32);
extern void func_L01_005110E8(void *, s32, f32, f32, f32);
extern s32 func_L01_003FB640(f32, void *, s32, void *);
extern s32 func_L01_003FC480(f32, f32, void *, s32, void *);
extern s32 func_L01_003FDCA0(void *, s32, f32);
extern f32 func_0038CEA8(void *);
extern void func_0038CF68(void *, void *, f32);

/* Runs the hero's body collision: pushes a sphere out of the world up to 8 times, moving him and
   recording the contact. Returns 1 normally, or -1 when he ended more than three radii from
   where he started; on attempt 15 that move is also cut down to one radius. */
s32 func_L01_004F0640(s32 attempt)
{
    vu0_v4 start_position;
    vu0_v4 center_offset;
    vu0_v4 moved;
    u8 *h = D_001A4BE0_004F0640;
    u8 *h2;
    u8 *h3;
    u8 *pos;
    u8 *contact;
    s32 tilted;
    s32 st;
    s32 i;
    s32 hit;
    f32 probe_height;
    f32 moved_length;
    u8 *hp;
    u8 *hc;
    void **skip_moby;

    if (*(s16 *)(h + 0x1F0) != 0) {
        return 1;
    }
    start_position = *(vu0_v4 *)(h + 0x80);
    qzero(&center_offset);
    if (*(s16 *)(h + 0x2886) != 0) {
        func_L01_00512490();
        *(s16 *)(h + 0x2886) = 0;
    }
    tilted = 0;
    if (-0.92f < func_0038CE68(h + 0x20, h + 0x2E0)) {
        tilted = 1;
    }
    switch (*(s32 *)(h + 0x25CC)) {
    case 0x11:
        break;
    case 0xF:
        qzero(&center_offset);
        center_offset.z = 0.8f;
        func_0038D000(&center_offset, &center_offset, *(u8 **)(h + 0x25C0) + 0xC0);
        break;
    default:
        if (h[0x25F4] != 0 || *(s16 *)(h + 0x218) != 0 || tilted != 0) {
            hc = D_001A4BE0_004F0640;
            if (hc[0x25E4] == 2) {
                func_L01_00511280(&center_offset, &center_offset, 5.0f);
            } else if (hc[0x25F4] == 1 || *(s16 *)(hc + 0x218) != 0) {
                func_L01_005110E8(&center_offset, 0, 0.0f, 0.0f, 0.6f);
            } else if (D_L01_001D673C != 0) {
                func_L01_00511280(&center_offset, &center_offset, 0.77f);
            } else {
                func_L01_005110E8(&center_offset, 0, 0.0f, 0.0f, *(f32 *)(hc + 0x274));
            }
        } else {
            center_offset.z = *(f32 *)(h + 0x274);
        }
        break;
    }
    vec_add_ab(D_001A4BE0_004F0640 + 0x80, D_001A4BE0_004F0640 + 0x80, &center_offset);
    for (i = 0; i < 8; i++) {
        h2 = D_001A4BE0_004F0640;
        skip_moby = (void **)(h2 + 0x25C0);
        if (*(s32 *)(h2 + 0x25CC) == 0x11) {
            if (func_L01_003FB640(0.6f, h2 + 0x80, 0x24, *skip_moby) == 0) {
                break;
            }
        } else if (*(s32 *)(h2 + 0x25CC) == 0xF) {
            if (func_L01_003FB640(0.54f, h2 + 0x80, 0x24, *skip_moby) == 0) {
                break;
            }
        } else {
            if (h2[0x25F4] != 0 || tilted != 0) {
                pos = h2 + 0x80;
                hit = func_L01_003FB640(*(f32 *)(h2 + 0x284), pos, 0x24, *skip_moby);
                if (*(s16 *)(h2 + 0x1E6) == 0) {
                    hit |= func_L01_003FDCA0(pos, 0, *(f32 *)(h2 + 0x284));
                }
            } else {
                probe_height = *(f32 *)(h2 + 0x270) - *(f32 *)(h2 + 0x274);
                if (probe_height < 0.05f) {
                    probe_height = 0.05f;
                }
                pos = h2 + 0x80;
                hit = func_L01_003FC480(*(f32 *)(h2 + 0x284), probe_height, pos, 0x24, *skip_moby);
                if (*(s16 *)(h2 + 0x1E6) == 0) {
                    hit |= func_L01_003FDCA0(pos, 0, *(f32 *)(h2 + 0x284));
                }
            }
            if (hit == 0) {
                break;
            }
        }
        /* Take the pushed-out position, then the contact's vectors, moby and the wall flag. */
        contact = (u8 *)D_L01_001EAA30_004F0640;
        *(vu0_q *)(D_001A4BE0_004F0640 + 0x80) = *(vu0_q *)contact;
        *(vu0_q *)(D_001A4BE0_004F0640 + 0x250) = *(vu0_q *)(contact + 0x10);
        *(vu0_q *)(D_001A4BE0_004F0640 + 0x260) = *(vu0_q *)(contact - 0x10);
        hp = D_001A4BE0_004F0640;
        hp[0x2A7] = 1;
        *(s32 *)(hp + 0x28C) = *(s32 *)(contact - 0x18);
    }
    vec_sub_ab(D_001A4BE0_004F0640 + 0x80, D_001A4BE0_004F0640 + 0x80, &center_offset);
    vec_sub_ab(&moved, D_001A4BE0_004F0640 + 0x80, &start_position);
    moved_length = func_0038CEA8(&moved);
    if (*(f32 *)(D_001A4BE0_004F0640 + 0x284) * 3.0f < moved_length) {
    if (attempt == 0xF) {
    if (moved.x > 512.0f) {
        moved.x = 512.0f;
    } else if (moved.x < -512.0f) {
        moved.x = -512.0f;
    }
    if (moved.y > 512.0f) {
        moved.y = 512.0f;
    } else if (moved.y < -512.0f) {
        moved.y = -512.0f;
    }
    if (moved.z > 512.0f) {
        moved.z = 512.0f;
    } else if (moved.z < -512.0f) {
        moved.z = -512.0f;
    }
    h3 = D_001A4BE0_004F0640;
    func_0038CF68(&moved, &moved, *(f32 *)(h3 + 0x284));
    vec_add_ab(h3 + 0x80, &start_position, &moved);
    }
    return -1;
    }
    return 1;
}
/* localdecomp:end func_L01_004F0640 */

/* localdecomp:start func_L01_004F0AB0 */
typedef int s128_004ECCD8 __attribute__((mode(TI)));

typedef struct {
    u8 pad[128];
    s128_004ECCD8 out;
    u8 pad2[9972 - 144];
    s32 idx;
    s32 count;
} St_004ECCD8;

extern St_004ECCD8 D_001A4BE0;
extern s128_004ECCD8 D_001A6C20[];
extern s32 func_L01_004F0640(s32);

/* Tries the hero's collision test up to 16 times. After each failure, restores the preceding
   position if one remains in the 32-entry history, otherwise reuses the oldest position. */
void func_L01_004F0AB0(void) {
    s32 attempt;

    for (attempt = 0; attempt < 16; attempt++) {
        if (func_L01_004F0640(attempt) == 1) {
            return;
        }
        if (D_001A4BE0.count > 1) {
            D_001A4BE0.count--;
            D_001A4BE0.idx = (D_001A4BE0.idx + 31) % 32;
        }
        D_001A4BE0.out = D_001A6C20[D_001A4BE0.idx];
    }
}
/* localdecomp:end func_L01_004F0AB0 */

/* localdecomp:start func_L01_004F0B78 */
typedef struct {
    u8 p0[0x80]; vu0_v4 position;
    vu0_v4 v90;
    u8 pA0[0xF0 - 0xA0]; vu0_v4 intended_velocity;
    vu0_v4 carry;
    vu0_v4 velocity;
    vu0_v4 v120;
    vu0_v4 v130;
    vu0_v4 v140;
    vu0_v4 v150;
    u8 p160[0x170 - 0x160]; f32 f170, f174, f178, f17C, f180, f184;
    u8 p188[0x1F0 - 0x188]; s16 h1F0;
    u8 p1F2[0x284 - 0x1F2]; f32 radius;
    u8 p288[0x28C - 0x288]; s32 f28C;
    u8 p290[0x2A7 - 0x290]; u8 b2A7;
    u8 p2A8[0x33C - 0x2A8]; f32 f33C;
    u8 p340[0x538 - 0x340]; s32 f538;
    u8 p53C[0x9E0 - 0x53C]; vu0_v4 push;
    u8 p9F0[0x25C4 - 0x9F0]; s32 f25C4;
    u8 p25C8[0x25CC - 0x25C8]; s32 f25CC;
} Hero_004F0B78;
/* The hero's move for one frame: caps the intended velocity to just under his radius, adds it
   and any push, then runs collision, the ground probe and ground snapping. Afterwards it derives
   the actual velocity, speeds and climb rate, and applies a platform carry as a second collided
   move. */
void func_L01_004F0B78(void) {
    extern void func_L01_00511B50(s32, void *, void *);
    extern f32 func_L01_00511408(void *);
    extern void func_L01_00511588(void *, void *, f32);
    extern f32 func_L01_005114B0(void *);
    extern void func_L01_00511508(void *, void *, f32);
    extern f32 func_0038CEA8(void *);
    extern void func_0038CE20(Vec4_3A8 *, Vec4_3A8 *, f32);
    extern f32 func_0038CED8(void *);
    extern void func_0038CFB8(void *, void *, f32);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_L01_004F0AB0(void);
    extern void func_L01_004EF840(void);
    extern void func_L01_004F02D8(void);
    extern f32 func_0038CE68(void *, void *);
    extern void func_L01_00511320(void *, void *);
    extern f32 func_L01_004F05F0(Q_004F05F0 *);
    vu0_v4 start_position, temp, flat_velocity;
    s32 state;
    f32 length, max_length, dot;
    *(vu0_q *)&start_position = *(vu0_q *)&((Hero_004F0B78 *)&D_001A4BE0)->position;
    func_L01_00511B50(((Hero_004F0B78 *)&D_001A4BE0)->f538, &((Hero_004F0B78 *)&D_001A4BE0)->carry, &((Hero_004F0B78 *)&D_001A4BE0)->v90);
    state = ((Hero_004F0B78 *)&D_001A4BE0)->f25C4;
    if (state == 20 || state == 95 || state == 92 || state == 162 || state == 134) {
        if (((Hero_004F0B78 *)&D_001A4BE0)->h1F0 == 0) {
            length = func_L01_00511408(&((Hero_004F0B78 *)&D_001A4BE0)->intended_velocity);
            max_length = ((Hero_004F0B78 *)&D_001A4BE0)->radius - 0.02f;
            if (max_length < length) func_L01_00511588(&((Hero_004F0B78 *)&D_001A4BE0)->intended_velocity, &((Hero_004F0B78 *)&D_001A4BE0)->intended_velocity, max_length);
        }
        {
            f32 up_speed = func_L01_005114B0(&((Hero_004F0B78 *)&D_001A4BE0)->intended_velocity);
            if (up_speed < 0.0f && up_speed < -((Hero_004F0B78 *)&D_001A4BE0)->f33C) {
                if (up_speed < -((Hero_004F0B78 *)&D_001A4BE0)->f33C - 0.1f)
                    up_speed = -((Hero_004F0B78 *)&D_001A4BE0)->f33C - 0.1f;
                if (up_speed > 0.0f) up_speed = 0.0f;
                func_L01_00511508(&((Hero_004F0B78 *)&D_001A4BE0)->intended_velocity, &((Hero_004F0B78 *)&D_001A4BE0)->intended_velocity, up_speed);
            }
        }
        if (((Hero_004F0B78 *)&D_001A4BE0)->f25C4 == 20) {
            f32 length2 = func_0038CEA8(&((Hero_004F0B78 *)&D_001A4BE0)->intended_velocity);
            f32 max_length2 = ((Hero_004F0B78 *)&D_001A4BE0)->radius - 0.02f;
            if (max_length2 < length2) func_0038CE20((Vec4_3A8 *)&((Hero_004F0B78 *)&D_001A4BE0)->intended_velocity, (Vec4_3A8 *)&((Hero_004F0B78 *)&D_001A4BE0)->intended_velocity, max_length2 / length2);
        }
    } else {
        s32 state_type = ((Hero_004F0B78 *)&D_001A4BE0)->f25CC;
        if (state_type == 15) {
            if (((Hero_004F0B78 *)&D_001A4BE0)->h1F0 == 0) {
                length = func_0038CED8(&((Hero_004F0B78 *)&D_001A4BE0)->intended_velocity);
                max_length = ((Hero_004F0B78 *)&D_001A4BE0)->radius - 0.02f;
                if (max_length < length) func_0038CFB8(&((Hero_004F0B78 *)&D_001A4BE0)->intended_velocity, &((Hero_004F0B78 *)&D_001A4BE0)->intended_velocity, max_length);
            }
        } else if (state_type == 13) {
        } else if (state_type == 14) {
        } else if (state != 68 && ((Hero_004F0B78 *)&D_001A4BE0)->h1F0 == 0) {
            length = func_0038CEA8(&((Hero_004F0B78 *)&D_001A4BE0)->intended_velocity);
            max_length = ((Hero_004F0B78 *)&D_001A4BE0)->radius - 0.02f;
            if (max_length < length) func_0038CF68(&((Hero_004F0B78 *)&D_001A4BE0)->intended_velocity, &((Hero_004F0B78 *)&D_001A4BE0)->intended_velocity, max_length);
        }
    }
    {
        vec_add_ab(&((Hero_004F0B78 *)&D_001A4BE0)->position, &((Hero_004F0B78 *)&D_001A4BE0)->position, &((Hero_004F0B78 *)&D_001A4BE0)->intended_velocity);
        vec_add_ab(&((Hero_004F0B78 *)&D_001A4BE0)->position, &((Hero_004F0B78 *)&D_001A4BE0)->position, &((Hero_004F0B78 *)&D_001A4BE0)->push);
        qzero(&((Hero_004F0B78 *)&D_001A4BE0)->push);
        ((Hero_004F0B78 *)&D_001A4BE0)->b2A7 = 0;
        ((Hero_004F0B78 *)&D_001A4BE0)->f28C = 0;
        if (func_0038CEA8(&((Hero_004F0B78 *)&D_001A4BE0)->carry) <= 0.00009999999747378752f) {
            func_L01_004F0AB0();
            func_L01_004EF840();
            vec_sub_ab(&((Hero_004F0B78 *)&D_001A4BE0)->velocity, &((Hero_004F0B78 *)&D_001A4BE0)->position, &start_position);
            func_L01_004F02D8();
        } else func_L01_004EF840();
    }
    {
        vec_sub_ba(&((Hero_004F0B78 *)&D_001A4BE0)->v120, &((Hero_004F0B78 *)&D_001A4BE0)->position, &start_position);
        *(vu0_q *)&((Hero_004F0B78 *)&D_001A4BE0)->v140 = *(vu0_q *)&((Hero_004F0B78 *)&D_001A4BE0)->v120;
        *(vu0_q *)&((Hero_004F0B78 *)&D_001A4BE0)->v130 = *(vu0_q *)&((Hero_004F0B78 *)&D_001A4BE0)->v120;
        func_0038CF68(&((Hero_004F0B78 *)&D_001A4BE0)->v120, &((Hero_004F0B78 *)&D_001A4BE0)->v120, 1.0f);
        dot = func_0038CE68(&((Hero_004F0B78 *)&D_001A4BE0)->v120, &((Hero_004F0B78 *)&D_001A4BE0)->intended_velocity);
        if (dot < 0.0f) dot = 0.0f;
        func_0038CF68(&((Hero_004F0B78 *)&D_001A4BE0)->v120, &((Hero_004F0B78 *)&D_001A4BE0)->intended_velocity, dot);
        *(vu0_q *)&temp = *(vu0_q *)&((Hero_004F0B78 *)&D_001A4BE0)->intended_velocity;
        func_L01_00511320(&temp, &temp);
        func_L01_00511320(&((Hero_004F0B78 *)&D_001A4BE0)->v140, &((Hero_004F0B78 *)&D_001A4BE0)->v140);
        func_0038CF68(&((Hero_004F0B78 *)&D_001A4BE0)->v140, &((Hero_004F0B78 *)&D_001A4BE0)->v140, 1.0f);
        dot = func_0038CE68(&((Hero_004F0B78 *)&D_001A4BE0)->v140, &temp);
        if (dot < 0.0f) dot = 0.0f;
        func_0038CF68(&((Hero_004F0B78 *)&D_001A4BE0)->v140, &temp, dot);
        *(vu0_q *)&flat_velocity = *(vu0_q *)&((Hero_004F0B78 *)&D_001A4BE0)->intended_velocity;
        func_L01_00511588(&flat_velocity, &flat_velocity, 0.0f);
        func_L01_00511588(&((Hero_004F0B78 *)&D_001A4BE0)->v130, &((Hero_004F0B78 *)&D_001A4BE0)->v130, 0.0f);
        func_0038CF68(&((Hero_004F0B78 *)&D_001A4BE0)->v130, &((Hero_004F0B78 *)&D_001A4BE0)->v130, 1.0f);
        dot = func_0038CE68(&((Hero_004F0B78 *)&D_001A4BE0)->v130, &flat_velocity);
        if (dot < 0.0f) dot = 0.0f;
        func_0038CF68(&((Hero_004F0B78 *)&D_001A4BE0)->v130, &flat_velocity, dot);
        ((Hero_004F0B78 *)&D_001A4BE0)->f170 = func_0038CEA8(&((Hero_004F0B78 *)&D_001A4BE0)->v120);
        ((Hero_004F0B78 *)&D_001A4BE0)->f174 = func_L01_00511408(&((Hero_004F0B78 *)&D_001A4BE0)->v120);
        *(vu0_q *)&temp = *(vu0_q *)&((Hero_004F0B78 *)&D_001A4BE0)->v120;
        ((Hero_004F0B78 *)&D_001A4BE0)->f178 = func_L01_004F05F0((Q_004F05F0 *)&temp);
        ((Hero_004F0B78 *)&D_001A4BE0)->f180 = func_L01_005114B0(&((Hero_004F0B78 *)&D_001A4BE0)->v120);
        if (((Hero_004F0B78 *)&D_001A4BE0)->f178 < 0.0f) ((Hero_004F0B78 *)&D_001A4BE0)->f178 = 0.0f;
        *(vu0_q *)&temp = *(vu0_q *)&((Hero_004F0B78 *)&D_001A4BE0)->position;
        /* A platform carry over 0.0001 is a second move, with its own collision. */
        if (func_0038CEA8(&((Hero_004F0B78 *)&D_001A4BE0)->carry) > 0.00009999999747378752f) {
            vec_add_ba(&((Hero_004F0B78 *)&D_001A4BE0)->position, &((Hero_004F0B78 *)&D_001A4BE0)->position, &((Hero_004F0B78 *)&D_001A4BE0)->carry);
            { f32 saved_w = ((Hero_004F0B78 *)&D_001A4BE0)->carry.w;
              qzero(&((Hero_004F0B78 *)&D_001A4BE0)->carry);
              ((Hero_004F0B78 *)&D_001A4BE0)->carry.w = saved_w;
            }
            func_L01_004F0AB0();
            func_L01_004EF840();
            vec_sub_ab(&((Hero_004F0B78 *)&D_001A4BE0)->velocity, &((Hero_004F0B78 *)&D_001A4BE0)->position, &start_position);
            func_L01_004F02D8();
        }
        vec_sub_ba(&((Hero_004F0B78 *)&D_001A4BE0)->v150, &((Hero_004F0B78 *)&D_001A4BE0)->position, &temp);
        ((Hero_004F0B78 *)&D_001A4BE0)->f184 = func_0038CEA8(&((Hero_004F0B78 *)&D_001A4BE0)->v150);
        ((Hero_004F0B78 *)&D_001A4BE0)->v150.w = ((Hero_004F0B78 *)&D_001A4BE0)->carry.w;
        ((Hero_004F0B78 *)&D_001A4BE0)->carry.w = 0.0f;
        vec_sub_ba(&((Hero_004F0B78 *)&D_001A4BE0)->velocity, &((Hero_004F0B78 *)&D_001A4BE0)->position, &start_position);
        ((Hero_004F0B78 *)&D_001A4BE0)->f17C = 0.0f;
        if (((Hero_004F0B78 *)&D_001A4BE0)->f174 > 0.004000000189989805f) {
            ((Hero_004F0B78 *)&D_001A4BE0)->f17C = ((Hero_004F0B78 *)&D_001A4BE0)->velocity.z / ((Hero_004F0B78 *)&D_001A4BE0)->f174;
            if (((Hero_004F0B78 *)&D_001A4BE0)->f17C > 0.5f) ((Hero_004F0B78 *)&D_001A4BE0)->f17C = 0.5f;
            else if (((Hero_004F0B78 *)&D_001A4BE0)->f17C < -0.5f) ((Hero_004F0B78 *)&D_001A4BE0)->f17C = -0.5f;
        }
    }
    /* Cap the measured speed at 1.04 units a frame. */
    if (((Hero_004F0B78 *)&D_001A4BE0)->f170 > 1.040000081062317f) {
        func_0038CE20((Vec4_3A8 *)&((Hero_004F0B78 *)&D_001A4BE0)->velocity, (Vec4_3A8 *)&((Hero_004F0B78 *)&D_001A4BE0)->velocity, 1.040000081062317f / ((Hero_004F0B78 *)&D_001A4BE0)->f170);
        ((Hero_004F0B78 *)&D_001A4BE0)->f170 = 1.040000081062317f;
    }
}
/* localdecomp:end func_L01_004F0B78 */

/* localdecomp:start func_L01_004F1190 */
typedef struct {
    f32 v[4];
} Vec4ED3B8;

typedef struct {
    u8 pad0[0x1B4];
    f32 f1B4;
} Cam4ED3B8;

extern Vec4ED3B8 D_001A4CF0[];
extern void func_0038CE20(Vec4ED3B8 *, Vec4ED3B8 *, f32);

/* Scales the hero's motion by the factor: his velocity vectors and ground speed. A factor of 0
   stops him. */
void func_L01_004F1190(f32 factor) {
    Vec4ED3B8 *velocity = D_001A4CF0;
    func_0038CE20(velocity, velocity, factor);
    func_0038CE20(velocity + 1, velocity + 1, factor);
    func_0038CE20(velocity + 2, velocity + 2, factor);
    func_0038CE20(velocity - 2, velocity - 2, factor);
    func_0038CE20(velocity + 5, velocity + 5, factor);
    {
        Cam4ED3B8 *hero = (Cam4ED3B8 *)(velocity - 17);
        hero->f1B4 *= factor;
    }
}
/* localdecomp:end func_L01_004F1190 */

/* localdecomp:start func_L01_004F1220 */
#include "vu0.h"
typedef struct {
    u8 p0[0xF0]; vu0_v4 velocity;
    u8 p100[0x140-0x100]; vu0_q copied;
    u8 p150[0x174-0x150]; f32 speed_a; f32 speed_b;
    u8 p17c[0x190-0x17c]; vu0_q target;
    f32 angle; u8 p1a4[0x1b0-0x1a4]; f32 target_speed; f32 speed;
    u8 p1b8[0x2a7-0x1b8]; u8 b2a7;
    u8 p2a8[0x36a-0x2a8]; s16 h36a;
    u8 p36c[0x4f4-0x36c]; s16 h4f4;
    u8 p4f6[0x9e0-0x4f6]; vu0_q q9e0;
    u8 p9f0[0x1434-0x9f0]; s16 lock;
    u8 p1436[0x16b0-0x1436]; s32 camera;
    u8 p16b4[0x25c4-0x16b4]; s32 state;
    u8 p25c8[4]; s32 state_type;
    u8 p25d0[0x25f4-0x25d0]; u8 mode;
} Hero_004F1220;
extern Hero_004F1220 D_001A4BE0_004F1220;
extern vu0_v4 D_001A4CD0_004F1220;
extern vu0_q D_001A4D70_004F1220;
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038CED8(void *);
extern void func_0038CFB8(void *, void *, f32);
extern f32 func_L01_004F05F0(Q_004F05F0 *);
extern void func_L01_00511508(void *, void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038CE68(void *, void *);
extern f32 func_L01_00511408(void *);
extern void func_L01_00511588(void *, void *, f32);
extern s32 func_L01_004606E8(s32, s32, s32, s32);
/* Steers the horizontal intended velocity toward the stick direction times the target speed, by
   at most accel scaled up to 3 times when turning against the current velocity, then sets the
   ground speed. Gravity modes 1 and 2 do the same in the hero's own frame. */
void func_L01_004F1220(f32 accel) {
    vu0_v4 change;
    vu0_v4 saved_vector;
    vu0_v4 flat_velocity;
    vu0_v4 *velocity;
    vu0_q *target;
    Hero_004F1220 *hero;
    f32 move_angle, speed, turn_factor, a, b;
    s32 strafe_locked;
    switch (D_001A4BE0_004F1220.mode) {
    case 0:
        move_angle = D_001A4BE0_004F1220.angle;
        speed = D_001A4BE0_004F1220.target_speed;
        if (D_001A4BE0_004F1220.state_type == 4 && D_001A4BE0_004F1220.h4f4 != 0 && D_001A4BE0_004F1220.b2a7 != 0) speed = 0.100000009f;
        if (D_001A4BE0_004F1220.h36a != 0 && D_001A4BE0_004F1220.state == 14 && speed > 0.0200000014f) speed = 0.0200000014f;
        change.x = func_0038D098(move_angle) * speed;
        change.y = func_0038D0B0(move_angle) * speed;
        change.z = D_001A4BE0_004F1220.velocity.z;
        turn_factor = -(D_001A4BE0_004F1220.velocity.x * change.x + D_001A4BE0_004F1220.velocity.y * change.y);
        a = func_0038CED8(&change);
        b = func_0038CED8(&D_001A4BE0_004F1220.velocity);
        if (a == 0.0f || b == 0.0f) turn_factor = 0.0f;
        else { turn_factor /= a; turn_factor /= b; }
        if (D_001A4BE0_004F1220.state == 176) turn_factor += 0.5f;
        else { turn_factor += 1.0f; turn_factor *= 1.5f; }
        if (turn_factor > 3.0f) turn_factor = 3.0f;
        if (turn_factor < 1.0f) turn_factor = 1.0f;
        velocity = &D_001A4CD0_004F1220;
        vec_sub_ab(&change, &change, &D_001A4CD0_004F1220);
        accel *= turn_factor;
        if (accel < func_0038CED8(&change)) func_0038CFB8(&change, &change, accel);
        vec_add_ab(velocity, velocity, &change);
        *(vu0_q *)((u8 *)velocity + 0x50) = *(vu0_q *)velocity;
        *(vu0_q *)&saved_vector = *(vu0_q *)((u8 *)velocity + 0x8F0);
        hero = (Hero_004F1220 *)((u8 *)velocity - 0xF0);
        b = func_L01_004F05F0((Q_004F05F0 *)&saved_vector);
        strafe_locked = hero->lock;
        hero->speed = hero->speed_b - b;
        break;
    case 1:
    case 2:
        target = &D_001A4D70_004F1220;
        *(vu0_q *)&saved_vector = *target;
        speed = *(f32 *)((u8 *)target + 0x20);
        func_L01_00511508(&change, &saved_vector, 0.0f);
        target = (vu0_q *)((u8 *)target - 0xA0);
        func_0038CF68(&change, &change, speed);
        func_L01_00511508(&flat_velocity, target, 0.0f);
        turn_factor = -func_0038CE68(&flat_velocity, &change);
        a = func_L01_00511408(&change);
        b = func_L01_00511408(target);
        if (a == 0.0f || b == 0.0f) turn_factor = 0.0f;
        else { turn_factor /= a; turn_factor /= b; }
        turn_factor += 1.0f;
        turn_factor *= 1.5f;
        if (turn_factor > 3.0f) turn_factor = 3.0f;
        if (turn_factor < 1.0f) turn_factor = 1.0f;
        vec_sub_ab(&change, &change, &D_001A4CD0_004F1220);
        func_L01_00511508(&change, &change, 0.0f);
        accel *= turn_factor;
        if (accel < func_L01_00511408(&change)) func_L01_00511588(&change, &change, accel);
        vec_add_ab(&D_001A4CD0_004F1220, &D_001A4CD0_004F1220, &change);
        hero = (Hero_004F1220 *)((u8 *)&D_001A4CD0_004F1220 - 0xF0);
        strafe_locked = hero->lock;
        hero->speed = hero->speed_b;
        break;
    default:
        return;
    }
    if (strafe_locked != 0 || (hero->camera == 1 && func_L01_004606E8(40, 2, 0, 0) != 0)) hero->speed = hero->speed_a;
}
/* localdecomp:end func_L01_004F1220 */

/* localdecomp:start func_L01_004F1638 */
#include "vu0.h"
typedef struct { f32 f0; f32 f4; s32 n; } Step_4F1638_004F1638;
typedef struct {
    s32 start;
    s32 end;
    u8 pad8[0xC];
    Step_4F1638_004F1638 *steps;
    s32 idx;
    s32 count;
    f32 value;
} Seq_4F1638_004F1638;
typedef struct {
    u8 pad0[0x80];
    vu0_v4 pos;
    u8 pad90[0xF0 - 0x90];
    vu0_v4 vel;
    u8 pad100[0x1B8 - 0x100];
    s32 timer;
    u8 pad1BC[0x400 - 0x1BC];
    Seq_4F1638_004F1638 seq;
    u8 pad424[0x430 - 0x424];
    vu0_v4 anchor;
    u8 pad440[0x46C - 0x440];
    u8 b46C;
    u8 b46D;
    u8 b46E;
    u8 pad46F;
    f32 f470;
    u8 pad474[4];
    f32 f478;
    s16 h47C;
    u8 pad47E[2];
    f32 rise_pending;
    f32 rise_applied;
    u8 pad488[0x4D8 - 0x488];
    f32 f4D8;
    f32 f4DC;
    u8 pad4E0[8];
    s16 h4E8;
    u8 pad4EA[0x4F0 - 0x4EA];
    f32 gravity;
    u8 pad4F4[0x25C0 - 0x4F4];
    void *moby;
    s32 state;
    u8 pad25C8[0x279C - 0x25C8];
    s32 effect;
    u8 pad27A0[0x2884 - 0x27A0];
    s16 h2884;
} Hero_4F1638_004F1638;
typedef struct { u8 pad[0xD0]; u8 active; u8 padD1[0xDC - 0xD1]; void *owner; u8 padE0[0x80 - 0xE0 + 0x80]; } Slot_4F1638_004F1638;
typedef struct { u8 pad[0x1a0]; s32 mask; } Pad_4F1638_004F1638;
extern St_004ECCD8 D_001A4BE0;
extern u8 D_00142CA2[];
extern u8 D_001A30B0[];
extern Pad_4F1638_004F1638 *D_001D52FC_004F1638;
extern void func_L01_00511508_004F1638(void *, void *, f32);
extern void func_L01_00510F08_004F1638(void *, void *, f32);
extern f32 func_L01_005114B0_004F1638(void *);
extern s32 func_L01_004E9238_004F1638(s32);
extern void func_L01_004F4F18_004F1638(s32, s32, s32);
extern void func_003A4F28(s32);
extern void func_L01_005110E8_004F1638(void *, f32, f32, f32, s32);
extern s32 func_003D3CB0(void *, void *, s32, void *, void *);
extern f32 func_003C4138(f32 *, f32, f32);
extern s32 func_003A3BB8(s32, s32);
extern void func_L01_00511280_004F1638(void *, void *, f32);
/* Vertical motion of the jumping states for one frame: fall speed cap and gravity, the thruster
   or heli-pack high jump, the higher jump while the button is held, the double-jump push and a
   thrust table. */
void func_L01_004F1638(void) {
    vu0_v4 from_anchor, probe_end, probe_start;
    f32 rise_speed, risen, up_speed, fall_speed;
    s32 has_thruster, not_rising;
    s32 sound;
    Slot_4F1638_004F1638 *slot;
    Seq_4F1638_004F1638 *thrust;

    if (!((((Hero_4F1638_004F1638 *)&D_001A4BE0)->state == 0x1B && ((Hero_4F1638_004F1638 *)&D_001A4BE0)->timer < 3) || (((Hero_4F1638_004F1638 *)&D_001A4BE0)->state == 0x48 && ((Hero_4F1638_004F1638 *)&D_001A4BE0)->timer < 11))) {
        if (((Hero_4F1638_004F1638 *)&D_001A4BE0)->timer < ((Hero_4F1638_004F1638 *)&D_001A4BE0)->h47C) {
            func_L01_00511508_004F1638(&((Hero_4F1638_004F1638 *)&D_001A4BE0)->vel, &((Hero_4F1638_004F1638 *)&D_001A4BE0)->vel, 0.0f);
            func_L01_00510F08_004F1638(&((Hero_4F1638_004F1638 *)&D_001A4BE0)->vel, &((Hero_4F1638_004F1638 *)&D_001A4BE0)->vel, 0.0192000009f);
        } else if (((Hero_4F1638_004F1638 *)&D_001A4BE0)->b46C) {
            func_L01_00511508_004F1638(&((Hero_4F1638_004F1638 *)&D_001A4BE0)->vel, &((Hero_4F1638_004F1638 *)&D_001A4BE0)->vel, 0.0f);
            func_L01_00510F08_004F1638(&((Hero_4F1638_004F1638 *)&D_001A4BE0)->vel, &((Hero_4F1638_004F1638 *)&D_001A4BE0)->vel, 0.0216000006f);
        } else {
            func_L01_00510F08_004F1638(&((Hero_4F1638_004F1638 *)&D_001A4BE0)->vel, &((Hero_4F1638_004F1638 *)&D_001A4BE0)->vel, ((Hero_4F1638_004F1638 *)&D_001A4BE0)->gravity);
            fall_speed = func_L01_005114B0_004F1638(&((Hero_4F1638_004F1638 *)&D_001A4BE0)->vel);
            if (fall_speed < -((Hero_4F1638_004F1638 *)&D_001A4BE0)->f470) fall_speed = -((Hero_4F1638_004F1638 *)&D_001A4BE0)->f470;
            func_L01_00511508_004F1638(&((Hero_4F1638_004F1638 *)&D_001A4BE0)->vel, &((Hero_4F1638_004F1638 *)&D_001A4BE0)->vel, fall_speed);
        }
    }
    if (((Hero_4F1638_004F1638 *)&D_001A4BE0)->state == 0xE) {
        rise_speed = 0.140000015f;
        has_thruster = 0;
        if (D_00142CA2[0] != 0 && ((Hero_4F1638_004F1638 *)&D_001A4BE0)->h2884 == 0) has_thruster = func_L01_004E9238_004F1638(3) == 3;
        vec_sub_ab(&from_anchor, &((Hero_4F1638_004F1638 *)&D_001A4BE0)->pos, &((Hero_4F1638_004F1638 *)&D_001A4BE0)->anchor);
        risen = func_L01_005114B0_004F1638(&from_anchor);
        if (has_thruster) {
            if (((Hero_4F1638_004F1638 *)&D_001A4BE0)->b46E == 0) {
                func_L01_004F4F18_004F1638(4, (s32)((Hero_4F1638_004F1638 *)&D_001A4BE0)->moby, 0xD);
            } else {
                sound = ((Hero_4F1638_004F1638 *)&D_001A4BE0)->effect;
                if (sound != -1) {
                    slot = (Slot_4F1638_004F1638 *)(D_001A30B0 + sound * 128);
                    if (slot->owner == ((Hero_4F1638_004F1638 *)&D_001A4BE0)->moby && slot->active) func_003A4F28(sound);
                }
                ((Hero_4F1638_004F1638 *)&D_001A4BE0)->effect = -1;
            }
        }
        func_L01_005110E8_004F1638(&probe_start, 0.0f, 0.0f, 1.0f, 1);
        func_L01_005110E8_004F1638(&probe_end, 0.0f, 0.0f, 2.70000005f, 1);
        if (func_003D3CB0(&probe_start, &probe_end, 2, 0, 0) == 0) {
            if (risen > 2.79999995f) rise_speed *= 0.469999999f;
            else if (risen > 2.20000005f) rise_speed *= 0.699999988f;
        } else {
            if (risen > 2.09999990f) rise_speed *= 0.449999988f;
            else if (risen > 1.70000005f) rise_speed *= 0.699999988f;
        }
        rise_speed *= 1.25f;
        if (((Hero_4F1638_004F1638 *)&D_001A4BE0)->timer < 7) {
            up_speed = func_L01_005114B0_004F1638(&((Hero_4F1638_004F1638 *)&D_001A4BE0)->vel);
            if (up_speed < rise_speed) func_003C4138(&up_speed, rise_speed, 0.0600000024f);
            func_L01_00511508_004F1638(&((Hero_4F1638_004F1638 *)&D_001A4BE0)->vel, &((Hero_4F1638_004F1638 *)&D_001A4BE0)->vel, up_speed);
        }
    } else {
        not_rising = 0;
        if (((Hero_4F1638_004F1638 *)&D_001A4BE0)->rise_pending == 0.0f && ((Hero_4F1638_004F1638 *)&D_001A4BE0)->rise_applied == 0.0f) not_rising = 1;
        if ((D_001D52FC_004F1638->mask & func_003A3BB8(0x40, 0)) || not_rising || ((Hero_4F1638_004F1638 *)&D_001A4BE0)->state == 0x12) {
            if (((Hero_4F1638_004F1638 *)&D_001A4BE0)->f478 < ((Hero_4F1638_004F1638 *)&D_001A4BE0)->f4DC && !(((Hero_4F1638_004F1638 *)&D_001A4BE0)->h4E8 < ((Hero_4F1638_004F1638 *)&D_001A4BE0)->timer)) {
                ((Hero_4F1638_004F1638 *)&D_001A4BE0)->f478 += (((Hero_4F1638_004F1638 *)&D_001A4BE0)->f4DC - ((Hero_4F1638_004F1638 *)&D_001A4BE0)->f4D8) / (f32)((Hero_4F1638_004F1638 *)&D_001A4BE0)->h4E8;
                if (((Hero_4F1638_004F1638 *)&D_001A4BE0)->f4DC < ((Hero_4F1638_004F1638 *)&D_001A4BE0)->f478) ((Hero_4F1638_004F1638 *)&D_001A4BE0)->f478 = ((Hero_4F1638_004F1638 *)&D_001A4BE0)->f4DC;
                ((Hero_4F1638_004F1638 *)&D_001A4BE0)->rise_pending += sqrt_asm(2.0f * ((Hero_4F1638_004F1638 *)&D_001A4BE0)->f478 * ((Hero_4F1638_004F1638 *)&D_001A4BE0)->gravity) - ((Hero_4F1638_004F1638 *)&D_001A4BE0)->rise_applied - ((Hero_4F1638_004F1638 *)&D_001A4BE0)->rise_pending;
            }
        }
        if (!(((Hero_4F1638_004F1638 *)&D_001A4BE0)->timer < ((Hero_4F1638_004F1638 *)&D_001A4BE0)->h47C) && 0.0f < ((Hero_4F1638_004F1638 *)&D_001A4BE0)->rise_pending) {
            func_L01_00511280_004F1638(&((Hero_4F1638_004F1638 *)&D_001A4BE0)->vel, &((Hero_4F1638_004F1638 *)&D_001A4BE0)->vel, ((Hero_4F1638_004F1638 *)&D_001A4BE0)->rise_pending);
            ((Hero_4F1638_004F1638 *)&D_001A4BE0)->rise_applied += ((Hero_4F1638_004F1638 *)&D_001A4BE0)->rise_pending;
            ((Hero_4F1638_004F1638 *)&D_001A4BE0)->rise_pending = 0.0f;
        }
        if (((Hero_4F1638_004F1638 *)&D_001A4BE0)->b46D && !(((Hero_4F1638_004F1638 *)&D_001A4BE0)->timer < ((Hero_4F1638_004F1638 *)&D_001A4BE0)->seq.start) && ((Hero_4F1638_004F1638 *)&D_001A4BE0)->timer < ((Hero_4F1638_004F1638 *)&D_001A4BE0)->seq.end) {
            thrust = &((Hero_4F1638_004F1638 *)&D_001A4BE0)->seq;
            /* The thrust table: each step lasts n * 5 / 6 frames (rounded), and adds to the
               thrust. */
            thrust->count++;
            while (thrust->idx == -1 || thrust->count >= (thrust->steps[thrust->idx].n * 5 + 2) / 6) {
                thrust->idx++;
                thrust->count = 0;
                if (thrust->steps[thrust->idx].f0 != -999999.0f) thrust->value = thrust->steps[thrust->idx].f0 * 0.000400000019f;
            }
            if (thrust->count > 0) thrust->value += thrust->steps[thrust->idx].f4 * 0.000400000019f;
            func_L01_00511280_004F1638(&((Hero_4F1638_004F1638 *)&D_001A4BE0)->vel, &((Hero_4F1638_004F1638 *)&D_001A4BE0)->vel, thrust->value);
        }
    }
}
/* localdecomp:end func_L01_004F1638 */

/* localdecomp:start func_L01_004F1C88 */

typedef int u128_004F1C88 __attribute__((mode(TI)));
typedef union { u8 b[0x2900]; s8 c[0x2900]; s16 h[0x1480]; u16 uh[0x1480]; s32 i[0xA40]; f32 f[0xA40]; u128_004F1C88 q[0x290]; } Hero_004F1C88;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_004F1C88;
typedef struct { u8 x0[0x18]; f32 x18; u8 x1C[0x364]; u128_004F1C88 x380; } S_1E22C0_004F1C88;


#include "vu0.h"
extern char D_001A4BE0_004F1C88[];


extern char D_001A4D40[];
extern char D_001A508C[];
extern s32 D_L01_001D673C_004F1C88;
extern f32 D_L01_001DBE18;

extern S_1E22C0_004F1C88 D_L01_001E2A40_004F1C88;

extern void func_L01_004EE850_004F1C88(s32, f32);
extern void func_L01_004F1220(f32);
extern void func_L01_004F0558_004F1C88(f32, f32);
extern void func_L01_004EF128(f32, f32);
extern void func_L01_004EEDD0_004F1C88(s32, f32, f32, f32);
extern void func_L01_004EE388(void);
extern void func_L01_004EF6F0_004F1C88(void *, void *, f32, f32, s32);
extern void func_L01_00511588(void *, void *, f32);
extern void func_L01_00511178(void *, void *, f32);
extern f32 func_L01_00511408(void *);
extern void func_L01_00511508_004F1C88(void *, void *, f32);
extern void func_L01_004E5290(f32, f32, f32);
extern void func_0038CFB8(void *, void *, f32);
extern f32 func_003C4138_004F1C88(f32 *, f32, f32);
extern f32 func_0038D098_004F1C88(f32);
extern f32 func_0038D0B0_004F1C88(f32);
extern f32 func_0038CE68_004F1C88(void *, void *);
extern void func_0038D000(void *, void *, void *);
extern s32 func_L01_004606E8_004F1C88(s32, s32, s32, s32);
extern f32 func_0038DBA0(f32, f32);
extern void func_0038CF68_004F1C88(void *, void *, f32);
extern f32 func_L01_00448728_004F1C88(f32 *, f32, void *, f32, f32, f32, s32);
extern f32 func_0038DB00_004F1C88(f32, f32);
extern s32 func_003D5630(void);

/* Air control of the jumping states after push-off: turns the hero and steers his horizontal
   velocity, with special handling for some states, among them a long jump that slows when there
   is no ground ahead. */
void func_L01_004F1C88(void) {
    V4_004F1C88 point;
    V4_004F1C88 near_top;
    V4_004F1C88 near_bottom;
    V4_004F1C88 far_top;
    V4_004F1C88 far_bottom;
    f32 yaw;
    f32 flat_speed;
    s32 state = ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->i[0x25C4 / 4];

    if (state == 0xA2) {
        func_L01_004EE850_004F1C88(0, 0.194f);
        ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x1A0 / 4] = ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x98 / 4];
        func_L01_004F1220(0.028f);
        ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x1B4 / 4] = ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x174 / 4];
    } else if (state == 0xA) {
        func_L01_004F0558_004F1C88(0.7f, 0.0f);
        ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->q[0x160 / 16] = ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->q[0x9E0 / 16];
        ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x1B4 / 4] = ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x174 / 4];
    } else if (state == 0x10) {
        if (((Hero_004F1C88 *)D_001A4BE0_004F1C88)->i[0x1B8 / 4] >= 46) {
            func_003C4138_004F1C88(&((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x4F0 / 4], 0.010000001f, 0.0028000001f);
        }
        if (((Hero_004F1C88 *)D_001A4BE0_004F1C88)->i[0x1B8 / 4] < 46) {
            ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x1B0 / 4] = ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x424 / 4];
        } else {
            ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x1B0 / 4] = 0.07000001f;
        }
        func_L01_004EF128(0.0176f, 0.018000001f);
        func_L01_00511588(D_001A4CD0, D_001A4CD0, 0.0f);
        func_L01_00511178(D_001A4CD0, D_001A4CD0, ((Hero_004F1C88 *)D_001A4CD0)->f[0xC4 / 4]);
    } else if (state == 0x1B) {
        f32 d;

        if (((Hero_004F1C88 *)D_001A4BE0_004F1C88)->i[0x1B8 / 4] >= 34) {
            func_L01_004EEDD0_004F1C88(0, 0.057600003f, 0.28800002f, 0.30019665f);
            func_L01_004F1220(0.008f);
        }
        d = ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0xC18 / 4];
        if (13.0f <= d && d <= 30.0f) {
            if (d > 27.0f) {
                func_003C4138_004F1C88(&((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x48C / 4], 0.0f, 0.0032000002f);
            } else {
                func_003C4138_004F1C88(&((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x48C / 4], 0.040000003f, 0.0032000002f);
            }
        }
        point.y = 0.0f;
        point.x = ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x48C / 4];
        point.z = func_0038CE68_004F1C88(D_001A4BE0_004F1C88 + 0xF0, D_001A4BE0_004F1C88 + 0x20);
        func_0038D000(D_001A4BE0_004F1C88 + 0xF0, &point, D_001A4BE0_004F1C88);
    } else if (state == 0x48) {
        f32 d;

        d = ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0xC18 / 4];
        if (5.0f <= d && d <= 18.0f) {
            if (d > 15.0f) {
                func_003C4138_004F1C88(&((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x48C / 4], 0.0f, 0.0032000002f);
            } else {
                func_003C4138_004F1C88(&((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x48C / 4], 0.025000002f, 0.0032000002f);
            }
        }
        point.y = 0.0f;
        point.x = ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x48C / 4];
        point.z = func_0038CE68_004F1C88(D_001A4BE0_004F1C88 + 0xF0, D_001A4BE0_004F1C88 + 0x20);
        func_0038D000(D_001A4BE0_004F1C88 + 0xF0, &point, D_001A4BE0_004F1C88);
    } else if (state == 0xB) {
        s32 no_ground_ahead;

        if (((Hero_004F1C88 *)D_001A4BE0_004F1C88)->h[0x1434 / 2] != 0
            || (((Hero_004F1C88 *)D_001A4BE0_004F1C88)->i[0x16B0 / 4] == 1 && func_L01_004606E8_004F1C88(0x28, 2, 0, 0) != 0)) {
            func_L01_004EE388();
        } else {
            ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x1A0 / 4] = ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x494 / 4];
            ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->q[0x190 / 16] = ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->q[0x450 / 16];
            func_L01_004EEDD0_004F1C88(0, 0.057600003f, 0.28800002f, 0.13962635f);
        }
        if (((Hero_004F1C88 *)D_001A4BE0_004F1C88)->i[0x4A4 / 4] != 3) {
            ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x1B4 / 4] = ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x4A8 / 4];
        } else {
            ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x1B4 / 4] = 0.0f;
        }
        no_ground_ahead = 0;
        if (D_L01_001D673C_004F1C88 == 0 && ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x33C / 4] < 3.0f
            && ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->i[0x1B8 / 4] >= 12) {
            /* Look for ground 0.57 and then 5.5 units along the velocity. */
            func_0038CFB8(&point, D_001A4BE0_004F1C88 + 0x110, 0.57f);
            vec_add_ab(&point, &point, D_001A4BE0_004F1C88 + 0x80);
            point.z = ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x308 / 4];
            near_top = point;
            near_bottom = point;
            near_top.z += 2.0f;
            near_bottom.z -= 3.0f;
            if (func_003D3CB0(&near_top, &near_bottom, 2, 0, 0) == 0) {
                func_0038CFB8(&point, D_001A4BE0_004F1C88 + 0x110, 5.5f);
                vec_add_ab(&point, &point, D_001A4BE0_004F1C88 + 0x80);
                point.z = ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x308 / 4];
                far_top = point;
                far_bottom = point;
                far_top.z += 2.0f;
                far_bottom.z -= 3.0f;
                if (func_003D3CB0(&far_top, &far_bottom, 2, 0, 0) == 0) {
                    ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x4AC / 4] = 0.0f;
                    no_ground_ahead = 1;
                }
            }
        }
        if (((Hero_004F1C88 *)D_001A4BE0_004F1C88)->b[0x4FD] != 0) {
            if (no_ground_ahead == 0) {
                f32 wanted_speed = ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x2838 / 4] * 0.11000001f;
                if (wanted_speed < 0.040000003f) {
                    wanted_speed = 0.040000003f;
                }
                func_003C4138_004F1C88(&((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x4AC / 4], wanted_speed, 0.018800002f);
                ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x1B4 / 4] = ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x174 / 4];
            }
        } else if (((Hero_004F1C88 *)D_001A4BE0_004F1C88)->b[0x46E] != 0 && ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->h[0x47E / 2] < 10) {
            func_003C4138_004F1C88(&((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x4AC / 4], 0.0f, 0.0032000002f);
        } else if (no_ground_ahead == 0) {
            func_003C4138_004F1C88((f32 *)D_001A508C, 0.084f, 0.0032000002f);
        }
        if (((Hero_004F1C88 *)D_001A4BE0_004F1C88)->b[0x25F4] == 0) {
            ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0xF0 / 4] = func_0038D098_004F1C88(((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x490 / 4]) * ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x4AC / 4];
            ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0xF4 / 4] = func_0038D0B0_004F1C88(((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x490 / 4]) * ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x4AC / 4];
        } else {
            func_L01_00511588(&point, D_001A4BE0_004F1C88 + 0x440, ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x4AC / 4]);
            func_L01_00511508_004F1C88(&point, &point, 0.0f);
            func_L01_00511588(D_001A4BE0_004F1C88 + 0xF0, D_001A4BE0_004F1C88 + 0xF0, 0.0f);
            vec_add_ab(D_001A4BE0_004F1C88 + 0xF0, D_001A4BE0_004F1C88 + 0xF0, &point);
        }
        if (((Hero_004F1C88 *)D_001A4BE0_004F1C88)->b[0x25F4] == 0 && ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->b[0x4FD] == 0) {
            f32 s = ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x4A8 / 4]
                  * func_0038D0B0_004F1C88(func_0038DBA0(((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x494 / 4], ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x490 / 4]));
            ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0xF0 / 4] += func_0038D098_004F1C88(((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x494 / 4]) * s;
            ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0xF4 / 4] += func_0038D0B0_004F1C88(((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x494 / 4]) * s;
        }
        func_L01_004F0558_004F1C88(0.7f, 0.0f);
        *(u128_004F1C88 *)(D_001A4BE0_004F1C88 + 0x160) = *(u128_004F1C88 *)(D_001A4BE0_004F1C88 + 0x160 + 0x880);
    } else if (state == 0x11) {
        char *target = D_001A4BE0_004F1C88 + 0x190;

        ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x1A0 / 4] = ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x4CC / 4];
        ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->q[0x190 / 16] = ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->q[0x4C0 / 16];
        if (((Hero_004F1C88 *)D_001A4BE0_004F1C88)->i[0x1B8 / 4] >= 8) {
            func_L01_004EEDD0_004F1C88(-1, 0.060480002f, 0.28800002f, 0.23736478f);
        }
        if (((Hero_004F1C88 *)D_001A4BE0_004F1C88)->i[0x1B8 / 4] >= 7) {
            if (((Hero_004F1C88 *)D_001A4BE0_004F1C88)->h[0x368 / 2] == 0) {
                ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0xF0 / 4] = func_0038D098_004F1C88(((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x1A0 / 4]) * 0.09800001f;
                ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0xF4 / 4] = func_0038D0B0_004F1C88(((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x1A0 / 4]) * 0.09800001f;
            } else {
                    func_L01_00511588(D_001A4BE0_004F1C88 + 0xF0, D_001A4BE0_004F1C88 + 0xF0, 0.0f);
                func_0038CF68_004F1C88(&point, target, 0.09800001f);
                vec_add_ab(D_001A4BE0_004F1C88 + 0xF0, D_001A4BE0_004F1C88 + 0xF0, &point);
            }
        }
        ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x1B4 / 4] = ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x174 / 4];
    } else if (state == 0x86 && D_L01_001D673C_004F1C88 == 0) {
        func_L01_004EEDD0_004F1C88(0, 0.057600003f, 0.28800002f, ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x464 / 4]);
        ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x1B4 / 4] = 0.0f;
    } else {
        f32 accel;

        if (((Hero_004F1C88 *)D_001A4BE0_004F1C88)->i[0x25C4 / 4] == 0x2C) {
            f32 r;

            yaw = ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x98 / 4];
            ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x1A8 / 4] = func_L01_00448728_004F1C88(&yaw, ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x1A0 / 4], D_001A4BE0_004F1C88 + 0x1A4, 0.02592f, 0.28800002f, 0.14660767f, 0);
            r = func_0038DB00_004F1C88(yaw, ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x98 / 4]);
            func_L01_004E5290(0.0f, 0.0f, r);
        } else {
            f32 a;

            point = *(V4_004F1C88 *)(D_001A4BE0_004F1C88 + 0x190);
            a = ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x1A0 / 4];

            if (((Hero_004F1C88 *)D_001A4BE0_004F1C88)->h[0x1434 / 2] != 0
                || (((Hero_004F1C88 *)D_001A4BE0_004F1C88)->i[0x16B0 / 4] == 1 && func_L01_004606E8_004F1C88(0x28, 2, 0, 0) != 0)) {
                ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x1A0 / 4] = D_L01_001E2A40_004F1C88.x18;
                ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->q[0x190 / 16] = D_L01_001E2A40_004F1C88.x380;
            }
            func_L01_004EEDD0_004F1C88(0, 0.057600003f, 0.28800002f, ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x464 / 4]);
            if (((Hero_004F1C88 *)D_001A4BE0_004F1C88)->h[0x1434 / 2] != 0
                || (((Hero_004F1C88 *)D_001A4BE0_004F1C88)->i[0x16B0 / 4] == 1 && func_L01_004606E8_004F1C88(0x28, 2, 0, 0) != 0)) {
                ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x1438 / 4] = a;
                ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->q[0x1420 / 16] = *(u128_004F1C88 *)&point;
                ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x1A0 / 4] = a;
                ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->q[0x190 / 16] = *(u128_004F1C88 *)&point;
            }
        }
        accel = 0.008f;
        func_L01_004F0558_004F1C88(0.7f, 0.0f);
        *(u128_004F1C88 *)(D_001A4BE0_004F1C88 + 0x160) = *(u128_004F1C88 *)(D_001A4BE0_004F1C88 + 0x160 + 0x880);
        if (((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x1B0 / 4] < D_L01_001DBE18 * 0.020000001f * 0.2f) {
            if (((Hero_004F1C88 *)D_001A4BE0_004F1C88)->i[0x25CC / 4] == 2) {
                f32 rate;

                rate = ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0xA04 / 4];
                if (((Hero_004F1C88 *)D_001A4BE0_004F1C88)->b[0x1474] != 0) {
                    rate = 6.8e-05f;
                }
                flat_speed = func_L01_00511408(D_001A4BE0_004F1C88 + 0xF0);
                func_003C4138_004F1C88(&flat_speed, 0.0f, rate);
                func_L01_00511588(D_001A4BE0_004F1C88 + 0xF0, D_001A4BE0_004F1C88 + 0xF0, flat_speed);
                return;
            }
            if (((Hero_004F1C88 *)D_001A4BE0_004F1C88)->h[0x36A / 2] != 0) {
                accel = 0.0044f;
            } else if (((Hero_004F1C88 *)D_001A4BE0_004F1C88)->h[0x4F4 / 2] != 0) {
                accel = 0.00080000004f;
            } else {
                accel = 0.0032000002f;
            }
        }
        if (((Hero_004F1C88 *)D_001A4BE0_004F1C88)->h[0x4F8 / 2] != 0 && ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->b[0x1474] != 0) {
            accel = 0.00020000001f;
            if (((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x2838 / 4] > 0.9f) {
                func_L01_004EF6F0_004F1C88(&point, &near_top, 0.5f, -1.5f, 0);
                point.x += func_0038D098_004F1C88(((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x1A0 / 4]) * 0.7f;
                point.y += func_0038D0B0_004F1C88(((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x1A0 / 4]) * 0.7f;
                near_top.x += func_0038D098_004F1C88(((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x1A0 / 4]) * 0.7f;
                near_top.y += func_0038D0B0_004F1C88(((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x1A0 / 4]) * 0.7f;
                if (func_003D3CB0(&point, &near_top, 2, 0, 0) != 0 && func_003D5630() != 7) {
                    ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x1B0 / 4] = 0.10000001f;
                    accel = 0.004f;
                }
            }
            if (((Hero_004F1C88 *)D_001A4BE0_004F1C88)->i[0x25C4 / 4] == 0xF) {
                accel = 0.0012f;
                func_L01_004EE850_004F1C88(0, 0.050000004f);
            }
            if (((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x340 / 4] > 0.2617994f) {
                ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x1B0 / 4] = 0.0f;
                accel = ((Hero_004F1C88 *)D_001A4BE0_004F1C88)->f[0x340 / 4] * 0.0036000002f / 0.7853982f;
            }
        }
        func_L01_004F1220(accel);
    }
}
/* localdecomp:end func_L01_004F1C88 */

/* localdecomp:start func_L01_004F2880 */
#include "vu0.h"
typedef struct {
    vu0_q start;
    u8 p10[0x80-0x10]; vu0_v4 pos;
    u8 p90[8]; f32 yaw;
    u8 p9c[0x190-0x9c]; vu0_q saved;
    f32 saved_yaw;
    u8 p1a4[0xba0-0x1a4]; vu0_v4 delta;
    u8 pbb0[0xbc4-0xbb0]; void *target; s32 active; f32 angle;
    u8 pbd0[0x1434-0xbd0]; s16 lock;
    u8 p1436[0x16b0-0x1436]; s32 mode;
    u8 p16b4[0x2838-0x16b4]; f32 mag;
} Hero_004F2880;
extern s32 func_L01_004606E8(s32,s32,s32,s32);
extern void func_L01_004EE850(s32,f32);
extern void *func_L01_004E9980(f32,f32,f32,f32,void *,s32,s32);
extern f32 func_0038D160(f32,f32);
extern void func_L01_00511508(void *,void *,f32);
/* Picks the attack's target within range, cone and rise, aiming along the stick direction when
   the stick is pushed and there is no strafe lock. Records the target and the direction and yaw
   to attack in, falling back to the aim direction without one. */
void func_L01_004F2880(f32 range, f32 cone, f32 max_rise) {
    Hero_004F2880 *hero=(Hero_004F2880 *)&D_001A4BE0;
    vu0_q aim_direction;
    f32 aim_yaw;
    u8 *target_moby;
    if (hero->active != 0) return;
    aim_direction=hero->start;
    aim_yaw=hero->yaw;
    if (hero->mag > 0.5f && hero->lock == 0 &&
        (hero->mode != 1 || func_L01_004606E8(40,2,0,0)==0)) {
        func_L01_004EE850(0,1.0f);
        aim_direction=hero->saved;
        hero->active=1;
        hero->target=0;
        aim_yaw=hero->saved_yaw;
    }
    target_moby=func_L01_004E9980(range,aim_yaw,cone,max_rise,&aim_direction,-1,0);
    if (target_moby != 0 && (((Hero_004F2880 *)&D_001A4BE0)->target == 0 || ((Hero_004F2880 *)&D_001A4BE0)->active != 0)) {
        ((Hero_004F2880 *)&D_001A4BE0)->angle=func_0038D160(*(f32 *)(target_moby+0x10)-((Hero_004F2880 *)&D_001A4BE0)->pos.x,*(f32 *)(target_moby+0x14)-((Hero_004F2880 *)&D_001A4BE0)->pos.y);
        vec_sub_ab(&((Hero_004F2880 *)&D_001A4BE0)->delta,target_moby+0x10,&((Hero_004F2880 *)&D_001A4BE0)->pos);
        ((Hero_004F2880 *)&D_001A4BE0)->target=target_moby;
    } else {
        ((Hero_004F2880 *)&D_001A4BE0)->angle=aim_yaw;
        *(vu0_q *)&((Hero_004F2880 *)&D_001A4BE0)->delta=aim_direction;
    }
    func_L01_00511508(&((Hero_004F2880 *)&D_001A4BE0)->delta,&((Hero_004F2880 *)&D_001A4BE0)->delta,0.0f);
}
/* localdecomp:end func_L01_004F2880 */

/* localdecomp:start func_L01_004F2A08 */
typedef int s128_4F2A08 __attribute__((mode(TI)));
typedef union {
    s128_4F2A08 q;
    struct {
        f32 x;
        f32 y;
        f32 z;
        f32 w;
    } v;
} V_4F2A08;
typedef struct {
    u8 pad0[0x60];
    f32 target_x;
    f32 target_y;
    f32 target_z;
    u8 pad6C[0xA4 - 0x6C];
    f32 gain;
    f32 damping;
    f32 one;
} Spring_4F2A08;
/* the hero's joint springs (43, from D_L01_002F4540) */
typedef struct {
    Spring_4F2A08 root;
    Spring_4F2A08 waist;
    Spring_4F2A08 chest;
    Spring_4F2A08 neck;
    Spring_4F2A08 legs[4];
    Spring_4F2A08 other_clavicle;
    Spring_4F2A08 gun_clavicle;
    Spring_4F2A08 elbow;
    Spring_4F2A08 spring11;
    Spring_4F2A08 eyes;
    Spring_4F2A08 tail[4];
} Springs_4F2A08;
typedef struct {
    u8 pad0[0x40];
    u8 matrix[0x40]; /* 0x40: his rotation */
    V_4F2A08 pos; /* 0x80 */
    u8 pad90[0x35C - 0x90];
    s32 ground_moby;
    u8 pad360[0x368 - 0x360];
    s16 on_slope;
    u8 pad36A[0x25C4 - 0x36A];
    s32 state;
    u8 pad25C8[0x25EB - 0x25C8];
    u8 firing_held;
    u8 hold_type; /* 0 none, 1 one hand, 2 both */
    u8 pad25ED[0x25F4 - 0x25ED];
    u8 b25F4; /* 1: the clavicles drop near (330, 245, 138) */
    u8 pad25F5[0x2874 - 0x25F5];
    s16 gun_arm_raised;
} H_4F2A08;
extern s32 D_001D545C; /* the level */
extern Springs_4F2A08 D_L01_002F4540;
extern void func_0038D028(f32 *out, void *a, void *b);
extern f32 func_0038CF00(void *a, void *b);
extern void func_L01_004E63A8(f32 gain, f32 damping);

/* hero_slope_lean: on a slope, not firing a held gun, the waist leans with the ground's tilt
   (up to 21 deg; 7 deg with a gun), the neck half of it back, the clavicles against it with a
   gun not raised; the tail too. */
void func_L01_004F2A08(void) {
    V_4F2A08 v; /* the ground's down in his frame, then a spot */
    f32 limit;
    f32 lean;
    f32 tilt;
    f32 tail;
    s32 near;

    if (D_001D545C == 21) {
        return;
    }
    if ((*(H_4F2A08 *)&D_001A4BE0).on_slope != 0 && (*(H_4F2A08 *)&D_001A4BE0).firing_held == 0) {
        v.q = 0;
        v.v.z = -1.0f;
        func_0038D028(&v.v.x, &v, (*(H_4F2A08 *)&D_001A4BE0).matrix);
        func_L01_004E63A8(0.018720001f, 0.432000041f);
        limit = 0.366519153f; /* 21 deg */
        if ((*(H_4F2A08 *)&D_001A4BE0).state == 0x72) {
            limit = 0.0872664601f; /* 5 deg */
        } else if ((*(H_4F2A08 *)&D_001A4BE0).state == 0x73 || (*(H_4F2A08 *)&D_001A4BE0).state == 4) {
            limit = 0.191986218f; /* 11 deg */
        }
        if ((*(H_4F2A08 *)&D_001A4BE0).hold_type != 0 && limit > 0.122173049f) {
            limit = 0.122173049f; /* 7 deg with a gun */
        }
        if ((*(H_4F2A08 *)&D_001A4BE0).ground_moby != 0 && limit > 0.157079637f) {
            limit = 0.157079637f; /* 9 deg on a moby */
        }
        if ((*(H_4F2A08 *)&D_001A4BE0).gun_arm_raised == 0) {
            lean = v.v.x * 0.698131680f; /* 40 deg */
            if (lean > limit) {
                lean = limit;
            } else if (lean < -limit) {
                lean = -limit;
            }
            D_L01_002F4540.waist.target_y = lean;
            D_L01_002F4540.neck.target_y = -lean * 0.5f;
            if ((*(H_4F2A08 *)&D_001A4BE0).hold_type != 0) {
                D_L01_002F4540.other_clavicle.target_y = -lean;
                D_L01_002F4540.gun_clavicle.target_y = -lean;
            }
        }
        tilt = -v.v.y * 0.698131680f;
        if (tilt > limit) {
            tilt = limit;
        } else if (tilt < -limit) {
            tilt = -limit;
        }
        D_L01_002F4540.waist.target_x = tilt;
        D_L01_002F4540.neck.target_x = -tilt * 0.25f;
        tail = -v.v.x * 1.22173047f; /* 70 deg */
        if (tail > 0.994837642f) {
            tail = 0.994837642f; /* 57 deg */
        }
        if (tail < -0.122173049f) {
            tail = -0.122173049f;
        }
        if (v.v.z > 0.850000024f) {
            if (tail < 1.39626336f) {
                tail = 1.39626336f; /* 80 deg */
            }
        } else if (v.v.z > 0.5f) {
            if (tail < 1.22173047f) {
                tail = 1.22173047f;
            }
        }
        tilt = v.v.y * 1.22173047f;
        D_L01_002F4540.tail[0].target_y = tail * 0.569999993f;
        D_L01_002F4540.tail[1].target_y = tail * 0.5f;
        D_L01_002F4540.tail[2].target_y = tail * 0.5f;
        D_L01_002F4540.tail[3].target_y = tail * 0.349999994f;
        if (tilt > 1.22173047f) {
            tilt = 1.22173047f;
        } else if (tilt < -1.22173047f) {
            tilt = -1.22173047f;
        }
        D_L01_002F4540.tail[3].target_x = tilt;
        D_L01_002F4540.tail[0].target_x = tilt * 0.699999988f;
        D_L01_002F4540.tail[1].target_x = tilt * 0.699999988f;
        D_L01_002F4540.tail[2].target_x = tilt * 0.699999988f;
    }
    if ((*(H_4F2A08 *)&D_001A4BE0).b25F4 == 1) {
        v.q = 0;
        v.v.x = 330.0f;
        v.v.y = 245.0f;
        v.v.z = 138.0f;
        near = 0;
        if (func_0038CF00(&(*(H_4F2A08 *)&D_001A4BE0).pos, &v) < 35.0f) {
            near = 1;
        }
        if ((*(H_4F2A08 *)&D_001A4BE0).hold_type != 0 && near) {
            D_L01_002F4540.gun_clavicle.gain = 0.0720000044f;
            D_L01_002F4540.gun_clavicle.damping = 0.432000041f;
            D_L01_002F4540.gun_clavicle.target_y = -0.226892799f;
            D_L01_002F4540.other_clavicle.gain = 0.0720000044f;
            D_L01_002F4540.other_clavicle.damping = 0.432000041f;
            D_L01_002F4540.other_clavicle.target_y = -0.226892799f;
        }
    }
}
/* localdecomp:end func_L01_004F2A08 */

/* localdecomp:start func_L01_004F2E68 */
#include "vu0.h"
typedef struct {
    u8 pad_0[0x98];
    f32 yaw; /* 0x98: rot.z */
    u8 pad_9C[0x118 - 0x9C];
    f32 vel_z; /* 0x118: vel.z */
    u8 pad_11C[0x174 - 0x11C];
    f32 speed_own_b; /* 0x174 */
    u8 pad_178[0x1A0 - 0x178];
    f32 move_angle; /* 0x1A0 */
    f32 yaw_rate; /* 0x1A4 */
    f32 turn_left; /* 0x1A8 */
    u8 pad_1AC[0x1B8 - 0x1AC];
    s32 state_timer; /* 0x1B8 */
    u8 pad_1BC[0x3EF - 0x1BC];
    u8 skid; /* 0x3EF: skid flag of the walk */
    u8 pad_3F0[0x1420 - 0x3F0];
    f32 strafe_vec[4]; /* 0x1420: lock-on block +0x00 */
    u8 pad_1430[0x1434 - 0x1430];
    s16 lockon_strafing; /* 0x1434 */
    u8 lockon_strafe_back; /* 0x1436 */
    u8 pad_1437;
    f32 lockon_strafe_heading; /* 0x1438 */
    u8 pad_143C[0x16B0 - 0x143C];
    s32 camera_mode; /* 0x16B0: 0 follow, 1 lock-strafe, 2 first person */
    u8 pad_16B4[0x25C4 - 0x16B4];
    s32 state; /* 0x25C4 */
    s32 substate; /* 0x25C8 */
    s32 state_type; /* 0x25CC */
    u8 pad_25D0[0x25EC - 0x25D0];
    u8 hold_type; /* 0x25EC: 0 none, 1 one hand, 2 both */
    u8 pad_25ED[0x25F4 - 0x25ED];
    u8 clavicles_near; /* 0x25F4 */
    u8 pad_25F5[0x2838 - 0x25F5];
    f32 stick_mag; /* 0x2838 */
} H_4F2E68;

extern void func_L01_004E6390(f32 a, f32 b);
extern void func_L01_004E63C0(f32 a, f32 b);
extern void func_L01_004E63D8(f32 a, f32 b);
extern f32 func_0038DB00(f32 a, f32 b);
extern f32 func_0038DAB8(f32 a, f32 b);
extern f32 func_0038D0B0(f32 a);
extern f32 func_0038D098(f32 a);
extern f32 func_003C4138(f32 *, f32, f32);
extern s32 func_L01_004606E8(s32, s32, s32, s32);
extern f32 func_L01_004F4E20_004F2E68(void *a0, void *a1);

/* hero_body_twist: procedural joint offsets on top of the animation. Sideways strafing
   turns the root by the strafe's angle to the hero's yaw; the walk, the glide and the
   jumps lean the body by the turn and the yaw rate. */
void func_L01_004F2E68(void)
{

    if ((*(H_4F2E68 *)&D_001A4BE0).lockon_strafing != 0 || ((*(H_4F2E68 *)&D_001A4BE0).camera_mode == 1 && func_L01_004606E8(0x28, 2, 0, 0) != 0)) {
        if (0.150000006f < (*(H_4F2E68 *)&D_001A4BE0).stick_mag && (*(H_4F2E68 *)&D_001A4BE0).state != 0x0B && (*(H_4F2E68 *)&D_001A4BE0).state != 0x66 && (*(H_4F2E68 *)&D_001A4BE0).state != 0x69
            && (*(H_4F2E68 *)&D_001A4BE0).lockon_strafe_back == 0) {
            /* sideways strafe: the root turns to the strafe heading, minus the hero's yaw */
            f32 lean;

            D_L01_002F4540.root.gain = 0.0532800034f;
            D_L01_002F4540.waist.gain = 0.0360000022f;
            D_L01_002F4540.root.damping = 0.388800025f;
            D_L01_002F4540.waist.damping = 0.388800025f;
            if ((*(H_4F2E68 *)&D_001A4BE0).clavicles_near != 0) {
                lean = func_L01_004F4E20_004F2E68((*(H_4F2E68 *)&D_001A4BE0).strafe_vec, 0);
            } else {
                lean = func_0038DB00((*(H_4F2E68 *)&D_001A4BE0).lockon_strafe_heading, (*(H_4F2E68 *)&D_001A4BE0).yaw);
            }
            D_L01_002F4540.root.target_z = lean;
            D_L01_002F4540.waist.target_z = -lean;
            return;
        }
    }

    if ((*(H_4F2E68 *)&D_001A4BE0).state == 2) {
        f32 damping = 0.200000003f;
        f32 gain = 0.0399999991f;
        func_L01_004E6390(gain, damping);
        func_L01_004E63A8(gain, damping);
        func_L01_004E63C0(gain, damping);
        func_L01_004E63D8(0.0199999996f, damping);
        if ((*(H_4F2E68 *)&D_001A4BE0).substate == 1) {
            f32 lean;
            f32 c;

            lean = (*(H_4F2E68 *)&D_001A4BE0).yaw_rate * 17.0f;
            if (1.39999998f < lean) {
                lean = 1.39999998f;
            } else if (lean < -1.39999998f) {
                lean = -1.39999998f;
            }
            {
                f32 lim = fabs_asm((*(H_4F2E68 *)&D_001A4BE0).turn_left);
                if (lim * 3.0f < lean) {
                    lean = lim * 3.0f;
                } else {
                    lim = -lim;
                    if (lean < lim * 3.0f) {
                        lean = lim * 3.0f;
                    }
                }
            }
            if ((*(H_4F2E68 *)&D_001A4BE0).skid != 0) {
                if (1.10000002f < lean) {
                    lean = 1.10000002f;
                } else if (lean < -1.10000002f) {
                    lean = -1.10000002f;
                }
                func_L01_004E63A8(0.0791999996f, 0.432000041f);
                func_L01_004E63D8(0.100800008f, 0.432000041f);
                {
                    f32 lim = fabs_asm((*(H_4F2E68 *)&D_001A4BE0).turn_left);
                    if (lim < lean) {
                        lean = lim;
                    } else if (lean < -lim) {
                        lean = -lim;
                    }
                }
            }
            c = -lean;
            D_L01_002F4540.root.target_x = c * 0.109999999f;
            if ((*(H_4F2E68 *)&D_001A4BE0).skid != 0) {
                D_L01_002F4540.root.target_x = D_L01_002F4540.root.target_x * 0.25f;
            }
            {
                f32 speed = (*(H_4F2E68 *)&D_001A4BE0).speed_own_b / 0.114000008f;
                if (1.0f < speed) {
                    speed = 1.0f;
                }
                if (speed < 0.0f) {
                    speed = 0.0f;
                }
                D_L01_002F4540.root.target_x = D_L01_002F4540.root.target_x * speed;
            }
            D_L01_002F4540.waist.target_z = lean * 0.310000002f;
            if ((*(H_4F2E68 *)&D_001A4BE0).skid != 0) {
                D_L01_002F4540.waist.target_z = 0.0f;
            }
            {
            f32 a = fabs_asm(lean);
            D_L01_002F4540.chest.target_x = lean * -0.150000006f;
            D_L01_002F4540.neck.target_y = a * -0.150000006f;
            D_L01_002F4540.tail[0].target_z = c * 0.349999994f;
            D_L01_002F4540.neck.target_z = lean * 0.699999988f;
            D_L01_002F4540.tail[1].target_z = c * 0.300000012f;
            D_L01_002F4540.neck.target_x = a * 0.159999996f;
            D_L01_002F4540.tail[1].target_y = a * 0.200000003f;
            D_L01_002F4540.tail[2].target_z = c * 0.300000012f;
            D_L01_002F4540.tail[0].target_y = a * 0.349999994f;
            D_L01_002F4540.tail[3].target_z = c * 0.300000012f;
            }
            return;
        }
        {
        f32 turn_copy = (*(H_4F2E68 *)&D_001A4BE0).turn_left;
        f32 step;
        f32 c;

        if ((*(H_4F2E68 *)&D_001A4BE0).stick_mag < 0.800000012f && (*(H_4F2E68 *)&D_001A4BE0).state_timer < 33) {
            step = (f32)(33 - (*(H_4F2E68 *)&D_001A4BE0).state_timer) * 0.0872664601f;
            func_003C4138(&turn_copy, 0.0f, step);
        }
        c = turn_copy * 0.5f;
        if (0.800000012f < c) {
            c = 0.800000012f;
        } else if (c < -0.800000012f) {
            c = -0.800000012f;
        }
        c = c * fabs_asm(c) * 1.25f;
        D_L01_002F4540.waist.target_z = c;
        D_L01_002F4540.neck.target_z = c;
        D_L01_002F4540.neck.target_y = fabs_asm(c) * 0.25f;
        D_L01_002F4540.tail[0].target_z = -c * 0.349999994f;
        D_L01_002F4540.tail[1].target_z = -c * 0.300000012f;
        D_L01_002F4540.tail[2].target_z = -c * 0.300000012f;
        D_L01_002F4540.tail[3].target_z = -c * 0.300000012f;
        }
        return;
    }

    if ((*(H_4F2E68 *)&D_001A4BE0).state == 8) {
        f32 c;
        f32 a;

        func_L01_004E6390(0.00800000038f, 0.0799999982f);
        func_L01_004E63A8(0.0149999997f, 0.0799999982f);
        func_L01_004E63C0(0.0149999997f, 0.0799999982f);
        func_L01_004E63D8(0.00800000038f, 0.100000001f);
        c = (*(H_4F2E68 *)&D_001A4BE0).turn_left * 1.60000002f;
        if (1.25f < c) {
            c = 1.25f;
        } else if (c < -1.25f) {
            c = -1.25f;
        }
        D_L01_002F4540.root.target_x = -c * 0.519999981f;
        if (0.280000001f < D_L01_002F4540.root.target_x) {
            D_L01_002F4540.root.target_x = 0.280000001f;
        } else if (D_L01_002F4540.root.target_x < -0.280000001f) {
            D_L01_002F4540.root.target_x = -0.280000001f;
        }
        D_L01_002F4540.neck.target_z = c * 1.20000005f;
        D_L01_002F4540.waist.target_z = c * 0.579999983f;
        D_L01_002F4540.chest.target_x = c * -0.280000001f;
        if (0.600000024f < D_L01_002F4540.neck.target_z) {
            D_L01_002F4540.neck.target_z = 0.600000024f;
        } else if (D_L01_002F4540.neck.target_z < -0.600000024f) {
            D_L01_002F4540.neck.target_z = -0.600000024f;
        }
        D_L01_002F4540.neck.target_y = fabs_asm(c) * 0.200000003f;
        if (0.200000003f < D_L01_002F4540.neck.target_y) {
            D_L01_002F4540.neck.target_y = 0.200000003f;
        } else if (D_L01_002F4540.neck.target_y < -0.200000003f) {
            D_L01_002F4540.neck.target_y = -0.200000003f;
        }
        D_L01_002F4540.neck.target_x = fabs_asm(c) * 0.159999996f;
        D_L01_002F4540.tail[0].target_z = -c * 0.349999994f;
        D_L01_002F4540.tail[1].target_z = -c * 0.300000012f;
        D_L01_002F4540.tail[2].target_z = -c * 0.300000012f;
        D_L01_002F4540.tail[3].target_z = -c * 0.300000012f;
        return;
    }

    if ((*(H_4F2E68 *)&D_001A4BE0).state == 0x87) {
        f32 c;
        f32 a;
        f32 step;
        func_L01_004E6390(0.0170000009f, 0.330000013f);
        func_L01_004E63A8(0.0149999997f, 0.25f);
        func_L01_004E63C0(0.0149999997f, 0.25f);
        func_L01_004E63D8(0.00800000038f, 0.25f);
        c = (*(H_4F2E68 *)&D_001A4BE0).turn_left * 0.699999988f;
        if (1.20000005f < c) {
            c = 1.20000005f;
        } else if (c < -1.20000005f) {
            c = -1.20000005f;
        }
        D_L01_002F4540.root.target_x = -c * 0.519999981f;
        if (0.280000001f < D_L01_002F4540.root.target_x) {
            D_L01_002F4540.root.target_x = 0.280000001f;
        } else if (D_L01_002F4540.root.target_x < -0.280000001f) {
            D_L01_002F4540.root.target_x = -0.280000001f;
        }
        D_L01_002F4540.neck.target_z = c * 1.20000005f;
        D_L01_002F4540.waist.target_z = c * 0.579999983f;
        D_L01_002F4540.chest.target_x = c * -0.280000001f;
        if (0.600000024f < D_L01_002F4540.neck.target_z) {
            D_L01_002F4540.neck.target_z = 0.600000024f;
        } else if (D_L01_002F4540.neck.target_z < -0.600000024f) {
            D_L01_002F4540.neck.target_z = -0.600000024f;
        }
        D_L01_002F4540.neck.target_x = fabs_asm(c) * 0.159999996f;
        D_L01_002F4540.root.target_y = func_0038DAB8(D_L01_002F4540.root.target_y, -0.122173049f);
        if (0.100000001f < (*(H_4F2E68 *)&D_001A4BE0).stick_mag) {
            a = func_0038DB00((*(H_4F2E68 *)&D_001A4BE0).move_angle, (*(H_4F2E68 *)&D_001A4BE0).yaw);
            step = (*(H_4F2E68 *)&D_001A4BE0).stick_mag * 0.610865235f;
            D_L01_002F4540.root.target_x = -func_0038D0B0(a) * step;
            D_L01_002F4540.root.target_y = func_0038DAB8(D_L01_002F4540.root.target_y, func_0038D098(a) * step);
            if (0.471238881f < D_L01_002F4540.root.target_x) {
                D_L01_002F4540.root.target_x = 0.471238881f;
            } else if (D_L01_002F4540.root.target_x < -0.471238881f) {
                D_L01_002F4540.root.target_x = -0.471238881f;
            }
            if (0.471238881f < D_L01_002F4540.root.target_y) {
                D_L01_002F4540.root.target_y = 0.471238881f;
            } else if (D_L01_002F4540.root.target_y < -0.471238881f) {
                D_L01_002F4540.root.target_y = -0.471238881f;
            }
        }
        D_L01_002F4540.other_clavicle.gain = 0.0250000004f;
        D_L01_002F4540.other_clavicle.damping = 0.370000005f;
        D_L01_002F4540.gun_clavicle.gain = 0.0250000004f;
        D_L01_002F4540.gun_clavicle.damping = 0.370000005f;
        {
            f32 lean;
            s32 arm_one = 1;
            s32 arm_two = 1;
            if ((*(H_4F2E68 *)&D_001A4BE0).hold_type == 1) {
                arm_two = 0;
            } else if ((*(H_4F2E68 *)&D_001A4BE0).hold_type == 2) {
                arm_one = 0;
                arm_two = 0;
            }
            lean = func_0038DAB8((*(H_4F2E68 *)&D_001A4BE0).vel_z * 5.0f, 0.296705961f);
            if (arm_one != 0) {
                D_L01_002F4540.other_clavicle.target_z = -0.34906584f;
                D_L01_002F4540.other_clavicle.target_x = -lean;
                if (0.610865235f < -lean) {
                    D_L01_002F4540.other_clavicle.target_x = 0.610865235f;
                } else if (-lean < -0.610865235f) {
                    D_L01_002F4540.other_clavicle.target_x = -0.610865235f;
                }
            }
            if (arm_two != 0) {
                D_L01_002F4540.gun_clavicle.target_x = lean;
                D_L01_002F4540.gun_clavicle.target_z = 0.34906584f;
                if (0.610865235f < lean) {
                    D_L01_002F4540.gun_clavicle.target_x = 0.610865235f;
                } else if (lean < -0.610865235f) {
                    D_L01_002F4540.gun_clavicle.target_x = -0.610865235f;
                }
            }
        }
        D_L01_002F4540.neck.target_y = -(*(H_4F2E68 *)&D_001A4BE0).vel_z * 7.69999981f;
        if (0.645771801f < D_L01_002F4540.neck.target_y) {
            D_L01_002F4540.neck.target_y = 0.645771801f;
        } else if (D_L01_002F4540.neck.target_y < -0.645771801f) {
            D_L01_002F4540.neck.target_y = -0.645771801f;
        }
        D_L01_002F4540.tail[0].target_z = -c * 0.349999994f;
        D_L01_002F4540.tail[1].target_z = -c * 0.300000012f;
        D_L01_002F4540.tail[2].target_z = -c * 0.300000012f;
        D_L01_002F4540.tail[3].target_z = -c * 0.300000012f;
        return;
    }

    if ((*(H_4F2E68 *)&D_001A4BE0).state_type == 2 || (*(H_4F2E68 *)&D_001A4BE0).state_type == 4) {
        f32 c;
        func_L01_004E6390(0.0399999991f, 0.200000003f);
        func_L01_004E63A8(0.0399999991f, 0.200000003f);
        func_L01_004E63C0(0.0399999991f, 0.200000003f);
        func_L01_004E63D8(0.0199999996f, 0.200000003f);
        c = (*(H_4F2E68 *)&D_001A4BE0).turn_left;
        if (1.39999998f < c) {
            c = 1.39999998f;
        } else if (c < -1.39999998f) {
            c = -1.39999998f;
        }
        D_L01_002F4540.waist.target_z = c * 0.289999992f;
        D_L01_002F4540.chest.target_x = c * -0.270000011f;
        D_L01_002F4540.neck.target_z = c * 0.870000005f;
        D_L01_002F4540.tail[0].target_z = -c * 0.349999994f;
        D_L01_002F4540.tail[1].target_z = -c * 0.300000012f;
        D_L01_002F4540.tail[2].target_z = -c * 0.300000012f;
        D_L01_002F4540.tail[3].target_z = -c * 0.300000012f;
    }
}
/* localdecomp:end func_L01_004F2E68 */

/* localdecomp:start func_L01_004F3BE0 */
#include "vu0.h"
extern St_004ECCD8 D_001A4BE0;
typedef struct {
    u8 p0[0x10E0]; f32 f10E0; u8 p10E4[4]; f32 f10E8;
    u8 p10EC[0x1190-0x10EC]; f32 f1190, f1194, f1198;
    u8 p119C[0x1240-0x119C]; f32 f1240;
} Springs_004F3BE0;
extern Springs_004F3BE0 D_L01_002F4540_004F3BE0;
/* Clank's version of the body twist: sets joint spring targets from the yaw rate and speed in
   state 0x40 and from the remaining turn in state 0x4B and state types 2 and 4. */
void func_L01_004F3BE0(void) {
    if ((*(H_4F2E68 *)&D_001A4BE0).state == 0x40) {
        f32 turn = (*(H_4F2E68 *)&D_001A4BE0).yaw_rate * 9.0f;
        f32 speed_fraction;
        f32 opposite_turn;
        if (turn > 0.7f) turn = 0.7f;
        else if (turn < -0.7f) turn = -0.7f;
        turn = turn * fabs_asm(turn) * 1.25f;
        opposite_turn = -turn;
        D_L01_002F4540_004F3BE0.f1240 = opposite_turn * 0.2f;
        speed_fraction = (*(H_4F2E68 *)&D_001A4BE0).speed_own_b / 0.06000000238418579f;
        if (speed_fraction > 1.0f) speed_fraction = 1.0f;
        if (speed_fraction < 0.0f) speed_fraction = 0.0f;
        D_L01_002F4540_004F3BE0.f1240 *= speed_fraction;
        D_L01_002F4540_004F3BE0.f10E8 = turn;
        D_L01_002F4540_004F3BE0.f10E0 = opposite_turn * 0.35f;
        D_L01_002F4540_004F3BE0.f1198 = turn * 1.35f;
        D_L01_002F4540_004F3BE0.f1194 = fabs_asm(turn) * 0.25f;
    } else if ((*(H_4F2E68 *)&D_001A4BE0).state == 0x4B) {
        f32 turn = (*(H_4F2E68 *)&D_001A4BE0).turn_left * 1.6f;
        if (turn > 1.25f) turn = 1.25f;
        else if (turn < -1.25f) turn = -1.25f;
        D_L01_002F4540_004F3BE0.f1240 = -turn * 0.52f;
        if (D_L01_002F4540_004F3BE0.f1240 > 0.28f) D_L01_002F4540_004F3BE0.f1240 = 0.28f;
        else if (D_L01_002F4540_004F3BE0.f1240 < -0.28f) D_L01_002F4540_004F3BE0.f1240 = -0.28f;
        D_L01_002F4540_004F3BE0.f1198 = turn * 1.7f;
        D_L01_002F4540_004F3BE0.f10E8 = turn * 0.58f;
        if (D_L01_002F4540_004F3BE0.f1198 > 0.7f) D_L01_002F4540_004F3BE0.f1198 = 0.7f;
        else if (D_L01_002F4540_004F3BE0.f1198 < -0.7f) D_L01_002F4540_004F3BE0.f1198 = -0.7f;
        D_L01_002F4540_004F3BE0.f1194 = fabs_asm(turn) * 0.2f;
        if (D_L01_002F4540_004F3BE0.f1194 > 0.2f) D_L01_002F4540_004F3BE0.f1194 = 0.2f;
        else if (D_L01_002F4540_004F3BE0.f1194 < -0.2f) D_L01_002F4540_004F3BE0.f1194 = -0.2f;
        D_L01_002F4540_004F3BE0.f1190 = fabs_asm(turn) * 0.16f;
    } else if ((*(H_4F2E68 *)&D_001A4BE0).state_type == 2 || (*(H_4F2E68 *)&D_001A4BE0).state_type == 4) {
        f32 turn = (*(H_4F2E68 *)&D_001A4BE0).turn_left;
        if (turn > 1.4f) turn = 1.4f;
        else if (turn < -1.4f) turn = -1.4f;
        D_L01_002F4540_004F3BE0.f10E8 = turn * 0.29f;
        D_L01_002F4540_004F3BE0.f1198 = turn * 0.87f;
    }
}
/* localdecomp:end func_L01_004F3BE0 */

/* localdecomp:start func_L01_004F3F40 */
typedef struct {
    u8 pad0[0x1A8]; f32 turn;
    u8 pad1AC[0x12F4 - 0x1AC]; u8 *clank;
    u8 pad12F8[0x25C4 - 0x12F8]; s32 state;
} H_004F3F40;
typedef struct {
    u8 pad0[0xCC8]; f32 lean;
    u8 padCCC[0xCF8 - 0xCCC]; f32 speed;
    u8 padCFC[8]; f32 gain; f32 damping; f32 reset;
} S_004F3F40;
extern u8 D_001D5464_004F3F40[16] __attribute__((section(".sdata")));
extern f32 D_L01_001DBD3C;

/* While Clank is on the hero's back, sets the spring targets that sway him against the turn in
   state 2, scaled by 1024 over his moby's scale. */
void func_L01_004F3F40(void) {
    f32 scale;
    f32 turn_left;
    f32 lean;
    f32 speed;

    if (((H_004F3F40 *)&D_001A4BE0)->clank == 0) return;
    if (D_001D5464_004F3F40[12]) {
        ((S_004F3F40 *)&D_L01_002F4540)->reset = D_L01_001DBD3C;
    }
    scale = 1024.0f / *(f32 *)(((H_004F3F40 *)&D_001A4BE0)->clank + 0x2C);
    if (((H_004F3F40 *)&D_001A4BE0)->state == 2) {
        turn_left = ((H_004F3F40 *)&D_001A4BE0)->turn;
        ((S_004F3F40 *)&D_L01_002F4540)->gain = 0.02f;
        ((S_004F3F40 *)&D_L01_002F4540)->damping = 0.35f;
        if (turn_left > 1.4f) turn_left = 1.4f;
        else if (turn_left < -1.4f) turn_left = -1.4f;
        lean = -turn_left * 1.2f;
        if (lean > 1.30899692f) lean = 1.30899692f;
        else if (lean < -1.30899692f) lean = -1.30899692f;
        ((S_004F3F40 *)&D_L01_002F4540)->lean = lean;
        speed = 0.1f;
        speed += fabs_asm(turn_left) * speed;
        if (speed > 0.07f) speed = 0.07f;
        ((S_004F3F40 *)&D_L01_002F4540)->speed = speed * scale;
    }
}
/* localdecomp:end func_L01_004F3F40 */

/* localdecomp:start func_L01_004F40A8 */
#include "vu0.h"
extern void func_0038D328(void *, void *);
extern void func_0038D5B0(void *, void *);
extern s32 D_001A71A0[];
extern void func_0038D028(f32 *out, void *a, void *b);
extern f32 func_0038D160(f32 a, f32 b);

/* Takes a vector into the frame of the hero's body moby and writes two angles: the sideways
   tilt, then the negated angle from up toward forward. Used for ground normals. */
void func_L01_004F40A8(vu0_v4 *normal, f32 *angles) {
    vu0_v4 body_matrix[4];
    vu0_v4 inverse_matrix[4];
    vu0_v4 local;

    local = *normal;
    func_0038D328(body_matrix, (u8 *)D_001A71A0[0] + 0xF0);
    func_0038D5B0(inverse_matrix, body_matrix);
    func_0038D028(&local.x, &local, inverse_matrix);
    angles[0] = func_0038D160(sqrt_asm(local.x * local.x + local.z * local.z), local.y);
    angles[1] = -func_0038D160(local.z, local.x);
}
/* localdecomp:end func_L01_004F40A8 */

/* localdecomp:start func_L01_004F4148 */
#include "vu0.h"
extern St_004ECCD8 D_001A4BE0;
extern u8 D_001A4C84[];
extern u8 D_001A4C70[];
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038D160(f32, f32);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038D348(void *, void *);
extern void func_0038D640(void *, void *, void *);
extern void func_0038D028(f32 *, void *, void *);
extern f32 func_L01_00448728(f32 *, void *, s32, f32, f32, f32, f32);
extern void func_003C48A8(void *, void *);
/* Builds into out the hero's matrix tilted so that its up axis turns toward direction. With
   out_angles the whole tilt is applied at once and the angles go there; without it the tilt
   angle is sprung with a, b and c and the angles go to the hero's rotation. */
void func_L01_004F4148(void *new_up, vu0_q *out, void *out_angles, f32 gain, f32 damping, f32 cap) {
    vu0_v4 m0[4], m1[4], rotation, axis;
    f32 step_angle = 0.0f;
    f32 dot, tilt_angle, roll, pitch;
    out[0] = ((vu0_q *)&D_001A4BE0)[0];
    out[1] = ((vu0_q *)&D_001A4BE0)[1];
    out[2] = ((vu0_q *)&D_001A4BE0)[2];
    out[3] = ((vu0_q *)&D_001A4BE0)[3];
    dot = func_0038CE68(new_up, &out[2]);
    tilt_angle = func_0038D160(dot, sqrt_asm(1.0f - dot * dot));
    func_0038CE90(&axis, new_up, &out[2]);
    if (axis.z < 0.99f) {
        roll = func_0038D160(axis.x, axis.y);
        rotation.x = 0.0f;
        rotation.y = 0.0f;
        rotation.z = -roll;
        func_0038D348(m1, &rotation);
        func_0038D640(out, m1, out);
        func_0038D028(&axis.x, &axis, m1);
        pitch = func_0038D160(axis.z, axis.x);
        rotation.x = 0.0f;
        rotation.z = 0.0f;
        rotation.y = -pitch;
        func_0038D348(m0, &rotation);
        func_0038D640(out, m0, out);
        func_0038D028(&axis.x, &axis, m0);
    } else {
        roll = 0.0f;
        pitch = roll;
    }
    if (out_angles) {
        rotation.z = tilt_angle;
        rotation.x = 0;
    } else {
        func_L01_00448728(&step_angle, D_001A4C84, 0, tilt_angle, gain, damping, cap);
        rotation.z = step_angle;
        rotation.x = 0;
    }
    rotation.y = 0;
    func_0038D348(m1, &rotation);
    func_0038D640(out, m1, out);
    rotation.y = pitch;
    rotation.z = 0;
    func_0038D348(m0, &rotation);
    func_0038D640(out, m0, out);
    rotation.z = roll;
    rotation.y = 0;
    func_0038D348(m1, &rotation);
    func_0038D640(out, m1, out);
    if (out_angles) func_003C48A8(out, out_angles);
    else func_003C48A8(out, D_001A4C70);
}
/* localdecomp:end func_L01_004F4148 */

/* localdecomp:start func_L01_004F4410 */
#include "vu0.h"
typedef struct { u8 pad[0x218]; s16 h218; u8 pad21A[0x2C0 - 0x21A]; vu0_v4 direction; u8 pad2D0[0x33C - 0x2D0]; f32 f33C; u8 pad340[0x36E - 0x340]; s16 h36E; u8 pad370[0x25F4 - 0x370]; u8 mode; } Hero_004F4410;
extern void func_0038D028(f32 *, void *, void *);
extern void func_0038CE20(Vec4ED3B8 *, Vec4ED3B8 *, f32);
extern void func_0038D000(void *, void *, void *);
extern void func_L01_004F4148(void *, vu0_q *, void *, f32, f32, f32);
/* Aligns the hero to the ground normal (or against gravity in gravity mode 2), sprung over
   several frames. In mode 1, while airborne, it also shifts him so that a point 0.8 units above
   his feet stays put through the turn. */
void func_L01_004F4410(void) {
    vu0_q matrix[4];
    vu0_v4 up, old_pivot, new_pivot, copy;
    Hero_004F4410 *h = (Hero_004F4410 *)&D_001A4BE0;
    f32 gain, damping;
    *(vu0_q *)&up = 0;
    *(vu0_q *)&old_pivot = 0;
    *(vu0_q *)&new_pivot = 0;
    up.z = 1.0f;
    new_pivot.z = old_pivot.z = 0.8f;
    func_0038D028(&old_pivot.x, &old_pivot, h);
    gain = 0.05040000379085541f;
    damping = 0.4320000410079956f;
    { s32 mode = h->mode;
    up = h->direction;
    if (mode == 2) func_0038CE20((Vec4ED3B8 *)&up, (Vec4ED3B8 *)((u8 *)h + 0x2E0), -1.0f); }
    if (h->mode == 1 && (*(s16 *)((u8 *)h + 0x36E) < 8 || h->f33C < 1.0f))
        up = h->direction;
    if (((Hero_004F4410 *)&D_001A4BE0)->h36E != 0 && ((Hero_004F4410 *)&D_001A4BE0)->h218 != 0) gain = damping = 0.001440000138245523f;
    h = (Hero_004F4410 *)&D_001A4BE0;
    if (*(s32 *)((u8 *)h + 0x16B0)) func_0038D000((u8 *)h + 0x1630, (u8 *)h + 0x1630, (u8 *)h + 0x40);
    func_L01_004F4148(&up, matrix, 0, gain, damping, 0.0f);
    if (*(s32 *)((u8 *)h + 0x16B0)) func_0038D000((u8 *)h + 0x1630, (u8 *)h + 0x1630, matrix);
    if (h->mode == 1 && *(s16 *)((u8 *)h + 0x36E) != 0) {
        func_0038D028(&new_pivot.x, &new_pivot, matrix);
        __asm__(
            "lqc2 $vf1, %2\n\t"
            "lqc2 $vf2, %0\n\t"
            "vsub.xyz $vf2, $vf2, $vf1\n\t"
            "lqc2 $vf1, %3\n\t"
            "sqc2 $vf1, %1\n\t"
            "sqc2 $vf2, %0\n\t"
            "lqc2 $vf1, %0\n\t"
            "lqc2 $vf2, %1\n\t"
            "vadd.xyz $vf1, $vf1, $vf2\n\t"
            "sqc2 $vf1, %0"
            : "+m"(*(vu0_v4 *)((u8 *)h + 0x80)), "=m"(copy)
            : "m"(new_pivot), "m"(old_pivot)
            : "vf1", "vf2");
    }
}
/* localdecomp:end func_L01_004F4410 */

/* localdecomp:start func_L01_004F45F0 */
extern f32 func_L01_00448728_004F45F0(void *, f32, void *, f32, f32, f32, s32);
extern void func_L01_004EEC98(f32, f32, f32);
extern void func_L01_004F4410(void);
/* Keeps the hero's tilt up to date: in gravity mode 0 it springs his x and y angles back to
   upright (except in a few states), in modes 1 and 2 it aligns him with the ground. */
void func_L01_004F45F0(void) {
    vu0_q angles;
    u8 *hero = (u8 *)&D_001A4BE0;
    s32 gravity_mode = hero[0x25F4];
    if (*(s16 *)(hero + 0x218)) gravity_mode = 1;
    switch (gravity_mode) {
    case 0: {
        s32 state = *(s32 *)(hero + 0x25C4);
        if (state == 36 || state == 37 || *(s32 *)(hero + 0x25CC) == 17 || state == 121 || state == 48 || state == 44 || state == 43) return;
        angles = *(vu0_q *)(hero + 0x90);
        func_L01_00448728_004F45F0(&angles, 0.0f, hero + 0xA0, 0.02160000056028366f, 0.4320000410079956f, 0.10471975803375244f, 0);
        func_L01_00448728_004F45F0((u8 *)&angles + 4, 0.0f, hero + 0xA4, 0.02160000056028366f, 0.4320000410079956f, 0.10471975803375244f, 0);
        func_L01_004EEC98(*(f32 *)(hero + 0xA0), *(f32 *)(hero + 0xA4), 0.0f);
        break;
    }
    case 1:
    case 2:
        ((void (*)(s32))func_L01_004F4410)(gravity_mode);
        break;
    }
}
/* localdecomp:end func_L01_004F45F0 */

/* localdecomp:start func_L01_004F4730 */
typedef struct {
    u8 p0[0xF0];
    vu0_q pos;
    u8 pF0[0x70 - 0x10];
    vu0_q vel;
} H_4F4730;
extern f32 func_L01_00511408(void *);
extern void func_L01_00511508(void *, void *, f32);
extern void func_L01_00511588(void *, void *, f32);

/* Shortens the horizontal residual velocity by decel and adds it to the intended velocity; this
   is the short slide after the stick is released. */
void func_L01_004F4730(f32 decel) {
    f32 length = func_L01_00511408(&(*(H_4F4730 *)&D_001A4BE0).vel);
    f32 zero;
    f32 new_length;
    if (0.001f < length) {
        zero = 0.0f;
        func_L01_00511508(&(*(H_4F4730 *)&D_001A4BE0).vel, &(*(H_4F4730 *)&D_001A4BE0).vel, zero);
        new_length = length - decel;
        if (new_length < zero) {
            new_length = zero;
        }
        func_L01_00511588(&(*(H_4F4730 *)&D_001A4BE0).vel, &(*(H_4F4730 *)&D_001A4BE0).vel, new_length);
        vec_add_ba(&(*(H_4F4730 *)&D_001A4BE0).pos, &(*(H_4F4730 *)&D_001A4BE0).pos, &(*(H_4F4730 *)&D_001A4BE0).vel);
    } else {
        qzero(&(*(H_4F4730 *)&D_001A4BE0).vel);
    }
}
/* localdecomp:end func_L01_004F4730 */

/* localdecomp:start func_L01_004F47F0 */
#include "vu0.h"
typedef struct {
 u8 pad0[0x88];
 f32 z;
 u8 pad8C[0xC];
 f32 yaw;
 u8 pad9C[0x54];
 vu0_v4 velocity;
 u8 pad100[0x70];
 f32 speed;
 u8 pad174[0x2C];
 f32 heading;
 u8 pad1A4[0xC];
 f32 magnitude;
 u8 pad1B4[0x4];
 s32 ticks;
 u8 pad1BC[0x104];
 vu0_v4 slope;
 u8 pad2D0[0x68];
 f32 floor;
 u8 pad33C[0x4];
 f32 slope_angle;
 f32 last_angle;
 u8 pad348[0x98];
 f32 alignment;
 f32 last_slope;
 u8 pad3E8[0x5F8];
 vu0_v4 push;
 f32 push_time;
 u8 pad9F4[0xA40];
 s16 lock;
 u8 pad1436[0x2];
 f32 lock_heading;
 u8 pad143C[0x274];
 s32 camera;
 u8 pad16B4[0xF10];
 s32 state;
 u8 pad25C8[0x270];
 f32 stick;
} Hero_004F47F0;
typedef struct { u8 pad[0x1d4]; s32 active; } State_004F47F0;
extern State_004F47F0 *D_001D52FC;
extern St_004ECCD8 D_001A4BE0;
extern u8 D_001A4CD0[];
extern vu0_v4 D_001A4D20;
/* One frame of stick-driven movement on the ground: turns the hero, moves his intended velocity
   toward the stick direction at walking speed (with any push), adds a drift down slopes, slides
   along walls and snaps his height to the ground when close. */
void func_L01_004F47F0(void) {
 extern void func_L01_004EE850(s32,f32);
 extern s32 func_L01_004606E8(s32,s32,s32,s32);
 extern void func_L01_004EE400(void);
 extern void func_L01_004F2E68(void);
 extern void func_L01_004EEDD0(s32,f32,f32,f32);
 extern f32 func_0038D098(f32);
 extern f32 func_0038D0B0(f32);
 extern void func_L01_004F0558(f32,f32);
 extern f32 func_0038CED8(void *);
 extern f32 func_0038CE68(void *,void *);
 extern f32 func_0038CEA8(void *);
 extern void func_0038CF68(void *,void *,f32);
 extern f32 func_0038D160(f32,f32);
 extern void func_0038CE20(Vec4ED3B8 *,Vec4ED3B8 *,f32);
 extern void func_L01_004EF3A8(s32);
 vu0_v4 wanted,original,push,delta,slope_change;
 f32 heading,opposing,accel,component,length,rate;
 func_L01_004EE850(0,1.0f);
 if((*(Hero_004F47F0 *)&D_001A4BE0).lock ||
   ((*(Hero_004F47F0 *)&D_001A4BE0).camera==1 && func_L01_004606E8(40,2,0,0))) {
  func_L01_004EE400();
  func_L01_004F2E68();
 } else {
  func_L01_004EEDD0(0,0.028800001367926598f,0.2880000174045563f,0.07330383360385895f);
 }
 if((*(Hero_004F47F0 *)&D_001A4BE0).state==19) {
  if((*(Hero_004F47F0 *)&D_001A4BE0).stick<0.2f)
   (*(Hero_004F47F0 *)&D_001A4BE0).heading=(*(Hero_004F47F0 *)&D_001A4BE0).yaw;
  (*(Hero_004F47F0 *)&D_001A4BE0).magnitude=0.4f;
 } else if((*(Hero_004F47F0 *)&D_001A4BE0).state==21) {
  (*(Hero_004F47F0 *)&D_001A4BE0).magnitude=0;
 }
 heading=(*(Hero_004F47F0 *)&D_001A4BE0).heading;
 if((*(Hero_004F47F0 *)&D_001A4BE0).lock ||
   ((*(Hero_004F47F0 *)&D_001A4BE0).camera==1 && func_L01_004606E8(40,2,0,0))) {
  heading=(*(Hero_004F47F0 *)&D_001A4BE0).lock_heading;
 }
 wanted.x=func_0038D098(heading)*((*(Hero_004F47F0 *)&D_001A4BE0).magnitude*0.11800000816583633f);
 wanted.y=func_0038D0B0(heading)*((*(Hero_004F47F0 *)&D_001A4BE0).magnitude*0.11800000816583633f);
 wanted.z=0;
 original=wanted;
 if((*(Hero_004F47F0 *)&D_001A4BE0).push_time>0) {
  func_L01_004F0558(0.7f,0.0f);
  push=(*(Hero_004F47F0 *)&D_001A4BE0).push;
  vec_add_ba(&wanted,&wanted,&(*(Hero_004F47F0 *)&D_001A4BE0).push);
  qzero(&(*(Hero_004F47F0 *)&D_001A4BE0).push);
 }
 opposing=-((*(Hero_004F47F0 *)&D_001A4BE0).velocity.x*wanted.x+
          (*(Hero_004F47F0 *)&D_001A4BE0).velocity.y*wanted.y);
 if(opposing>0) {
  opposing/=func_0038CED8(&wanted);
  opposing/=func_0038CED8(&(*(Hero_004F47F0 *)&D_001A4BE0).velocity);
 }
 if(opposing>1) opposing=1;
 if(opposing<0) opposing=0;
 accel=(*(Hero_004F47F0 *)&D_001A4BE0).magnitude*0.0009800000116229057f;
 accel+=opposing*0.000800000037997961f;
 if(D_001D52FC->active) accel=0.00044000003254041076f;
 if((*(Hero_004F47F0 *)&D_001A4BE0).state==19 &&
    (*(Hero_004F47F0 *)&D_001A4BE0).ticks<12 &&
    (*(Hero_004F47F0 *)&D_001A4BE0).speed<0.06000000238418579f) accel=0.004399999976158142f;
 if((*(Hero_004F47F0 *)&D_001A4BE0).speed>0.11800000816583633f) accel=0.0052000004798173904f;
 if((*(Hero_004F47F0 *)&D_001A4BE0).push_time>0) {
  component=-func_0038CE68(&original,&push);
  length=func_0038CEA8(&original);
  if(length>0) component/=length;
  length=func_0038CED8(&push);
  rate=(length-component)/length*0.0012000000569969416f;
  if((*(Hero_004F47F0 *)&D_001A4BE0).stick<0.3f && rate<0.0012000000569969416f) rate=0.0012000000569969416f;
  if(rate>accel) accel=rate;
 }
 vec_sub_ab(&delta,&wanted,((u8 *)&D_001A4BE0+0x140));
 delta.z=0;
 if(func_0038CEA8(&delta)>accel) func_0038CF68(&delta,&delta,accel);
 vec_add_ab(((u8 *)&D_001A4BE0+0xf0),((u8 *)&D_001A4BE0+0x140),&delta);
 /* On slopes over 5 degrees, drift toward the slope's direction. */
 if((*(Hero_004F47F0 *)&D_001A4BE0).slope_angle>0.0872664600610733f) {
  f32 slope_heading,slope_rate,slope_amount;
  slope_heading=func_0038D160((*(Hero_004F47F0 *)&D_001A4BE0).slope.x,(*(Hero_004F47F0 *)&D_001A4BE0).slope.y);
  slope_amount=(*(Hero_004F47F0 *)&D_001A4BE0).slope_angle*0.1600000113248825f/0.7853981852531433f;
  slope_rate=(*(Hero_004F47F0 *)&D_001A4BE0).slope_angle*0.0034000002779066563f/0.7853981852531433f;
  delta.x=func_0038D098(slope_heading)*slope_amount;
  delta.y=func_0038D0B0(slope_heading)*slope_amount;
  delta.z=0;
  vec_sub_ba(&slope_change,&delta,((u8 *)&D_001A4BE0+0xf0));
  slope_change.z=0;
  if(func_0038CEA8(&slope_change)>slope_rate) func_0038CF68(&slope_change,&slope_change,slope_rate);
  vec_add_ab(((u8 *)&D_001A4BE0+0xf0),((u8 *)&D_001A4BE0+0xf0),&slope_change);
 }
 delta=*(vu0_v4 *)((u8 *)&D_001A4BE0+0xf0);
 delta.z=0;
 (*(Hero_004F47F0 *)&D_001A4BE0).alignment=func_0038CE68(&delta,&wanted);
 { f32 length=func_0038CEA8(&wanted);
 if(length>0) (*(Hero_004F47F0 *)&D_001A4BE0).alignment/=length*0.11800000816583633f; }
 func_L01_004EF3A8(0);
 if((*(Hero_004F47F0 *)&D_001A4BE0).last_slope<0.01745329238474369f &&
    (*(Hero_004F47F0 *)&D_001A4BE0).last_angle>0.0872664600610733f) {
  func_0038CE20((Vec4ED3B8 *)((u8 *)&D_001A4BE0+0xf0),(Vec4ED3B8 *)((u8 *)&D_001A4BE0+0xf0),
                func_0038D098((*(Hero_004F47F0 *)&D_001A4BE0).last_angle));
 }
 (*(Hero_004F47F0 *)&D_001A4BE0).last_slope=(*(Hero_004F47F0 *)&D_001A4BE0).last_angle;
 if(fabs_asm((*(Hero_004F47F0 *)&D_001A4BE0).z-(*(Hero_004F47F0 *)&D_001A4BE0).floor)<0.15f)
  (*(Hero_004F47F0 *)&D_001A4BE0).z=(*(Hero_004F47F0 *)&D_001A4BE0).floor;
}
/* localdecomp:end func_L01_004F47F0 */

/* localdecomp:start func_L01_004F4E20 */
extern u8 D_001A4C20[];
extern void func_0038D028(f32 *out, void *a, void *b);
extern f32 func_0038D160(f32 a, f32 b);
extern void func_L01_004485E0(void *p, f32 a, f32 b);

/* Returns the vector's yaw in the hero's frame; a nonzero direction makes it the angle turned
   that way only. */
void func_L01_004F4E20(void *vector, void *direction)
{
    f32 local[4];
    func_0038D028(local, vector, D_001A4C20);
    func_L01_004485E0(direction, func_0038D160(local[0], local[1]), 0.0f);
}
/* localdecomp:end func_L01_004F4E20 */

/* localdecomp:start func_L01_004F4E70 */
extern St_004ECCD8 D_001A4BE0;
typedef int u128_4F1068 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x10];
    u128_4F1068 v10;
} S_4F1068b;

typedef struct {
    u8 pad0[0x80];
    u128_4F1068 v80;
    u8 pad90[0xBF8 - 0x90];
    S_4F1068b *pBF8;
    u8 padBFC[0x25C0 - 0xBFC];
    S_4F1068b *p25C0;
    u8 pad25C4[0x25E4 - 0x25C4];
    u8 b25E4;
} S_4F1068;

extern s32 func_003A52A0(s32 a0, s32 a1, S_4F1068b *a2);

/* Plays a sound on the hero's body moby, or while disguised on Ratchet's own moby after moving
   it to the hero. Returns the sound slot, or -1 when the disguise case has no moby. */
s32 func_L01_004F4E70(s32 sound, s32 flags) {
    S_4F1068 *hero = ((S_4F1068 *)&D_001A4BE0);
    if (hero->b25E4 == 3) {
        if (hero->pBF8 != 0) {
            hero->pBF8->v10 = hero->v80;
            return func_003A52A0(sound, flags, hero->pBF8);
        }
    } else {
        return func_003A52A0(sound, flags, hero->p25C0);
    }
    return -1;
}
/* localdecomp:end func_L01_004F4E70 */

/* localdecomp:start func_L01_004F4ED0 */
extern s32 D_001A71A0[];
extern void func_L01_004AA760(s32, s32);
/* Stops the playing sounds with this number on the hero's body moby. */
void func_L01_004F4ED0(s32 sound) {
    func_L01_004AA760(sound, D_001A71A0[0]);
}
/* localdecomp:end func_L01_004F4ED0 */

/* localdecomp:start func_L01_004F4EF8 */
extern void func_L01_004F4ED0(s32);
/* Stops sound 25 on the hero's body moby. */
void func_L01_004F4EF8(void) {
    func_L01_004F4ED0(25);
}
/* localdecomp:end func_L01_004F4EF8 */

/* localdecomp:start func_L01_004F4F18 */
extern s32 func_003A52A0(s32 a0, s32 a1, S_4F1068b *a2);
extern St_004ECCD8 D_001A4BE0;
typedef struct {
    u8 pad0[202];
    s16 idx;
    u8 pad1[4];
    u8 active;
    u8 pad2[11];
    s32 id;
    u8 pad3[52];
} Slot;

typedef struct {
    u8 pad[10124];
    s32 slot[9];
    s32 id[9];
} SlotMap;

extern u8 D_001A30B0[];

/* Keeps a sound playing in one of the hero's sound slots: starts it on the moby unless that slot
   already holds a live sound of the same moby. */
void func_L01_004F4F18(s32 slot, s32 moby, s32 sound) {
    s32 handle;
    Slot *playing;

    handle = (*(SlotMap *)&D_001A4BE0).slot[slot];
    if (handle != -1) {
        playing = (Slot *)(D_001A30B0 + handle * 128);
        if (playing->id == moby && playing->active != 0) {
            goto done;
        }
    }
    (*(SlotMap *)&D_001A4BE0).slot[slot] = ((s32 (*)(s32, s32, s32))func_003A52A0)(sound, 4, moby);
done:
    (*(SlotMap *)&D_001A4BE0).id[slot] = moby;
}
/* localdecomp:end func_L01_004F4F18 */

/* localdecomp:start func_L01_004F4FC0 */
extern St_004ECCD8 D_001A4BE0;
typedef struct { s16 on; s16 a; s16 b; s16 c; } Slot_4F4FC0;
/* Queues a delayed sound in the first free of the hero's 8 entries, to play after delay frames;
   does nothing when all are in use. */
void func_L01_004F4FC0(s32 sound, s32 delay, s32 flags) {
    u8 *hero = (u8 *)&D_001A4BE0;
    Slot_4F4FC0 *entry = (Slot_4F4FC0 *)(hero + 0x274C);
    s32 i = 0;
    do {
        if (entry->on == 0) {
            entry->on = 1;
            entry->c = flags;
            entry->b = delay;
            entry->a = sound;
            return;
        }
        i++;
        entry++;
    } while (i < 8);
}
/* localdecomp:end func_L01_004F4FC0 */

/* localdecomp:start func_L01_004F5010 */
extern s32 func_0038CB00(s16 *);
extern void func_L01_004E11C0(s32, s32, s32, s32);
typedef struct { s16 on; s16 id; s16 timer; s16 arg; } Slot_004F5010;
typedef struct { u8 pad[0x147F]; u8 b147F; u8 pad1480[0x274C - 0x1480]; Slot_004F5010 slot[8]; } Hero_004F5010;

/* Counts down the hero's 8 delayed sounds and plays each one as it expires; sound 0x1B stands
   for a footstep. */
void func_L01_004F5010(void) {
    s32 i;

    for (i = 0; i < 8; i++) {
        if (func_0038CB00(&((Hero_004F5010 *)&D_001A4BE0)->slot[i].timer) == 2) {
            ((Hero_004F5010 *)&D_001A4BE0)->slot[i].on = 0;
            if (((Hero_004F5010 *)&D_001A4BE0)->slot[i].id == 0x1B) {
                func_L01_004E11C0(((Hero_004F5010 *)&D_001A4BE0)->b147F, 1, 1, 0x32);
            } else {
                func_L01_004F4E70(((Hero_004F5010 *)&D_001A4BE0)->slot[i].id, ((Hero_004F5010 *)&D_001A4BE0)->slot[i].arg);
            }
        }
    }
}
/* localdecomp:end func_L01_004F5010 */

/* localdecomp:start func_L01_004F50C8 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x80]; vu0_q pos; vu0_v4 rot;
    u8 padA0[0x36E - 0xA0]; s16 active;
    u8 pad370[0x3C0 - 0x370]; s32 f3C0; s32 flags;
    u8 pad3C8[0xBF8 - 0x3C8]; void *pBF8;
    u8 padBFC[0x1580 - 0xBFC]; f32 f1580;
    u8 pad1584[0x15A0 - 0x1584]; s32 f15A0;
    u8 pad15A4[0x1630 - 0x15A4]; vu0_q q1630;
    u8 pad1640[0x16CC - 0x1640]; f32 f16CC;
    u8 pad16D0[0x25C0 - 0x16D0]; u8 *moby;
    u8 pad25C4[8]; s32 state_type;
    u8 pad25D0[0x26F8 - 0x25D0]; s32 f26F8;
    u8 pad26FC[0x27FC - 0x26FC]; s32 f27FC;
    u8 pad2800[0x2877 - 0x2800]; u8 b2877;
} Hero_004F50C8;
extern St_004ECCD8 D_001A4BE0;
extern vu0_q D_001A4C60[];
extern s32 D_L01_001E2E90[];
extern void func_L01_004606A8(s32);
extern void func_0038D328(void *, void *);
extern void func_0038D308(void *, void *);
extern void func_L01_004ED5F8(void);
extern void func_L01_0044E740(void *);
extern void func_L01_004EAA80(void);
extern void func_L01_004E04E8(void);
extern void func_L01_005003D0(s32, s32);
extern void func_L01_0050FDD8(s32, s32);
extern void *func_L01_004E9200(s32);
extern s32 func_L01_004EDFA8(void *);
extern void func_003C3938(void *, s32, s32);
extern void func_L01_004EF840(void);
extern f32 func_0038CF00(void *, void *);
extern void func_L01_003F5AC0(s32, s32);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_00412E70(void *, void *, void *, f32, f32);
extern void func_L01_00513FD8(void);
extern void func_L01_0043B260(void *);
/* Teleports the hero to the position and angles, stops him and his actions, enters the state
   unless it is -1, probes the ground and re-aims the first-person camera. With reset_camera the
   follow camera is reset too. */
void func_L01_004F50C8(vu0_q *position, vu0_q *angles, s32 state, s32 reset_camera) {
    Hero_004F50C8 *hero;
    Hero_004F50C8 *hero_after;
    void *p;
    vu0_q eye;
    f32 yaw;
    func_L01_004606A8(0);
    hero = (Hero_004F50C8 *)&D_001A4BE0;
    hero->f26F8 = 0;
    hero->pos = *position;
    *(vu0_q *)(hero->moby + 0x10) = *position;
    *(vu0_q *)&hero->rot = *angles;
    func_0038D328(hero, &hero->rot);
    func_0038D308(hero->moby + 0xC0, &hero->rot);
    *(f32 *)((u8 *)hero + 0x1580) = hero->rot.z;
    *(vu0_q *)((u8 *)hero + 0x1630) = *(vu0_q *)hero;
    *(s32 *)((u8 *)hero + 0x15A0) = 0;
    func_L01_004ED5F8();
    func_L01_0044E740((u8 *)hero + 0x1B90);
    func_L01_0044E740((u8 *)hero + 0x1CE0);
    hero->flags &= ~1;
    *(s16 *)((u8 *)hero + 0x36E) = 1;
    hero->flags &= ~2;
    *(s32 *)((u8 *)hero + 0x3C0) = 0;
    *(s32 *)((u8 *)hero + 0x27FC) = 0;
    hero->b2877 = 0;
    func_L01_004EAA80();
    func_L01_004E04E8();
    if (state != -1) func_L01_005003D0(state, 2);
    func_L01_0050FDD8(hero->moby[0x43], hero->moby[0x41]);
    p = func_L01_004E9200(0);
    if (func_L01_004EDFA8(p)) func_003C3938(p, 1, 0);
    if (hero->state_type == 17) D_L01_001E2E90[0] = 1;
    else D_L01_001E2E90[0] = 0;
    func_L01_004EF840();
    if (func_0038CF00(D_001A4C60, (u8 *)D_001A4C60 + 0x270) < 1.0f)
        D_001A4C60[0] = D_001A4C60[0x27];
    if (reset_camera) func_L01_003F5AC0(0, 1);
    hero_after = (Hero_004F50C8 *)((u8 *)D_001A4C60 - 0x80);
    func_0038CF68(&eye, (u8 *)D_001A4C60 - 0x60, hero_after->f16CC);
    yaw = hero_after->rot.z;
    vec_add_ba(&eye, &eye, D_001A4C60);
    func_L01_00412E70((u8 *)D_001A4C60 + 0x14C0, &eye, hero_after->pBF8, yaw, 0.0f);
    func_L01_00513FD8();
    func_L01_0043B260(hero_after->moby);
}
/* localdecomp:end func_L01_004F50C8 */

/* localdecomp:start func_L01_004F52E0 */
#include "vu0.h"
extern u8 D_001A4CD0[];
typedef struct {
    u8 p0[0x1C]; s32 count;
    u8 p20[0x20]; vu0_v4 normal;
} Hit_004F52E0;
extern Hit_004F52E0 D_L01_001EAA00[];
extern f32 func_L01_00511408(void *);
extern void func_0038CE20(Vec4ED3B8 *, Vec4ED3B8 *, f32);
extern void func_L01_00511588(void *, void *, f32);
extern void func_L01_00511178(void *, void *, f32);
extern void func_L01_00511508(void *, void *, f32);
extern void func_L01_00511280(void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, void *);
extern f32 func_L01_00511848(void *);
extern void func_L01_004F1190(f32);
/* Stops a lunge at a drop: looks frames_ahead frames along the velocity for walkable ground just
   below. If there is none it zeroes his motion and returns 1, otherwise 0. */
s32 func_L01_004F52E0(f32 frames_ahead, f32 min_distance, f32 drop_depth)
{
    Vec4ED3B8 probe[2];
    u8 *hero;
    u8 *hero_base;
    u8 *ground;
    Hit_004F52E0 *hit;
    s32 should_stop;
    if (func_L01_00511408(D_001A4CD0) == 0.0f) return 0;
    hero_base = D_001A4CD0 - 0xF0;
    if (*(f32 *)(hero_base + 0x2838) > 0.5f && *(s32 *)(hero_base + 0x25CC) != 6 &&
        *(s16 *)(hero_base + 0x214) == 0 && hero_base[0x1479] == 0) return 0;
    ground = (u8 *)&D_001A4BE0;
    if (*(s16 *)(ground + 0x36E) != 0 && *(s32 *)(ground + 0x25C4) != 0x80) return 0;
    func_0038CE20(&probe[0], (Vec4ED3B8 *)(ground + 0xF0), frames_ahead);
    if (min_distance > 0.0f && func_L01_00511408(probe) < min_distance) {
        func_L01_00511588(probe, probe, 0.0f);
        func_L01_00511178(probe, probe, min_distance);
    }
    func_L01_00511508(probe, probe, 0.0f);
    vec_add_ab(probe, probe, D_001A4C60);
    *(vu0_q *)&probe[1] = *(vu0_q *)&probe[0];
    if (*((u8 *)D_001A4C60 + 0x2564) == 5) func_L01_00511280(probe, probe, 1.0f);
    else func_L01_00511280(probe, probe, 0.3f);
    hero = (u8 *)&D_001A4BE0;
    drop_depth = -drop_depth;
    if (hero[0x25E4] == 2) drop_depth = -0.7f;
    func_L01_00511280(&probe[1], &probe[1], drop_depth);
    should_stop = 1;
    if (func_003D3CB0(probe, &probe[1], 4, *(void **)(hero + 0x25C0), 0) &&
        (hit = D_L01_001EAA00)->count > 0) {
        if (func_L01_00511848(&hit->normal) <= 0.87266463f ||
            *(s32 *)(hero + 0x25C4) == 0x80) should_stop = 0;
    }
    if (!should_stop) return 0;
    func_L01_004F1190(0.0f);
    return 1;
}
/* localdecomp:end func_L01_004F52E0 */

/* localdecomp:start func_L01_004F5540 */
#include "vu0.h"
extern vu0_q D_001A4C60[];
extern s32 D_001D545C;
/* Spawns 10 orange smoke puffs rising at random spots round the hero, at the liquid surface
   height except on level 6. Probably the smoke from sinking into lava. */
void func_L01_004F5540(void) {
    extern f32 func_003824E0(f32, f32);
    extern f32 func_00382538(void);
    extern void func_00382760(void *, f32, f32, f32);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern void func_L01_004637C8(void *, void *, s32, s32, s32, s32, s32, s32);
    struct { vu0_q position, velocity; } v;
    s32 i, size, life;
    f32 speed, angle, elevation, radius;
    vu0_q *base = D_001A4C60;
    u8 *hero = (u8 *)base - 0x80;
    for (i = 0; i < 10; i++) {
        size = (s32)(func_003824E0(4200.0f, 7350.0f) / 1000.0f);
        life = (s32)(func_003824E0(21000.0f, 31500.001953125f) / 1000.0f);
        speed = func_003824E0(0.00300000026f, 0.014f);
        v.position = *base;
        if (D_001D545C != 6) ((f32 *)&v.position)[2] = *(f32 *)(hero + 0x354);
        do {
            angle = func_00382538();
            elevation = func_003824E0(0.34906584f, 1.39626336f);
            radius = func_003824E0(0.05f, *(f32 *)(hero + 0x284) + 0.2f);
        } while (0);
        func_00382760(&v.velocity, speed, angle, elevation);
        ((f32 *)&v.position)[0] += func_0038D098(angle) * radius;
        ((f32 *)&v.position)[1] += func_0038D0B0(angle) * radius;
        func_L01_004637C8(&v.position, &v.velocity, 0x7000C0F0, 0x70F0, 0x21, size, life, 1);
    }
}
/* localdecomp:end func_L01_004F5540 */

/* localdecomp:start func_L01_004F5730 */
#include "vu0.h"
typedef struct { vu0_v4 position; f32 pad10, pitch, yaw; } Camera_004F5730;
extern Camera_004F5730 D_L01_001E2A40;
extern vu0_v4 D_L01_001EAA20;
extern s32 func_003D3CB0_004F5730(void *,void *,s32,void *,s32);
extern void func_L01_005110E8(void *,s32,f32,f32,f32);
extern f32 func_0038CED8(void *);
/* Casts 10 units along the camera's view; on a hit, stores the yaw and pitch from a point in
   front of the hero to the hit point as his aim and returns 1, else returns 0. */
s32 func_L01_004F5730(void) {
    vu0_v4 ray_end,launch_point,delta;
    u8 *hero;
    func_00382760(&ray_end,10.0f,D_L01_001E2A40.yaw,-D_L01_001E2A40.pitch);
    vec_add_ab(&ray_end,&ray_end,&D_L01_001E2A40.position);
    hero=(u8 *)&D_001A4BE0;
    if (func_003D3CB0_004F5730(&D_L01_001E2A40,&ray_end,4,*(void **)(hero+0x25C0),0)) {
    func_L01_005110E8(&launch_point,1,0.5f,0.0f,0.5f);
    vec_sub_ba(&delta,&D_L01_001EAA20,&launch_point);
    *(f32 *)(hero+0xBE4)=func_0038D160(delta.x,delta.y);
    *(f32 *)(hero+0xBE8)=func_0038D160(func_0038CED8(&delta),delta.z);
    return 1;
    } else return 0;
}
/* localdecomp:end func_L01_004F5730 */

/* localdecomp:start func_L01_004F5810 */
typedef struct {
    u8 p0[0x184]; f32 f184;
    u8 p188[0x1B8-0x188]; s32 timer;
    u8 p1BC[0x298-0x1BC]; f32 f298; f32 f29C; f32 f2A0; u8 b2A4;
    u8 p2A5[0xBE4-0x2A5]; f32 pitch, yaw;
    u8 pBEC[0x1200-0xBEC]; u8 *target;
    u8 p1204[0x121A-0x1204]; u8 active;
    u8 p121B[0x1228-0x121B]; s32 mode;
    u8 p122C[0x16B0-0x122C]; s32 camera_mode;
    u8 p16B4[0x1CE0-0x16B4]; u8 sound[0x100];
    u8 p1DE0[0x25C0-0x1DE0]; u8 *moby; s32 state;
} Hero_004F5810;
extern s32 D_L01_001DBCFC __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DBCFC, 4");
extern s32 func_L01_004EDFA8(void *);
extern s32 func_L01_00513EF0(void);
extern void func_0038D308(void *, void *);
extern void func_0038D5F0(void *, void *, void *);
extern void func_003C48A8(void *, void *);
extern void func_L01_0044E318(void *, void *);
extern void func_L01_0044E340(void *, s32, s32, f32);
extern void func_003C3A10(void *, s32, s32, s32);
/* Releases the thrown wrench from the hand, giving it its direction (the camera's aim in first
   person, otherwise the hero's facing) and orientation; also starts its trail when the hero is
   moving slowly. */
void func_L01_004F5810(void)
{
    vu0_v4 rotation, matrix[3], camera[3];
    s32 first_person;
    u8 *moby;
    u8 *pvars;
    u8 *direction;
    if(((Hero_004F5810 *)&D_001A4BE0)->active) return;
    D_L01_001DBCFC=0;
    first_person=0;
    if(((Hero_004F5810 *)&D_001A4BE0)->camera_mode==2) first_person=1;
    if(((Hero_004F5810 *)&D_001A4BE0)->state==1 || ((Hero_004F5810 *)&D_001A4BE0)->state==29) {
        first_person=0;
        if(((Hero_004F5810 *)&D_001A4BE0)->timer>=18) first_person=1;
    }

    if(first_person && !func_L01_004F5730()) {
        ((Hero_004F5810 *)&D_001A4BE0)->pitch=D_L01_001E2A40.yaw;
        ((Hero_004F5810 *)&D_001A4BE0)->yaw=func_0038DAB8(-D_L01_001E2A40.pitch,0.122173049f);
    }
    moby=((Hero_004F5810 *)&D_001A4BE0)->target;
    if(func_L01_004EDFA8(moby)) {
        ((Hero_004F5810 *)&D_001A4BE0)->active=1;
        if(first_person && ((Hero_004F5810 *)&D_001A4BE0)->mode!=127)
            func_L01_004F4E70(17,0);
        pvars=*(u8 **)(moby+0x68);
        moby[0x20]=10;
        if(func_L01_00513EF0()!=2) {
            if(((Hero_004F5810 *)&D_001A4BE0)->f298<1.2f && ((Hero_004F5810 *)&D_001A4BE0)->f2A0>0.663225114f && ((Hero_004F5810 *)&D_001A4BE0)->b2A4==0)
                *(s16 *)(pvars+0x76)=1;
        }
        direction=pvars+0x40;
        qzero(direction);
        if(!first_person)
            func_L01_00511178(direction,direction,1.0f);
        else
            func_00382760(direction,1.0f,((Hero_004F5810 *)&D_001A4BE0)->pitch,((Hero_004F5810 *)&D_001A4BE0)->yaw);
        qzero(&rotation);
        func_0038D308(matrix,&rotation);
        if(first_person) {
            rotation.x=D_L01_001E2A40.pad10;
            rotation.y=D_L01_001E2A40.pitch;
            rotation.z=D_L01_001E2A40.yaw;
            func_0038D308(camera,&rotation);
            func_0038D5F0(matrix,camera,matrix);
        } else {
            func_0038D5F0(matrix,((Hero_004F5810 *)&D_001A4BE0)->moby+0xC0,matrix);
        }
        func_003C48A8(matrix,moby+0xF0);
        *(s32 *)(pvars+0x64)=0;
        *(f32 *)(pvars+0x60)=0.460000038f;
        if(((Hero_004F5810 *)&D_001A4BE0)->f184<0.400000036f) {
            u8 *sound=((Hero_004F5810 *)&D_001A4BE0)->sound;
            func_L01_0044E318(moby,sound);
            func_L01_0044E340(sound,48,3,0.0f);
            func_L01_0044E340(sound,23,5,0.0f);
        }
        func_003C3A10(moby,6,0,4);
    }
}
/* localdecomp:end func_L01_004F5810 */

/* localdecomp:start func_L01_004F5AE8 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x184]; f32 speed;
    u8 pad188[0x1B8-0x188]; s32 timer;
    u8 pad1BC[0x298-0x1BC]; f32 wall_height; f32 pad29C; f32 wall_normal; u8 blocked;
    u8 pad2A5[0xBE4-0x2A5]; f32 yaw, pitch;
    u8 padBEC[0x1200-0xBEC]; u8 *moby;
    u8 pad1204[0x121A-0x1204]; u8 active;
    u8 pad121B[0x1228-0x121B]; s32 trigger;
    u8 pad122C[0x16B0-0x122C]; s32 camera;
    u8 pad16B4[0x1CE0-0x16B4]; u8 effect_state[0x30];
    u8 pad1D10[0x25C0-0x1D10]; u8 *hero_moby; s32 state;
} Hero_004F5AE8;
extern s32 D_L01_001DBCFC;
__asm__(".extern D_L01_001DBCFC, 4");
/* The Plasma Whip's throw: takes a round and, on the frame the trigger timer is 127, sends out a
   wrench-class moby along the aim for the whip's end to follow. */
void func_L01_004F5AE8(void) {
    extern void func_L01_005118D0(s32, s32);
    extern s32 func_L01_004F5730(void);
    extern f32 func_0038DAB8(f32, f32);
    extern u8 *func_003C24B0(s32, s32);
    extern void func_L01_00456160(u8 *, u8 *);
    extern void func_L01_004AA7E8(u8 *, s32);
    extern void func_L01_00511178(void *, void *, f32);
    extern void func_00382760(void *, f32, f32, f32);
    extern void func_0038D308(void *, void *);
    extern void func_0038D5F0(void *, void *, void *);
    extern void func_003C48A8(void *, void *);
    extern void func_L01_0044E318(void *, void *);
    extern void func_L01_0044E340(void *, s32, s32, f32);
    vu0_v4 rotation;
    vu0_v4 matrix[3], camera_matrix[3];
    s32 aiming;
    u8 *pvars, *moby, *thrown_pvars;
    if ((*(Hero_004F5AE8 *)&D_001A4BE0).active) return;
    func_L01_005118D0(-1, 1);
    D_L01_001DBCFC = 0;
    if ((*(Hero_004F5AE8 *)&D_001A4BE0).camera == 2) aiming = 1; else aiming = 0;
    if ((*(Hero_004F5AE8 *)&D_001A4BE0).state == 1 || (*(Hero_004F5AE8 *)&D_001A4BE0).state == 29) {
        if ((*(Hero_004F5AE8 *)&D_001A4BE0).timer >= 18) aiming = 1; else aiming = 0;
    }
    if (aiming && !func_L01_004F5730()) {
        (*(Hero_004F5AE8 *)&D_001A4BE0).yaw = D_L01_001E2A40.yaw;
        (*(Hero_004F5AE8 *)&D_001A4BE0).pitch = func_0038DAB8(-D_L01_001E2A40.pitch, 0.12217304855585098f);
    }
    moby = (*(Hero_004F5AE8 *)&D_001A4BE0).moby;
    if ((*(Hero_004F5AE8 *)&D_001A4BE0).trigger == 127) {
        pvars = *(u8 **)(moby + 0x68);
        *(u8 **)(pvars + 0x20) = func_003C24B0(71, 0x80);
        func_L01_00456160(*(u8 **)(pvars + 0x20), moby);
        moby = *(u8 **)(pvars + 0x20);
        *(s32 *)(moby + 0x98) = 0;
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        func_L01_004AA7E8(moby, 1);
        (*(Hero_004F5AE8 *)&D_001A4BE0).active = 1;
        moby[0x20] = 10;
        thrown_pvars = *(u8 **)(moby + 0x68);
        if ((*(Hero_004F5AE8 *)&D_001A4BE0).wall_height < 1.2f && (*(Hero_004F5AE8 *)&D_001A4BE0).wall_normal > 0.6632251143455505f && !(*(Hero_004F5AE8 *)&D_001A4BE0).blocked)
            *(s16 *)(thrown_pvars + 0x76) = 1;
        {
            u8 *dir = thrown_pvars + 0x40;
            qzero(thrown_pvars + 0x40);
            if (!aiming) func_L01_00511178(dir, dir, 1.0f);
            else func_00382760(dir, 1.0f, (*(Hero_004F5AE8 *)&D_001A4BE0).yaw, (*(Hero_004F5AE8 *)&D_001A4BE0).pitch);
        }
        qzero(&rotation);
        func_0038D308(matrix, &rotation);
        if (aiming) {
            rotation.x = D_L01_001E2A40.pad10;
            rotation.y = D_L01_001E2A40.pitch;
            rotation.z = D_L01_001E2A40.yaw;
            func_0038D308(camera_matrix, &rotation);
            func_0038D5F0(matrix, camera_matrix, matrix);
        } else func_0038D5F0(matrix, (*(Hero_004F5AE8 *)&D_001A4BE0).hero_moby + 0xC0, matrix);
        func_003C48A8(matrix, moby + 0xF0);
        *(s32 *)(thrown_pvars + 0x64) = 0;
        *(f32 *)(thrown_pvars + 0x60) = 0.46000003814697266f;
        if ((*(Hero_004F5AE8 *)&D_001A4BE0).speed < 0.40000003576278687f) {
            u8 *sound = (*(Hero_004F5AE8 *)&D_001A4BE0).effect_state;
            func_L01_0044E318(moby, sound);
            func_L01_0044E340(sound, 48, 3, 0.0f);
            func_L01_0044E340(sound, 23, 5, 0.0f);
        }
    }
}
/* localdecomp:end func_L01_004F5AE8 */

/* localdecomp:start func_L01_004F5DC8 */
extern St_004ECCD8 D_001A4BE0;
typedef int s128_4F1FC0 __attribute__((mode(TI)));
typedef int s64_4F1FC0 __attribute__((mode(DI)));

typedef struct {
    u8 pad0[128];
    s128_4F1FC0 q80;
    s128_4F1FC0 q90;
    u8 padA0[2908];
    u8 *unkBFC;
    u8 padC00[6592];
    u8 *unk25C0;
} S_001A4BE0;

extern u8 D_L01_001FDBD0[];
extern s32 D_L01_001FD180[];
extern u8 *func_003C24B0(s32, s32);
extern void func_003C7C38(u8 *);
extern void func_L01_004ED3F8(s32, s32, u8 *);

/* Spawns the Tyhrra-Guise moby at the hero (class 0x1A4E instead of 0x173B when that class is
   loaded) and switches his character to the disguise. */
void func_L01_004F5DC8(void) {
    s32 moby_class = 5947;
    u8 *guise;

    if (D_L01_001FDBD0[6734] != 255 && D_L01_001FD180[D_L01_001FDBD0[6734]] != 0) {
        moby_class = 6734;
    }
    guise = func_003C24B0(moby_class, 128);
    ((S_001A4BE0 *)&D_001A4BE0)[0].unkBFC = guise;
    if (guise != 0) {
        *(s128_4F1FC0 *)(guise + 16) = ((S_001A4BE0 *)&D_001A4BE0)[0].q80;
        *(s128_4F1FC0 *)(((S_001A4BE0 *)&D_001A4BE0)[0].unkBFC + 240) = ((S_001A4BE0 *)&D_001A4BE0)[0].q90;
        *(s16 *)(((S_001A4BE0 *)&D_001A4BE0)[0].unkBFC + 50) = 64;
        ((S_001A4BE0 *)&D_001A4BE0)[0].unkBFC[49] = 1;
        *(s32 *)(((S_001A4BE0 *)&D_001A4BE0)[0].unkBFC + 120) = 0;
        *(s64_4F1FC0 *)(((S_001A4BE0 *)&D_001A4BE0)[0].unkBFC + 56) = *(s64_4F1FC0 *)(((S_001A4BE0 *)&D_001A4BE0)[0].unk25C0 + 56);
        func_003C7C38(((S_001A4BE0 *)&D_001A4BE0)[0].unkBFC);
        func_L01_004ED3F8(3, 81, ((S_001A4BE0 *)&D_001A4BE0)[0].unkBFC);
    }
}
/* localdecomp:end func_L01_004F5DC8 */
