#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_002F78B0 (src/levels/shared/L01_002F7800.c): rates at 60 Hz (0.00432 -> 0.003, 0.16 -> 0.133333, 0.02 -> 0.0138889), frame counts not scaled by 5/6 */
#include "vu0.h"

typedef struct {
    float a[4];
    float b[4];
} BoltCoinSpinPair;
typedef struct {
    float scale;
    float f4;
    float f8;
    float pitch;
    float f;
    float speed;
    s32 bolts;
} BoltCoinKind;
extern const BoltCoinKind D_L01_002BE708_002F7930[];
extern void fe_func_0038D750(float *, s32, float);

/* localdecomp:start func_L01_002F7930 */
typedef struct {
    vu0_v4 home;                /* 0x00 */
    vu0_v4 rot;                 /* 0x10 */
    vu0_v4 spin;                /* 0x20 */
    vu0_v4 vel;                 /* 0x30 */
    vu0_v4 up;                  /* 0x40 */
    vu0_v4 tilt;                /* 0x50 */
    f32 radius;                 /* 0x60 */
    u8 *hit;                    /* 0x64 */
    u8 *target;                 /* 0x68 */
    u8 landed;                  /* 0x6C */
    u8 flags;                   /* 0x6D */
    u8 hop_len;                 /* 0x6E */
    u8 hop;                     /* 0x6F */
    f32 f70;                    /* 0x70 */
    f32 f74;                    /* 0x74 */
    f32 floor;                  /* 0x78 */
} BoltCoinVars;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;                 /* 0x10 */
    u8 state;                   /* 0x20 */
    u8 pad21[3];
    u8 *cls;                    /* 0x24 */
    u8 pad28[4];
    f32 scale;                  /* 0x2C */
    u8 f30;                     /* 0x30 */
    u8 f31;                     /* 0x31 */
    u16 f32;                    /* 0x32 */
    u16 flags;                  /* 0x34 */
    u8 pad36[0x63 - 0x36];
    u8 f63;                     /* 0x63 */
    u8 pad64[4];
    BoltCoinVars *vars;            /* 0x68 */
    u8 pad6C[0xB0 - 0x6C];
    u8 fB0;                     /* 0xB0 */
    u8 padB1;
    s16 fB2;                    /* 0xB2 */
    u8 padB4[0xC0 - 0xB4];
    vu0_v4 m0;                  /* 0xC0 */
    vu0_v4 m1;                  /* 0xD0 */
    vu0_v4 m2;                  /* 0xE0 */
} BoltCoinMoby;
typedef struct {
    u8 pad0[0x18];
    u8 *obj;                    /* 0x18 */
    u8 pad1C[4];
    vu0_v4 pos;                 /* 0x20 */
    u8 pad30[0x10];
    vu0_v4 normal;              /* 0x40 */
} BoltCoinCollResult;
typedef struct {
    u8 pad0[0x20];
    vu0_v4 v20;                 /* 0x20 */
    vu0_v4 v30;
    vu0_v4 v40;                 /* 0x40 */
    u8 pad50[0x30];
    vu0_v4 pos;                 /* 0x80 */
    u8 pad90[0x50];
    vu0_v4 vE0;                 /* 0xE0 */
    u8 padF0[0x60];
    vu0_v4 v150;                /* 0x150 */
    u8 pad160[0x2F0 - 0x160];
    vu0_v4 v2F0;                /* 0x2F0 */
    u8 pad300[0x25C0 - 0x300];
    u8 *hero;                   /* 0x25C0 */
    u8 pad25C4[0x2824 - 0x25C4];
    f32 near_r;                 /* 0x2824 */
    f32 near_h;                 /* 0x2828 */
    u8 pad282C[0x2850 - 0x282C];
    s32 f2850;                  /* 0x2850 */
} BoltCoinHeroView;
typedef struct { f32 scale; u8 pad4[8]; f32 pitch; f32 f10; f32 speed; s32 bolts; } Kind_2F78B0;
typedef struct { u8 pad0[0x3C]; s32 bolts; } P_2F78B0;
typedef struct { u8 pad[0x464]; u8 arr[1]; } Drop_2F78B0;
extern BoltCoinHeroView D_001A4BE0_002F78B0;
extern vu0_v4 hero_pickup_point_us;
extern u8 coll_result_us[];
extern Kind_2F78B0 D_L01_002BE708_002F78B0[];
extern P_2F78B0 D_00142660_002F78B0;
extern u8 *moby_array_end_veldin_us;
__asm__(".extern D_L01_001E00A0, 4");
extern BoltCoinMoby *D_L01_001E0020_002F78B0;
extern s32 level_current_us;
__asm__(".extern D_001D545C, 4");
extern u8 progress_flags_us[];
extern u8 D_L01_001DFF00_002F7930[] __attribute__((section(".sdata")));
extern Drop_2F78B0 checkpoint_live_record_us;
extern Drop_2F78B0 checkpoint_saved_record_us;

