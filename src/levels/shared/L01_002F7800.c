#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_002F7800 */
/* Does nothing. */
void func_L01_002F7800(void) {
}
/* localdecomp:end func_L01_002F7800 */

/* localdecomp:start func_L01_002F7808 */
typedef struct {
    float a[4];
    float b[4];
} Pair_002F7888;
typedef struct {
    float scale;
    float up_offset;
    float axis_offset;
    float pitch;
    float spin_step;
    float speed;
    s32 bolts;
} Src_002F7888;
__asm__(".extern D_L01_001DC2C0, 4");
extern s32 D_L01_001DC2C0;
extern Pair_002F7888 D_L01_0026E050[];
extern const Src_002F7888 D_L01_002BE708[];
extern void func_0038D750(float *, s32, float);
/* Builds, once only, the two spin quaternions of each of the 10 bolt-coin kinds: one turning by
   the kind's spin step about axis 0 and one by its negative. Each coin picks one of the pair by
   bit 0 of its flags. */
void func_L01_002F7808(void) {
    s32 i;
    if (D_L01_001DC2C0 == 0) {
        for (i = 0; i < 10; i++) {
            func_0038D750(D_L01_0026E050[i].a, 0, D_L01_002BE708[i].spin_step);
            func_0038D750(D_L01_0026E050[i - 1].b, 0, -D_L01_002BE708[i].spin_step);
        }
        D_L01_001DC2C0 = 1;
    }
}
/* localdecomp:end func_L01_002F7808 */

/* localdecomp:start func_L01_002F78B0 */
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
    f32 curve_pitch;            /* 0x70 */
    f32 curve_yaw;              /* 0x74 */
    f32 floor;                  /* 0x78 */
} St_2F78B0;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;                 /* 0x10 */
    u8 state;                   /* 0x20 */
    u8 pad21[3];
    u8 *cls;                    /* 0x24 */
    u8 pad28[4];
    f32 scale;                  /* 0x2C */
    u8 update_dist;             /* 0x30 */
    u8 drawn;                   /* 0x31 */
    u16 draw_dist;              /* 0x32 */
    u16 flags;                  /* 0x34 */
    u8 pad36[0x63 - 0x36];
    u8 f63;                     /* 0x63 */
    u8 pad64[4];
    St_2F78B0 *vars;            /* 0x68 */
    u8 pad6C[0xB0 - 0x6C];
    u8 fB0;                     /* 0xB0 */
    u8 padB1;
    s16 fB2;                    /* 0xB2 */
    u8 padB4[0xC0 - 0xB4];
    vu0_v4 m0;                  /* 0xC0 */
    vu0_v4 m1;                  /* 0xD0 */
    vu0_v4 m2;                  /* 0xE0 */
} M_2F78B0;
typedef struct {
    u8 pad0[0x18];
    u8 *obj;                    /* 0x18 */
    u8 pad1C[4];
    vu0_v4 pos;                 /* 0x20 */
    u8 pad30[0x10];
    vu0_v4 normal;              /* 0x40 */
} Hit_2F78B0;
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
} G_2F78B0;
typedef struct { f32 scale; u8 pad4[8]; f32 pitch; f32 f10; f32 speed; s32 bolts; } Kind_2F78B0;
typedef struct { u8 pad0[0x3C]; s32 bolts; } P_2F78B0;
typedef struct { u8 pad[0x464]; u8 arr[1]; } Drop_2F78B0;
extern G_2F78B0 D_001A4BE0_002F78B0;
extern vu0_v4 D_001A4CC0;
extern u8 D_L01_001EAA00[];
extern Kind_2F78B0 D_L01_002BE708_002F78B0[];
extern P_2F78B0 D_00142660_002F78B0;
extern u8 *D_L01_001E0020;
__asm__(".extern D_L01_001E0020, 4");
extern M_2F78B0 *D_L01_001E0020_002F78B0;
extern s32 D_001D545C;
__asm__(".extern D_001D545C, 4");
extern u8 D_001BBC40[];
extern u8 D_L01_001DFE80[] __attribute__((section(".sdata")));
extern Drop_2F78B0 D_L01_00236B90;
extern Drop_2F78B0 D_L01_00237800;

/* The bolt's update: spawn, hop, rest, hop in place, pulled to the hero. The f31 check that ends
 * cases 1-3 is written out where each branch returns; gcc cross-jumps the copies into one. */
void func_L01_002F78B0(M_2F78B0 *self) {
    extern void func_L01_002F88E0(u8 *);
    extern void func_L01_002F8AA8(u8 *, vu0_q *, vu0_q *);
    extern s32 func_L01_002F8D40(u8 *, u8 *, s32, f32, f32);
    extern void func_L01_002F9310(void *, s32);
    extern s32 func_L01_002F94F8();
    extern s32 func_003D3CB0(void *, void *, s32, void *, void *);
    extern s32 func_L01_003FB640(void *, s32, void *, f32);
    extern s32 func_003D5630(void);
    extern void func_0038CDF8(f32 *, f32 *, f32 *, f32);
    extern f32 func_0038CEA8(void *);
    extern f32 func_0038CED8(void *);
    extern f32 func_L01_0040E4C0(u8 *);
    extern f32 func_L01_0040E548(void *, void *);
    extern f32 func_L01_0040E570(void *, void *);
    extern void func_L01_0040E790(void *, void *, void *);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_0038D000(void *, void *, void *);
    extern void func_0038D028(void *, void *, void *);
    extern f32 func_0038D160(f32, f32);
    extern void func_0038D308(void *, void *);
    extern void func_0038D688(void *, void *, void *);
    extern void func_0038D6C8(void *, void *, void *, f32);
    extern void func_0038D810(void *, void *);
    extern void func_L01_0040F128(void *, void *, void *, void *, void *, void *, void *);
    extern f32 func_0038DAB8(f32, f32);
    extern void func_003C2880(void *);
    extern void func_003C6F90(void *, s32, s32, s32, s32);
    extern void func_L01_0043B9E8(u8 *, s32, s32, s32);
    extern void func_003C6FB0(void *, s32 *, s32 *, s32 *);
    extern s32 func_00382468(s32);
    extern f32 func_003824E0(f32, f32);
    extern void func_L01_004450F0(u8 *, s32, s32);
    extern void func_003C3FC0(void *, void *);
    extern f32 func_003C4138(f32 *, f32, f32);
    extern void func_003C4840(void *, void *, f32);
    extern void func_003C48A8(void *, void *);
    extern void func_003C4BB0(float *, float);
    extern u8 *func_003C4D58(void *);
    extern void func_L01_0044CB18(void *, void *, void *, void *, void *, void *);
    extern void func_L01_0044E820(u8 *, s32);
    extern s32 func_003A52A0(s32, s32, void *);
    St_2F78B0 *vars = self->vars;
    vu0_v4 a;           /* 0x00 */
    vu0_v4 b;           /* 0x10 */
    vu0_v4 c;           /* 0x20 */
    vu0_v4 q1;          /* 0x30 */
    vu0_v4 q2;          /* 0x40 */
    s32 rx, ry, rz;      /* 0x50 */

    f32 hero_dist_sq, max_speed, bearing;
    s32 collecting, hit;
    u8 flags;

    switch (self->state) {
    case 0:
        func_L01_002F7808();
        func_L01_004450F0((u8 *)self, 3, -1);
        self->f63 = 10;
        self->flags |= 0x100;
        self->update_dist = 0x20;
        self->draw_dist = 0x20;
        vars->flags = 0;
        if (func_00382468(2) == 0) {
            vars->flags |= 1;
        }
        func_0038CF68(&a, &self->m2, 0.200000003f);
        vec_add_ab(&a, &a, &self->pos);
        func_0038CF68(&b, &self->m2, -3.0f);
        vec_add_ab(&b, &b, &self->pos);
        hit = func_003D3CB0(&a, &b, 0x22, 0, 0);
        if (vars->landed == 0 && hit != 0) {
            qzero(&c);
            c.y = func_0038D160(((Hit_2F78B0 *)D_L01_001EAA00)->normal.z, func_0038CED8(&((Hit_2F78B0 *)D_L01_001EAA00)->normal));
            c.y = func_0038DAB8(c.y, D_L01_002BE708_002F78B0[func_L01_002F94F8(self)].pitch);
            c.z = func_0038D160(((Hit_2F78B0 *)D_L01_001EAA00)->normal.x, ((Hit_2F78B0 *)D_L01_001EAA00)->normal.y);
            func_0038D750((f32 *)&q1, 1, c.y);
            func_0038D750((f32 *)&q2, 2, c.z);
            func_0038D688(&vars->rot, &q1, &q2);
            func_0038D750((f32 *)&vars->tilt, 0, 0.0f);
            func_0038CF68(&vars->up, &((Hit_2F78B0 *)D_L01_001EAA00)->normal, 1.0f);
            if (vars->flags & 1) {
                func_003C4840(&vars->vel, &vars->up, -D_L01_002BE708_002F78B0[func_L01_002F94F8(self)].speed);
            } else {
                func_003C4840(&vars->vel, &vars->up, D_L01_002BE708_002F78B0[func_L01_002F94F8(self)].speed);
            }
            *(vu0_q *)&vars->home = *(vu0_q *)&((Hit_2F78B0 *)D_L01_001EAA00)->pos;
            if (((Hit_2F78B0 *)D_L01_001EAA00)->obj != 0 && func_003C4D58(((Hit_2F78B0 *)D_L01_001EAA00)->obj) != 0) {
                vars->hit = ((Hit_2F78B0 *)D_L01_001EAA00)->obj;
                func_L01_0044CB18(self, vars->hit, vars, &c, vars, &c);
            }
        } else {
            *(vu0_q *)&vars->home = *(vu0_q *)&self->pos;
            func_0038D750((f32 *)&vars->rot, 2, 0.0f);
            func_0038D750((f32 *)&vars->tilt, 0, 0.0f);
            if (vars->flags & 1) {
                func_0038D750((f32 *)&vars->vel, 2, -D_L01_002BE708_002F78B0[func_L01_002F94F8(self)].speed);
            } else {
                func_0038D750((f32 *)&vars->vel, 2, D_L01_002BE708_002F78B0[func_L01_002F94F8(self)].speed);
            }
        }
        vars->floor = self->pos.z;
        func_L01_0044E820((u8 *)self, 0x80181010);
        func_003C6FB0(self, &rx, &ry, &rz);
        func_003C6F90(self, 0, 13, 0, 0);
        func_L01_0043B9E8((u8 *)self, rx, ry, rz);
        self->scale = *(f32 *)(self->cls + 0x24) * D_L01_002BE708_002F78B0[func_L01_002F94F8(self)].scale;
        return;
    case 1:
        {
        f32 near_dist_sq = func_L01_0040E570(&self->pos, &D_001A4BE0_002F78B0.pos);
        flags = vars->flags;
        if (!(flags & 4) && near_dist_sq < D_001A4BE0_002F78B0.near_r * D_001A4BE0_002F78B0.near_r && fabs_asm(self->pos.z - D_001A4BE0_002F78B0.pos.z) < D_001A4BE0_002F78B0.near_h) {
            vars->flags = flags | 4;
        }
        }
        vars->vel.z -= 0.0043200003f;
        vec_add_ab(&self->pos, &self->pos, &vars->vel);
        func_L01_0040F128(&self->m0, &self->m1, &self->m2, &self->m0, &self->m1, &self->m2, &vars->spin);
        if (self->pos.z < vars->floor - 2.0f && self->pos.z < D_001A4BE0_002F78B0.pos.z - 2.0f) {
            func_L01_002F8D40((u8 *)self, D_001A4BE0_002F78B0.hero, 0, func_003824E0(-0.261799395f, 0.261799395f), 0.0f);
        } else if (func_L01_003FB640(&self->pos, 0x22, self, 0.25f) != 0) {
            vec_sub_ab(&a, &self->pos, &((Hit_2F78B0 *)D_L01_001EAA00)->pos);
            func_L01_0040E790(&vars->vel, &vars->vel, &a);
            func_0038CF68(&vars->up, &((Hit_2F78B0 *)D_L01_001EAA00)->normal, 1.0f);
            if (D_001A4BE0_002F78B0.f2850 != 0 && ((vars->flags & 4)
                    || (func_L01_0040E570(&self->pos, &D_001A4BE0_002F78B0.pos) < D_001A4BE0_002F78B0.near_r * D_001A4BE0_002F78B0.near_r && fabs_asm(self->pos.z - D_001A4BE0_002F78B0.pos.z) < D_001A4BE0_002F78B0.near_h)
                    || func_003D5630() != -1)) {
                func_0038CF68(&vars->vel, &vars->vel, 0.160000011f);
                func_L01_002F8D40((u8 *)self, D_001A4BE0_002F78B0.hero, 0, 0.0f, 0.0f);
            } else if (func_0038D160(a.z, func_0038CED8(&a)) < 0.785398185f
                       && func_0038D160(((Hit_2F78B0 *)D_L01_001EAA00)->normal.z, func_0038CED8(&((Hit_2F78B0 *)D_L01_001EAA00)->normal)) < 0.785398185f) {
                qzero(&b);
                b.y = func_0038D160(((Hit_2F78B0 *)D_L01_001EAA00)->normal.z, func_0038CED8(&((Hit_2F78B0 *)D_L01_001EAA00)->normal));
                b.y = func_0038DAB8(b.y, D_L01_002BE708_002F78B0[func_L01_002F94F8(self)].pitch);
                b.z = func_0038D160(((Hit_2F78B0 *)D_L01_001EAA00)->normal.x, ((Hit_2F78B0 *)D_L01_001EAA00)->normal.y);
                func_0038D750((f32 *)&c, 1, b.y);
                func_0038D750((f32 *)&q1, 2, b.z);
                func_0038D688(&vars->rot, &c, &q1);
                func_0038D750((f32 *)&vars->tilt, 0, 0.0f);
                if (vars->flags & 1) {
                    func_003C4840(&vars->vel, &vars->up, -D_L01_002BE708_002F78B0[func_L01_002F94F8(self)].speed);
                } else {
                    func_003C4840(&vars->vel, &vars->up, D_L01_002BE708_002F78B0[func_L01_002F94F8(self)].speed);
                }
                *(vu0_q *)&vars->home = *(vu0_q *)&((Hit_2F78B0 *)D_L01_001EAA00)->pos;
                func_L01_004450F0((u8 *)self, 2, -1);
                vars->hop = vars->hop_len = (func_003824E0(30.0f, 40.0f) * 5.0f + 2.0f) / 6.0f;
                if (((Hit_2F78B0 *)D_L01_001EAA00)->obj != 0 && func_003C4D58(((Hit_2F78B0 *)D_L01_001EAA00)->obj) != 0) {
                    vars->hit = ((Hit_2F78B0 *)D_L01_001EAA00)->obj;
                    func_L01_0044CB18(self, vars->hit, vars, &b, vars, &b);
                }
                func_003C48A8(&self->m0, &q2);
                func_003C3FC0(&vars->spin, &q2);
                if (self->drawn != 0) {
                    func_L01_002F9310(self, 1);
                }
                return;
            }
        }
        if (self->drawn != 0) {
            func_L01_002F9310(self, 1);
        }
        return;
    case 2:
        {
        f32 near_dist_sq = func_L01_0040E570(&self->pos, &D_001A4BE0_002F78B0.pos);
        flags = vars->flags;
        if (!(flags & 4) && near_dist_sq < D_001A4BE0_002F78B0.near_r * D_001A4BE0_002F78B0.near_r && fabs_asm(self->pos.z - D_001A4BE0_002F78B0.pos.z) < D_001A4BE0_002F78B0.near_h) {
            vars->flags = flags | 4;
        }
        }
        func_L01_002F8AA8((u8 *)self, (vu0_q *)&a, (vu0_q *)&b);
        a.z += 0.25f;
        {
            f32 k = vars->hop;
            f32 inv = 1.0f / k;
            k = k / vars->hop_len;
            func_0038D6C8(&vars->spin, &vars->spin, &b, inv);
            func_0038CDF8((f32 *)&self->pos, (f32 *)&self->pos, (f32 *)&a, k);
            k -= 0.5f;
            self->pos.z += -(k * k - 0.25f) * (vars->hop_len * 0.0250000004f);
        }
        func_0038D810(&vars->spin, &self->m0);
        if (--vars->hop == 0) {
            func_L01_004450F0((u8 *)self, 3, -1);
            vars->hop = vars->hop_len = (func_003824E0(10.0f, 20.0f) * 5.0f + 2.0f) / 6.0f;
        }
        if (self->drawn != 0) {
            func_L01_002F9310(self, 1);
        }
        return;
    case 3:
        hero_dist_sq = func_L01_0040E570(&self->pos, &D_001A4BE0_002F78B0.pos);
        if ((vars->flags & 4) || (hero_dist_sq < D_001A4BE0_002F78B0.near_r * D_001A4BE0_002F78B0.near_r && fabs_asm(self->pos.z - D_001A4BE0_002F78B0.pos.z) < D_001A4BE0_002F78B0.near_h)) {
            func_L01_002F8D40((u8 *)self, D_001A4BE0_002F78B0.hero, 0, 0.0f, 0.0f);
        } else if (self > (M_2F78B0 *)D_L01_001E0020 && hero_dist_sq > 1024.0f && self->drawn == 0) {
            D_00142660_002F78B0.bolts += D_L01_002BE708_002F78B0[func_L01_002F94F8(self)].bolts;
            func_003C2880(self);
            return;
        } else if (self->drawn != 0 || vars->hit != 0) {
            func_L01_002F8AA8((u8 *)self, 0, 0);
            if (vars->hop != 0) {
                f32 k = (f32)vars->hop / vars->hop_len - 0.5f;
                self->pos.z += -(k * k - 0.25f) * (vars->hop_len * 0.0125000002f);
                vars->hop--;
            }
            if (self->drawn != 0) {
                func_L01_002F9310(self, 1);
            }
            return;
        } else if (vars->hop != 0) {
            vars->hop--;
        }
        if (self->drawn != 0) {
            func_L01_002F9310(self, 1);
        }
        return;
    case 4:
        collecting = 0;
        if (*(s16 *)(vars->target + 0xAA) == 0) {
            vec_sub_ab(&a, &self->pos, &D_001A4BE0_002F78B0.v2F0);
            func_0038D028(&a, &a, &D_001A4BE0_002F78B0.v40);
            if (a.z < 0.0f) {
                collecting = 1;
            }
        }
        if (collecting != 0) {
            func_0038CF68(&a, &D_001A4BE0_002F78B0.v20, 0.160000011f);
            vec_sub_ba(&b, &a, &vars->vel);
            func_003C4BB0((f32 *)&b, 0.0200000014f);
            vec_add_ab(&vars->vel, &vars->vel, &b);
        } else {
            max_speed = 0.00960000046f;
            if (vars->flags & 8) {
                func_003C4138(&vars->radius, 1.60000014f, 0.0256000012f);
            } else {
                if (func_0038CEA8(&vars->vel) > max_speed) {
                    func_0038CF68(&a, &vars->vel, max_speed);
                    vec_sub_ab(&vars->vel, &vars->vel, &a);
                }
                func_003C4138(&vars->radius, 0.640000045f, max_speed);
            }
        }
        {
            f32 hero_speed = func_0038CEA8(&D_001A4BE0_002F78B0.v150);
            if (hero_speed > 0.0800000057f) {
                func_0038CF68(&a, &D_001A4BE0_002F78B0.v150, hero_speed - 0.0800000057f);
            vec_add_ab(&self->pos, &self->pos, &a);
            }
        }
        func_L01_0040F128(&self->m0, &self->m1, &self->m2, &self->m0, &self->m1, &self->m2, &vars->spin);
        vec_add_ab(&self->pos, &self->pos, &vars->vel);
        if (!(vars->flags & 8) || !(func_L01_0040E548(vars->target + 0x10, &self->pos) < 0.25f)) {
            if (*(s16 *)(vars->target + 0xAA) == 0) {
                vec_sub_ab(&a, &D_001A4CC0, &self->pos);
            } else {
                vec_sub_ab(&a, vars->target + 0x10, &self->pos);
            }
            if (func_L01_0040E4C0((u8 *)&a) > vars->radius * vars->radius) {
                if (vars->curve_yaw != 0.0f || vars->curve_pitch != 0.0f) {
                    func_0038D000(&a, &a, &D_001A4BE0_002F78B0.v40);
                    bearing = func_0038D160(a.x, a.y);
                    qzero(&q2);
                    {
                        f32 y = vars->curve_pitch;
                        q2.y = y;
                        if (bearing < 1.57079637f && bearing > -1.57079637f) {
                            q2.y = -y;
                        }
                    }
                    q2.z = vars->curve_yaw;
                    func_0038D308(&b, &q2);
                    func_0038D000(&a, &a, &b);
                    func_0038D000(&a, &a, &D_001A4BE0_002F78B0);
                }
                func_0038CF68(&a, &a, vars->radius);
                vec_add_ab(&self->pos, &self->pos, &a);
                break;
            }
        }
        func_L01_002F88E0((u8 *)self);
        func_003A52A0(0, 0x20, (u8 *)self);
        if (self < D_L01_001E0020_002F78B0) {
            (&D_L01_00236B90)->arr[self->fB2] = self->fB0 + 2;
            if (self->fB0 == 0xFF
                || (!(D_L01_001DFE80[self->fB0] & 0x80) && (D_001BBC40[self->fB0 + (D_001D545C << 4)] & 0x80))) {
                D_L01_00237800.arr[self->fB2] = self->fB0 + 2;
            }
        }
        func_003C2880(self);
        return;
    default:
        return;
    }
    if (self->drawn != 0) {
        func_L01_002F9310(self, 0);
    }
}

