#include "common.h"

typedef int u128_t __attribute__((mode(TI)));

typedef int Q __attribute__((mode(TI)));
typedef struct {u8 pad[0x30]; Q pos; u8 tail[0x40];} Rec;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    u8 pad14[0xC];
    s32 ids[8];
    u8 quads[0x80];
} P_003AD358;

/* declared by functions of L19_003ADE70.c, which this file was cut from */
extern Rec *D_L19_001DF800_003AC268;
extern u8 D_1A30B0[];
extern void func_L19_003AE108(void *);
extern void func_L19_003AE5A8(void *);
extern int func_L01_004561B8(void *);
extern void func_003A4F28(int);

/* localdecomp:start func_L19_003AE108 */
#include "vu0.h"
extern s32 D_L19_001DF240;
extern vu0_v4 D_L19_001E8E60;
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038CF38(void *, void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_L01_0040E570(void *, void *);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);

/* the path points: D_L19_001DF800_003AC268 (the file's Rec view, reached through lui) and here
 * the same table through $gp, as retail reads it once */
typedef struct {
    u8 pad[0x30];
    vu0_v4 pos;
    u8 tail[0x40];
} R_003AE108;
__asm__(".extern D_L19_001DF800, 4");
extern R_003AE108 *D_L19_001DF800;

typedef struct {
    s32 mode;
    s32 period;
    s32 sound_slot;
    s32 xC;
    s32 center;
    s32 sound_cooldown;
    s32 flags;
    s32 phase;
    s32 pos_from;
    s32 pos_to;
    s32 aim_from;
    s32 aim_to;
    u8 pad30[0x10];
    vu0_v4 target;
} P_003AE108;

typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 pad20[0x48];
    P_003AE108 *vars;
    u8 pad6C[0x84];
    f32 rot[3];
} M_003AE108;

/* bit 0 of the flags clear: the moby's own position follows the path */
static __inline__ s32 movespos_003AE108(P_003AE108 *p) {
    return !(*(u8 *)&p->flags & 1);
}

/* Moves the emitter and its aim point for this frame: mode 0 swings them between two path points
   each on a sine, mode 1 turns them about a center point, modes 2 and 3 snap them on state
   entry. Flag bit 0 holds the emitter still, bit 1 the aim point, and bit 2 leaves the rotation
   alone. */
void func_L19_003AE108(void *moby_ptr) {
    M_003AE108 *moby = moby_ptr;
    P_003AE108 *pvars = moby->vars;
    vu0_v4 points[4];
    f32 t;
    s32 mode;

    t = (f32)((D_L19_001DF240 + pvars->phase) % pvars->period) / (f32)pvars->period;
    mode = pvars->mode;
    if (mode == 0) {
        t = func_0038D098((t - 0.5f) * 2.0f * 3.1415927f) * 0.5f + 0.5f;
        if (movespos_003AE108(pvars)) {
            vec_sub_ba(&points[0], &D_L19_001DF800_003AC268[pvars->pos_to].pos, &D_L19_001DF800_003AC268[pvars->pos_from].pos);
            func_0038CE20(&points[0], &points[0], t);
            vec_add_ab(&moby->pos, &points[0], &D_L19_001DF800_003AC268[pvars->pos_from].pos);
        }
        if (!(pvars->flags & 2)) {
            vec_sub_ba(&points[0], &D_L19_001DF800_003AC268[pvars->aim_to].pos, &D_L19_001DF800_003AC268[pvars->aim_from].pos);
            func_0038CE20(&points[0], &points[0], t);
            vec_add_ab(&pvars->target, &points[0], &D_L19_001DF800_003AC268[pvars->aim_from].pos);
        }
        if (movespos_003AE108(pvars)) {
            vec_sub_ba(&points[0], &pvars->target, &moby->pos);
            vec_sub_ab(&points[0], &moby->pos, &points[0]);
            if (func_003D3CB0(&moby->pos, &points[0], 2, moby, 0)) {
                moby->pos = D_L19_001E8E60;
            }
        }
    } else if (mode == 1) {
        f32 angle = (t + t - 1.0f) * 3.1415927f;
        f32 wave_a = func_0038D098(angle);
        f32 wave_b = func_0038D0B0(angle);
        *(Q *)&points[0] = D_L19_001DF800_003AC268[pvars->center].pos;
        *(Q *)&points[1] = D_L19_001DF800_003AC268[pvars->pos_from].pos;
        *(Q *)&points[2] = D_L19_001DF800_003AC268[pvars->aim_from].pos;
        if (movespos_003AE108(pvars)) {
            vec_sub_ab(&points[3], &points[1], &points[0]);
            moby->pos.x = points[0].x + (points[3].x * wave_a - points[3].y * wave_b);
            moby->pos.y = points[0].y + (points[3].y * wave_a + points[3].x * wave_b);
        }
        if (!(pvars->flags & 2)) {
            vec_sub_ab(&points[3], &points[2], &points[0]);
            pvars->target.x = points[0].x + (points[3].x * wave_a - points[3].y * wave_b);
            pvars->target.y = points[0].y + (points[3].y * wave_a + points[3].x * wave_b);
        }
    } else if (mode == 2 || mode == 3) {
        if (func_L01_004561B8(moby)) {
            vu0_v4 *pos = &moby->pos;
            *(Q *)pos = D_L19_001DF800_003AC268[pvars->pos_from].pos;
            *(Q *)&pvars->target = D_L19_001DF800_003AC268[pvars->aim_from].pos;
            if (movespos_003AE108(pvars)) {
                vec_sub_ba(&points[0], &pvars->target, pos);
                vec_sub_ab(&points[0], pos, &points[0]);
                if (func_003D3CB0(pos, &points[0], 2, moby, 0)) {
                    *pos = D_L19_001E8E60;
                }
            }
        }
    }
    if (!(pvars->flags & 4)) {
        moby->rot[0] = -3.1415927f;
        moby->rot[1] = -func_0038D160(func_0038CF38(&moby->pos, &pvars->target), pvars->target.z - moby->pos.z);
        if (func_L01_0040E570(&D_L19_001DF800_003AC268[pvars->pos_to].pos, &D_L19_001DF800_003AC268[pvars->pos_from].pos) > 0.0f) {
            R_003AE108 *r = D_L19_001DF800;
            moby->rot[2] = func_0038D160(r[pvars->pos_from].pos.x - r[pvars->pos_to].pos.x, r[pvars->pos_from].pos.y - r[pvars->pos_to].pos.y);
        } else {
            moby->rot[2] = func_0038D160(pvars->target.x - moby->pos.x, pvars->target.y - moby->pos.y);
        }
    }
}
/* localdecomp:end func_L19_003AE108 */

