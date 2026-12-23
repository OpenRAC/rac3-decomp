#include "common.h"

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    f32 f24;
} Vec_00349D18;
typedef struct {
    u8 pad[0x68];
    Vec_00349D18 *w68;
} Obj_00349D18;

extern f32 D_L31_001DD018;
extern float D_L31_001DD09C;
extern float D_L31_001DD0A0;
extern u8 D_L31_001D66B0[8];
extern void func_L30_0034CB68(s32, u8 *, s32, s32, s32, s32, float, float);

/* localdecomp:start func_L31_0034BB58 */
/* log:
 * v1: first draft, vu0.h helpers (j-form)
 */
#include "vu0.h"

__asm__(".extern D_L31_001DD218, 4");
__asm__(".extern D_L31_001DD224, 4");
__asm__(".extern D_L31_001DD220, 4");

extern f32 D_L31_001DD218;
extern f32 D_L31_001DD224;
extern f32 D_L31_001DD220;
extern f32 D_L31_001E12B4;
extern vu0_v4 D_L31_001E22A0;
extern void func_L31_0034BA10(void *, vu0_v4 *, f32);
extern f32 func_0038DB48(f32);
extern f32 func_0038D0B0(f32);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);

/* Writes to out the point at fraction t of the boss's path, pushed sideways by a sine wave that
   varies with the distance along the path, so that the body wriggles. */
void func_L31_0034BB58(void *moby, vu0_v4 *out, f32 t) {
    vu0_v4 sideways;
    vu0_v4 point;
    vu0_v4 ahead;
    vu0_v4 behind;
    vu0_v4 tangent;
    f32 ahead_t;
    f32 behind_t;
    f32 wave_offset;

    if (t > 1.0f) {
        t = 1.0f;
    } else if (t < 0.0f) {
        t = 0.0f;
    }
    ahead_t = t + D_L31_001DD218;
    if (ahead_t > 1.0f) {
        ahead_t = 1.0f;
    }
    behind_t = t - D_L31_001DD218;
    if (behind_t < 0.0f) {
        behind_t = 0.0f;
    }
    func_L31_0034BA10(moby, &ahead, ahead_t);
    func_L31_0034BA10(moby, &point, t);
    func_L31_0034BA10(moby, &behind, behind_t);
    wave_offset = D_L31_001DD220 * func_0038D0B0(func_0038DB48(D_L31_001E12B4 * 6.2831855f * D_L31_001DD224 * t));
    vec_sub_ba(&tangent, &ahead, &behind);
    func_0038CE90(&sideways, &tangent, &D_L31_001E22A0);
    func_0038CF68(&sideways, &sideways, wave_offset);
    vec_add_ab(out, &point, &sideways);
}
/* localdecomp:end func_L31_0034BB58 */

/* localdecomp:start func_L31_0034BCA8 */
#include "vu0.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_0034BCA8;

typedef struct {
    void *owner;
    u8 pad4[0x4];
    s32 w8;
} Cv_0034BCA8;

typedef struct {
    u8 pad0[0x68];
    Cv_0034BCA8 *vars;
} Child_0034BCA8;

typedef struct {
    u8 pad0[0xD4];
    s32 timer;
    u8 padD8[0x158 - 0xD8];
    Child_0034BCA8 *child;
} Vars_0034BCA8;

typedef struct {
    u8 pad0[0x68];
    Vars_0034BCA8 *vars;
} Moby_0034BCA8;

typedef struct {
    vu0_q colour;
    u8 pad10[0x30];
} Row_0034BCA8;

__asm__(".extern D_L31_001DD250, 4");
__asm__(".extern D_L31_001DD1FC, 4");
extern s32 D_L31_001DD250;
extern f32 D_L31_001DD1FC;
extern void *D_L31_001E12D0[] __attribute__((section(".sdata")));
extern Row_0034BCA8 D_L31_00284130[];

/* Runs one frame of the boss's death: a position moving from joint 30 down to joint 0 as the
   timer runs out spawns explosions and throws off body pieces, and shrinks the joints near it
   through their joint layers. */
/* t is one temporary used twice: the integer part of pos in the then-block, then the loop divisor
 * read once before the loop. Retail keeps both values in $f1, one after the other, as one variable
 * does; with the divisor read inside the loop, cse merges the two cvt.s.w (2 rows). */