/* The file's read-only data that retail's object holds right after this function's jump table, in this order
 * and with nothing between (docs/build/levels.md, "Read-only data of a level file"): the bolt kinds' table
 * (10 kinds of 28 bytes, read by func_L01_002F7808, this function, func_L01_002F88E0, func_L01_002F8AA8 and
 * func_L01_002F8F20) and the 0x50-byte block func_L01_002FA1F8 and func_L01_002FAAA0 copy. */
typedef struct { u8 b[0x50]; } __attribute__((aligned(16))) P_002FAAA0;
const Src_002F7888 D_L01_002BE708[10] = {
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
const P_002FAAA0 D_L01_002BE820 = { {
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x3F, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0xFF, 0x00, 0x80, 0x09, 0x00, 0xFF, 0x00, 0x80, 0x0C, 0x00, 0x64, 0x00, 0x80, 0x0D,
        0x00, 0x00, 0xA0, 0x41, 0x00, 0x00, 0xA0, 0x41, 0x00, 0x00, 0xA0, 0x41, 0x0A, 0xD7, 0x23, 0x3C,
        0x0A, 0xD7, 0x23, 0x3C, 0x46, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0xFF, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
} };
/* localdecomp:end func_L01_002F78B0 */

/* localdecomp:start func_L01_002F88E0 */
extern s32 D_00142660[];
extern s32 D_L01_001D6714;
extern u8 *D_L01_001E0020;
__asm__(".extern D_001D545C_sda, 4");
extern s32 D_001D545C_sda;
extern s32 D_001A9280[];
typedef struct { u8 pad[24]; s32 val; } Row_88E0;
typedef struct { Row_88E0 arr[10]; } Tbl_88E0;
typedef struct {
    u8 pad[0xAA];
    u16 f_AA;
} S_002F94F8;
/* Credits a collected bolt coin: adds its kind's value to the player's bolts (and to the current
   level's bolt-rate tally when the coin counts towards it), shows the bolt counter for 150
   frames and spawns two sparkles near the coin. */
void func_L01_002F88E0(u8 *moby) {
    extern s32 func_L01_002F94F8(S_002F94F8 *);
    extern void func_0038CE20(f32 *, f32 *, f32);
    extern f32 func_003824E0(f32, f32);
    extern s32 func_00382468(s32);
    extern void func_003E54E0(s32);
    extern void func_L01_00443B88(f32 *, f32, f32);
    extern void func_L01_0046B458(f32 *, s32, s32, s32, s32, f32 *, s32, f32, f32, f32);
    f32 direction[4] __attribute__((aligned(16)));
    f32 position[4] __attribute__((aligned(16)));
    Tbl_88E0 *kinds = (Tbl_88E0 *)D_L01_002BE708;
    u8 *vars = *(u8 **)(moby + 0x68);
    s32 spin_sign;
    s32 value;
    f32 size;
    value = kinds->arr[func_L01_002F94F8((void *)moby)].val;
    D_00142660[0] += value;
    if ((vars[0x6D] & 2) || (D_L01_001D6714 && moby < D_L01_001E0020)) {
        D_001A9280[D_001D545C_sda] += value;
    }
    func_003E54E0(150);
    func_L01_00443B88(direction, 0.014f, 0.020000001f);
    func_0038CE20(position, direction, 10.0f);
    vec_add_ba(position, position, moby + 0x10);
    spin_sign = func_00382468(2);
    if (spin_sign == 0) spin_sign--;
    size = func_003824E0(0.4f, 0.5f);
    func_L01_0046B458(position, 21, 0x7F207F7F, 0, spin_sign, direction, 0, size * 0.2f, size, 0.0f);
    func_L01_0046B458(position, 21, 0x7F7F7F7F, 1, -spin_sign, direction, 0, size * 0.14f, size * 0.7f, 0.0f);
}
/* localdecomp:end func_L01_002F88E0 */

/* localdecomp:start func_L01_002F8AA8 */
#include "vu0.h"
typedef struct {
    u8 pad[0xAA];
    u16 f_AA;
} S_002F94F8_8AA8;
extern vu0_v4 D_L01_0026E040[][2];
extern u8 *D_L01_001E001C;
extern s32 D_L01_001DFB40_002F8AA8;
__asm__(".extern D_L01_001DFB40_002F8AA8, 16");
/* Works out where a bolt coin sits this frame: advances its spin and places it from its resting
   point, or from the moby it is pinned to. A resting coin whose platform is gone, or that no
   longer touches anything (checked every 8 frames), comes loose and goes to state 1. Writes the
   unoffset position and the rotation to the optional outputs. */
void func_L01_002F8AA8(u8 *moby, vu0_q *out_position, vu0_q *out_rotation) {
    extern s32 func_L01_002F94F8_002F8AA8(S_002F94F8_8AA8 *);
    extern void func_0038D688(void *, void *, void *);
    extern void func_L01_0044C998(void *, void *, void *, void *, void *, void *);
    extern void func_003C3FC0(void *, void *);
    extern void func_0038D850(void *, void *, void *);
    extern s32 func_L01_003FB640(void *, s32, void *, f32);
    extern void func_L01_004450F0(void *, s32, s32);
    extern u8 *func_003C4D58(void *);
    extern void func_0038D810(void *, void *);
    extern void func_0038CE20(f32 *, f32 *, f32);
    vu0_v4 offset, position, rotation, direction, angles, parent_matrix;
    u8 *vars = *(u8 **)(moby + 0x68);
    s32 kind = func_L01_002F94F8_002F8AA8((S_002F94F8_8AA8 *)moby);
    Src_002F7888 *kind_data;
    func_0038D688(vars + 0x50, &D_L01_0026E040[kind][vars[0x6D] & 1], vars + 0x50);
    func_0038D688(vars + 0x10, vars + 0x10, vars + 0x30);
    func_0038D688(&rotation, vars + 0x50, vars + 0x10);
    if (*(u8 **)(vars + 0x64)) {
        s32 detach;
        u8 *parent;
        qzero(&angles);
        func_L01_0044C998(moby, *(u8 **)(vars + 0x64), vars, &angles, &position, &angles);
        func_003C3FC0(&parent_matrix, &angles);
        func_0038D688(&rotation, &rotation, &parent_matrix);
        func_0038D850(&direction, vars + 0x40, &parent_matrix);
        if (moby[0x20] == 3) {
            detach = 0;
            parent = *(u8 **)(vars + 0x64);
            if (parent == 0 || parent[0x20] == 0xFE || parent[0x20] == 0xFD) {
                detach = 1;
            } else if (((D_L01_001DFB40_002F8AA8 + ((moby - D_L01_001E001C) >> 8)) & 7) == 0) {
                detach = !func_L01_003FB640(moby + 0x10, 0x22, moby, 0.25f);
            }
            if (detach) {
                u8 *platform_collision;
                func_L01_004450F0(moby, 1, -1);
                qzero(vars + 0x20);
                *(f32 *)(vars + 0x2C) = 1.0f;
                platform_collision = func_003C4D58(*(u8 **)(vars + 0x64));
                if (platform_collision) *(vu0_q *)(vars + 0x30) = *(vu0_q *)(platform_collision + 0x10);
                else qzero(vars + 0x30);
                *(s32 *)(vars + 0x64) = 0;
            }
        }
    } else {
        *(vu0_q *)&position = *(vu0_q *)vars;
        *(vu0_q *)&direction = *(vu0_q *)(vars + 0x40);
    }
    func_0038D810(&rotation, moby + 0xC0);
    kind = func_L01_002F94F8_002F8AA8((S_002F94F8_8AA8 *)moby);
    kind_data = &D_L01_002BE708[kind];
    func_0038CE20((f32 *)(moby + 0x10), (f32 *)&direction, *(f32 *)((u8 *)kind_data + 4));
    func_0038CE20((f32 *)&offset, (f32 *)(moby + 0xC0), *(f32 *)((u8 *)kind_data + 8));
    vec_add_ba(moby + 0x10, moby + 0x10, &offset);
    vec_add_ab(moby + 0x10, moby + 0x10, &position);
    if (out_position) *out_position = *(vu0_q *)&position;
    if (out_rotation) *out_rotation = *(vu0_q *)&rotation;
}
/* localdecomp:end func_L01_002F8AA8 */

/* localdecomp:start func_L01_002F8D40 */
#include "vu0.h"
/* Sends a bolt coin flying to target (state 4), with a sideways curve given by two angles; a 0
   angle is replaced by a random one. directed sets the coin's flag 8, giving a faster start and
   a collection radius that grows to 1.6 units instead of 0.64. Returns 0 if the coin is already
   on its way, else 1. */
s32 func_L01_002F8D40(u8 *coin, u8 *target, s32 directed, f32 curve_yaw, f32 curve_pitch) {
    extern f32 func_003824E0(f32, f32);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_0038CE90(void *, void *, void *);
    extern void func_003C4840(void *, void *, f32);
    extern void func_L01_004450F0(void *, s32, s32);
    vu0_v4 delta, toward;
    u8 *vars = *(u8 **)(coin + 0x68);
    if (coin[0x20] == 4) return 0;
    if (curve_yaw == 0.0f) curve_yaw = func_003824E0(-0.5235987901687622f, 0.5235987901687622f);
    if (curve_pitch == 0.0f) curve_pitch = func_003824E0(0.0f, 0.5235987901687622f);
    if (directed) vars[0x6D] |= 8;
    if ((u32)(coin[0x20] - 2) < 2) {
        if (directed) {
            vec_sub_ab(&delta, target + 0x10, coin + 0x10);
            func_0038CF68(vars + 0x30, &delta, 0.40000003576278687f);
        } else {
            func_0038CF68(vars + 0x30, vars + 0x40, 0.1600000113248825f);
        }
    }
    *(f32 *)(vars + 0x74) = curve_yaw;
    *(f32 *)(vars + 0x70) = curve_pitch;
    *(s32 *)(vars + 0x60) = 0;
    *(u8 **)(vars + 0x68) = target;
    vec_sub_ba(&toward, target + 0x10, coin + 0x10);
    func_0038CE90(&delta, vars + 0x30, &toward);
    func_0038CF68(vars + 0x20, &delta, 1.0f);
    func_003C4840(vars + 0x20, vars + 0x20, 0.25132742524147034f);
    func_L01_004450F0(coin, 4, -1);
    return 1;
}
/* localdecomp:end func_L01_002F8D40 */

/* localdecomp:start func_L01_002F8F10 */
/* Does nothing. */
void func_L01_002F8F10(void) {

}
/* localdecomp:end func_L01_002F8F10 */

LINKER_REMNANT("asm/levels", func_L01_002F8F18);

/* localdecomp:start func_L01_002F8F20 */
#include "vu0.h"
typedef struct {
    u8 pad[0x3C];
    s32 bolts;              /* 0x3C: the bolt count */
} Stats_002F8F20;
extern vu0_v4 D_L01_001E29C0;   /* the camera position */
extern Stats_002F8F20 D_00142660_002F8F20;
extern u8 *D_001A71A0[];
/* the moby at the root of a chain of parents (0xB8) */
static __inline__ u8 *root_002F8F20(u8 *moby) {
    while (*(u8 **)(moby + 0xB8)) moby = *(u8 **)(moby + 0xB8);
    return moby;
}
/* bolt_coin_spawn: spawns a coin moby worth value bolts (its class by value) at position, moving
   with velocity, spun toward its parent; 64 u or more from the camera it banks the bolts instead */
u8 *func_L01_002F8F20(u8 *parent, vu0_q *position, vu0_q *velocity, s32 flags, s32 value, s32 counts_for_rate) {
    extern f32 func_L01_0040E548(void *, void *);
    extern u8 *func_003C24B0_002F8F20(s32, s32);
    extern void func_L01_002F7808(void);
    extern void func_L01_004450F0(void *, s32, s32);
    extern s32 func_L01_002F94F8();
    extern void func_0038D308(void *, void *);
    extern void func_L01_0044E820(u8 *, u32);
    extern void func_003C6FB0(u8 *, s32 *, s32 *, s32 *);
    extern void func_003C6F90(u8 *, s32, s32, s32, s32);
    extern void func_L01_0043B9E8(u8 *, s32, s32, s32);
    extern s32 func_00382468(s32);
    extern f32 func_003824E0(f32, f32);
    extern void func_0038CE90(void *, void *, void *);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_003C4840(void *, void *, f32);
    extern s32 func_L01_002F8D40(u8 *, u8 *, s32, f32, f32);
    extern void func_003C7C38(u8 *);
    vu0_v4 axis, toward;
    s32 red, green, blue;
    s32 coin_class;
    u8 *coin, *vars, *root;
    f32 spin, angle;
    if (func_L01_0040E548(position, &D_L01_001E29C0) >= 4096.0f) {
        D_00142660_002F8F20.bolts += value;
        return 0;
    }
    if (value >= 30000) coin_class = 0x1BA5;
    else if (value >= 10000) coin_class = 0x1D5D;
    else if (value >= 3000) coin_class = 0x1D5C;
    else if (value >= 1000) coin_class = 0x13;
    else if (value >= 500) coin_class = 0x12;
    else if (value >= 100) coin_class = 0x11;
    else if (value >= 50) coin_class = 0x10;
    else if (value >= 20) coin_class = 0xF;
    else if (value >= 50) coin_class = 0xE; /* never true: retail tests 50 again here (slti 0x32; movz) */
    else coin_class = 0xD;
    coin = func_003C24B0_002F8F20(coin_class, 0x80);
    if (coin == 0) return 0;
    func_L01_002F7808();
    vars = *(u8 **)(coin + 0x68);
    vars[0x6D] = 0;
    if (counts_for_rate) vars[0x6D] = 2;
    if (!parent) root = 0;
    else root = root_002F8F20(parent);
    *(u8 **)(coin + 0xB8) = root;
    coin[0x63] = 10;
    coin[0x30] = 64;
    *(s16 *)(coin + 0x32) = 64;
    coin[0x31] = 1;
    func_L01_004450F0(coin, 1, -1);
    *(u16 *)(coin + 0x34) |= 0x100;
    *(f32 *)(coin + 0x2C) = *(f32 *)(*(u8 **)(coin + 0x24) + 0x24) *
        *(f32 *)&D_L01_002BE708[func_L01_002F94F8(coin)];
    func_0038D308(coin + 0xC0, coin + 0xF0);
    func_L01_0044E820(coin, 0x80181010);
    func_003C6FB0(coin, &red, &green, &blue);
    func_003C6F90(coin, 0, 13, 0, 0);
    func_L01_0043B9E8(coin, red, green, blue);
    *(vu0_q *)(coin + 0x10) = *position;
    *(vu0_q *)(vars + 0x30) = *velocity;
    if (func_00382468(2)) vars[0x6D] |= 1;
    *(f32 *)(vars + 0x78) = *(f32 *)(coin + 0x18);
    spin = func_003824E0(0.0f, 0.25132742524147034f);
    vec_sub_ba(&toward, parent + 0x10, coin + 0x10);
    func_0038CE90(&axis, vars + 0x30, &toward);
    func_0038CF68(vars + 0x20, &axis, 1.0f);
    func_003C4840(vars + 0x20, vars + 0x20, spin);
    if (flags & 2) {
        angle = 0.0f;
        if (flags & 0x10) angle = func_003824E0(-0.5235987901687622f, 0.5235987901687622f);
        func_L01_002F8D40(coin, D_001A71A0[0], 0, angle, 0.0f);
    }
    func_003C7C38(coin);
    return coin;
}
/* localdecomp:end func_L01_002F8F20 */

/* localdecomp:start func_L01_002F9310 */
#include "vu0.h"
extern s32 D_L01_001DC310, D_L01_001DC2E0, D_L01_001DC308, D_L01_001DC30C;
extern f32 D_L01_001DC2D0, D_L01_001DC2C8;
extern f32 D_L01_001DC300[] __attribute__((section(".sdata")));
extern f32 D_L01_001DC300_002F9310[] __attribute__((section(".sdata")));
extern f32 D_L01_001DC2CC;
extern f32 D_L01_001DC2D8;
extern s32 D_L01_001DC2E0_002F9310[] __attribute__((section(".sdata")));
extern f32 D_L01_001D66B0;
extern u8 *D_L01_00221190 __attribute__((section(".data")));
extern s32 D_L01_001DFB40;
__asm__(".extern D_L01_001DC310, 4");
__asm__(".extern D_L01_001DC2E0, 4");
__asm__(".extern D_L01_001DC308, 4");
__asm__(".extern D_L01_001DC30C, 4");
__asm__(".extern D_L01_001DC300, 4");
__asm__(".extern D_L01_001DC2D0, 4");
__asm__(".extern D_L01_001DC2C8, 4");
/* Spawns a bolt coin's glints: now and then a sparkle, each call a still glow, and unless
   no_drift is set, every other frame a slowly falling speck near the coin. */
void func_L01_002F9310(u8 *moby, s32 no_drift) {
    extern s32 func_00382468(s32);
    extern f32 func_003824E0(f32,f32);
    extern s32 func_00382498(s32,s32);
    extern u32 func_0038DBD8(u32,u32,f32);
    extern void func_L01_0046B458(void *,f32,f32,s32,s32,s32,s32,void *,f32,s32);
    extern u8 *func_L01_0046C2E8(void *,s32,s32,s32,s32,s32,s32,s32,f32);
    extern void func_L01_00443B88(void *,f32,f32);
    extern void func_L01_0046C470(void *,void *,u32,s32,s32,s32,s32,s32,f32);
    vu0_v4 velocity, position;
    s32 life;
    u32 color;
    u8 *glow;
    qzero(&velocity);
    if (!func_00382468(D_L01_001DC310)) {
        /* The direction test sits in the argument list and the two sizes and the colour are block
         * elements, as in rac2's part_spawn_trail_puff: their addresses are taken before the test's call. */
        func_L01_0046B458(moby+0x10,D_L01_001DC300[0],D_L01_001DC300_002F9310[1],D_L01_001DC30C,D_L01_001DC2E0_002F9310[1],2,func_00382468(1) ? -D_L01_001DC308 : D_L01_001DC308,&D_L01_001D66B0,0.0f,0);
    }
    glow=func_L01_0046C2E8(moby+0x10,D_L01_001DC2E0,0,0,0,2,0,0,D_L01_001DC2D0);
    if(glow) glow[2]=*D_L01_00221190;
    if(!no_drift && (D_L01_001DFB40 & 1)) {
        func_L01_00443B88(&position,0.0f,0.05f);
        vec_add_ba(&position,&position,moby+0x10);
        velocity.z=-(func_003824E0(D_L01_001DC2C8,D_L01_001DC2CC)*0.020000001415610313f);
        life=(func_00382498(D_L01_001DC2E0_002F9310[5],D_L01_001DC2E0_002F9310[6])*5+2)/6;
        { f32 blend=func_003824E0(0.0f,1.0f); color=func_0038DBD8(D_L01_001DC2E0_002F9310[2],D_L01_001DC2E0_002F9310[3],blend); }
        func_L01_0046C470(&position,&velocity,color,life,func_00382468(255)&255,0,64,0,D_L01_001DC2D8);
    }
}
/* localdecomp:end func_L01_002F9310 */

/* localdecomp:start func_L01_002F94F8 */
/* Returns a bolt coin's kind, 0 to 9, from its moby class: 13-19 give 0-6, then 7516, 7517 and
   7077 give 7, 8 and 9. Any other class gives 0. */
s32 func_L01_002F94F8(S_002F94F8 *moby) {
    u16 oclass = moby->f_AA;
    if ((u32)(oclass - 13) < 7) {
        return (s16)oclass - 13;
    }
    switch ((s16)oclass) {
    case 7516:
        return 7;
    case 7517:
        return 8;
    case 7077:
        return 9;
    default:
        return 0;
    }
}
/* localdecomp:end func_L01_002F94F8 */

/* localdecomp:start func_L01_002F9578 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec_2F9578;

typedef struct {
    Vec_2F9578 origin; /* 0x00: the spawner's second point (explosion_spawn: the blast raised) */
    void *owner;       /* 0x10: the moby it is for, or 0 */
    s32 life;          /* 0x14: ticks it lives */
    f32 scale;         /* 0x18: its full scale */
    s16 timer;         /* 0x1C: ticks left */
    s16 opacity;       /* 0x1E: its opacity while it holds */
} DomeVars_2F9578;