/* localdecomp:start func_L19_003AE5A8 */
#include "vu0.h"
__asm__(".extern D_L19_001DE5A8, 4");
extern f32 D_L19_001DE5A8;
__asm__(".extern D_L19_001DE5AC, 4");
extern f32 D_L19_001DE5AC;
__asm__(".extern D_L19_001DE5B0, 4");
extern f32 D_L19_001DE5B0;
__asm__(".extern D_L19_001DE5B8, 4");
extern s32 D_L19_001DE5B8;
extern f32 D_L19_001DE5B4;
__asm__(".extern D_L19_001DE5B4, 16");
extern s32 D_L19_001DE5B8_003AE5A8[2];
__asm__(".extern D_L19_001DE5B8_003AE5A8, 16");
extern s32 D_L19_001DE5C0;
__asm__(".extern D_L19_001DE5C0, 16");
extern s32 D_L19_001DE5C0_003AE5A8[2];
__asm__(".extern D_L19_001DE5C0_003AE5A8, 16");
extern u8 D_L19_001E1F40[];
extern s32 D_001A71A0[];
extern u8 D_001A3190[];
extern u8 D_001A30B0[];
extern s32 func_00382498(s32, s32);
extern f32 func_003824E0(f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_0038DBD8(s32, s32, f32);
extern s32 func_L01_00463378(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L01_00446748(void *, void *, s32, f32);
extern u8 *func_00382348(s32);
extern void func_L01_00466F50(void *, void *, s32, f32, f32);
extern s32 func_0038CAD0(void *);
extern void func_L01_00404808(void *, void *);
extern void func_L19_003AEC08(void);

/* the hero */
static __inline__ u8 *hero_003AE5A8(void) {
    return D_L19_001E1F40;
}

static __inline__ u8 *slotrec_003AE5A8(s32 i) {
    return D_001A30B0 + (i << 7);
}

/* Runs the emitter's beam: traces from the emitter to the aim point, damaging what it hits, and
   near the camera adds impact sparks and particles, moves a looping sound to the beam end and
   plays a hit sound at most every 25 frames. While stopping (state 3) it instead sprays sparks
   along the beam after a random delay. */
void func_L19_003AE5A8(void *moby_ptr) {
    u8 *moby = moby_ptr;
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 spark_velocity;
    vu0_v4 velocity;
    vu0_v4 work[3];
    s32 hit_something;
    s32 slot;
    u8 *sound;
    f32 camera_dist_sq;

    if (moby[0x20] == 3 && func_00382498(0, 0x19) < *(u16 *)(moby + 0x96)) {
        vec_sub_ba(&spark_velocity, pvars + 0x60, moby + 0x10);
        func_0038CF68(&spark_velocity, &spark_velocity, D_L19_001DE5A8);
        spark_velocity.x += func_003824E0(-D_L19_001DE5AC, D_L19_001DE5AC);
        spark_velocity.y += func_003824E0(-D_L19_001DE5AC, D_L19_001DE5AC);
        spark_velocity.z += func_003824E0(-D_L19_001DE5AC, D_L19_001DE5AC);
        spark_velocity.w = func_003824E0(D_L19_001DE5B0, D_L19_001DE5B4);
        func_0038CE20(&velocity, &spark_velocity, 0.5f);
        velocity.z -= 0.12133334f;
        func_L01_00463378(moby + 0x10, &spark_velocity, &velocity,
                          func_0038DBD8(D_L19_001DE5B8, D_L19_001DE5B8_003AE5A8[1], func_003824E0(0.0f, 1.0f)),
                          func_0038DBD8(D_L19_001DE5C0, D_L19_001DE5C0_003AE5A8[1], func_003824E0(0.0f, 1.0f)),
                          8, 0x11, 5, 0x1003C);
        slot = *(s32 *)(pvars + 8);
        if (slot != -1) {
            sound = D_001A30B0 + (slot << 7);
            if (*(u8 **)(sound + 0xDC) == moby && sound[0xD0] != 0) {
                func_003A4F28(slot);
            }
        }
        *(s32 *)(pvars + 8) = -1;
        return;
    }
    hit_something = 0;
    camera_dist_sq = func_L01_0040E570(pvars + 0x40, D_L19_001E1F40 + 0x140);
    if (camera_dist_sq < 256.0f) {
        func_L01_00446748(work, moby, 0x110001, 10.0f);
        *(u16 *)((u8 *)work + 0x1A) = *(u16 *)(moby + 0xAA);
        *(u128_t *)(pvars + 0x50) = *(u128_t *)(pvars + 0x60);
        if (func_003D3CB0(moby + 0x10, pvars + 0x40, 0, moby, moby[0x20] != 3 ? (s32)work : 0) != 0) {
            *(u128_t *)(pvars + 0x60) = *(u128_t *)&D_L19_001E8E60;
            if (*(s32 *)((u8 *)&D_L19_001E8E60 - 8) == D_001A71A0[0] ||
                func_00382348(*(s32 *)((u8 *)&D_L19_001E8E60 - 8)) != 0) {
                hit_something = 1;
            }
        } else {
            *(u128_t *)(pvars + 0x60) = *(u128_t *)(pvars + 0x40);
        }
    } else {
        *(u128_t *)(pvars + 0x60) = *(u128_t *)(pvars + 0x40);
    }
    vec_sub_ba(&spark_velocity, pvars + 0x60, D_L19_001E1F40 + 0x140);
    if (*(s32 *)pvars != 3 && camera_dist_sq < 256.0f &&
        0.0f < *(f32 *)(hero_003AE5A8() + 0x160) * spark_velocity.x + *(f32 *)(hero_003AE5A8() + 0x164) * spark_velocity.y) {
        if (*(s32 *)pvars != 2) {
            qzero(&velocity);
            func_L01_00466F50(pvars + 0x60, &velocity, 0, -1.0f, 0.0f);
            if (camera_dist_sq < 128.0f) {
                vec_add_ab(&work[0], pvars + 0x60, pvars + 0x50);
                func_0038CE20(&work[0], &work[0], 0.5f);
                func_L01_00466F50(&work[0], &velocity, 0, -1.0f, 0.0f);
            }
        }
        if (camera_dist_sq < 128.0f) {
            if (D_L19_001DF240 & 1) {
                qzero(&velocity);
                velocity.x = func_003824E0(-0.005f, 0.005f);
                velocity.y = func_003824E0(-0.005f, 0.005f);
                qzero(&work[0]);
                velocity.z = 0.03f;
                velocity.w = 0.1f;
                work[0].x = velocity.x * 0.5f;
                work[0].y = velocity.y * 0.5f;
                work[0].z = 0.01f;
                work[0].w = 0.4f;
                func_L01_00463378(pvars + 0x60, &velocity, &work[0], 0x75000000, 0x60404040, 4, 8, 8, -1);
            } else {
                qzero(&velocity);
                velocity.x = func_003824E0(-0.01f, 0.01f);
                velocity.y = func_003824E0(-0.01f, 0.01f);
                qzero(&work[0]);
                velocity.z = 0.03f;
                velocity.w = 0.1f;
                work[0].x = velocity.x * 0.5f;
                work[0].y = velocity.y * 0.5f;
                work[0].z = 0.0f;
                work[0].w = 0.2f;
                func_L01_00463378(pvars + 0x60, &velocity, &work[0], 0x7F0040FF, 0x40204060, 2, 5, 3, -1);
            }
        }
    }
    if (*(s32 *)(pvars + 8) < 0 || *(u8 **)(slotrec_003AE5A8(*(s32 *)(pvars + 8)) + 0xDC) != moby) {
        *(s32 *)(pvars + 8) = func_003A52A0(0, 0xC, moby);
    }
    if (*(s32 *)(pvars + 8) >= 0) {
        *(u128_t *)(D_001A3190 + (*(s32 *)(pvars + 8) << 7)) = *(u128_t *)(pvars + 0x60);
    }
    if (func_0038CAD0(pvars + 0x14) != 0 && hit_something != 0) {
        func_003A52A0(1, 0, moby);
        *(s32 *)(pvars + 0x14) = 0x19;
    }
    func_L01_00404808((void *)func_L19_003AEC08, moby);
}
/* localdecomp:end func_L19_003AE5A8 */