void func_L31_0034BCA8(Moby_0034BCA8 *moby) {
    extern s32 func_L01_003303B8(V4_0034BCA8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                                 s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                                 s32, s32);
    extern void func_L31_0034ADF0(Moby_0034BCA8 *, V4_0034BCA8 *, s32);
    extern void func_003C2F58(void *, s32, void *);
    extern void func_0038CE20(void *, void *, f32);
    Vars_0034BCA8 *vars = moby->vars;
    Cv_0034BCA8 *pieces_vars = vars->child->vars;
    V4_0034BCA8 point;
    V4_0034BCA8 next_point;
    V4_0034BCA8 joint_scale;
    f32 progress;
    f32 joint_pos;
    f32 frac;
    f32 joint_f;
    f32 t;
    s32 piece;
    s32 joint;
    s32 i;

    progress = 1.0f - (f32)vars->timer / (f32)D_L31_001DD250;
    piece = progress / 0.0714286f;
    joint_pos = (1.0f - progress) * 30.0f;
    if ((pieces_vars != 0 && D_L31_001E12D0[piece] == 0) || (pieces_vars->owner == moby && pieces_vars->w8 == 0)) {
        joint = joint_pos;
        func_003C2F58(moby, joint, &point);
        func_003C2F58(moby, joint + 1, &next_point);
        t = cvtws_asm(joint_pos);
        joint_f = t;
        joint_f = cvtsw_asm(joint_f);
        if (joint_pos - joint_f != 0.0f) {
            t = cvtsw_asm(t);
            frac = joint_pos - t;
            func_0038CE20(&next_point, &next_point, frac);
            func_0038CE20(&point, &point, 1.0f - frac);
            vec_add_ab(&point, &point, &next_point);
        }
        func_L01_003303B8(&point, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, 0.9f, 0.0f, 0.0f, 2.0f,
                          1, 1, 0, 0, 1, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                          0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        func_L31_0034ADF0(moby, &point, piece);
    }
    t = D_L31_001DD1FC;
    for (i = 0; i < 30; i++) {
        joint_f = i;
        if (joint_pos < joint_f) {
            D_L31_00284130[i].colour = *(vu0_q *)D_L31_001D66B0;
        } else {
            joint_f = fabs_asm(joint_f - joint_pos) / t;
            if (1.0f < joint_f) {
                joint_f = 1.0f;
            }
            joint_scale.x = joint_scale.y = joint_scale.z = joint_f;
            D_L31_00284130[i].colour = *(vu0_q *)&joint_scale;
        }
    }
}
/* localdecomp:end func_L31_0034BCA8 */

/* localdecomp:start func_L31_0034BF90 */
#include "vu0.h"

typedef struct {
    f32 pos[4];
    u8 pad10[0x10];
    u8 state;
    u8 pad21[0x3];
    struct Cls_0034BF90 *cls;
    u8 pad28[0x4];
    f32 f2C;
    u8 pad30[0x13];
    u8 b43;
    u8 pad44[0x1C];
    u8 flags;
    u8 pad61[0x7];
    struct Vars_0034BF90 *vars;
    u8 pad6C[0x3C];
    u8 bA8;
    u8 padA9[0x17];
    u8 c0[0x30];
    u8 f0[0x10];
} Moby_0034BF90;

typedef struct Cls_0034BF90 {
    u8 pad0[0x24];
    f32 f24;
} Cls_0034BF90;

typedef struct {
    u8 pad0[0x20];
    Moby_0034BF90 *moby;
    u8 pad24[0x8];
    f32 f2C;
} Hit_0034BF90;

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0x89];
    s16 oClass;
} Other_0034BF90;

typedef struct Vars_0034BF90 {
    u8 pad0[0x30];
    f32 health;
    s16 max_health;
    u8 pad36[0xE];
    u8 b44;
    u8 pad45[0x2B];
    u8 w70[0x7];
    u8 b77;
    u8 pad78[0x60];
    s32 hit_cooldown;
    u8 padDC[0x34];
    u8 w110[0xC];
    s32 w11C;
    u8 pad120[0x20];
    u8 w140[0x10];
    Other_0034BF90 *w150;
    s32 w154;
} Vars_0034BF90;

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_0034BF90;