typedef struct {
    u8 pad_0[0x10];
    Vec_2F9578 position; /* 0x10 */
    u8 state;            /* 0x20 */
    u8 pad_21[0x23 - 0x21];
    u8 opacity;          /* 0x23 */
    u8 pad_24[0x2C - 0x24];
    f32 scale;           /* 0x2C */
    u8 update_dist;      /* 0x30: names for 0x30-0x32 from Horizon Private Server's libuya */
    u8 drawn;            /* 0x31 */
    s16 draw_dist;       /* 0x32 */
    u8 pad_34[0x68 - 0x34];
    DomeVars_2F9578 *vars; /* 0x68 */
    u8 pad_6C[0xF0 - 0x6C];
    Vec_2F9578 rotation; /* 0xF0: angles x, y, z */
} DomeMoby_2F9578;

extern DomeMoby_2F9578 *func_003C24B0_002F9578(s32, s32);
extern f32 func_003824E0(f32, f32);
extern void func_L01_0043B9E8(u8 *, s32, s32, s32);
extern void func_003C7C38(u8 *);

/* explosion_dome_spawn: spawns the explosions' dome (class 0x70) at place, at its class's scale
 * times factor, turned at random on all three axes, tinted (r, g, b), for life ticks. */
DomeMoby_2F9578 *func_L01_002F9578(f32 factor, void *owner, Vec_2F9578 *place, Vec_2F9578 *origin,
                                   s32 life, u8 r, u8 g, u8 b, u8 opacity)
{
    DomeMoby_2F9578 *moby;
    DomeVars_2F9578 *vars;
    Vec_2F9578 rotation;

    moby = func_003C24B0_002F9578(0x70, 0x80);
    if (moby != 0) {
        vars = moby->vars;
        {
            Vec_2F9578 turn = { 0 }; /* -pi to pi on each axis */
            turn.x = func_003824E0(-3.1415927f, 3.1415927f);
            turn.y = func_003824E0(-3.1415927f, 3.1415927f);
            turn.z = func_003824E0(-3.1415927f, 3.1415927f);
            rotation = turn;
        }
        moby->state = 0;
        moby->opacity = opacity;
        moby->update_dist = 0xFF;
        moby->draw_dist = 0x1FF;
        moby->drawn = 1;
        func_L01_0043B9E8((u8 *)moby, r, g, b);
        vars->scale = moby->scale * factor;
        moby->scale = 0.0f;
        vars->owner = owner;
        moby->position = *place;
        vars->origin = *origin;
        moby->rotation = rotation;
        vars->life = life;
        vars->timer = vars->life - 3; /* it starts with 3 ticks gone */
        moby->scale = (f32)(life - vars->timer) * vars->scale / (f32)life;
        vars->opacity = opacity;
        func_003C7C38((u8 *)moby);
    }
    return moby;
}
/* localdecomp:end func_L01_002F9578 */

/* localdecomp:start func_L01_002F9738 */
typedef struct {
    u8 pad_0[0x14];
    s32 life;    /* 0x14: ticks it lives */
    f32 scale;   /* 0x18: its full scale */
    s16 timer;   /* 0x1C: ticks left */
    s16 opacity; /* 0x1E: its opacity while it holds */
} DomeVars_2F9738;

typedef struct {
    u8 pad_0[0x23];
    u8 opacity;  /* 0x23 */
    u8 pad_24[0x2C - 0x24];
    f32 scale;   /* 0x2C */
    u8 pad_30[0x68 - 0x30];
    DomeVars_2F9738 *vars; /* 0x68 */
    u8 pad_6C[0xF0 - 0x6C];
    f32 rotation[3]; /* 0xF0: angles x, y, z */
} DomeMoby_2F9738;

extern f32 func_0038DAB8(f32, f32);
extern s32 func_0038CB00(void *p);
extern void func_003C2880(void *);

/* explosion_dome_update: the explosions' dome (class 0x70) grows to its scale over its life,
 * turns on all three axes and fades over the last half of its life. */
void func_L01_002F9738(DomeMoby_2F9738 *moby)
{
    DomeVars_2F9738 *vars = moby->vars;
    f32 turn = 0.06283186f; /* 2 pi / 100 rad (3.6 degrees) a frame: NTSC-U turns 3 degrees at 60 Hz */
    s32 half;

    moby->scale = (f32)(vars->life - vars->timer) * vars->scale / (f32)vars->life;
    moby->rotation[0] = func_0038DAB8(moby->rotation[0], turn);
    moby->rotation[1] = func_0038DAB8(moby->rotation[1], turn);
    moby->rotation[2] = func_0038DAB8(moby->rotation[2], turn);
    if (func_0038CB00(&vars->timer)) {
        func_003C2880(moby);
        return;
    }
    half = vars->life / 2;
    if (vars->timer < half) {
        moby->opacity = vars->timer * vars->opacity / half;
    }
}
/* localdecomp:end func_L01_002F9738 */

/* localdecomp:start func_L01_002F9830 */
/* Update of a lobbed bomb. In state 0 it flies (through air, or through water once it has
   splashed down), tumbles and tints itself; in state 1 it is the expanding blast. */
void func_L01_002F9830(u8 *moby) {
    extern void func_L01_002F9F20(u8 *);
    extern void func_L01_002F9B08(u8 *);
    extern void func_L01_002F9A18(u8 *);
    extern void func_L01_004CAB30(u8 *, u8 *);
    extern void func_L01_004CAC40(u8 *, u8 *);
    extern void func_L01_002FB208(u8 *);
    extern f32 func_0038DAB8(f32, f32);
    u8 *vars = *(u8 **)(moby + 0x68);
    switch (moby[0x20]) {
    case 0:
        if (*(s32 *)(vars + 0x14)) func_L01_002F9F20(moby);
        else func_L01_002F9B08(moby);
        *(f32 *)(moby + 0xF0) = func_0038DAB8(*(f32 *)(moby + 0xF0), 0.041887905448675156f);
        *(f32 *)(moby + 0xF4) = func_0038DAB8(*(f32 *)(moby + 0xF4), 0.15707963705062866f);
        func_L01_002F9A18(moby);
        break;
    case 1:
        func_L01_004CAB30(moby + 0x10, moby + 0x10);
        func_L01_004CAC40(vars, vars);
        func_L01_002FB208(moby);
        break;
    }
}
/* localdecomp:end func_L01_002F9830 */

/* localdecomp:start func_L01_002F98F8 */
typedef int Q_002F98F8 __attribute__((mode(TI)));
/* Spawns a lobbed bomb (class 0x79) at position with the given velocity, a random orientation, a
   250-frame fuse and a slot that turns its velocity with the level's gravity. Returns the moby,
   or 0. */
u8 *func_L01_002F98F8(Q_002F98F8 *position, Q_002F98F8 *velocity) {
    extern s32 func_L01_004C85C8(u8 *, s32, f32, f32, f32);
    u8 *moby = (u8 *)func_003C24B0(0x79, 0x80);
    u8 *vars;
    if (moby) {
        moby[0x30] = 0xFF;
        *(s16 *)(moby + 0x32) = 0x1FF;
        moby[0x31] = 1;
        moby[0x20] = 0;
        vars = *(u8 **)(moby + 0x68);
        *(Q_002F98F8 *)(moby + 0x10) = *position;
        *(Q_002F98F8 *)vars = *velocity;
        *(s32 *)(vars + 0x14) = 0;
        *(s32 *)(vars + 0x10) = 25;
        *(s32 *)(vars + 0x18) = 250;
        *(f32 *)(moby + 0xF0) = func_003824E0(-3.1415927f, 3.1415927f);
        *(f32 *)(moby + 0xF4) = func_003824E0(-3.1415927f, 3.1415927f);
        *(f32 *)(moby + 0xF8) = func_003824E0(-3.1415927f, 3.1415927f);
        *(s32 *)(moby + 0xFC) = 0;
        func_003C7C38(moby);
        *(s32 *)(vars + 0x1C) = func_L01_004C85C8(moby, 0, 1.0f, 1.0f, 1.0f);
    }
    return moby;
}
/* localdecomp:end func_L01_002F98F8 */

/* localdecomp:start func_L01_002F9A18 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Color_002F9A18;
/* Counts down the bomb's 25-frame tint timer and colors it, going from neutral gray to red as
   the timer runs out. */
void func_L01_002F9A18(u8 *moby) {
    extern s32 func_0038CAD0(s32 *);
    Color_002F9A18 color = {0};
    u8 *vars = *(u8 **)(moby + 0x68);
    f32 fraction;
    s32 r, g, b;
    color.z = color.y = color.x = 128.0f;
    color.w = 255.0f;
    func_0038CAD0((s32 *)(vars + 0x10));
    fraction = (f32)*(s32 *)(vars + 0x10) / 25.0f;
    b = (s32)((color.z - 64.0f) * fraction + 64.0f);
    g = (s32)((color.y - 64.0f) * fraction + 64.0f);
    r = (s32)((color.x - 255.0f) * fraction + 255.0f);
    *(u32 *)(moby + 0x78) = (b << 16) | 0xFF000000 | (g << 8) | r;
}
/* localdecomp:end func_L01_002F9A18 */

/* localdecomp:start func_L01_002F9B08 */
#include "vu0.h"
typedef struct { vu0_v4 vector; u8 *object; u32 flags; u8 mode,active; u16 oclass; f32 scale; s32 enabled; } Packet_002F9B08;
typedef struct { u8 pad[0x18]; u8 *object; s32 count; vu0_v4 position; u8 pad30[0x10]; vu0_v4 normal; } Hit_002F9B08;
extern s32 D_L01_001E1090;
__asm__(".extern D_L01_001E1090, 4");
extern s32 D_L01_001E1098;
extern f32 D_L01_001EAA28[];
extern u8 D_L01_001EAA00[];
extern u8 *D_001A71A0[];
extern s32 D_L01_001D9E60;
/* One frame of a bomb in the air: applies gravity, moves it, leaves a trail and tests for a hit.
   Falling into liquid makes a splash and switches it to the underwater behavior; hitting
   something, or the fuse running out, explodes it. */
void func_L01_002F9B08(u8 *moby) {
    extern void func_L01_004C8688(s32,void *,s32);
    extern void func_L01_004CAB30(void *,void *);
    extern void func_L01_004CAC40(void *,void *);
    extern void func_L01_004C7D40(void *,void *,f32);
    extern void func_L01_002FB2F0(u8 *);
    extern void func_0038CFB8(void *,void *,f32);
    extern s32 func_003D3CB0(void *,void *,s32,void *,void *);
    extern s32 func_003D5630(void);
    extern void func_L01_004C67A0(s32,s32,s32,f32,f32,f32,f32);
    extern u8 *func_L01_003016B0(void *,s32,f32,f32);
    extern f32 func_00382538(void);
    extern f32 func_003824E0(f32,f32);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern s32 func_00382498(s32,s32);
    extern s32 func_00382468(s32);
    extern void func_L01_00468A68(void *,void *,s32,s32);
    extern void func_L01_0040E790(void *,void *,void *);
    extern void func_0038CF68(void *,void *,f32);
    extern s32 func_0038CAD0(s32 *);
    extern void func_L01_004C8668(s32);
    extern void func_L01_002FA1F8(u8 *,void *,void *);
    vu0_v4 previous_position,impact_velocity,impact_normal;
    Packet_002F9B08 damage_record;
    vu0_v4 position,velocity;
    u8 *vars=*(u8 **)(moby+0x68);
    *(vu0_q *)&impact_velocity=0;
    *(vu0_q *)&impact_normal=0;
    impact_velocity.z=0.04000000283122063f;
    *(vu0_q *)&previous_position=*(vu0_q *)(moby+0x10);
    impact_normal.z=1.0f;
    vec_add_ba(moby+0x10,vars,moby+0x10);
    func_L01_004C8688(*(s32 *)(vars+0x1C),vars,0);
    func_L01_004CAB30(moby+0x10,moby+0x10);
    func_L01_004CAC40(vars,vars);
    func_L01_004C7D40(moby+0x10,vars,0.004399999976158142f);
    func_L01_002FB2F0(moby);
    damage_record.object=moby;
    damage_record.flags=0x1030000;
    if (*(s32 *)(vars+0x18)<242) damage_record.flags=0x1030001;
    damage_record.scale=1.0f;
    damage_record.enabled=1;
    *(vu0_q *)&damage_record.vector=*(vu0_q *)vars;
    func_0038CFB8(&damage_record.vector,&damage_record.vector,1.0f);
    damage_record.vector.z=1.0f;
    damage_record.vector.w=5627.9248046875f;
    damage_record.mode=2;
    damage_record.oclass=*(u16 *)(moby+0xAA);
    damage_record.active=1;
    if (func_003D3CB0(&previous_position,moby+0x10,0x10,moby,&damage_record)) {
        /* Material 0 is a liquid; only a falling bomb splashes. */
        if (func_003D5630()==0 && *(f32 *)(vars+8)<0.0f) {
            u8 *ring;
            s32 i;
            func_L01_004C67A0(D_L01_001E1090,D_L01_001E1098,1,*(f32 *)(moby+0x10),*(f32 *)(moby+0x14),0.5f,-0.35f);
            qzero(vars);
            *(s32 *)(vars+0x14)=1;
            *(f32 *)(vars+8)=-0.030000001192092896f;
            position.x=*(f32 *)(moby+0x10);
            position.y=*(f32 *)(moby+0x14);
            position.z=D_L01_001EAA28[0];
            ring=func_L01_003016B0(&position,3,2.0f,1.025f);
            if (ring) ring[0x23]=0x70;
            { vu0_v4 *velocity_ptr=&velocity;
            i=15;
            do {
                f32 angle=func_00382538();
                f32 speed=func_003824E0(0.0f,0.06000000238418579f);
                s32 life;
                velocity.x=func_0038D098(angle)*speed;
                velocity.y=func_0038D0B0(angle)*speed;
                velocity.z=func_003824E0(0.06000000238418579f,0.1300000101327896f);
                life=func_00382498(90,120);
                func_L01_00468A68(&position,velocity_ptr,func_00382468(2),life);
            } while (--i>=0);
            }
        } else {
            if (((Hit_002F9B08 *)D_L01_001EAA00)->object) {
                if (((Hit_002F9B08 *)D_L01_001EAA00)->object==D_001A71A0[0] || *(s16 *)(((Hit_002F9B08 *)D_L01_001EAA00)->object+0xAA)==0xC0) {
                    if (*(s32 *)(vars+0x18)>=242) goto done;
                }
                if (*(u8 **)(((Hit_002F9B08 *)D_L01_001EAA00)->object+0x64)==(u8 *)D_L01_001D9E60 && *(s16 *)(((Hit_002F9B08 *)D_L01_001EAA00)->object+0xAA)!=0x336) goto done;
                moby[0xBC]=1;
                *(vu0_q *)(moby+0x10)=*(vu0_q *)&((Hit_002F9B08 *)D_L01_001EAA00)->position;
                func_L01_0040E790(&impact_velocity,vars,&((Hit_002F9B08 *)D_L01_001EAA00)->normal);
                func_0038CF68(&impact_velocity,&impact_velocity,0.04000000283122063f);
                func_0038CF68(&impact_normal,&((Hit_002F9B08 *)D_L01_001EAA00)->normal,1.0f);
            } else if (((Hit_002F9B08 *)D_L01_001EAA00)->count>0) {
                moby[0xBC]=1;
                *(vu0_q *)(moby+0x10)=*(vu0_q *)&((Hit_002F9B08 *)D_L01_001EAA00)->position;
                func_L01_0040E790(&impact_velocity,vars,&((Hit_002F9B08 *)D_L01_001EAA00)->normal);
                func_0038CF68(&impact_velocity,&impact_velocity,0.04000000283122063f);
                func_0038CF68(&impact_normal,&((Hit_002F9B08 *)D_L01_001EAA00)->normal,1.0f);
            }
        }
    } else if (func_0038CAD0((s32 *)(vars+0x18))) {
        moby[0xBC]=1;
        vec_add_ab(&impact_velocity,&impact_velocity,vars);
    }
done:
    if (moby[0xBC]) {
        func_L01_004C8668(*(s32 *)(vars+0x1C));
        func_L01_002FA1F8(moby,&impact_velocity,&impact_normal);
    }
}
/* localdecomp:end func_L01_002F9B08 */