/* The bolt's update: spawn, hop, rest, hop in place, pulled to the hero. The f31 check that ends
 * cases 1-3 is written out where each branch returns; gcc cross-jumps the copies into one. */
void bolt_coin_update_us(BoltCoinMoby *self) {
    extern void bolt_pickup_collect_us(u8 *);
    extern void bolt_coin_update_pose_us(u8 *, vu0_q *, vu0_q *);
    extern s32 bolt_coin_start_collect_us(u8 *, u8 *, s32, f32, f32);
    extern void bolt_coin_spawn_glints_us(void *, s32);
    extern s32 bolt_coin_kind();
    extern s32 fe_func_003D3CB0(void *, void *, s32, void *, void *);
    extern s32 coll_sphere_push(void *, s32, void *, f32);
    extern s32 fe_func_003D5630(void);
    extern void fe_func_0038CDF8(f32 *, f32 *, f32 *, f32);
    extern f32 fe_func_0038CEA8(void *);
    extern f32 fe_func_0038CED8(void *);
    extern f32 lensq_cc2e8(u8 *);
    extern f32 vec_distance_squared(void *, void *);
    extern f32 dist2_xy(void *, void *);
    extern void vec_reflect(void *, void *, void *);
    extern void fe_func_0038CF68(void *, void *, f32);
    extern void fe_func_0038D000(void *, void *, void *);
    extern void fe_func_0038D028(void *, void *, void *);
    extern f32 fe_func_0038D160(f32, f32);
    extern void fe_func_0038D308(void *, void *);
    extern void fe_func_0038D688(void *, void *, void *);
    extern void fe_func_0038D6C8(void *, void *, void *, f32);
    extern void fe_func_0038D810(void *, void *);
    extern void mat3_rotate_by_quat(void *, void *, void *, void *, void *, void *, void *);
    extern f32 fe_func_0038DAB8(f32, f32);
    extern void fe_func_003C2880(void *);
    extern void fe_func_003C6F90(void *, s32, s32, s32, s32);
    extern void moby_set_colour(u8 *, s32, s32, s32);
    extern void fe_func_003C6FB0(void *, s32 *, s32 *, s32 *);
    extern s32 fe_func_00382468(s32);
    extern f32 fe_func_003824E0(f32, f32);
    extern void moby_set_state(u8 *, s32, s32);
    extern void fe_func_003C3FC0(void *, void *);
    extern f32 fe_func_003C4138(f32 *, f32, f32);
    extern void fe_func_003C4840(void *, void *, f32);
    extern void fe_func_003C48A8(void *, void *);
    extern void fe_func_003C4BB0(float *, float);
    extern u8 *fe_func_003C4D58(void *);
    extern void moby_pin_set(void *, void *, void *, void *, void *, void *);
    extern void moby_set_colour_packed(u8 *, s32);
    extern s32 fe_func_003A52A0(s32, s32, void *);
    BoltCoinVars *st = self->vars;
    vu0_v4 a;           /* 0x00 */
    vu0_v4 b;           /* 0x10 */
    vu0_v4 c;           /* 0x20 */
    vu0_v4 q1;          /* 0x30 */
    vu0_v4 q2;          /* 0x40 */
    s32 rx, ry, rz;      /* 0x50 */

    f32 d, t, ang;
    s32 n, hit;
    u8 f;

    switch (self->state) {
    case 0:
        bolt_coin_spin_init();
        moby_set_state((u8 *)self, 3, -1);
        self->f63 = 10;
        self->flags |= 0x100;
        self->f30 = 0x20;
        self->f32 = 0x20;
        st->flags = 0;
        if (fe_func_00382468(2) == 0) {
            st->flags |= 1;
        }
        fe_func_0038CF68(&a, &self->m2, 0.200000003f);
        vec_add_ab(&a, &a, &self->pos);
        fe_func_0038CF68(&b, &self->m2, -3.0f);
        vec_add_ab(&b, &b, &self->pos);
        hit = fe_func_003D3CB0(&a, &b, 0x22, 0, 0);
        if (st->landed == 0 && hit != 0) {
            qzero(&c);
            c.y = fe_func_0038D160(((BoltCoinCollResult *)coll_result_us)->normal.z, fe_func_0038CED8(&((BoltCoinCollResult *)coll_result_us)->normal));
            c.y = fe_func_0038DAB8(c.y, D_L01_002BE708_002F78B0[bolt_coin_kind(self)].pitch);
            c.z = fe_func_0038D160(((BoltCoinCollResult *)coll_result_us)->normal.x, ((BoltCoinCollResult *)coll_result_us)->normal.y);
            fe_func_0038D750((f32 *)&q1, 1, c.y);
            fe_func_0038D750((f32 *)&q2, 2, c.z);
            fe_func_0038D688(&st->rot, &q1, &q2);
            fe_func_0038D750((f32 *)&st->tilt, 0, 0.0f);
            fe_func_0038CF68(&st->up, &((BoltCoinCollResult *)coll_result_us)->normal, 1.0f);
            if (st->flags & 1) {
                fe_func_003C4840(&st->vel, &st->up, -D_L01_002BE708_002F78B0[bolt_coin_kind(self)].speed);
            } else {
                fe_func_003C4840(&st->vel, &st->up, D_L01_002BE708_002F78B0[bolt_coin_kind(self)].speed);
            }
            *(vu0_q *)&st->home = *(vu0_q *)&((BoltCoinCollResult *)coll_result_us)->pos;
            if (((BoltCoinCollResult *)coll_result_us)->obj != 0 && fe_func_003C4D58(((BoltCoinCollResult *)coll_result_us)->obj) != 0) {
                st->hit = ((BoltCoinCollResult *)coll_result_us)->obj;
                moby_pin_set(self, st->hit, st, &c, st, &c);
            }
        } else {
            *(vu0_q *)&st->home = *(vu0_q *)&self->pos;
            fe_func_0038D750((f32 *)&st->rot, 2, 0.0f);
            fe_func_0038D750((f32 *)&st->tilt, 0, 0.0f);
            if (st->flags & 1) {
                fe_func_0038D750((f32 *)&st->vel, 2, -D_L01_002BE708_002F78B0[bolt_coin_kind(self)].speed);
            } else {
                fe_func_0038D750((f32 *)&st->vel, 2, D_L01_002BE708_002F78B0[bolt_coin_kind(self)].speed);
            }
        }
        st->floor = self->pos.z;
        moby_set_colour_packed((u8 *)self, 0x80181010);
        fe_func_003C6FB0(self, &rx, &ry, &rz);
        fe_func_003C6F90(self, 0, 13, 0, 0);
        moby_set_colour((u8 *)self, rx, ry, rz);
        self->scale = *(f32 *)(self->cls + 0x24) * D_L01_002BE708_002F78B0[bolt_coin_kind(self)].scale;
        return;
    case 1:
        {
        f32 dd = dist2_xy(&self->pos, &D_001A4BE0_002F78B0.pos);
        f = st->flags;
        if (!(f & 4) && dd < D_001A4BE0_002F78B0.near_r * D_001A4BE0_002F78B0.near_r && fabs_asm(self->pos.z - D_001A4BE0_002F78B0.pos.z) < D_001A4BE0_002F78B0.near_h) {
            st->flags = f | 4;
        }
        }
        st->vel.z -= 0.003f;
        vec_add_ab(&self->pos, &self->pos, &st->vel);
        mat3_rotate_by_quat(&self->m0, &self->m1, &self->m2, &self->m0, &self->m1, &self->m2, &st->spin);
        if (self->pos.z < st->floor - 2.0f && self->pos.z < D_001A4BE0_002F78B0.pos.z - 2.0f) {
            bolt_coin_start_collect_us((u8 *)self, D_001A4BE0_002F78B0.hero, 0, fe_func_003824E0(-0.261799395f, 0.261799395f), 0.0f);
        } else if (coll_sphere_push(&self->pos, 0x22, self, 0.25f) != 0) {
            vec_sub_ab(&a, &self->pos, &((BoltCoinCollResult *)coll_result_us)->pos);
            vec_reflect(&st->vel, &st->vel, &a);
            fe_func_0038CF68(&st->up, &((BoltCoinCollResult *)coll_result_us)->normal, 1.0f);
            if (D_001A4BE0_002F78B0.f2850 != 0 && ((st->flags & 4)
                    || (dist2_xy(&self->pos, &D_001A4BE0_002F78B0.pos) < D_001A4BE0_002F78B0.near_r * D_001A4BE0_002F78B0.near_r && fabs_asm(self->pos.z - D_001A4BE0_002F78B0.pos.z) < D_001A4BE0_002F78B0.near_h)
                    || fe_func_003D5630() != -1)) {
                fe_func_0038CF68(&st->vel, &st->vel, 0.13333334f);
                bolt_coin_start_collect_us((u8 *)self, D_001A4BE0_002F78B0.hero, 0, 0.0f, 0.0f);
            } else if (fe_func_0038D160(a.z, fe_func_0038CED8(&a)) < 0.785398185f
                       && fe_func_0038D160(((BoltCoinCollResult *)coll_result_us)->normal.z, fe_func_0038CED8(&((BoltCoinCollResult *)coll_result_us)->normal)) < 0.785398185f) {
                qzero(&b);
                b.y = fe_func_0038D160(((BoltCoinCollResult *)coll_result_us)->normal.z, fe_func_0038CED8(&((BoltCoinCollResult *)coll_result_us)->normal));
                b.y = fe_func_0038DAB8(b.y, D_L01_002BE708_002F78B0[bolt_coin_kind(self)].pitch);
                b.z = fe_func_0038D160(((BoltCoinCollResult *)coll_result_us)->normal.x, ((BoltCoinCollResult *)coll_result_us)->normal.y);
                fe_func_0038D750((f32 *)&c, 1, b.y);
                fe_func_0038D750((f32 *)&q1, 2, b.z);
                fe_func_0038D688(&st->rot, &c, &q1);
                fe_func_0038D750((f32 *)&st->tilt, 0, 0.0f);
                if (st->flags & 1) {
                    fe_func_003C4840(&st->vel, &st->up, -D_L01_002BE708_002F78B0[bolt_coin_kind(self)].speed);
                } else {
                    fe_func_003C4840(&st->vel, &st->up, D_L01_002BE708_002F78B0[bolt_coin_kind(self)].speed);
                }
                *(vu0_q *)&st->home = *(vu0_q *)&((BoltCoinCollResult *)coll_result_us)->pos;
                moby_set_state((u8 *)self, 2, -1);
                st->hop = st->hop_len = fe_func_003824E0(30.0f, 40.0f);
                if (((BoltCoinCollResult *)coll_result_us)->obj != 0 && fe_func_003C4D58(((BoltCoinCollResult *)coll_result_us)->obj) != 0) {
                    st->hit = ((BoltCoinCollResult *)coll_result_us)->obj;
                    moby_pin_set(self, st->hit, st, &b, st, &b);
                }
                fe_func_003C48A8(&self->m0, &q2);
                fe_func_003C3FC0(&st->spin, &q2);
                if (self->f31 != 0) {
                    bolt_coin_spawn_glints_us(self, 1);
                }
                return;
            }
        }
        if (self->f31 != 0) {
            bolt_coin_spawn_glints_us(self, 1);
        }
        return;
    case 2:
        {
        f32 dd = dist2_xy(&self->pos, &D_001A4BE0_002F78B0.pos);
        f = st->flags;
        if (!(f & 4) && dd < D_001A4BE0_002F78B0.near_r * D_001A4BE0_002F78B0.near_r && fabs_asm(self->pos.z - D_001A4BE0_002F78B0.pos.z) < D_001A4BE0_002F78B0.near_h) {
            st->flags = f | 4;
        }
        }
        bolt_coin_update_pose_us((u8 *)self, (vu0_q *)&a, (vu0_q *)&b);
        a.z += 0.25f;
        {
            f32 k = st->hop;
            f32 inv = 1.0f / k;
            k = k / st->hop_len;
            fe_func_0038D6C8(&st->spin, &st->spin, &b, inv);
            fe_func_0038CDF8((f32 *)&self->pos, (f32 *)&self->pos, (f32 *)&a, k);
            k -= 0.5f;
            self->pos.z += -(k * k - 0.25f) * (st->hop_len * 0.0250000004f);
        }
        fe_func_0038D810(&st->spin, &self->m0);
        if (--st->hop == 0) {
            moby_set_state((u8 *)self, 3, -1);
            st->hop = st->hop_len = fe_func_003824E0(10.0f, 20.0f);
        }
        if (self->f31 != 0) {
            bolt_coin_spawn_glints_us(self, 1);
        }
        return;
    case 3:
        d = dist2_xy(&self->pos, &D_001A4BE0_002F78B0.pos);
        if ((st->flags & 4) || (d < D_001A4BE0_002F78B0.near_r * D_001A4BE0_002F78B0.near_r && fabs_asm(self->pos.z - D_001A4BE0_002F78B0.pos.z) < D_001A4BE0_002F78B0.near_h)) {
            bolt_coin_start_collect_us((u8 *)self, D_001A4BE0_002F78B0.hero, 0, 0.0f, 0.0f);
        } else if (self > (BoltCoinMoby *)moby_array_end_veldin_us && d > 1024.0f && self->f31 == 0) {
            D_00142660_002F78B0.bolts += D_L01_002BE708_002F78B0[bolt_coin_kind(self)].bolts;
            fe_func_003C2880(self);
            return;
        } else if (self->f31 != 0 || st->hit != 0) {
            bolt_coin_update_pose_us((u8 *)self, 0, 0);
            if (st->hop != 0) {
                f32 k = (f32)st->hop / st->hop_len - 0.5f;
                self->pos.z += -(k * k - 0.25f) * (st->hop_len * 0.0125000002f);
                st->hop--;
            }
            if (self->f31 != 0) {
                bolt_coin_spawn_glints_us(self, 1);
            }
            return;
        } else if (st->hop != 0) {
            st->hop--;
        }
        if (self->f31 != 0) {
            bolt_coin_spawn_glints_us(self, 1);
        }
        return;
    case 4:
        n = 0;
        if (*(s16 *)(st->target + 0xAA) == 0) {
            vec_sub_ab(&a, &self->pos, &D_001A4BE0_002F78B0.v2F0);
            fe_func_0038D028(&a, &a, &D_001A4BE0_002F78B0.v40);
            if (a.z < 0.0f) {
                n = 1;
            }
        }
        if (n != 0) {
            fe_func_0038CF68(&a, &D_001A4BE0_002F78B0.v20, 0.13333334f);
            vec_sub_ba(&b, &a, &st->vel);
            fe_func_003C4BB0((f32 *)&b, 0.013888889f);
            vec_add_ab(&st->vel, &st->vel, &b);
        } else {
            t = 0.0066666668f;
            if (st->flags & 8) {
                fe_func_003C4138(&st->radius, 1.3333334f, 0.017777778f);
            } else {
                if (fe_func_0038CEA8(&st->vel) > t) {
                    fe_func_0038CF68(&a, &st->vel, t);
                    vec_sub_ab(&st->vel, &st->vel, &a);
                }
                fe_func_003C4138(&st->radius, 0.53333336f, t);
            }
        }
        {
            f32 len = fe_func_0038CEA8(&D_001A4BE0_002F78B0.v150);
            if (len > 0.06666667f) {
                fe_func_0038CF68(&a, &D_001A4BE0_002F78B0.v150, len - 0.06666667f);
            vec_add_ab(&self->pos, &self->pos, &a);
            }
        }
        mat3_rotate_by_quat(&self->m0, &self->m1, &self->m2, &self->m0, &self->m1, &self->m2, &st->spin);
        vec_add_ab(&self->pos, &self->pos, &st->vel);
        if (!(st->flags & 8) || !(vec_distance_squared(st->target + 0x10, &self->pos) < 0.25f)) {
            if (*(s16 *)(st->target + 0xAA) == 0) {
                vec_sub_ab(&a, &hero_pickup_point_us, &self->pos);
            } else {
                vec_sub_ab(&a, st->target + 0x10, &self->pos);
            }
            if (lensq_cc2e8((u8 *)&a) > st->radius * st->radius) {
                if (st->f74 != 0.0f || st->f70 != 0.0f) {
                    fe_func_0038D000(&a, &a, &D_001A4BE0_002F78B0.v40);
                    ang = fe_func_0038D160(a.x, a.y);
                    qzero(&q2);
                    {
                        f32 y = st->f70;
                        q2.y = y;
                        if (ang < 1.57079637f && ang > -1.57079637f) {
                            q2.y = -y;
                        }
                    }
                    q2.z = st->f74;
                    fe_func_0038D308(&b, &q2);
                    fe_func_0038D000(&a, &a, &b);
                    fe_func_0038D000(&a, &a, &D_001A4BE0_002F78B0);
                }
                fe_func_0038CF68(&a, &a, st->radius);
                vec_add_ab(&self->pos, &self->pos, &a);
                break;
            }
        }
        bolt_pickup_collect_us((u8 *)self);
        fe_func_003A52A0(0, 0x20, (u8 *)self);
        if (self < D_L01_001E0020_002F78B0) {
            (&checkpoint_live_record_us)->arr[self->fB2] = self->fB0 + 2;
            if (self->fB0 == 0xFF
                || (!(D_L01_001DFF00_002F7930[self->fB0] & 0x80) && (progress_flags_us[self->fB0 + (level_current_us << 4)] & 0x80))) {
                checkpoint_saved_record_us.arr[self->fB2] = self->fB0 + 2;
            }
        }
        fe_func_003C2880(self);
        return;
    default:
        return;
    }
    if (self->f31 != 0) {
        bolt_coin_spawn_glints_us(self, 0);
    }
}