extern u8 D_001A4C60[];
extern s32 D_L31_001DD1B0;
__asm__(".extern D_L31_001DD1B0, 4");
extern f32 D_L31_001DD214;
__asm__(".extern D_L31_001DD214, 4");
extern s32 D_L31_001DD258;
__asm__(".extern D_L31_001DD258, 4");
extern f32 D_L31_001DD29C;
__asm__(".extern D_L31_001DD29C, 4");
extern V4_0034BF90 D_L31_001E12C0 __attribute__((section(".sdata")));
extern f32 D_L31_001E14F0;
extern f32 D_L31_001E14F4;
extern f32 D_L31_001E14F8;
extern f32 D_L31_001E14FC;
extern f32 D_L31_001E1500;
extern f32 D_L31_001E1504;

extern Hit_0034BF90 *func_L01_00447490(void *, s32, s32);
extern void func_L01_0044ABD0(void *, void *);
extern s32 func_L01_004AAC98(s32, s32, s32, s32);
extern void func_003C4A40(void *, void *);
extern void func_L01_004D5C70(void *, void *);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_003C2F58(void *, s32, void *);
extern int func_L30_0034D8D8(void *, float);
extern f32 func_0038CF00(void *, void *);
extern s32 func_0038CAD0(void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_L31_003478E8(void *, void *, void *, f32, f32, f32, f32, f32, f32, f32, s32);
extern void func_0038D308(void *, void *);
extern void func_L31_00412DF0(void *);
extern s32 func_L01_004450F0(void *, s32, s32);

/* Per-frame upkeep of the boss's body: takes damage from hits, plays a sound when the head
   leaves view near the hero, switches to the dying state once health is gone and both ends are
   in view, makes every joint damaging, updates the animation and health meter, and sets the
   bounding sphere around the body. */
void func_L31_0034BF90(Moby_0034BF90 *moby) {
    Vars_0034BF90 *vars = moby->vars;
    Hit_0034BF90 *hit;
    V4_0034BF90 head_pos;
    V4_0034BF90 tail_pos;
    V4_0034BF90 away;
    V4_0034BF90 joint_pos;
    s32 joint;
    u8 state;

    hit = func_L01_00447490(moby, 0x10000, 0);
    func_L01_0044ABD0(moby, vars->w70);
    if (hit != 0) {
        if (0.0f < hit->f2C && moby->state != 0x42 && hit->moby != 0) {
            s16 source_class = ((Other_0034BF90 *)hit->moby)->oClass;
            if ((source_class == 0x1363 || source_class == 0x1EF9 || source_class == 0x15C6) && vars->hit_cooldown == 0) {
                vars->health -= hit->f2C;
                if (!(vars->health <= 0.0f)) {
                    func_L01_004AAC98(2, 0, hit->moby ? (s32)hit->moby : (s32)moby, 0x165E);
                    vars->b77 = 0xFF;
                    func_003C4A40(moby, vars->w70);
                    vars->hit_cooldown = D_L31_001DD258;
                    func_L01_004D5C70(moby, hit);
                    if (moby->b43 != 1) {
                        func_003C3A10(moby, 1, 0, (D_L31_001DD1B0 * 5 + 2) / 6);
                    }
                }
            }
        }
        moby->bA8 = 0xFF;
    }
    func_003C2F58(moby, 0, &head_pos);
    if (func_L30_0034D8D8(&head_pos, 1.5f)) {
        vars->w11C = 1;
    } else {
        if (vars->w11C != 0) {
            u8 *hero = D_001A4C60;
            if (func_0038CF00(&head_pos, hero) < 30.0f) {
                func_L01_004AAC98(6, 0, *(s32 *)(hero + 0x2540), 0x165E);
            }
        }
        vars->w11C = 0;
    }
    func_003C2F58(moby, 0x1E, &tail_pos);
    state = moby->state;
    if (state != 0x42 && state != 4 && state != 0xFE && state != 0xFD && vars->health <= 0.0f) {
        if (func_L30_0034D8D8(&head_pos, 1.5f) && func_L30_0034D8D8(&tail_pos, 1.5f)) {
            func_L01_004450F0(moby, 4, -1);
        }
    }
    func_0038CAD0(&vars->hit_cooldown);
    func_0038CAD0(vars->w110);
    state = moby->state;
    if (state != 0x42 && state != 4 && state != 1 && state != 5 && state != 6 && state != 0xFD && state != 0xFE && vars->hit_cooldown == 0) {
        for (joint = 0; joint < 0x1F; joint++) {
            func_003C2F58(moby, joint, &joint_pos);
            vec_sub_ba(&away, D_001A4C60, &joint_pos);
            func_0038CF68(&away, &away, 1.0f);
            func_L30_0034CB68((s32)moby, (u8 *)&away, 1, -1, (s32)&joint_pos, 0, (f32)vars->b44,
                              D_L31_001DD214 * moby->f2C / moby->cls->f24);
        }
    }
    if (vars->w150 != 0) {
        if ((u8)(vars->w150->state + 3) < 2) {
            vars->w150 = 0;
        } else {
            func_L31_003478E8(vars->w150, (u8 *)vars->w150 + 0x10, vars->w140, -0.0095f, 0.5f, 0.07f, 0.05f, 0.05f, 0.08f, 0.0f, 0);
        }
    }
    if (moby->flags & 2) {
        state = moby->state;
        if (state == 4 || state == 0x42) {
            if (moby->b43 != 1) {
                func_003C3A10(moby, 1, 0, (D_L31_001DD1B0 * 5 + 2) / 6);
            }
        } else if (moby->b43 != 0) {
            func_003C3A10(moby, 0, 0, (D_L31_001DD1B0 * 5 + 2) / 6);
        }
    }
    if (vars->w154 == 0 && (state = moby->state) != 0x42 && state != 4 && state != 0 && state != 5 && state != 6) {
        /* The health meter is split into three parts. */
        s32 third = vars->max_health / 3;
        D_L31_001E14F4 = third;
        D_L31_001E14FC = third;
        D_L31_001E1504 = (f32)vars->max_health - D_L31_001E14F4 - D_L31_001E14FC;
        D_L31_001E14F0 = vars->health - D_L31_001E14F4 - D_L31_001E1504;
        if (D_L31_001E14F0 < 0.0f) {
            D_L31_001E14F0 = 0.0f;
        }
        D_L31_001E14F8 = vars->health - D_L31_001E1504;
        if (D_L31_001E14F8 > D_L31_001E14FC) {
            D_L31_001E14F8 = D_L31_001E14FC;
        } else if (D_L31_001E14F8 < 0.0f) {
            D_L31_001E14F8 = 0.0f;
        }
        D_L31_001E1500 = vars->health;
        if (D_L31_001E1500 > D_L31_001E1504) {
            D_L31_001E1500 = D_L31_001E1504;
        } else if (D_L31_001E1500 < 0.0f) {
            D_L31_001E1500 = 0.0f;
        }
    } else if (vars->w154 == 0) {
        D_L31_001E14F4 = 0.0f;
    }
    moby->pos[0] = D_L31_001E12C0.x * 1024.0f;
    moby->pos[1] = D_L31_001E12C0.y * 1024.0f;
    moby->pos[2] = D_L31_001E12C0.z * 1024.0f;
    moby->pos[3] = D_L31_001DD29C * 1024.0f;
    func_0038D308(moby->c0, moby->f0);
    func_L31_00412DF0(moby);
}
/* localdecomp:end func_L31_0034BF90 */

/* localdecomp:start func_L31_0034C5A0 */
#include "vu0.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_0034C5A0;

typedef struct {
    u8 pad0[0x120];
    V4_0034C5A0 pos;
    f32 f130;
    f32 f134;
    s32 w138;
} Vars_0034C5A0;

typedef struct {
    u8 pad0[0x10];
    V4_0034C5A0 v10;
    u8 pad20[0x68 - 0x20];
    Vars_0034C5A0 *vars;
} Moby_0034C5A0;

typedef struct {
    f32 m[4][4];
} M_0034C5A0;

typedef struct {
    u8 pad0[0x10];
    M_0034C5A0 m[36];
} Mats_0034C5A0;

__asm__(".extern D_L31_001DD218, 4");
__asm__(".extern D_L31_001DD228, 4");
__asm__(".extern D_L31_001DD22C, 4");
__asm__(".extern D_L31_001DD230, 4");
__asm__(".extern D_L31_001DD234, 4");
__asm__(".extern D_L31_001DD238, 4");
__asm__(".extern D_L31_001DD23C, 4");
extern f32 D_L31_001DD218;
extern f32 D_L31_001DD228;
extern f32 D_L31_001DD22C;
extern f32 D_L31_001DD230;
extern f32 D_L31_001DD234;
extern s32 D_L31_001DD238;
extern s32 D_L31_001DD23C;
extern s32 D_L31_001DF340 __attribute__((section(".sdata")));
extern V4_0034C5A0 D_L31_001E12C0_0034C5A0 __attribute__((section(".sdata")));
extern f32 D_L31_002B2D00[];
extern M_0034C5A0 D_L31_00284120[];
extern Mats_0034C5A0 D_L31_00284110;

extern void func_L31_0034BB58(void *, vu0_v4 *, f32);
extern void func_L31_0034B700(Moby_0034C5A0 *, V4_0034C5A0 *, V4_0034C5A0 *, V4_0034C5A0 *, f32, f32);
extern f32 func_L31_0034B688(V4_0034C5A0 *, V4_0034C5A0 *);
extern void func_0038D750(void *, s32, f32);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038DB48(f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);

/* Lays the boss along its path with the head at fraction t: places 30 segments at fixed
   distances behind the head, sets each joint's turn relative to the one before, records where
   the body crosses either side edge, centers the bounding point on the segments and animates
   joint layers 32 to 35. */
void func_L31_0034C5A0(Moby_0034C5A0 *moby, f32 t) {
    Vars_0034C5A0 *vars = moby->vars;
    V4_0034C5A0 previous_pos;
    V4_0034C5A0 segment_pos;
    V4_0034C5A0 blend;
    V4_0034C5A0 segment_t;
    f32 previous_angle = 0.0f;
    f32 angle;
    f32 side;
    s32 i;
    f32 swing;

    qzero(&D_L31_001E12C0_0034C5A0);
    vars->w138 = 0;
    if (t > 1.0f - D_L31_001DD218 * 0) {
        t = 1.0f - D_L31_001DD218 * 0;
    } else if (t < D_L31_001DD218 * 30) {
        t = D_L31_001DD218 * 30;
    }
    func_L31_0034BB58(moby, (vu0_v4 *)&previous_pos, t);
    moby->v10 = previous_pos;
    for (i = 0; i < 30; i++) {
        func_L31_0034B700(moby, &segment_pos, &segment_t, &previous_pos, t, D_L31_002B2D00[i]);
        vec_add_ab(&D_L31_001E12C0_0034C5A0, &D_L31_001E12C0_0034C5A0, &segment_pos);
        angle = func_L31_0034B688(&segment_pos, &previous_pos);
        func_0038D750(&D_L31_00284120[i], 1, angle - previous_angle);
        side = (t - vars->f130) * (segment_t.x - vars->f130);
        if (side < 0.0f) {
            vars->w138 = 1;
            func_0038CE20(&blend, &segment_pos, fabs_asm((t - vars->f130) / (t - segment_t.x)));
            func_0038CE20(&vars->pos, &previous_pos, fabs_asm((segment_t.x - vars->f130) / (t - segment_t.x)));
            vec_add_ab(&vars->pos, &vars->pos, &blend);
        }
        side = (t - vars->f134) * (segment_t.x - vars->f134);
        if (side < 0.0f) {
            vars->w138 = 2;
            func_0038CE20(&blend, &segment_pos, fabs_asm((t - vars->f134) / (t - segment_t.x)));
            func_0038CE20(&vars->pos, &previous_pos, fabs_asm((segment_t.x - vars->f134) / (t - segment_t.x)));
            vec_add_ab(&vars->pos, &vars->pos, &blend);
        }
        previous_angle = angle;
        t = segment_t.x;
        previous_pos = segment_pos;
        if (t > 1.0f - D_L31_001DD218 * i) {
            t = 1.0f - D_L31_001DD218 * i;
        } else if (t < (30 - i) * D_L31_001DD218) {
            t = (30 - i) * D_L31_001DD218;
        }
    }
    func_0038CE20(&D_L31_001E12C0_0034C5A0, &D_L31_001E12C0_0034C5A0, 1.0f / 30.0f);
    D_L31_00284110.m[34].m[1][0] = D_L31_00284110.m[32].m[1][0] = D_L31_001DD228;
    D_L31_00284110.m[34].m[1][2] = D_L31_00284110.m[32].m[1][2] = D_L31_001DD22C;
    swing = D_L31_001DD230 * 0.5f * (func_0038D098(func_0038DB48(D_L31_001DF340 * 6.2831855f / D_L31_001DD238)) + 1.0f);
    func_0038D750(&D_L31_00284110.m[32], 1, swing);
    swing = D_L31_001DD230 * 0.5f * (func_0038D0B0(func_0038DB48(D_L31_001DF340 * 6.2831855f / D_L31_001DD238)) + 1.0f);
    func_0038D750(&D_L31_00284110.m[34], 1, -swing);
    swing = D_L31_001DD234 * 0.5f * (func_0038D098(func_0038DB48(D_L31_001DF340 * 6.2831855f / D_L31_001DD23C)) + 1.0f);
    func_0038D750(&D_L31_00284110.m[33], 1, swing);
    swing = D_L31_001DD234 * 0.5f * (func_0038D0B0(func_0038DB48(D_L31_001DF340 * 6.2831855f / D_L31_001DD23C)) + 1.0f);
    func_0038D750(&D_L31_00284110.m[35], 1, -swing);
}
/* localdecomp:end func_L31_0034C5A0 */

/* localdecomp:start func_L31_0034CA18 */
#include "vu0.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_0034CA18;

typedef struct {
    u8 pad0[0x120];
    V4_0034CA18 pos;
    u8 pad130[0x138 - 0x130];
    s32 w138;
    f32 f13C;
} Vars_0034CA18;

typedef struct {
    u8 pad0[0x68];
    Vars_0034CA18 *vars;
} Moby_0034CA18;

__asm__(".extern D_L31_001DD27C, 4");
__asm__(".extern D_L31_001DD28C, 4");
__asm__(".extern D_L31_001DD288, 4");
__asm__(".extern D_L31_001DD274, 4");
__asm__(".extern D_L31_001DD298, 4");
__asm__(".extern D_L31_001DD294, 4");
__asm__(".extern D_L31_001DD270, 4");
__asm__(".extern D_L31_001DD284, 4");
__asm__(".extern D_L31_001DD280, 4");
__asm__(".extern D_L31_001DD290, 4");
__asm__(".extern D_L31_001DD278, 4");
__asm__(".extern D_L31_001DD26C, 4");
__asm__(".extern D_L31_001DD264, 4");
extern s32 D_001A71A0[];
extern f32 D_L31_001DD27C;
extern f32 D_L31_001DD28C;
extern f32 D_L31_001DD288;
extern f32 D_L31_001DD274;
extern f32 D_L31_001DD298;
extern f32 D_L31_001DD294;
extern f32 D_L31_001DD270;
extern f32 D_L31_001DD284;
extern f32 D_L31_001DD280;
extern f32 D_L31_001DD290;
extern s32 D_L31_001DD278;
extern f32 D_L31_001DD26C;
extern s32 D_L31_001DD264;
extern s32 func_L01_004AAC98(s32, s32, s32, s32);
extern f32 func_003824E0(f32, f32);
extern f32 func_003C4088(f32, f32, f32);
/* the definition (L31_003ABC08.c) lists its ints first; ints and floats take registers apart, and
 * this interleaving gives retail's argument-move order */
extern u8 *func_L31_003AC0B0(vu0_q *, vu0_q *, s32, s32, f32, f32, s32, s32, f32, f32);

/* While the body is crossing a side edge of the arena, plays a sound and throws a lump of debris
   from the crossing point at intervals, sent inwards with a random height, speed, size and spin. */
void func_L31_0034CA18(Moby_0034CA18 *moby) {
    Vars_0034CA18 *vars = moby->vars;
    V4_0034CA18 velocity;
    V4_0034CA18 pos;
    f32 scale;
    f32 radius;
    f32 spin;

    if (vars->w138 == 0) {
        return;
    }
    func_L01_004AAC98(1, 0, D_001A71A0[0], 0x165E);
    vars->f13C += D_L31_001DD27C;
    if (!(1.0f < vars->f13C)) {
        return;
    }
    scale = func_003824E0(D_L31_001DD28C, D_L31_001DD288);
    vars->f13C -= 1.0f;
    pos = vars->pos;
    pos.z += func_003824E0(-D_L31_001DD274, D_L31_001DD274);
    qzero(&velocity);
    if (vars->w138 == 1) {
        velocity.x = func_003824E0(D_L31_001DD298, D_L31_001DD294);
        pos.x += D_L31_001DD270;
    } else {
        velocity.x = -func_003824E0(D_L31_001DD298, D_L31_001DD294);
        pos.x -= D_L31_001DD270;
    }
    radius = func_003C4088(D_L31_001DD284, D_L31_001DD280,
                      (scale - D_L31_001DD28C) / (D_L31_001DD288 - D_L31_001DD28C));
    spin = func_003824E0(-D_L31_001DD290, D_L31_001DD290);
    func_L31_003AC0B0((vu0_q *)&pos, (vu0_q *)&velocity, D_L31_001DD278, 0, scale, D_L31_001DD26C, D_L31_001DD264, (s32)moby, radius, spin);
}
/* localdecomp:end func_L31_0034CA18 */