/* localdecomp:start func_L01_002F9F20 */
#include "vu0.h"
typedef struct {
    vu0_v4 vector;
    u8 *owner;
    u32 flags;
    u8 type, enabled;
    u16 kind;
    f32 scale;
    s32 active;
} Hit_002F9F20;
typedef struct {
    u8 pad[0x18];
    u8 *object;
    s32 count;
    vu0_v4 position;
    u8 pad30[0x10];
    vu0_v4 normal;
} Collision_002F9F20;
extern u8 D_L01_001EAA00[];
extern u8 *D_001A71A0[];
extern s32 D_L01_001D9E60;
/* One frame of a bomb under water: moves it, releases bubbles and tests for a hit. A hit or the
   fuse running out explodes it, with the underwater explosion once it has been under for 17
   frames or more. */
void func_L01_002F9F20(u8 *moby) {
    extern void func_003C5180(void *,void *,s32);
    extern void func_0038CE20(f32 *,f32 *,f32);
    extern void func_L01_002FB5A8(u8 *);
    extern void func_0038CFB8(void *,void *,f32);
    extern s32 func_003D3CB0(void *,void *,s32,void *,void *);
    extern void func_L01_0040E790(void *,void *,void *);
    extern void func_0038CF68(void *,void *,f32);
    extern s32 func_0038CAD0(s32 *);
    extern void func_L01_004C8668(s32);
    extern void func_L01_002FA1F8(u8 *,void *,void *);
    extern void func_L01_002FAAA0(u8 *,void *,void *);
    vu0_v4 impact_velocity = {0,0,0,0};
    vu0_v4 impact_normal = {0,0,0,0};
    vu0_v4 previous_position;
    vu0_v4 up;
    Hit_002F9F20 damage_record;
    u8 *vars = *(u8 **)(moby+0x68);
    previous_position=*(vu0_v4 *)(moby+0x10);
    impact_velocity.z=0.04000000283122063f;
    impact_normal.z=1.0f;
    vec_add_ab(moby+0x10,moby+0x10,vars);
    func_003C5180(moby+0x10,&up,0);
    func_0038CE20((f32 *)&up,(f32 *)&up,0.0004400000034365803f);
    func_L01_002FB5A8(moby);
    damage_record.owner=moby;
    damage_record.flags=0x1030000;
    if (*(s32 *)(vars+0x18)<242) damage_record.flags=0x1030001;
    damage_record.scale=1;
    damage_record.active=1;
    damage_record.vector=*(vu0_v4 *)vars;
    func_0038CFB8(&damage_record.vector,&damage_record.vector,1.0f);
    damage_record.type=2;
    damage_record.vector.w=5627.9248046875f;
    damage_record.kind=*(u16 *)(moby+0xAA);
    damage_record.vector.z=1;
    damage_record.enabled=1;
    (*(s32 *)(vars+0x14))++;
    if (func_003D3CB0(&previous_position,moby+0x10,16,moby,&damage_record)) {
        if(((Collision_002F9F20 *)D_L01_001EAA00)->object) {
            if ((((Collision_002F9F20 *)D_L01_001EAA00)->object==D_001A71A0[0] || *(s16 *)(((Collision_002F9F20 *)D_L01_001EAA00)->object+0xAA)==0xC0) && *(s32 *)(vars+0x18)>=242) goto done;
            if (*(s32 *)(((Collision_002F9F20 *)D_L01_001EAA00)->object+0x64)==D_L01_001D9E60 && *(s16 *)(((Collision_002F9F20 *)D_L01_001EAA00)->object+0xAA)!=0x336) goto done;
            moby[0xBC]=1;
            *(vu0_v4 *)(moby+0x10)=((Collision_002F9F20 *)D_L01_001EAA00)->position;
            func_L01_0040E790(&impact_velocity,vars,&((Collision_002F9F20 *)D_L01_001EAA00)->normal);
            func_0038CF68(&impact_velocity,&impact_velocity,0.04000000283122063f);
            func_0038CF68(&impact_normal,&((Collision_002F9F20 *)D_L01_001EAA00)->normal,1.0f);
        } else if (((Collision_002F9F20 *)D_L01_001EAA00)->count>0) {
            moby[0xBC]=1;
            *(vu0_v4 *)(moby+0x10)=((Collision_002F9F20 *)D_L01_001EAA00)->position;
            func_L01_0040E790(&impact_velocity,vars,&((Collision_002F9F20 *)D_L01_001EAA00)->normal);
            func_0038CF68(&impact_velocity,&impact_velocity,0.04000000283122063f);
            func_0038CF68(&impact_normal,&((Collision_002F9F20 *)D_L01_001EAA00)->normal,1.0f);
        }
    } else if(func_0038CAD0((s32 *)(vars+0x18))) {
        moby[0xBC]=1;
        vec_add_ab(&impact_velocity,&impact_velocity,vars);
    }
done:
    if (moby[0xBC]) {
        func_L01_004C8668(*(s32 *)(vars+0x1C));
        if (*(s32 *)(vars+0x14)<17) func_L01_002FA1F8(moby,&impact_velocity,&impact_normal);
        else func_L01_002FAAA0(moby,&impact_velocity,&impact_normal);
    }
}
/* localdecomp:end func_L01_002F9F20 */

/* localdecomp:start func_L01_002FA1F8 */
#include "vu0.h"
typedef int Q_002FA1F8 __attribute__((mode(TI)));
typedef struct { Q_002FA1F8 q[5]; } Params_002FA1F8;
typedef struct { s32 c[6]; } Cols_002FA1F8;
extern Params_002FA1F8 D_L01_002BE820_002FA1F8;
extern Cols_002FA1F8 D_L01_001DC318;
extern Cols_002FA1F8 D_L01_001DC330;
typedef struct { vu0_v4 pos; u8 pad[0x10]; f32 shake_strength; s32 unused, shake_frames, shake_timer; } Cam_002FA1F8;
extern Cam_002FA1F8 D_L01_001E2A40_002FA1F8;
extern u8 D_L01_001EEA80[];
/* Explodes a bomb: deals blast damage, puts it in state 1, throws debris, fireballs and shock
   effects around the surface normal, plays its sound and spawns a light. Probably also shakes
   the camera, more strongly the nearer it is. */
void func_L01_002FA1F8(u8 *moby, f32 *impact_velocity, f32 *normal) {
    extern void func_0038CE20(f32 *, f32 *, f32);
    extern f32 func_0038CEA8(void *);
    extern s32 func_003D4D00(u8 *, f32, s32, u8 *, s32);
    extern void func_L01_00447718(u8 *, vu0_v4 *, u8 *, s32, s32, s32, f32, s32, s32, s32, f32, f32);
    extern f32 func_003824E0(f32, f32);
    extern f32 func_0038CE68(f32 *, f32 *);
    extern void func_0038CF68(void *, void *, f32);
    extern s32 func_00382498(s32, s32);
    extern s32 func_00382468(s32);
    extern void func_L01_0040E6B8(f32 *, f32 *, f32);
    extern s32 func_L01_00448D88(s32, s32);
    extern void func_L01_00464690(u8 *, f32 *, s32, s32, f32, s32, s32, f32, s32, s32);
    extern u8 *func_L01_00304018(u8 *, u8 *, f32 *, s32, f32, s32, s32, s32, s32);
    extern void func_L01_00448D28(s32 *, s32 *, s32 *, s32);
    extern s32 func_003A52A0(s32, s32, void *);
    extern void func_L01_003006C0(void *, u8 *, s32, s32);
    extern u8 *func_L01_002FB660(Q_002FA1F8 *, Q_002FA1F8 *, s32, s32, s32, s32);
    Params_002FA1F8 light_template;
    vu0_v4 to_camera, along_normal, velocity, random_dir;
    Cols_002FA1F8 colsA, colsB;
    s32 r1, g1, b1;
    s32 r2, g2, b2;
    s32 *vars;
    f32 scale;
    f32 camera_distance, twice, speed, force, dot;
    s32 i, n, hit, count, start_colour, end_colour, na;

    light_template = D_L01_002BE820_002FA1F8;
    vars = *(s32 **)(moby + 0x68);
    scale = 2.0f;
    func_0038CE20(impact_velocity, impact_velocity, scale);
    vec_sub_ba(&to_camera, &D_L01_001E2A40_002FA1F8.pos, moby + 0x10);
    camera_distance = func_0038CEA8(&to_camera);
    hit = func_003D4D00(moby + 0x10, 1.0f, 0x10, moby, 0);
    *(Q_002FA1F8 *)&velocity = *(Q_002FA1F8 *)(moby + 0x10);
    func_L01_00447718(moby, &velocity, D_L01_001EEA80, hit, 0, 0x01030000, 1.0f, 2, 1, -1, 1.0f, 1.0f);
    moby[0x20] = 1;
    for (i = 0; i < 10; i++) {
        *(Q_002FA1F8 *)&random_dir = 0;
        random_dir.x = func_003824E0(-1.0f, 1.0f);
        random_dir.y = func_003824E0(-1.0f, 1.0f);
        *(Q_002FA1F8 *)&velocity = *(Q_002FA1F8 *)&random_dir;
        dot = func_0038CE68((f32 *)&velocity, normal);
        func_0038CF68(&along_normal, normal, dot);
        vec_sub_ab(&velocity, &velocity, &along_normal);
        func_0038CF68(&along_normal, normal, func_003824E0(0.0f, 1.0f));
        vec_add_ab(&velocity, &velocity, &along_normal);
        func_0038CF68(&velocity, &velocity, scale * func_003824E0(3.5f, 6.5f) * 0.020000001f);
        vec_add_ab(&velocity, &velocity, impact_velocity);
        func_L01_002FB660((Q_002FA1F8 *)(moby + 0x10), (Q_002FA1F8 *)&velocity, func_00382498(50, 100), 0, 1, 0);
    }
    twice = camera_distance + camera_distance;
    for (n = 0; n < 4; n++) {
        *(Q_002FA1F8 *)&random_dir = 0;
        random_dir.x = func_003824E0(-1.0f, 1.0f);
        random_dir.y = func_003824E0(-1.0f, 1.0f);
        *(Q_002FA1F8 *)&velocity = *(Q_002FA1F8 *)&random_dir;
        dot = func_0038CE68((f32 *)&velocity, normal);
        func_0038CF68(&along_normal, normal, dot);
        vec_sub_ab(&velocity, &velocity, &along_normal);
        func_0038CF68(&along_normal, normal, func_003824E0(0.0f, 1.0f));
        vec_add_ab(&velocity, &velocity, &along_normal);
        func_0038CF68(&velocity, &velocity, scale * func_003824E0(6.5f, 10.0f) * 0.020000001f);
        vec_add_ab(&velocity, &velocity, impact_velocity);
        func_L01_002FB660((Q_002FA1F8 *)(moby + 0x10), (Q_002FA1F8 *)&velocity, func_00382498(50, 75), 1, 1, 0);
    }
    *(Q_002FA1F8 *)&random_dir = 0;
    random_dir.x = func_003824E0(-1.0f, 1.0f);
    random_dir.y = func_003824E0(-1.0f, 1.0f);
    random_dir.z = func_003824E0(-1.0f, 1.0f);
    to_camera.z = to_camera.z + camera_distance * 0.5f;
    *(Q_002FA1F8 *)&velocity = *(Q_002FA1F8 *)&random_dir;
    func_0038CF68(&velocity, &velocity, camera_distance / 5.0f * 0.020000001f);
    func_0038CF68(&to_camera, &to_camera, twice * 0.020000001f);
    vec_add_ab(&velocity, &velocity, &to_camera);
    func_L01_0040E6B8((f32 *)&velocity, (f32 *)&velocity, 0.20000002f);
    func_L01_002FB660((Q_002FA1F8 *)(moby + 0x10), (Q_002FA1F8 *)&velocity, func_00382498(50, 75), 1, 1, 0);
    if (camera_distance < 6.0f) {
        count = (s32)camera_distance + 1;
    } else {
        count = 4;
    }
    twice = 0.0f;
    if (camera_distance < 7.0f) {
        twice = 7.0f - camera_distance;
    }
    for (i = 0; i < count; i++) {
        force = scale;
        speed = scale * func_003824E0(8.0f, 10.0f);
        speed *= 0.020000001f;
        force *= 400000.0f;
        colsA = D_L01_001DC318;
        colsB = D_L01_001DC330;
        speed -= twice * 0.020000001f;
        start_colour = func_L01_00448D88(colsA.c[func_00382468(6)], 1);
        end_colour = func_L01_00448D88(colsB.c[func_00382468(6)], 1);
        na = func_00382498(12, 17);
        func_L01_00464690(moby + 0x10, impact_velocity, start_colour, end_colour, force, na, func_00382498(21, 25), speed, 0, 0);
    }
    if (camera_distance > 9.0f) {
        f32 size = scale * 4.0f;
        func_L01_00304018(moby, moby + 0x10, impact_velocity, 0xC, size, 0x7F, 0x7F, 0x7F, 0x20);
        r1 = 0x7F;
        g1 = 0x20;
        b1 = 0;
        func_L01_00448D28(&r1, &g1, &b1, 1);
        func_L01_00304018(moby, moby + 0x10, impact_velocity, 0x14, size, (u8)r1, (u8)g1, (u8)b1, 0x20);
    }
    r2 = 0x7F;
    g2 = 0x3F;
    b2 = 0;
    func_L01_00448D28(&r2, &g2, &b2, 1);
    func_L01_00304018(moby, moby + 0x10, impact_velocity, 0x11, scale * 4.0f, (u8)r2, (u8)g2, (u8)b2, 0x30);
    r2 = 0x60;
    g2 = 0x10;
    b2 = 0;
    func_L01_00448D28(&r2, &g2, &b2, 1);
    func_L01_00304018(moby, moby + 0x10, impact_velocity, 0x16, scale * 3.5f, (u8)r2, (u8)g2, (u8)b2, 0x40);
    r2 = 0x20;
    g2 = 0;
    b2 = 0;
    func_L01_00448D28(&r2, &g2, &b2, 1);
    func_L01_00304018(moby, moby + 0x10, impact_velocity, 0x18, scale * 3.0f, (u8)r2, (u8)g2, (u8)b2, 0x20);
    *vars = 0;
    moby[0xBC] = 0;
    func_003A52A0(0, 0, moby);
    {
        Cam_002FA1F8 *cam = &D_L01_001E2A40_002FA1F8;
        if (camera_distance < 20.0f) {
            cam->shake_strength = 0.4f - camera_distance * 0.0175f;
        } else {
            cam->shake_strength = 0.050000012f;
        }
    }
    D_L01_001E2A40_002FA1F8.shake_frames = 0x15;
    D_L01_001E2A40_002FA1F8.shake_timer = 0;
    func_L01_003006C0(&light_template, moby + 0x10, 0, 0);
}
/* localdecomp:end func_L01_002FA1F8 */

/* localdecomp:start func_L01_002FAAA0 */
typedef int Q_002FAAA0 __attribute__((mode(TI)));
typedef struct {
    vu0_v4 pos;
    u8 pad10[0x10];
    f32 shake_strength;
    u8 pad24[4];
    s32 shake_frames;
    s32 shake_timer;
} L_002FAAA0;
extern const P_002FAAA0 D_L01_002BE820;
extern L_002FAAA0 D_L01_001E2A40;
extern u8 *D_L01_00221098[];
/* The underwater explosion of a bomb: throws debris and 150 bubbles, adds spray and splash puffs
   when the water surface is apparently close above, spawns a light and removes the bomb.
   Probably also shakes the camera. */