/* The file's read-only data that retail's object holds right after this function's jump table, in this order
 * and with nothing between (docs/build/levels.md, "Read-only data of a level file"): the bolt kinds' table
 * (10 kinds of 28 bytes, read by `bolt_coin_spin_init`, this function, `bolt_pickup_collect_us`, `bolt_coin_update_pose_us` and
 * func_L01_002F8F20) and the 0x50-byte block func_L01_002FA1F8 and func_L01_002FAAA0 copy. */
typedef struct { u8 b[0x50]; } __attribute__((aligned(16))) P_002FAAA0;
const BoltCoinKind D_L01_002BE708_002F7930[10] = {
    { 0.5f, 0.04875f, 0.325f, -0.25f, 0.04f, -0.0125f, 1 },
    { 0.5f, 0.0245f, 0.35f, -0.5f, 0.03f, -0.0125f, 5 },
    { 0.5f, 0.05625f, 0.375f, -0.4f, 0.025f, -0.0125f, 20 },
    { 0.5f, 0.135f, 0.3f, -0.35f, 0.0175f, -0.0125f, 50 },
    { 0.5f, 0.135f, 0.3f, -0.35f, 0.0175f, -0.0125f, 100 },
    { 0.5f, 0.135f, 0.3f, -0.35f, 0.0175f, -0.0125f, 500 },
    { 0.5f, 0.135f, 0.3f, -0.35f, 0.0175f, -0.0125f, 1000 },
    { 0.5f, 0.135f, 0.3f, -0.35f, 0.0175f, -0.0125f, 3000 },
    { 0.5f, 0.135f, 0.3f, -0.35f, 0.0175f, -0.0125f, 10000 },
    { 0.5f, 0.15f, 0.3f, 0.0f, 0.02f, -0.0125f, 30000 }
};
const P_002FAAA0 D_L01_002BE820_002F7930 = { {
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x3F, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0xFF, 0x00, 0x80, 0x09, 0x00, 0xFF, 0x00, 0x80, 0x0C, 0x00, 0x64, 0x00, 0x80, 0x0D,
        0x00, 0x00, 0xA0, 0x41, 0x00, 0x00, 0xA0, 0x41, 0x00, 0x00, 0xA0, 0x41, 0x0A, 0xD7, 0x23, 0x3C,
        0x0A, 0xD7, 0x23, 0x3C, 0x46, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0xFF, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
} };
/* localdecomp:end func_L01_002F7930 */