void func_L01_002FAAA0(u8 *moby, vu0_v4 *impact_velocity, vu0_v4 *normal) {
    extern f32 func_003824E0(f32, f32);
    extern void func_003C2880(void *);
    extern f32 func_003C3EC8(u8 *position, f32 *out);
    extern void func_0038CE20(f32 *, f32 *, f32);
    extern void func_L01_00468678(u8 *position, f32 *velocity, f32 size, f32 f13, s32 colour);
    extern f32 func_0038CEA8(void *);
    extern void func_0038CF68(void *, void *, f32);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern s32 func_00382498(s32, s32);
    extern f32 func_0038CE68(void *, void *);
    extern void func_L01_004AAC98(s32, s32, u8 *, s32);
    extern f32 func_003C3D30(void *, s32, f32, s32);
    extern f32 func_L01_004463D0(void *);
    extern f32 func_00382538(void);
    extern void func_L01_0046CC58(vu0_v4 *, vu0_v4 *, s32, f32, f32, s32, s32, s32, f32);
    extern s32 func_L01_00447470(s32, s32, f32);
    extern void func_L01_00465738(vu0_v4 *, vu0_v4 *, s32, s32, f32, s32, s32, s32, s32, s32);
    extern void func_L01_003006C0(void *, u8 *, s32, s32);
    extern u8 *func_L01_002FB660(Q_002FAAA0 *, Q_002FAAA0 *, s32, s32, s32, s32);
    P_002FAAA0 light_template;
    vu0_v4 to_camera;
    vu0_v4 v70;
    vu0_v4 v80;
    vu0_v4 v90;
    vu0_v4 vA0;
    vu0_v4 vB0;
    s32 *vars = *(s32 **)(moby + 0x68);
    f32 scale;
    f32 camera_distance;
    f32 ground;
    f32 r;
    f32 floor;
    f32 size;
    f32 radius;
    f32 angle;
    s32 i;
    s32 j;
    s32 k;
    s32 m;
    s32 start_colour;
    s32 end_colour;
    L_002FAAA0 *camera;
    s32 red;
    s32 green;
    s32 blue;

    light_template = D_L01_002BE820;
    scale = 2.0f;
    func_0038CE20((f32 *)impact_velocity, (f32 *)impact_velocity, scale);
    vec_sub_ba(&to_camera, &D_L01_001E2A40, moby + 0x10);
    camera_distance = func_0038CEA8(&to_camera);
    for (i = 0; i < 10; i++) {
        *(Q_002FAAA0 *)&v90 = 0;
        v90.x = func_003824E0(-1.0f, 1.0f);
        v90.y = func_003824E0(-1.0f, 1.0f);
        v80 = v90;
        func_0038CF68(&v70, normal, func_0038CE68(&v80, normal));
        vec_sub_ab(&v80, &v80, &v70);
        func_0038CF68(&v70, normal, func_003824E0(0.0f, 1.0f));
        vec_add_ab(&v80, &v80, &v70);
        func_0038CF68(&v80, &v80, scale * func_003824E0(3.5f, 6.5f) * 0.020000001f);
        vec_add_ab(&v80, &v80, impact_velocity);
        func_L01_002FB660((Q_002FAAA0 *)(moby + 0x10), (Q_002FAAA0 *)&v80, func_00382498(50, 100), 0, 1, 0);
    }
    *(f32 *)(moby + 0x18) += 1.0f;
    ground = func_003C3EC8(moby + 0x10, (f32 *)&v80);
    *(f32 *)(moby + 0x18) -= 1.0f;
    for (j = 0; j < 150; j++) {
        *(Q_002FAAA0 *)&vA0 = 0;
        vA0.x = func_003824E0(-1.0f, 1.0f);
        vA0.y = func_003824E0(-1.0f, 1.0f);
        vA0.z = func_003824E0(-0.5f, 2.0f);
        v90 = vA0;
        func_0038CF68(&v90, &v90, scale * func_003824E0(0.080000006f, 0.16000001f));
        func_L01_00468678(moby + 0x10, (f32 *)&v90, func_003824E0(0.05f, 0.1f) * 210000.0f, ground, 0x88A0A0A0);
    }
    *vars = 0;
    moby[0xBC] = 0;
    func_L01_004AAC98(0x16, 0, moby, 0);
    v90 = *(vu0_v4 *)(moby + 0x10);
    v90.z += 3.5f;
    ground = func_003C3D30(&v90, 0, 0.5f, 0);
    floor = func_L01_004463D0(&v90);
    red = 0x60;
    green = 0x60;
    blue = 0x7F;
    if (ground != floor && ground - floor < 1.2f) {
        for (k = 0; k < 100; k++) {
            *(Q_002FAAA0 *)&vB0 = 0;
            vB0.x = func_003824E0(-0.015000001f, 0.015000001f);
            vB0.y = func_003824E0(-0.015000001f, 0.015000001f);
            vB0.z = func_003824E0(0.080000006f, 0.28000003f);
            vA0 = vB0;
            radius = func_003824E0(0.0f, 0.35f);
            angle = func_00382538();
            vB0.x = func_0038D098(angle) * radius;
            vB0.y = func_0038D0B0(angle) * radius;
            vB0.z = 0.0f;
            vec_add_ba(&vB0, &vB0, moby + 0x10);
            vB0.z = ground + 0.5f;
            vA0.z -= radius * 0.020000001f * 8.0f;
            func_L01_0046CC58(&vB0, &vA0, 0, func_003824E0(0.25f, 1.0f), ground, (0x16 << 24) | (blue << 16) | (green << 8) | red, (blue << 16) | (green << 8) | red, 1, 0.008f);
        }
        for (m = 0; m < 20; m++) {
            start_colour = func_L01_00447470(0x7F000000, 0x7F000000 | (blue << 16) | (green << 8) | red, func_003824E0(0.25f, 1.0f));
            end_colour = func_L01_00447470(0, ((blue / 2) << 16) | ((green / 2) << 8) | (red / 2), func_003824E0(0.5f, 1.0f));
            vB0.x = func_003824E0(-3.0f, 3.0f);
            vB0.y = func_003824E0(-3.0f, 3.0f);
            vB0.z = func_003824E0(0.080000006f, 0.28000003f);
            func_0038CF68(&vB0, &vB0, func_003824E0(1.5f, 3.0f) * 0.020000001f);
            r = func_003824E0(3.0f, 6.0f);
            vA0 = *(vu0_v4 *)(moby + 0x10);
            vB0.z = r * 0.020000001f;
            vA0.z = ground;
            size = func_003824E0(31500.002f, 52500.0f);
            func_L01_00465738(&vA0, &vB0, start_colour, end_colour, size, func_00382498(0x4B, 0x7D), 1, *D_L01_00221098[11], -1, 0);
        }
    }
    camera = &D_L01_001E2A40;
    if (camera_distance < 20.0f) {
        camera->shake_strength = 0.4f - camera_distance * 0.0175f;
    } else {
        camera->shake_strength = 0.050000012f;
    }
    D_L01_001E2A40.shake_frames = 0x15;
    D_L01_001E2A40.shake_timer = 0;
    func_L01_003006C0(&light_template, moby + 0x10, 0, 0);
    func_003C2880(moby);
}
/* localdecomp:end func_L01_002FAAA0 */

/* localdecomp:start func_L01_002FB208 */
typedef int Q_002FB208 __attribute__((mode(TI)));
extern u8 D_L01_001EEA80[];
/* The bomb's blast: for 12 frames damages everything in a ball that grows from 0.5 to 5.5 units,
   then removes the moby. */
void func_L01_002FB208(u8 *moby) {
    extern f32 func_003C4088(f32, f32, f32);
    extern s32 func_003D4D00(u8 *, s32, u8 *, s32, f32);
    extern void func_L01_00447718(u8 *, Q_002FB208 *, u8 *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    Q_002FB208 position;
    s32 hit;
    f32 radius;
    *(u16 *)(moby + 0x34) |= 0x41;
    radius = func_003C4088(0.5f, 5.5f, (f32)moby[0xBC] / 12.0f);
    hit = func_003D4D00(moby + 0x10, 16, moby, 0, radius);
    position = *(Q_002FB208 *)(moby + 0x10);
    func_L01_00447718(moby, &position, D_L01_001EEA80, hit, 0, 0x01030001, 2, 1, 1.0f, 1.0f, 1.0f, -1);
    if (++moby[0xBC] > 12) func_003C2880(moby);
}
/* localdecomp:end func_L01_002FB208 */

/* localdecomp:start func_L01_002FB2F0 */
extern s32 D_L01_001DFB40;
/* Every 8 frames, spawns one trail particle behind a flying bomb, with jittered velocity, random
   colors and random fade times. */
void func_L01_002FB2F0(u8 *moby) {
    extern void func_0038CE20(f32 *, f32 *, f32);
    extern void func_L01_00443B88(f32 *, f32, f32);
    extern f32 func_003824E0(f32, f32);
    extern u32 func_0038DBD8(u32, u32, f32);
    extern void func_003C5278(u8 *, f32 *, f32 *, f32);
    extern void func_L01_00463378(u8 *, f32 *, f32 *, u32, u32, s32, s32, s32, s32);
    f32 velocity[4] __attribute__((aligned(16)));
    f32 sphere[4] __attribute__((aligned(16)));
    f32 jitter[4] __attribute__((aligned(16)));
    f32 *vars = *(f32 **)(moby + 0x68);
    s32 i;
    u32 start_colour, end_colour;
    s32 fade_in, blend_frames, fade_out;
    if ((D_L01_001DFB40 & 7) != 0) return;
    {
    f32 *jitter_p = jitter;
    f32 *velocity_p = velocity;
    f32 *sphere_p = sphere;
    for (i = 0; i >= 0; i--) {
        func_0038CE20(velocity, vars, 0.5f);
        func_L01_00443B88(jitter_p, 0.0f, 0.020000001f);
        vec_add_ab(velocity, jitter, velocity);
        qzero(sphere);
        velocity[3] = func_003824E0(0.25f, 0.15f);
        sphere[3] = func_003824E0(0.15f, 0.05f);
        start_colour = func_0038DBD8(0x804080FF, 0x8040FFFF, func_003824E0(0.0f, 1.0f));
        end_colour = func_0038DBD8(0x80104040, 0x80002080, func_003824E0(0.0f, 1.0f));
        fade_in = (s32)(((func_003824E0(0.0f, 1.0f) + 1.0f) * 5.0f + 2.0f) / 6.0f);
        blend_frames = (s32)(((func_003824E0(-0.5f, 0.5f) + 1.0f) * 30.0f * 5.0f + 2.0f) / 6.0f);
        fade_out = (s32)(((func_003824E0(-0.5f, 0.5f) + 1.0f) * 10.0f * 5.0f + 2.0f) / 6.0f);
        func_003C5278(moby + 0x10, sphere_p, sphere_p, (f32)blend_frames * 0.0016000001f);
        func_L01_00463378(moby + 0x10, velocity_p, sphere_p, start_colour, end_colour, fade_in, blend_frames, fade_out, 0x10019);
    }
    }
}
/* localdecomp:end func_L01_002FB2F0 */

/* localdecomp:start func_L01_002FB5A8 */
extern s32 func_00382468(s32);
extern f32 func_003C3EC8(u8 *position, f32 *out);
extern void func_0038CE20(f32 *, f32 *, f32);
extern f32 func_003824E0(f32, f32);
extern void func_L01_00468678(u8 *position, f32 *velocity, f32 size, f32 f13, s32 colour);

/* One frame in four on average, a bubble (particle_spawn_bubble, type 0x22) at the moby, moving
 * at a quarter of the vector its vars start with; func_003C3EC8's result (it also writes the
 * buffer, which the scale then overwrites) goes to the bubble as its f13. */
void func_L01_002FB5A8(u8 *moby)
{
    f32 velocity[4];
    f32 floor_height;
    u8 *vars = *(u8 **)(moby + 0x68);

    if (func_00382468(4) != 0) {
        return;
    }
    floor_height = func_003C3EC8(moby + 0x10, velocity);
    func_0038CE20(velocity, (f32 *)vars, 0.25f);
    func_L01_00468678(moby + 0x10, velocity, func_003824E0(0.05f, 0.1f) * 210000.0f, floor_height, 0x88A0A0A0);
}
/* localdecomp:end func_L01_002FB5A8 */

/* localdecomp:start func_L01_002FB660 */
typedef int Q_002FB660 __attribute__((mode(TI)));
/* Spawns a piece of debris (class 0x7A) with the given velocity, lifetime in frames, color shift
   and random tumble; mode 0 shrinks it at random, and bounces makes it collide with the world.
   Returns the moby, or 0. */
u8 *func_L01_002FB660(Q_002FB660 *position, Q_002FB660 *velocity, s32 life, s32 mode, s32 colour_shift, s32 bounces) {
    u8 *moby = (u8 *)func_003C24B0_002F9578(0x7A, 0x80);
    u8 *vars;
    if (moby) {
        vars = *(u8 **)(moby + 0x68);
        moby[0x30] = 0xFF;
        *(s16 *)(moby + 0x32) = 0xFF;
        moby[0x31] = 1;
        moby[0x23] = 0x80;
        *(s32 *)(vars + 0x24) = bounces;
        func_L01_0043B9E8(moby, 0x7F, 0x7F, 0x7F);
        *(Q_002FB660 *)(moby + 0x10) = *position;
        *(Q_002FB660 *)vars = *velocity;
        *(f32 *)(vars + 0x10) = func_003824E0(0.12566371262073517f, 0.25132742524147034f);
        *(f32 *)(vars + 0x14) = func_003824E0(0.12566371262073517f, 0.25132742524147034f);
        *(s16 *)(vars + 0x18) = life;
        *(s16 *)(vars + 0x1A) = life;
        if (mode == 2) {
            mode = 1;
            *(s32 *)(vars + 0x20) = mode;
        }
        if (mode == 0) *(f32 *)(moby + 0x2C) *= func_003824E0(0.5f, 0.75f);
        *(f32 *)(vars + 0x1C) = *(f32 *)(moby + 0x2C);
        moby[0xBC] = mode | (colour_shift << 1);
        func_003C7C38(moby);
    }
    return moby;
}
/* localdecomp:end func_L01_002FB660 */

/* localdecomp:start func_L01_002FB7D8 */
#include "vu0.h"
typedef struct { s32 a[4]; } Colors_002FB7D8;
extern Colors_002FB7D8 D_L01_001DC348;
extern vu0_v4 D_L01_001EAA40;
/* Update of a debris piece: may leave smoke, tumbles, moves (bouncing off the world if set to),
   falls, shrinks over the last quarter of its life and is removed when it expires or leaves the
   map. */
void func_L01_002FB7D8(u8 *moby)
{
    extern s32 func_00382468(s32);
    extern f32 func_003824E0(f32, f32);
    extern void func_0038CF68(void *, void *, f32);
    extern s32 func_L01_00448D88(s32,s32);
    extern void func_L01_004637C8(void *,void *,s32,s32,s32,s32,s32,s32);
    extern f32 func_0038DAB8(f32,f32);
    extern s32 func_003D3CB0(void *,void *,s32,void *,s32);
    extern void func_L01_0040E790(void *,void *,void *);
    extern f32 func_0038CEA8(void *);
    extern void func_L01_00451388_002FB7D8(void *,void *,void *,f32);
    extern void func_003C2880(void *);
    extern s32 func_0038CB00(void *);
    u8 *vars=*(u8 **)(moby+0x68);
    s32 may_smoke=1;
    s32 fade_frames;
    union { Colors_002FB7D8 colors; vu0_v4 old; } temporary;
    if(*(s32 *)(vars+0x20)!=0) {
        if(func_00382468(2)) may_smoke=0;
    }
    if((moby[0xbc]&1) && may_smoke) {
        vu0_v4 direction;
        temporary.colors=D_L01_001DC348;
        {
            vu0_v4 random={0};
            random.x=func_003824E0(-1.0f,1.0f);
            random.y=func_003824E0(-1.0f,1.0f);
            random.z=func_003824E0(-1.0f,1.0f);
            direction=random;
        }
        func_0038CF68(&direction,&direction,0.020000001f);
        if(moby[0xbc]&0xfe) {
            s32 start_colour=func_L01_00448D88(temporary.colors.a[func_00382468(4)],moby[0xbc]>>1);
            s32 end_colour=func_L01_00448D88(0x4fff,moby[0xbc]>>1);
            func_L01_004637C8(moby+0x10,&direction,start_colour,end_colour,37,50,120,1);
        } else {
            func_L01_004637C8(moby+0x10,&direction,temporary.colors.a[func_00382468(4)],0x4fff,37,50,120,1);
        }
    }
    *(f32 *)(moby+0xf0)=func_0038DAB8(*(f32 *)(moby+0xf0),*(f32 *)(vars+0x10));
    *(f32 *)(moby+0xf4)=func_0038DAB8(*(f32 *)(moby+0xf4),*(f32 *)(vars+0x14));
    if(*(s32 *)(vars+0x24)) {
        temporary.old=*(vu0_v4 *)(moby+0x10);
        vec_add_ab(moby+0x10,moby+0x10,vars);
        if(func_003D3CB0(&temporary.old,moby+0x10,16,moby,0)) {
            func_L01_0040E790(vars,vars,&D_L01_001EAA40);
            func_0038CF68(vars,vars,func_0038CEA8(vars)*0.76f);
        }
    } else {
        vec_add_ab(moby+0x10,moby+0x10,vars);
    }
    func_L01_00451388_002FB7D8(moby,vars,vars,0.0058400002f);
    if(*(f32 *)(moby+0x10)<0.0f || *(f32 *)(moby+0x14)<0.0f || *(f32 *)(moby+0x18)<0.0f) {
        func_003C2880(moby);
        return;
    }
    fade_frames=*(s16 *)(vars+0x1a)/4;
    if(*(s16 *)(vars+0x18)<fade_frames) {
        *(f32 *)(moby+0x2c)=*(f32 *)(vars+0x1c)*(f32)*(s16 *)(vars+0x18)/(f32)fade_frames;
    }
    if(func_0038CB00(vars+0x18)) func_003C2880(moby);
}
/* localdecomp:end func_L01_002FB7D8 */

/* localdecomp:start func_L01_002FBB10 */
typedef struct Obj_002FBB10 Obj_002FBB10;
typedef struct {
    s32 unused;
    s32 timer;
    s32 hits_left;
    s32 hit_cooldown;
    s32 indices[4];
    Obj_002FBB10 *children[4];
} Vars_002FBB10;
struct Obj_002FBB10 {
    u8 pad[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x68 - 0x21];
    Vars_002FBB10 *vars;
    u8 pad6C[0xA8 - 0x6C];
    u8 active;
};
extern u8 *D_L01_001E001C;
__asm__(".extern D_L01_001DC358, 4");
__asm__(".extern D_L01_001DC35C, 4");
extern s32 D_L01_001DC358;
extern s32 D_L01_001DC35C;
extern s32 func_L01_00447490(void *, s32, s32);
extern s32 func_0038CAD0(s32 *);
extern void func_003C2880(void *);
/* Update of a moby that owns four others. While any of them is in state 80, every so often it
   moves one to its own position and sets it to state 81. It is removed after three hits. */
void func_L01_002FBB10(Obj_002FBB10 *moby) {
    Vars_002FBB10 *vars = moby->vars;
    s32 hit;
    s32 i;
    switch (moby->state) {
    case 0:
        moby->state = 1;
        vars->timer = D_L01_001DC358;
        vars->hits_left = 3;
        vars->children[0] = (Obj_002FBB10 *)(D_L01_001E001C + (vars->indices[0] << 8));
        vars->children[1] = (Obj_002FBB10 *)(D_L01_001E001C + (vars->indices[1] << 8));
        vars->children[2] = (Obj_002FBB10 *)(D_L01_001E001C + (vars->indices[2] << 8));
        vars->children[3] = (Obj_002FBB10 *)(D_L01_001E001C + (vars->indices[3] << 8));
        break;
    case 1:
        hit = func_L01_00447490(moby, 0x10000, 0);
        func_0038CAD0(&vars->hit_cooldown);
        if (hit && vars->hit_cooldown == 0) {
            moby->active = 255;
            vars->hit_cooldown = D_L01_001DC35C;
            if (--vars->hits_left <= 0) {
                func_003C2880(moby);
                return;
            }
        }
        if (vars->children[0]->state == 80 || vars->children[1]->state == 80 || vars->children[2]->state == 80 || vars->children[3]->state == 80) {
            if (func_0038CAD0(&vars->timer)) {
                vars->timer = D_L01_001DC358;
                for (i = 0; i < 4; i++) {
                    if (vars->children[i]->state == 80) {
                        vars->children[i]->state = 81;
                        vars->children[i]->position = moby->position;
                        vars->children[i]->active = 255;
                        break;
                    }
                }
            }
        }
        break;
    }
}
/* localdecomp:end func_L01_002FBB10 */

/* localdecomp:start func_L01_002FBCD0 */
typedef struct {
    vu0_v4 vertices[4];
    u32 colors[4];
    f32 uv[4][2];
    unsigned long tag[4];
} Quad_002FBCD0;
typedef struct { s32 a, b; } Pair_002FBCD0;
typedef struct { f32 x, y, z; } Pos_002FBCD0;
extern u8 D_001A4BE0[];
extern vu0_v4 D_L01_001E29C0;
extern vu0_v4 D_L01_001DC360[] __attribute__((section(".sdata")));
extern vu0_v4 D_L01_001DC3A0[] __attribute__((section(".sdata")));
extern f32 D_L01_001DC3E0[][2] __attribute__((section(".sdata")));
extern f32 D_L01_001DC400;
extern f32 D_L01_001DC404;
extern f32 D_L01_001DC408;
extern f32 D_L01_001DC40C;
__asm__(".extern D_L01_001DC400, 4");
__asm__(".extern D_L01_001DC360, 8");
__asm__(".extern D_L01_001DC3A0, 8");
__asm__(".extern D_L01_001DC3E0, 8");
__asm__(".extern D_L01_001DC404, 4");
__asm__(".extern D_L01_001DC408, 4");
__asm__(".extern D_L01_001DC40C, 4");
extern Pair_002FBCD0 D_L01_001DC410[];
extern Pair_002FBCD0 D_L01_001DC418[];
extern Pos_002FBCD0 D_L01_0026E180[];
extern vu0_v4 D_L01_002A4400[];
extern f32 D_L01_002A5040[][2];
extern u32 D_L01_002A5660[];
/* Draw callback for one thruster flame: positions the moby's matrix on the backpack (which side
   depends on the second pvar word), then draws the flame quads and the scrolling cone mesh.
   Draws nothing unless the backpack is moby class 0x260 or 0x96C. */
void func_L01_002FBCD0(u8 *moby) {
    extern s32 func_L01_00513EF0(void);
    extern f32 func_0038DAB8(f32, f32);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern void func_L01_0043A860(void *, s32, void *, void *);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_0038CE90(void *, void *, void *);
    extern void func_0038CE20(f32 *, f32 *, f32);
    extern void func_0038D028(void *, void *, void *);
    extern void func_0038D2A0(void *);
    extern void func_0038D640(void *, void *, void *);
    extern unsigned long func_00389598(s32);
    extern void func_003D2DA0(void *, void *, s32);
    extern void func_003A9440(s32, unsigned long);
    extern void func_0038C750(void);
    extern void func_003D3A24(s32, void *, void *, void *, s32);
    extern f32 func_003824E0(f32, f32);
    Quad_002FBCD0 quad;
    vu0_v4 matrix[4];
    vu0_v4 from;
    vu0_v4 to;
    vu0_v4 up;
    vu0_v4 offset;
    vu0_v4 view[4];
    vu0_v4 local[4];
    vu0_v4 glow[4];
    unsigned long color;
    u8 *vars;
    u8 *hero;
    u8 *backpack;
    f32 angle;
    s32 i;
    s32 j;

    hero = D_001A4BE0;
    backpack = *(u8 **)(hero + 0x12F0);
    vars = *(u8 **)(moby + 0x68);
    if (backpack == 0) {
        return;
    }
    if (*(s16 *)(backpack + 0xAA) != 0x260 && *(s16 *)(backpack + 0xAA) != 0x96C) {
        return;
    }
    quad.tag[2] = 0xFF9000000260UL;
    quad.tag[3] = 0x8000000048UL;
    quad.tag[0] = 0;
    if (func_L01_00513EF0() == 2) {
        angle = func_0038DAB8(*(f32 *)(hero + 0x1580), *(s32 *)(vars + 4) ? 1.5707964f : -1.5707964f);
        offset.x = func_0038D098(angle) * D_L01_001DC408;
        offset.y = func_0038D0B0(angle) * D_L01_001DC408;
        offset.z = 0;
        angle = func_0038DAB8(*(f32 *)(hero + 0x1580), 3.1415927f);
        up.x = func_0038D098(angle) * D_L01_001DC400;
        up.y = func_0038D0B0(angle) * D_L01_001DC400;
        up.z = 0;
        vec_add_ab(&up, &up, hero + 0x80);
        vec_add_ab(&up, &up, &offset);
        up.z += D_L01_001DC404;
        to = up;
        from = up;
        to.z += D_L01_001DC40C;
    } else if (*(s32 *)(vars + 4) != 0) {
        *(Pair_002FBCD0 *)&up = D_L01_001DC410[0];
        func_L01_0043A860(backpack, 2, &up, &from);
    } else {
        *(Pair_002FBCD0 *)&up = D_L01_001DC418[0];
        func_L01_0043A860(backpack, 2, &up, &from);
    }
    *(vu0_q *)&up = 0;
    up.y = 1.0f;
    vec_sub_ab(&matrix[2], &from, &to);
    func_0038CF68(&matrix[2], &matrix[2], 1.0f);
    matrix[2].w = 0;
    func_0038CE90(&matrix[0], &up, &matrix[2]);
    func_0038CF68(&matrix[0], &matrix[0], 1.0f);
    matrix[0].w = 0;
    func_0038CE90(&matrix[1], &matrix[2], &matrix[0]);
    matrix[3] = to;
    matrix[1].w = 0;
    matrix[3].w = 1.0f;
    *(vu0_v4 *)(moby + 0xC0) = matrix[0];
    *(vu0_v4 *)(moby + 0xD0) = matrix[1];
    *(vu0_v4 *)(moby + 0xE0) = matrix[2];
    *(vu0_v4 *)(moby + 0x10) = matrix[3];
    color = 0x80800000;
    color |= 0x8080;
    func_0038D2A0(local);
    local[3].x = 0;
    local[3].y = 0;
    local[3].z = -0.075f;
    local[3].w = 1.0f;
    func_0038D640(view, matrix, local);
    quad.tag[1] = func_00389598(12);
    for (i = 0; i < 4; i++) {
        quad.colors[i] = color;
        if (i == 0 || i == 2) {
            func_0038CE20((f32 *)&quad.vertices[i], (f32 *)&D_L01_001DC360[i], *(f32 *)(vars + 0x2C));
        } else {
            func_0038CE20((f32 *)&quad.vertices[i], (f32 *)&D_L01_001DC360[i], *(f32 *)(vars + 0x2C));
            quad.vertices[i].z -= func_003824E0(0.0f, 0.1f);
        }
        quad.uv[i][0] = D_L01_001DC3E0[i][0];
        quad.uv[i][1] = D_L01_001DC3E0[i][1];
    }
    func_003D2DA0(&quad, view, 0);
    for (i = 0; i < 4; i++) {
        if (i == 0 || i == 2) {
            func_0038CE20((f32 *)&quad.vertices[i], (f32 *)&D_L01_001DC3A0[i], *(f32 *)(vars + 0x2C));
        } else {
            func_0038CE20((f32 *)&quad.vertices[i], (f32 *)&D_L01_001DC3A0[i], *(f32 *)(vars + 0x2C));
            quad.vertices[i].z -= func_003824E0(0.0f, 0.1f);
        }
    }
    func_003D2DA0(&quad, view, 0);
    quad.tag[1] = func_00389598(11);
    func_0038CE20((f32 *)&glow[3], (f32 *)&matrix[2], -0.13f);
    vec_add_ab(&glow[3], &glow[3], &matrix[3]);
    vec_sub_ab(&glow[0], &D_L01_001E29C0, &glow[3]);
    func_0038CF68(&glow[0], &glow[0], 1.0f);
    func_0038CE90(&glow[1], &glow[0], D_001A4BE0 + 0x2E0);
    func_0038CF68(&glow[1], &glow[1], -1.0f);
    func_0038CE90(&glow[2], &glow[1], &glow[0]);
    quad.colors[0] = quad.colors[1] = quad.colors[2] = quad.colors[3] = 0x7F2020FF;
    for (j = 0; j < 4; j++) {
        func_0038CE20((f32 *)&quad.vertices[j], (f32 *)&D_L01_001DC360[j], 0.1f);
        func_0038D028(&quad.vertices[j], &quad.vertices[j], glow);
    }
    func_003D2DA0(&quad, 0, 0);
    func_003A9440(6, func_00389598(10));
    func_003A9440(0x42, quad.tag[3]);
    func_003A9440(8, 0);
    func_003A9440(0x14, 0xFF9000000260UL);
    func_003A9440(0x4A, 0);
    func_0038C750();
    for (i = 0; i < 196; i++) {
        f32 v;
        func_0038CE20((f32 *)&offset, (f32 *)&D_L01_002A4400[i], *(f32 *)(vars + 0x20));
        func_0038D028(&offset, &offset, matrix);
        D_L01_0026E180[i].x = offset.x;
        D_L01_0026E180[i].y = offset.y;
        D_L01_0026E180[i].z = offset.z;
        v = D_L01_002A5040[i][1] - 0.025f;
        D_L01_002A5040[i][1] = v;
        if (v < -7.0f) {
            D_L01_002A5040[i][1] = v + 7.0f;
        }
    }
    func_003D3A24(0x94, D_L01_0026E180, D_L01_002A5660, D_L01_002A5040, 1);
    func_003D3A24(0x32, (u8 *)D_L01_0026E180 + 0x6D8, (u8 *)D_L01_002A5660 + 0x248, (u8 *)D_L01_002A5040 + 0x490, 1);
}
/* localdecomp:end func_L01_002FBCD0 */

/* localdecomp:start func_L01_002FC3E8 */
#include "vu0.h"
#include "structs/hero.h"
extern vu0_v4 D_001A4D30;
extern s32 D_L01_001DFB40;
__asm__(".extern D_L01_001DFB40, 16");
/* Emits a thruster flame's smoke behind the nozzle, filling the gap since last frame's position
   with extra puffs. The amount, color and growth depend on the hero's state. */
void func_L01_002FC3E8(u8 *moby) {
    extern f32 func_00382538(void);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern f32 func_003824E0(f32,f32);
    extern void func_0038D000(void *,void *,void *);
    extern u8 *func_L01_00466588(void *,void *,s32,s32,s32,s32,f32);
    extern f32 func_0038CF00(void *,void *);
    extern void func_0038CF68(void *,void *,f32);
    extern s32 func_00382468(s32);
    extern u8 *func_L01_004669B0(void *,f32,f32,f32,f32,s32,void *,s32,s32);
    vu0_v4 velocity, pos, delta, step;
    u8 *vars=*(u8 **)(moby+0x68);
    struct Hero *hero;
    f32 step_fraction, growth;
    s32 i,count,colour;
    u8 *particle;
    velocity.x=func_0038D098(func_00382538())*0.05f;
    velocity.y=func_0038D0B0(func_00382538())*0.05f;
    velocity.z=0.0f;
    velocity.z=-func_003824E0(0.01f,0.03f);
    func_0038D000(&velocity,&velocity,moby+0xC0);
    vec_add_ba(&velocity,&velocity,&D_001A4D30);
    *(vu0_q *)&pos=*(vu0_q *)(moby+0x10);
    if(*(s32 *)((u8 *)&D_001A4D30+0x2474)==128) {
        if(D_L01_001DFB40%3==0)func_L01_00466588(&pos,&velocity,0x4F007FFF,0x1FFFFFFF,8,1,10000.0f);
    } else {
        func_L01_00466588(&pos,&velocity,0x4F007FFF,0x1FFFFFFF,8,1,10000.0f);
    }
    if(*(s32 *)(vars+0xC)) {
        step_fraction=func_0038CF00(vars+0x10,&pos)*0.5f;
        vec_sub_ab(&delta,vars+0x10,&pos);
        for(i=1;i<2;i++) {
            func_0038CF68(&step,&delta,step_fraction*(f32)i);
            vec_add_ab(&step,&pos,&step);
            func_L01_00466588(&step,&velocity,0x4F007FFF,0x1FFFFFFF,8,1,10000.0f);
        }
    }
    *(s32 *)vars=func_00382468(8);
    velocity.x=0.0f;
    velocity.y=0.0f;
    velocity.z=-0.3f;
    velocity.w=1.0f;
    func_0038D000(&velocity,&velocity,moby+0xC0);
    vec_add_ab(&pos,moby+0x10,&velocity);
    velocity.z=-0.075f;
    velocity.w=1.0f;
    velocity.x=0.0f;
    velocity.y=0.0f;
    func_0038D000(&velocity,&velocity,moby+0xC0);
    velocity.z=0.025f;
    vec_add_ab(&velocity,&velocity,&D_001A4D30);
    hero=(struct Hero *)((u8 *)&D_001A4D30-0x150);
    colour=0x808080;
    growth=1.075f;
    if(hero->state==8) {
        velocity.z-=0.10000000894069672f;
        colour=0xA0A0A0;
        growth=1.0165f;
    }
    if(hero->state==128) {
        velocity.z-=0.06000000238418579f;
        colour=0xA0A0A0;
        growth=1.037f;
    }
    {
        particle=func_L01_004669B0(&pos,0.05f,1.01f,growth,30000.0f,6,&velocity,colour,0);
        if(particle)particle[3]=68;
    }
    if(*(s32 *)(vars+0xC)) {
        step_fraction=func_0038CF00(vars+0x10,&pos)*0.16667f;
        count=4;
        if(hero->state==8)count=2;
        if(hero->state==128)count=1;
        vec_sub_ab(&delta,vars+0x10,&pos);
        for(i=1;i<count;i++) {
            func_0038CF68(&step,&delta,step_fraction*(f32)i);
            vec_add_ab(&step,&pos,&step);
            particle=func_L01_004669B0(&step,0.05f,1.01f,growth,30000.0f,6,&velocity,colour,0);
            if(particle)particle[3]=68;
        }
    }
    *(vu0_q *)(vars+0x10)=*(vu0_q *)&pos;
    *(s32 *)(vars+0xC)=1;
}
/* localdecomp:end func_L01_002FC3E8 */

/* localdecomp:start func_L01_002FC8A8 */
typedef struct {
    s32 w0;
    s32 side;
    s32 w8;
    s32 wC;
} S_2FC880b;

typedef struct {
    u8 pad0[0x20];
    u8 b20;
    u8 pad21[0x30 - 0x21];
    u8 update_dist;
    u8 drawn;
    s16 draw_dist;
    u8 pad34[0x68 - 0x34];
    S_2FC880b *p68;
} S_2FC880;

extern S_2FC880 *func_003C24B0(s32 a0, s32 a1);

/* Spawns a thruster flame moby (class 0xA7) for one side of the pack, side being stored in its
   pvars. Returns the moby, or 0. */
S_2FC880 *func_L01_002FC8A8(s32 side) {
    S_2FC880 *moby = func_003C24B0(167, 128);
    if (moby != 0) {
        S_2FC880b *vars = moby->p68;
        vars->side = side;
        vars->w0 = 0;
        vars->w8 = 0;
        vars->wC = 0;
        moby->update_dist = 255;
        moby->draw_dist = 126;
        moby->drawn = 0;
        moby->b20 = 0;
    }
    return moby;
}
/* localdecomp:end func_L01_002FC8A8 */

/* localdecomp:start func_L01_002FC910 */
typedef struct {
    u8 pad0[0x1B8]; s32 frame;
    u8 pad1BC[0x36E - 0x1BC]; s16 h36E;
    u8 pad370[0x46E - 0x370]; u8 disabled;
    u8 pad46F[0xC18 - 0x46F]; f32 anim;
    u8 padC1C[0x12F0 - 0xC1C]; void *backpack,*clank;
    u8 pad12F8[0x1318 - 0x12F8]; s32 item;
    u8 pad131C[0x25C0 - 0x131C]; u8 *moby;
    s32 state;
    u8 pad25C8[0x2884 - 0x25C8]; s16 suppressed;
} Hero_002FC910;
typedef struct {
    s32 timer,kind; void *owner; s32 active;
    u8 pad10[0x20 - 0x10];
    f32 cone_scale,b,c,flame_scale,cone_scale_step,db,dc,flame_scale_step;
} Vars_002FC910;
extern Hero_002FC910 D_001A4BE0_002FC910;
extern u8 *D_001D52FC;
extern u16 D_001A8EA4[];
/* Update of the thruster-pack's flame moby: decides from the hero's state whether the thruster
   is firing, grows the flame when it starts, keeps it and emits smoke while it lasts, and
   shrinks it when it stops. Removes itself if the thruster-pack is no longer worn. */
void func_L01_002FC910(u8 *moby)
{
    extern s32 func_L01_004E9238(s32);
    extern s32 func_003A3BB8(s32,s32);
    extern void func_003C2880(void *);
    extern void func_L01_0041A5B0(s32,s32);
    extern void func_L01_002FBCD0(u8 *);
    extern void (func_L01_00404A10_002FC910)(void (*)(u8 *),u8 *);
    extern s32 func_0038CAD0(s32 *);
    extern void func_L01_002FC3E8(u8 *);
    s32 firing=0;
    Vars_002FC910 *vars=*(Vars_002FC910 **)(moby+0x68);
    if((D_001A4BE0_002FC910.item==3 || func_L01_004E9238(3)==8) && (moby[0x20]==1 || moby[0x20]==3)) {
        Hero_002FC910 *hero=&D_001A4BE0_002FC910;
        if((u32)(hero->state-11)<4 || (hero->state==27 && hero->moby[0x42]==hero->moby[0x43] && hero->anim>=6.0f && hero->anim<=16.0f)) {if(!hero->disabled)firing=1;}
        if(D_001A4BE0_002FC910.state==135 && (*(s32 *)(D_001D52FC+0x1A0)&func_003A3BB8(64,0))) firing=1;
        if(D_001A4BE0_002FC910.state==16 && D_001A4BE0_002FC910.frame<=36)firing=1;
        if(D_001A4BE0_002FC910.state==33 && (D_001A4BE0_002FC910.frame<12 || (D_001A4BE0_002FC910.frame>=28 && D_001A4BE0_002FC910.h36E)))firing=1;
        if(D_001A4BE0_002FC910.state==8)firing=1;
        if(D_001A4BE0_002FC910.state==135)firing=1;
        if(D_001A4BE0_002FC910.suppressed)firing=0;
    }
    switch(moby[0x20]) {
    case 0:
        moby[0x20]=1;
        *(u16 *)(moby+0x34)|=1;
        moby[0x30]=255;
        *(f32 *)(moby+0x18)+=0.5f;
        break;
    case 1:
        if((func_L01_004E9238(3)!=3 && func_L01_004E9238(3)!=8) || !D_001A4BE0_002FC910.clank) {
            func_003C2880(moby);
            return;
        }
        if(!D_001A8EA4[0] && D_001A4BE0_002FC910.item==3)func_L01_0041A5B0(0x18CD,0x161);
        if(firing) {
            moby[0x20]=2;
            vars->timer=2;
            vars->cone_scale_step=0.00625f;
            vars->db=0.1f;
            vars->dc=0.025f;
            vars->flame_scale_step=0.0125f;
            vars->cone_scale=0;
            vars->b=0;
            vars->c=0;
            vars->flame_scale=0;
        }
        break;
    case 2:
        vars->cone_scale+=vars->cone_scale_step;
        vars->b+=vars->db;
        vars->c+=vars->dc;
        vars->flame_scale+=vars->flame_scale_step;
        vars->owner=D_001A4BE0_002FC910.backpack;
        (func_L01_00404A10_002FC910)(func_L01_002FBCD0,moby);
        if(func_0038CAD0(&vars->timer)) {
            f32 c, b, a;
            moby[0x20]=3;
            a=0.0125f;
            b=0.2f;
            c=0.05f;
            vars->flame_scale=0.025f;
            vars->cone_scale=a;
            vars->b=b;
            vars->c=c;
            vars->active=0;
        }
        break;
    case 3:
        vars->owner=D_001A4BE0_002FC910.backpack;
        (func_L01_00404A10_002FC910)(func_L01_002FBCD0,moby);
        if(!firing) {
            moby[0x20]=4;
            vars->timer=7;
            vars->cone_scale_step=0.0017857142956927419f;
            vars->db=0.02857142873108387f;
            vars->dc=0.0071428571827709675f;
            vars->flame_scale_step=0.0035714285913854837f;
        } else {
            vars->cone_scale=0.0125f;
            func_L01_002FC3E8(moby);
        }
        break;
    case 4:
        if(func_0038CAD0(&vars->timer))moby[0x20]=1;
        else {
            vars->cone_scale-=vars->cone_scale_step;
            vars->b-=vars->db;
            vars->c-=vars->dc;
            vars->flame_scale-=vars->flame_scale_step;
            vars->owner=D_001A4BE0_002FC910.backpack;
            (func_L01_00404A10_002FC910)(func_L01_002FBCD0,moby);
        }
        break;
    }
}
/* localdecomp:end func_L01_002FC910 */

/* localdecomp:start func_L01_002FCDC0 */
typedef struct { s32 a, b, c; } Params_002FCDC0;
typedef struct {
    u8 pad0[0x1210];
    s32 buttons;        /* 0x1210 */
    u8 pad1214[0xC];
    s32 health;         /* 0x1220 */
    u8 pad1224[0x25C4 - 0x1224];
    s32 state;          /* 0x25C4 */
    u8 pad25C8[0x25ED - 0x25C8];
    u8 busy;            /* 0x25ED */
    u8 pad25EE[0x28BC - 0x25EE];
    s32 timer;          /* 0x28BC */
} Hero_002FCDC0;
extern Params_002FCDC0 D_L01_001DC420;
extern Hero_002FCDC0 D_001A4BE0_002FCDC0;
extern void func_003C2F58(void *, s32, void *);
extern u8 *func_L01_004501E8(void *, void *, f32, f32, f32, void *, s32, s32, s32, f32, f32, s32, void *, s32, s32, s32);
extern void func_L01_004C7438(void *, void *, void *, f32, f32, f32, f32, s32);
extern s32 func_L01_004C7A18(f32, void *, void *, void *, void *, void *, s32, s32);
extern s32 func_L01_005118D0(s32, s32);
extern void func_L01_004EA7D8(s32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L01_004EAA80(void);
extern void func_L01_00404A10_002FCDC0(void (*)(u8 *), u8 *);
extern void func_L01_002FD090(u8 *);
extern u8 *func_L01_002F98F8(Q_002F98F8 *, Q_002F98F8 *);
extern s32 func_0038CAD0(s32 *);
/* Update of a held bomb-throwing gun: picks a target, solves the lob and predicts where the bomb
   lands. On the fire button, if there is ammo, it plays the firing animation and throws a bomb
   17 frames later, then waits 8 more. */
void func_L01_002FCDC0(u8 *moby) {
    Q_002F98F8 muzzle[1];
    Params_002FCDC0 aim_params;
    Q_002F98F8 throw_velocity[1];
    Q_002F98F8 *velocity_ptr;
    Q_002F98F8 hit[1];
    u8 *vars = *(u8 **)(moby + 0x68);
    u8 *ref;
    Hero_002FCDC0 *hero;
    u8 *target;
    f32 distance;
    s32 can_fire;

    func_003C2F58(moby, 0, muzzle);
    ref = (u8 *)&D_001A4BE0_002FCDC0 + 0x6F0;
    aim_params = D_L01_001DC420;
    target = func_L01_004501E8(moby + 0x10, ref, 0.39269909262657166f, 0.7853981852531433f, 11.100000381469727f,
                               hit, 0, 0, 0, 0.0f, 0.0f, 0, &aim_params, 1, -1, 0);
    hero = &D_001A4BE0_002FCDC0;
    velocity_ptr = throw_velocity;
    distance = 10.0f;
    if (hero->state == 29) distance = 11.0f;
    can_fire = 1;
    func_L01_004C7438(velocity_ptr, muzzle, target, 1.5f, distance, 0.20000001788139343f, 0.004399999976158142f, 0);
    *(s32 *)(vars + 0x24) = func_L01_004C7A18(0.004399999976158142f, muzzle, velocity_ptr, vars, vars + 0x10, moby, 0, 0);
    if (hero->state == 29) {
        if (func_0038CAD0(&hero->timer) == 0) can_fire = 0;
    } else {
        hero->timer = 33;
    }
    switch (moby[0x20]) {
    case 0:
        moby[0x20] = 1;
        *(s32 *)(vars + 0x24) = 0;
    case 1:
        if ((*(s32 *)(D_001D52FC + 0x1A0) & D_001A4BE0_002FCDC0.buttons) && D_001A4BE0_002FCDC0.busy == 0
            && D_001A4BE0_002FCDC0.health >= 19 && can_fire) {
            if (func_L01_005118D0(-1, 1)) {
                func_L01_004EA7D8(-1);
                moby[0x20] = 2;
                *(s32 *)(vars + 0x20) = 17;
            } else if (*(s32 *)(D_001D52FC + 0x1A4) & D_001A4BE0_002FCDC0.buttons) {
                func_003A52A0(2, 0, moby);
            }
        }
        break;
    case 2:
        if (func_0038CAD0((s32 *)(vars + 0x20))) {
            u8 *bomb = func_L01_002F98F8(muzzle, velocity_ptr);
            *(u8 **)(bomb + 0xB8) = moby;
            func_L01_004EAA80();
            moby[0x20] = 3;
            *(s32 *)(vars + 0x20) = 8;
        }
        break;
    case 3:
        if (func_0038CAD0((s32 *)(vars + 0x20)) != 0) moby[0x20] = 1;
        break;
    }
    func_L01_00404A10_002FCDC0(func_L01_002FD090, moby);
}
/* localdecomp:end func_L01_002FCDC0 */

/* localdecomp:start func_L01_002FD090 */
extern void func_L01_004C70A8(u8 *, u8 *, s32, s32, float);
/* Draw callback: draws the landing marker of the bomb gun when a landing point was found this
   frame. */
void func_L01_002FD090(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 104);
    if (*(s32 *)(vars + 36) != 0) {
        func_L01_004C70A8(vars, vars + 16, 0, 1, 1.0f);
    }
}
/* localdecomp:end func_L01_002FD090 */

/* localdecomp:start func_L01_002FD0C8 */
#include "vu0.h"
__asm__(".extern D_L01_001DC434, 4");
extern f32 D_L01_001DC434;
extern vu0_q D_L01_001E16C0[1] __attribute__((section(".sdata")));
/* Draw callback of the hook gadget: draws its electric arcs, then three pulsing glow billboards
   at its tip. */
void func_L01_002FD0C8(u8 *moby) {
    extern f32 func_0038DAB8(f32, f32);
    extern f32 func_0038D098(f32);
    extern u32 func_0038DBD8(u32, u32, f32);
    extern void func_L01_002FD818(u8 *);
    extern void func_003D9508(vu0_q *, s32, u32, s32, f32, f32, f32);
    f32 pulse, a, b, c;
    u32 x, y, z;
    D_L01_001DC434 = func_0038DAB8(D_L01_001DC434, 0.15f);
    pulse = (func_0038D098(D_L01_001DC434) + 1.0f) * 0.5f;
    a = pulse * 0.0625f + 0.0625f;
    b = pulse * 0.19999998807907104f + 0.15f;
    c = pulse * 0.125f + 0.125f;
    x = func_0038DBD8(0x2F007F00, 0x3F007F00, pulse);
    y = func_0038DBD8(0x2F7F7F7F, 0x5F7F7F7F, pulse);
    z = func_0038DBD8(0x10208040, 0x10208040, pulse);
    func_L01_002FD818(moby);
    func_003D9508(D_L01_001E16C0, 0x31, x, 1, c, 0.125f, 0.0f);
    func_003D9508(D_L01_001E16C0, 0x31, y, 1, a, 0.124f, 0.0f);
    func_003D9508(D_L01_001E16C0, 0xB, z, 1, b, 0.123f, 0.0f);
}
/* localdecomp:end func_L01_002FD0C8 */

/* localdecomp:start func_L01_002FD288 */
typedef struct {
    f32 pos[4], second[4], origin[4], attached[4];
    f32 angle[3], velocity[3], scale[3];
    f32 angle2[3], velocity2[3], scale2[3];
    s32 timer, source;
    u8 *target;
    s32 remaining, duration, finished;
} Effect_002FD288;
extern Effect_002FD288 D_L01_0026EAB0_002FD288[];
extern vu0_q D_L01_001E16C0[1] __attribute__((section(".sdata")));
/* Starts an electric arc from source to target lasting duration frames, in the first free of
   three slots, with random wobble for its two control points. Does nothing if all are busy. */
void func_L01_002FD288(s32 source, u8 *target, s32 duration) {
    extern f32 func_003824E0(f32, f32);
    extern f32 func_L01_00443A18(f32, f32);
    extern u8 *func_00382348(u8 *);
    extern void func_L01_00451290(u8 *, f32 *, s32);
    extern void func_0038CE20(f32 *, f32 *, f32);
    f32 offset[4] __attribute__((aligned(16)));
    Effect_002FD288 *arcs = D_L01_0026EAB0_002FD288;
    s32 i = 0;
    vu0_q *origin = D_L01_001E16C0;
    Effect_002FD288 *arc;
    u8 *damage_record;
    for (; i < 3; i++) {
        arc = &arcs[i];
        if (arc->source != 0) continue;
        arc->source = source;
        *(vu0_q *)arc->origin = *origin;
        arc->angle[0] = func_003824E0(-3.1415927f, 3.1415927f);
        arc->angle[1] = func_003824E0(-3.1415927f, 3.1415927f);
        arc->angle[2] = func_003824E0(-3.1415927f, 3.1415927f);
        arc->angle2[0] = func_003824E0(-3.1415927f, 3.1415927f);
        arc->angle2[1] = func_003824E0(-3.1415927f, 3.1415927f);
        arc->angle2[2] = func_003824E0(-3.1415927f, 3.1415927f);
        arc->velocity[0] = func_L01_00443A18(0.001f, 0.005f);
        arc->velocity[1] = func_L01_00443A18(0.001f, 0.005f);
        arc->velocity[2] = func_L01_00443A18(0.001f, 0.005f);
        arc->velocity2[0] = func_L01_00443A18(0.001f, 0.005f);
        arc->velocity2[1] = func_L01_00443A18(0.001f, 0.005f);
        arc->velocity2[2] = func_L01_00443A18(0.001f, 0.005f);
        arc->scale[0] = func_003824E0(3.25f, 4.75f) * 0.5f;
        arc->scale[1] = func_003824E0(3.25f, 4.75f) * 0.5f;
        arc->scale[2] = func_003824E0(3.25f, 4.75f) * 0.5f;
        arc->scale2[0] = func_003824E0(3.25f, 4.75f) * 0.5f;
        arc->scale2[1] = func_003824E0(3.25f, 4.75f) * 0.5f;
        arc->scale2[2] = func_003824E0(3.25f, 4.75f) * 0.5f;
        qzero(arc->pos);
        qzero(arc->second);
        arc->remaining = duration;
        arc->duration = duration;
        arc->timer = 12;
        arc->target = target;
        arc->finished = 0;
        damage_record = func_00382348(target);
        if (damage_record != 0) {
            func_L01_00451290(target, offset, 1);
            func_0038CE20(offset, offset, *(f32 *)(damage_record + 0x10));
            vec_add_ba(arc->attached, offset, target + 0x10);
        } else {
            *(vu0_q *)arc->attached = *(vu0_q *)(target + 0x10);
        }
        break;
    }
}
/* localdecomp:end func_L01_002FD288 */

/* localdecomp:start func_L01_002FD530 */
typedef struct {
    f32 pos[4], second[4], origin[4], attached[4];
    f32 angle[3], velocity[3], scale[3];
    f32 angle2[3], velocity2[3], scale2[3];
    s32 timer, source;
    u8 *target;
    s32 remaining, duration, finished;
} Effect_002FD530;
extern Effect_002FD530 D_L01_0026EAB0[];
extern vu0_q D_L01_001E16C0[1] __attribute__((section(".sdata")));
/* Advances the electric arcs that start at source: re-anchors them at the gadget's tip, wobbles
   their control points (slower once fully extended), stretches the far end towards the target
   and frees each slot 12 frames after it has arrived. */
void func_L01_002FD530(s32 source) {
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern u8 *func_00382348(u8 *);
    extern void func_L01_00451290(u8 *, f32 *, s32);
    extern void func_0038CDF8(f32 *, f32 *, f32 *, f32);
    extern s32 func_0038CAD0(s32 *);
    f32 offset[4] __attribute__((aligned(16)));
    vu0_q *origin = D_L01_001E16C0;
    Effect_002FD530 *arcs = D_L01_0026EAB0;
    s32 i;
    Effect_002FD530 *arc;
    u8 *damage_record;
    for (i = 0; i < 3; i++) {
        arc = &arcs[i];
        if (arc->source != source) continue;
        *(vu0_q *)arc->origin = *origin;
        if (arc->remaining) {
            arc->angle[0] = func_0038DAB8(arc->angle[0], arc->velocity[0] * 100.0f);
            arc->angle[1] = func_0038DAB8(arc->angle[1], arc->velocity[1] * 100.0f);
            arc->angle[2] = func_0038DAB8(arc->angle[2], arc->velocity[2] * 100.0f);
            arc->angle2[0] = func_0038DAB8(arc->angle2[0], arc->velocity2[0] * 100.0f);
            arc->angle2[1] = func_0038DAB8(arc->angle2[1], arc->velocity2[1] * 100.0f);
            arc->angle2[2] = func_0038DAB8(arc->angle2[2], arc->velocity2[2] * 100.0f);
        } else {
            arc->angle[0] = func_0038DAB8(arc->angle[0], arc->velocity[0] * 50.0f);
            arc->angle[1] = func_0038DAB8(arc->angle[1], arc->velocity[1] * 50.0f);
            arc->angle[2] = func_0038DAB8(arc->angle[2], arc->velocity[2] * 50.0f);
            arc->angle2[0] = func_0038DAB8(arc->angle2[0], arc->velocity2[0] * 50.0f);
            arc->angle2[1] = func_0038DAB8(arc->angle2[1], arc->velocity2[1] * 50.0f);
            arc->angle2[2] = func_0038DAB8(arc->angle2[2], arc->velocity2[2] * 50.0f);
        }
        arc->pos[0] = func_0038D098(arc->angle[0]) * arc->scale[0];
        arc->pos[1] = func_0038D0B0(arc->angle[1]) * arc->scale[1];
        arc->pos[2] = -func_0038D0B0(arc->angle[2]) * arc->scale[2];
        arc->second[0] = func_0038D098(arc->angle2[0]) * arc->scale2[0];
        arc->second[1] = func_0038D0B0(arc->angle2[1]) * arc->scale2[1];
        arc->second[2] = -func_0038D0B0(arc->angle2[2]) * arc->scale2[2];
        if (arc->target) {
            damage_record = func_00382348(arc->target);
            if (damage_record) {
                func_L01_00451290(arc->target, offset, 1);
                func_0038CE20(offset, offset, *(f32 *)(damage_record + 0x10));
                vec_add_ab(arc->attached, offset, arc->target + 0x10);
            } else {
                *(vu0_q *)arc->attached = *(vu0_q *)(arc->target + 0x10);
            }
            func_0038CDF8(arc->attached, arc->origin, arc->attached, 1.0f - (f32)arc->remaining / (f32)arc->duration);
        }
        if (func_0038CAD0(&arc->remaining)) {
            if (!arc->finished) arc->finished = 1;
            if (func_0038CAD0(&arc->timer)) arc->source = 0;
        }
    }
}
/* localdecomp:end func_L01_002FD530 */

/* localdecomp:start func_L01_002FD818 */
extern void func_L01_002FDA10(u8 *, void *);
extern void func_003D9508(vu0_q *, s32, u32, s32, f32, f32, f32);
/* Draws the electric arcs that start at source, adding three glows at the far end of those that
   have reached their target. */
void func_L01_002FD818(u8 *source) {
    s32 i;
    Effect_002FD530 *arc;

    for (i = 0; i < 3; i++) {
        Effect_002FD530 *arcs = D_L01_0026EAB0;
        arc = &arcs[i];
        if (arc->source == (s32)source) {
            func_L01_002FDA10(source, arc);
            if (arc->remaining == 0) {
                func_003D9508((vu0_q *)arc->attached, 0x31, 0x3F007F00, 1, func_003824E0(0.125f, 0.25f) * 5.0f, 1.25f, 0.0f);
                func_003D9508((vu0_q *)arc->attached, 0x31, 0x5F7F7F7F, 1, func_003824E0(0.0625f, 0.125f) * 5.0f, 1.24f, 0.0f);
                func_003D9508((vu0_q *)arc->attached, 0xB, 0x10003F00, 1, func_003824E0(0.15f, 0.35f) * 5.0f, 1.23f, 0.0f);
            }
        }
    }
}
/* localdecomp:end func_L01_002FD818 */

/* localdecomp:start func_L01_002FD988 */
/* Fills a quad buffer with the default GS tag words, texture coordinates and a unit square in
   the y-z plane. */
void func_L01_002FD988(f32 *quad) {
    *(long *)(quad + 32) = 0x0000FF9000000260L;
    *(long *)(quad + 28) = 0;
    quad[20] = 0.0f;
    quad[21] = 0.0f;
    quad[22] = 1.0f;
    quad[23] = 0.0f;
    quad[24] = 0.0f;
    quad[25] = 1.0f;
    quad[26] = 1.0f;
    quad[27] = 1.0f;
    quad[2] = -1.0f;
    quad[6] = 1.0f;
    quad[10] = -1.0f;
    quad[14] = 1.0f;
    quad[1] = -1.0f;
    quad[5] = -1.0f;
    quad[9] = 1.0f;
    quad[13] = 1.0f;
    quad[0] = 0.0f;
    quad[4] = 0.0f;
    quad[8] = 0.0f;
    quad[12] = 0.0f;
    quad[3] = 1.0f;
    quad[7] = 1.0f;
    quad[11] = 1.0f;
    quad[15] = 1.0f;
}
/* localdecomp:end func_L01_002FD988 */

/* localdecomp:start func_L01_002FDA10 */
#include "vu0.h"
/* Draws one electric arc: samples 24 points on a cubic curve between its two ends, jitters them
   and draws them as a ribbon that is brighter while the arc's fade timer is 6 or more. */
void func_L01_002FDA10(u8 *source, void *arc_ptr) {
    extern void func_L01_00445208_002FDA10(void *, void *, void *, void *, void *, f32);
    extern f32 func_003824E0(f32, f32);
    extern void func_0038CF68(void *, void *, f32);
    extern s32 func_00382498(s32, s32);
    extern void func_L01_002FDC18_002FDA10(void *, s32, void *, s32);
    Effect_002FD530 *arc = (Effect_002FD530 *)arc_ptr;
    vu0_q points[25];
    vu0_v4 control_a, control_b, jitter;
    vu0_q *out = points;
    s32 i;
    for (i = 0; i < 24; i++, out++) {
        /* both ends go into VU0 registers first; the "j" class has only vf1 and vf2, so the second
           is spilled to the stack around the first sum (retail's sqc2/lqc2 at sp+0x1C0) */
        vu0_q qo, qe, qa, qb;
        __asm__("lqc2 %0, %1" : "=j"(qo) : "m"(*(vu0_v4 *)arc->origin));
        __asm__("lqc2 %0, %1" : "=j"(qe) : "m"(*(vu0_v4 *)arc->attached));
        *(vu0_q *)&control_a = *(vu0_q *)arc->pos;
        *(vu0_q *)&control_b = *(vu0_q *)arc->second;
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)&control_a));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qo));
        __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&control_a) : "j"(qa));
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)&control_b));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qb) : "j"(qb), "j"(qe));
        __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&control_b) : "j"(qb));
        func_L01_00445208_002FDA10(out, arc->origin, arc->attached, &control_a, &control_b, (f32)i / 23.0f);
        jitter.w = 0.0f;
        jitter.x = func_003824E0(-1.0f, 1.0f);
        jitter.y = func_003824E0(-1.0f, 1.0f);
        jitter.z = func_003824E0(-1.0f, 1.0f);
        func_0038CF68(&jitter, &jitter, 0.075f);
        vec_add_ab(out, out, &jitter);
    }
    if (arc->timer >= 6) func_L01_002FDC18_002FDA10(source, func_00382498(64, 128), points, 25);
    else func_L01_002FDC18_002FDA10(source, func_00382498(0, 64), points, 25);
}
/* localdecomp:end func_L01_002FDA10 */

/* localdecomp:start func_L01_002FDBD8 */
/* Sets the last of n points by continuing the line through the two before it. */
void func_L01_002FDBD8(f32 (*points)[4], s32 count) {
    f32 step[4];

    vec_sub_ab(step, points[count - 2], points[count - 3]);
    vec_add_ab(points[count - 1], points[count - 2], step);
}
/* localdecomp:end func_L01_002FDBD8 */

/* localdecomp:start func_L01_002FDC18 */
#include "vu0.h"
/* Draws a list of points as a camera-facing ribbon made of two layers, a thin core and a wider
   glow with a scrolling texture. alpha is the blend strength; the glow gets a third of it. */
void func_L01_002FDC18(s32 unused, s32 alpha, f32 (*points)[4], s32 count) {
    extern unsigned long func_00389598(s32);
    extern void func_L01_002FDBD8(f32 (*)[4], s32);
    extern void func_L01_002FD988(f32 *);
    extern void func_0038CE20(f32 *, f32 *, f32);
    extern void func_0038CF68(f32 *, f32 *, f32);
    extern void func_0038CE90(f32 *, f32 *, f32 *);
    extern void func_0038D028(f32 *, f32 *, f32 *);
    extern void func_003D2DA0(f32 *, s32, s32);
    f32 core_quad[36] __attribute__((aligned(16)));
    f32 glow_quad[36] __attribute__((aligned(16)));
    f32 axis[4] __attribute__((aligned(16)));
    f32 eye[4] __attribute__((aligned(16)));
    f32 side[4] __attribute__((aligned(16)));
    f32 pos[4] __attribute__((aligned(16)));
    f32 core_edge[4] __attribute__((aligned(16)));
    f32 glow_edge[4] __attribute__((aligned(16)));
    s32 i;
    s32 edgeColour = 0x8000FF00;
    unsigned long texture;
    f32 u, v;
    f32 k;
    texture = func_00389598(43);
    *(unsigned long *)(core_quad + 28) = 0;
    *(unsigned long *)(core_quad + 32) = 0x0000FF9000000260UL;
    *(unsigned long *)(core_quad + 34) = ((unsigned long)(u32)alpha << 32) | 104;
    *(s32 *)(core_quad + 17) = 0x7FFFFFFF;
    *(s32 *)(core_quad + 16) = 0x7FFFFFFF;
    *(unsigned long *)(core_quad + 30) = texture;
    texture = func_00389598(43);
    *(unsigned long *)(glow_quad + 28) = 0;
    *(unsigned long *)(glow_quad + 32) = 0x0000FF9000000260UL;
    *(unsigned long *)(glow_quad + 34) = ((unsigned long)(u32)(alpha / 3) << 32) | 104;
    *(unsigned long *)(glow_quad + 30) = texture;
    *(vu0_q *)core_edge = 0;
    *(vu0_q *)glow_edge = 0;
    core_edge[2] = 0.05f;
    glow_edge[2] = 0.2f;
    *(s32 *)(core_quad + 17) = edgeColour;
    *(s32 *)(glow_quad + 16) = edgeColour;
    core_edge[3] = 1.0f; glow_edge[3] = 1.0f;
    func_L01_002FDBD8(points, count);
    func_L01_002FD988(core_quad);
    func_L01_002FD988(glow_quad);
    core_quad[20]=0.0f; core_quad[21]=0.0f; core_quad[22]=0.0f; core_quad[23]=1.0f;
    core_quad[24]=1.0f; core_quad[25]=0.0f; core_quad[26]=1.0f; core_quad[27]=1.0f;
    glow_quad[20]=0.0f; glow_quad[21]=0.0f; glow_quad[22]=0.0f; glow_quad[23]=1.0f;
    glow_quad[24]=0.33f; glow_quad[25]=0.0f; glow_quad[26]=0.33f; glow_quad[27]=1.0f;
    vec_sub_ba(axis, points[1], points[0]);
    func_0038CF68(axis, axis, 1.0f);
    vec_sub_ab(eye, (f32 *)&D_L01_001E29C0, points[0]);
    func_0038CE90(side, eye, axis);
    func_0038CF68(side, side, 1.0f);
    /* axis, eye, side and pos are used together as the matrix that places each cross-section. */
    func_0038CE90(eye, axis, side);
    *(vu0_q *)pos = *(vu0_q *)points[0];
    *(vu0_q *)core_quad = *(vu0_q *)core_edge;
    func_0038CE20(core_quad + 4, core_quad, -1.0f);
    func_0038D028(core_quad, core_quad, axis);
    func_0038D028(core_quad + 4, core_quad + 4, axis);
    *(vu0_q *)glow_quad = *(vu0_q *)glow_edge;
    func_0038CE20(glow_quad + 4, glow_quad, -1.0f);
    func_0038D028(glow_quad, glow_quad, axis);
    func_0038D028(glow_quad + 4, glow_quad + 4, axis);
    for (i = 1; i < count - 1; i++) {
        *(vu0_q *)(core_quad + 8) = *(vu0_q *)core_edge;
        func_0038CE20(core_quad + 12, core_quad + 8, -1.0f);
        *(vu0_q *)(glow_quad + 8) = *(vu0_q *)glow_edge;
        func_0038CE20(glow_quad + 12, glow_quad + 8, -1.0f);
        vec_sub_ab(axis, points[i + 1], points[i]);
        func_0038CF68(axis, axis, 1.0f);
        vec_sub_ab(eye, (f32 *)&D_L01_001E29C0, points[i]);
        func_0038CE90(side, eye, axis);
        func_0038CF68(side, side, 1.0f);
        func_0038CE90(eye, axis, side);
        *(vu0_q *)pos = *(vu0_q *)points[i];
        func_0038D028(core_quad + 8, core_quad + 8, axis);
        func_0038D028(core_quad + 12, core_quad + 12, axis);
        func_0038D028(glow_quad + 8, glow_quad + 8, axis);
        k = 0.33f;
        func_0038D028(glow_quad + 12, glow_quad + 12, axis);
        *(s32 *)(core_quad + 19) = 0x7F7F7F7F;
        *(s32 *)(core_quad + 18) = 0x7F7F7F7F;
        *(s32 *)(glow_quad + 19) = edgeColour;
        *(s32 *)(glow_quad + 18) = edgeColour;
        func_003D2DA0(core_quad, 0, 0);
        func_003D2DA0(glow_quad, 0, 0);
        u = i * k;
        v = u + k;
        if (u >= 1.0f) { u -= 1.0f; v -= 1.0f; }
        glow_quad[20] = u; glow_quad[24] = v; glow_quad[22] = u; glow_quad[26] = v;
        *(vu0_q *)core_quad = *(vu0_q *)(core_quad + 8);
        *(vu0_q *)(core_quad + 4) = *(vu0_q *)(core_quad + 12);
        *(vu0_q *)glow_quad = *(vu0_q *)(glow_quad + 8);
        *(vu0_q *)(glow_quad + 4) = *(vu0_q *)(glow_quad + 12);
    }
}
/* localdecomp:end func_L01_002FDC18 */

/* localdecomp:start func_L01_002FE0A0 */
extern f32 D_L01_001D66B0;
extern u8 *D_L01_00221208[];
/* Spawns sparks at pos: half the time a large ember at the point, and half the time a smaller
   one jittered by up to 0.04 units. The second argument is not used. */
void func_L01_002FE0A0(f32 *pos, f32 *unused, f32 size) {
    extern s32 func_00382468(s32);
    extern f32 func_L01_00443A18(f32, f32);
    extern u8 *func_L01_0046A610(f32 *, f32 *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
    f32 point[4];
    u8 *p;
    size *= 210000.0f;
    if (func_00382468(2)) {
        s32 spin = (s32)func_L01_00443A18(1.0f, -1.0f);
        p = func_L01_0046A610(pos, &D_L01_001D66B0, 2, 6, 0x20FF40, spin, size * 6.0f, 500.0f, 1.0f, 0.0f, 2.0f);
        if (p) p[2] = D_L01_00221208[0][1];
    }
    point[0] = pos[0] + func_L01_00443A18(0.0f, 0.04f);
    point[1] = pos[1] + func_L01_00443A18(0.0f, 0.04f);
    point[2] = pos[2] + func_L01_00443A18(0.0f, 0.04f);
    if (func_00382468(2)) {
        s32 spin = (s32)func_L01_00443A18(1.0f, -1.0f);
        p = func_L01_0046A610(point, &D_L01_001D66B0, 2, 127, 0x20FF40, spin, size * 2.4f, 500.0f, 1.0f, 0.0f, 2.0f);
        if (p) {
            p[3] = func_00382468(2) ? 72 : 68;
            p[2] = D_L01_00221208[0][0];
        }
    }
}
/* localdecomp:end func_L01_002FE0A0 */

/* localdecomp:start func_L01_002FE280 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_002FE280;
typedef struct {
    V4_002FE280 v[4];
    u32 col[4];
    f32 uv[4][2];
    unsigned long tag[4];
} Q_002FE280;
typedef struct {
    u8 pad0[0x14];
    u8 *hook;
    f32 wave_phase;
    f32 wave_length;
    f32 wave_amplitude;
    f32 uv_scroll;
} P_002FE280;
__asm__(".extern D_L01_001DC438, 4");
extern s32 D_L01_001DC438;
__asm__(".extern D_L01_001DC43C, 4");
extern s32 D_L01_001DC43C;
__asm__(".extern D_L01_001DC440, 4");
extern s32 D_L01_001DC440;
__asm__(".extern D_L01_001DC444, 4");
extern s32 D_L01_001DC444;
__asm__(".extern D_L01_001DC448, 4");
extern u32 D_L01_001DC448;
__asm__(".extern D_L01_001DC44C, 4");
extern s32 D_L01_001DC44C;
__asm__(".extern D_L01_001DC450, 4");
extern s32 D_L01_001DC450;
extern f32 D_L01_001E2880[];
extern u8 *D_L01_0022116C[];
extern unsigned long func_00389598(int);
extern void func_003C2F58(void *, s32, void *);
extern f32 func_0038CEA8(void *);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_L01_00443A18(f32, f32);
extern f32 func_003824E0(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern s32 func_00382498(s32, s32);
extern u8 *func_L01_004713C8(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern void func_003D9508(vu0_q *, s32, u32, s32, f32, f32, f32);
extern void func_0038CE90(void *, void *, void *);
extern f32 func_0038DB48(f32);
extern void func_003D2DA0(void *, s32, s32);
extern void func_L01_002FE0A0(f32 *, f32 *, f32);

/* Draw callback for the tether beam from the hook back to the gadget's tip: two layered ribbons
   with a scrolling texture and a sine wobble, plus sparks and glows at the hook end. */
void func_L01_002FE280(u8 *moby) {
    Q_002FE280 q;
    V4_002FE280 start;
    V4_002FE280 cur;
    V4_002FE280 end;
    V4_002FE280 direction;
    V4_002FE280 side;
    V4_002FE280 up;
    V4_002FE280 tmp;
    V4_002FE280 to;
    V4_002FE280 off;
    V4_002FE280 joint;
    V4_002FE280 pos;
    V4_002FE280 vel;
    P_002FE280 *vars;
    s32 i;
    s32 n;
    f32 ang;
    f32 dang;
    f32 width;
    f32 length;
    f32 travelled;
    f32 step;
    f32 wave;
    f32 s;
    f32 sn;
    f32 a;
    f32 amp;
    f32 sc;
    u8 *r;
    s32 k;
    unsigned long tex;
    unsigned long t2 = 0xFF9000000260;

    vars = *(P_002FE280 **)(moby + 0x68);
    if (vars == 0) {
        return;
    }
    vars->uv_scroll += 0.2f;
    if (vars->uv_scroll >= 3.0f) {
        vars->uv_scroll = 0.0f;
    }
    func_003C2F58(moby, 1, &joint);
    func_L01_002FE0A0((f32 *)&joint, &D_L01_001D66B0, 0.25f);
    for (i = 0; i < 2; i++) {
        if (i == 1) {
            D_L01_001DC44C = D_L01_001DC450;
            D_L01_001DC448 = 0x3020FF20;
            width = 0.11f;
        } else {
            D_L01_001DC44C = 0x45;
            D_L01_001DC448 = 0x80208040;
            width = 0.05f;
        }
        tex = func_00389598(D_L01_001DC44C);
        q.col[3] = D_L01_001DC448;
        q.col[2] = D_L01_001DC448;
        q.col[1] = D_L01_001DC448;
        q.col[0] = D_L01_001DC448;
        q.tag[1] = tex;
        q.tag[3] = (long)D_L01_001DC438 | ((long)D_L01_001DC43C << 2) | ((long)D_L01_001DC440 << 4)
                 | ((long)D_L01_001DC444 << 6) | 0xFF00000000;
        q.tag[2] = t2;
        q.tag[0] = 0;
        q.uv[0][0] = vars->uv_scroll + 0.0f;
        q.uv[0][1] = 0.0f;
        q.uv[1][0] = vars->uv_scroll + 1.0f;
        q.uv[1][1] = 0.0f;
        q.uv[2][0] = vars->uv_scroll + 0.0f;
        q.uv[2][1] = 1.0f;
        q.uv[3][0] = vars->uv_scroll + 1.0f;
        q.uv[3][1] = 1.0f;
        func_003C2F58(moby, 1, &end);
        start = *(V4_002FE280 *)(vars->hook + 0x10);
        cur = start;
        dang = func_0038D160(D_L01_001E2880[0x140 / 4] - *(f32 *)(moby + 0x10),
                            D_L01_001E2880[0x144 / 4] - *(f32 *)(moby + 0x14));
        n = func_L01_00443A18(2.0f, 5.0f);
        pos.x = *(f32 *)(moby + 0x10) + func_003824E0(-0.01f, 0.01f);
        pos.y = *(f32 *)(moby + 0x14) + func_003824E0(-0.01f, 0.01f);
        pos.z = *(f32 *)(moby + 0x18) + func_003824E0(-0.01f, 0.01f);
        s = func_003824E0(0.4f, 0.6f);
        sc = func_003824E0(4.5f, 6.0f);
        ang = func_0038DAB8(dang, func_L01_00443A18(0.0f, 1.3962634f));
        sc *= 0.020000001f;
        vel.x = func_0038D098(ang) * sc;
        vel.y = func_0038D0B0(ang) * sc;
        vel.z = 0.0f;
        vel.z = func_003824E0(0.0f, 0.5f);
        vel.z *= 0.020000001f;
        func_L01_004713C8(&start, &vel, (func_00382498(15, 25) * 5 + 2) / 6, 0x40FF7F, n, 0x7F, 0x7F,
                          s * 210000.0f, 2100.0f, 0.0064000003f, 6);
        n = -(n * 2);
        k = func_00382498(15, 25);
        s *= 3.0f;
        r = func_L01_004713C8(&start, &vel, (k * 5 + 2) / 6, 0xFF20, n, 0x30, 0x30,
                              s * 210000.0f, 4200.0f, 0.0064000003f, 0);
        if (r != 0) {
            r[2] = D_L01_0022116C[0][0];
        }
        func_003D9508((vu0_q *)&start, 0x31, 0x2F208040, 1, 0.25f, 0.125f, 0.0f);
        func_003D9508((vu0_q *)&start, 0x31, 0x2F208040, 1, 0.4f, 0.124f, 0.0f);
        func_003D9508((vu0_q *)&start, 0xB, 0x2F007F00, 1, 0.55f, 0.123f, 0.0f);
        vec_sub_ab(&direction, &end, &start);
        length = func_0038CEA8(&direction);
        tmp = direction;
        tmp.z -= 0.1f;
        func_0038CE90(&side, &direction, &tmp);
        func_0038CE90(&up, &direction, &side);
        q.v[0] = start;
        q.v[2] = start;
        q.v[2].z += width;
        q.v[0].z -= width;
        amp = func_0038D098(func_0038DB48(vars->wave_phase));
        travelled = 0.0f;
        while (travelled < length) {
            step = 0.4f;
            if (length - travelled < step) {
                step = length - travelled;
            }
            travelled += step;
            a = travelled * 3.1415927f;
            sn = func_0038D0B0(a / length);
            wave = func_0038D0B0(func_0038DB48(a / vars->wave_length)) * sn;
            wave *= amp;
            wave *= vars->wave_amplitude;
            func_0038CF68(&direction, &direction, step);
            vec_add_ab(&cur, &cur, &direction);
            q.v[1] = cur;
            q.v[3] = cur;
            vec_sub_ba(&to, &D_L01_001E29C0, &cur);
            func_0038CE90(&off, &to, &direction);
            func_0038CF68(&off, &off, width);
            vec_add_ab(&q.v[1], &q.v[1], &off);
            vec_sub_ab(&q.v[3], &q.v[3], &off);
            func_0038CF68(&tmp, &side, wave);
            vec_add_ab(&q.v[1], &q.v[1], &tmp);
            vec_add_ab(&q.v[3], &q.v[3], &tmp);
            func_003D2DA0(&q, 0, 1);
            start = cur;
            q.v[0] = q.v[1];
            q.v[2] = q.v[3];
        }
    }
}
/* localdecomp:end func_L01_002FE280 */
