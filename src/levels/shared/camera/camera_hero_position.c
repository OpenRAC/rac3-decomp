#include "common.h"

typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u8 pad[1120];
} Ent1120;
typedef int q128 __attribute__((mode(TI)));
typedef struct { u8 pad[0x120]; f32 x120[3]; } V_3E3730;
typedef struct { u8 pad[0x70]; V_3E3730 *x70; } O_3E3730;
typedef struct {
    u8 pad[80];
    u8 *p50;
    u8 pad2[1036];
} Entry_3E6C58;
typedef struct {
    u8 pad[80];
    u8 *p50;
    u8 pad2[1036];
} Entry_3E6CA8;
typedef struct {
    u8 pad[28];
    u8 *p1C;
} M_3E6CA8;
typedef struct {
    u8 pad[80];
    u8 *p;
    u8 pad2[1120 - 84];
} S_003E7430;
typedef struct {
    u8 pad[588];
    s32 v;
    u8 pad2[1120 - 592];
} Unk003E8810;
typedef int s128_003E8C50 __attribute__((mode(TI)));
typedef struct {
    u8 pad[512];
    u8 data[48];
    s128_003E8C50 q;
    u8 pad2[1120 - 576];
} Slot_003E8C50;
typedef struct {
    u8 pad[56];
    u8 a38[4];
    u8 a3C[4];
} Base_003E8C50;
typedef struct {
    u8 pad[28];
    Base_003E8C50 *p;
} Ent_003E8C50;
typedef struct {
    u8 pad[48];
    s128_003E8C50 q30;
    u8 pad2[112 - 64];
    s32 *f70;
    u8 pad3[10];
    s16 h7E;
    u8 pad4[4];
    s16 h84;
    u8 pad5[14];
    s32 f94;
} Obj_003E8C50;
typedef int u128_3E8D18 __attribute__((mode(TI)));
typedef struct { u8 pad[0x200]; u8 x200[0x30]; u128_3E8D18 x230; u8 pad240[0x2A0 - 0x240]; s16 x2A0; u8 pad2A2[0x2C0 - 0x2A2]; f32 x2C0; u8 pad2C4[1120 - 0x2C4]; } E_3E8D18;
typedef struct { u8 pad[0x25E5]; u8 x25E5; } G_3E8D18;
typedef struct { u8 pad[0x30]; u128_3E8D18 x30; u8 pad40[0x94 - 0x40]; s32 x94; } O_3E8D18;
typedef struct {
    u8 pad0[292];
    s32 w124;
    u8 pad128[672 - 296];
    s16 h2A0;
    u8 b2A2;
    u8 b2A3;
    u8 pad2A4[696 - 676];
    f32 f2B8;
    u8 pad2BC[712 - 700];
    f32 f2C8;
    u8 pad2CC[1120 - 716];
} Entry_3E92A8;
typedef int u128_003E94A0 __attribute__((mode(TI)));
typedef struct { u8 pad[80]; u8 *o; u8 pad2[1036]; } Slot_003E94A0;
typedef int u128_003E9510 __attribute__((mode(TI)));
typedef struct { u8 pad[80]; u8 *o; u8 pad2[1036]; } Slot_003E9510;

typedef struct {
    u8 pad[0x70];
    u8 *x70;
    u8 pad2[0x86 - 0x74];
    s16 h86;
} Q_003E8F20;

typedef struct {
    u8 pad00[0x10];
    u32 flags;
    f32 f14;
    u8 pad18[4];
    f32 f1C;
    u8 pad20[4];
    f32 f24;
} Input_003E92F8;
typedef struct {
    u8 pad00[0x134];
    f32 *p134;
} Ent_003E92F8;
typedef struct {
    u8 pad00[0x60];
    u16 count;
    u8 pad62[2];
    u32 best;
    u32 flags;
} Counter_003E92F8;
typedef struct {
    s32 v;
    u8 pad[0x1C];
} Pad_003E92F8;

typedef struct {
    u8 pad0[0x24C];
    s32 x24C;
    u8 pad1[0x2A0 - 0x250];
    s16 h2A0;
    u8 pad2[0x2A3 - 0x2A2];
    u8 b2A3;
    u8 pad3[0x2B8 - 0x2A4];
    f32 f2B8;
    f32 f2BC;
    f32 f2C0;
    f32 f2C4;
    f32 f2C8;
    f32 f2CC;
    u8 pad4[1120 - 0x2D0];
} Ent_003EB200;

LINKER_REMNANT("asm/levels", func_L01_003E3930);

/* localdecomp:start func_L01_003E3938 */
#include "vu0.h"
typedef struct { vu0_v4 velocity, anchor; s32 timer; u8 pad24[8]; s32 x2C; u8 *owner; } Vars_003E3938;
typedef struct { u8 pad[0x18]; u8 *hit; u8 pad1C[4]; vu0_v4 position; vu0_v4 spare; vu0_v4 normal; } Collision_003E3938;
typedef struct { u8 pad[0xD4]; u8 *pD4; } Table_003E3938;
extern Collision_003E3938 D_L01_001EAA00[1];
extern Table_003E3938 D_L01_00221098[1];
typedef struct { u8 pad[0x25C0]; u8 *hero; } G_003E3938;
extern G_003E3938 D_001A4BE0;
__asm__(".extern D_001A4BE0, 16");
extern f32 D_L01_001DF648;
extern u32 D_L01_001DF64C, D_L01_001DF650;
__asm__(".extern D_L01_001DF648, 4");
__asm__(".extern D_L01_001DF64C, 4");
__asm__(".extern D_L01_001DF650, 4");
/* Update of a thrown moby that sticks where it lands. In flight it falls, spins and collides
   (the hero excluded); hitting surface type 0, 1 or 11 (probably water) on the way down makes a
   splash and removes it. Once stuck it follows the moby it hit and draws a beam, and it emits
   sparkles throughout. */
void func_L01_003E3938(u8 *moby) {
    extern s32 func_0038CAD0(void *);
    extern void func_003C3938(void *, s32, s32);
    extern void func_L01_004C8688(s32, void *, s32);
    extern void func_L01_004C7D40(void *, void *, f32);
    extern f32 func_0038DAB8(f32, f32);
    extern s32 func_L01_003FB640(void *, s32, void *, f32);
    extern s32 func_003D5630(void);
    extern u8 *func_L01_003016B0(void *, s32, f32, f32);
    extern f32 func_00382538(void);
    extern f32 func_003824E0(f32, f32);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern s32 func_00382498(s32, s32);
    extern s32 func_00382468(s32);
    extern void func_L01_00468A68(void *, void *, s32, s32);
    extern void func_L01_003506B8(void);
    extern void func_0038CE20(void *, void *, f32);
    extern void func_0038CF68(f32 *, f32 *, f32);
    extern void func_0038CE90(f32 *, f32 *, f32 *);
    extern void func_003C48A8(void *, void *);
    extern f32 func_L01_00443A18(f32, f32);
    extern void func_003C2F58(void *, s32, void *);
    extern void func_0038CDF8(void *, void *, void *, f32);
    extern u8 *func_L01_004713C8(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
    extern void func_003C3A10(void *, s32, s32, s32);
    extern void func_L01_00404A10_003E3938(void (*)(u8 *), void *);
    extern void func_L01_003E3F08(u8 *);
    vu0_v4 point, vector, a, b, c, normal;
    Vars_003E3938 *vars = *(Vars_003E3938 **)(moby + 0x68);
    u8 *hero, *particle;
    s32 material, i, j, life, spin, joint, next_joint, sparkle_life;
    f32 angle, speed;
    if (moby[0x20] == 0) {
        if (func_0038CAD0(&vars->timer)) {
            func_L01_003506B8();
            return;
        }
        func_003C3938(moby, 0, 0);
        *(u128_t *)&point = *(u128_t *)(moby + 0x10);
        func_L01_004C8688(vars->x2C, vars, 0);
        func_L01_004C7D40(moby + 0x10, vars, 0.0044f);
        {
            vu0_q qa, qb;
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)(moby + 0x10)));
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(vars)));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
            __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)(moby + 0x10)) : "j"(qa));
        }
        *(f32 *)(moby + 0xF8) = func_0038DAB8(*(f32 *)(moby + 0xF8), D_L01_001DF648 * 0.017453292f);
        *(s32 *)(D_001A4BE0.hero + 0x98) = 0;

        if (func_L01_003FB640(moby + 0x10, 0, moby, 0.2f)) {
            u8 *h = D_001A4BE0.hero;
            *(s32 *)(h + 0x98) = *(s32 *)(*(u8 **)(h + 0x24) + 0x10);
            material = func_003D5630();
            if (((u32)material < 2 || material == 11) && vars->velocity.z < 0.0f) {
                qzero(&vars->velocity);
                vars->velocity.z = -0.030000001f;
                vector.x = *(f32 *)(moby + 0x10);
                vector.y = *(f32 *)(moby + 0x14);
                vector.z = D_L01_001EAA00[0].position.z;
                {
                    u8 *q = func_L01_003016B0(&vector, 3, 2.0f, 1.025f);
                    if (q != 0) q[0x23] = 0x70;
                }
                for (i = 0; i < 16; i++) {
                    angle = func_00382538();
                    speed = func_003824E0(0.0f, 0.060000002f);
                    a.x = func_0038D098(angle) * speed;
                    a.y = func_0038D0B0(angle) * speed;
                    a.z = func_003824E0(0.060000002f, 0.13000001f);
                    life = func_00382498(90, 120);
                    func_L01_00468A68(&vector, &a, func_00382468(2), life);
                }
                func_L01_003506B8();
                return;
            }
            if (D_L01_001EAA00[0].hit != 0) {
                vars->owner = D_L01_001EAA00[0].hit;
                *(u128_t *)&vars->anchor = *(u128_t *)(vars->owner + 0x10);
            }
            {
            f32 *pn = (f32 *)&normal;
            f32 *pb = (f32 *)&b;
            *(u128_t *)(moby + 0x10) = *(u128_t *)&D_L01_001EAA00[0].position;
            func_0038CE20(pn, (f32 *)&D_L01_001EAA00[0].normal, 0.0009765625f);
            func_0038CF68(pn, pn, 1.0f);
            func_0038CE90((f32 *)&c, (f32 *)(moby + 0xC0), pn);
            func_0038CF68((f32 *)&c, (f32 *)&c, 1.0f);
            func_0038CE90(pb, pn, (f32 *)&c);
            func_003C48A8(pb, moby + 0xF0);
            }
            moby[0x20] = 1;
        }
        hero = D_001A4BE0.hero;
        *(s32 *)(hero + 0x98) = *(s32 *)(*(u8 **)(hero + 0x24) + 0x10);
    }
    for (j = 0; j < 1; j++) {
        spin = func_L01_00443A18(2.0f, 5.0f);
        joint = func_00382498(1, 3);
        next_joint = joint + 1;
        if (joint == 3) next_joint = 1;
        func_003C2F58(moby, joint, &a);
        func_003C2F58(moby, next_joint, &b);
        func_0038CDF8(&point, &a, &b, func_003824E0(0.0f, 1.0f));
        *(u128_t *)&c = *(u128_t *)&point;
        c.z += 1.0f;
        __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvsub.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0" : "=m"(*(vu0_v4 *)(&vector)) : "m"(*(vu0_v4 *)(&c)), "m"(*(vu0_v4 *)(&point)) : "vf1", "vf2");
        func_0038CF68((f32 *)&vector, (f32 *)&vector, func_003824E0(1.5f, 2.0f) * 0.020000001415610313f);
        sparkle_life = (func_00382498(10, 15) * 5 + 2) / 6;
        func_L01_004713C8(&point, &vector, sparkle_life, D_L01_001DF64C, spin, 0x7F, 0x7F, 46200.0f, 4200.0f, -0.0012f, 1);
        spin = -(spin * 2);
        sparkle_life = (func_00382498(10, 15) * 5 + 2) / 6;
        particle = func_L01_004713C8(&point, &vector, sparkle_life, D_L01_001DF650, spin, 0x30, 0x30, 184800.0f, 8400.0f, -0.0012f, 0);
        if (particle != 0) particle[2] = D_L01_00221098[0].pD4[0];
    }
    if (moby[0x20] == 1) {
        *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 1.6f;
        if (moby[0x43] != 0) func_003C3A10(moby, 0, 0, 8);
        if (moby[0x60] & 2) *(s32 *)(moby + 0x48) = 0;
        if (vars->owner != 0) {
            __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvsub.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0" : "=m"(*(vu0_v4 *)(&point)) : "m"(*(vu0_v4 *)(vars->owner + 0x10)), "m"(*(vu0_v4 *)(&vars->anchor)) : "vf1", "vf2");
            *(u128_t *)&vars->anchor = *(u128_t *)(vars->owner + 0x10);
            __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0" : "=m"(*(vu0_v4 *)(moby + 0x10)) : "m"(*(vu0_v4 *)(moby + 0x10)), "m"(*(vu0_v4 *)(&point)) : "vf1", "vf2");
        }
        func_L01_00404A10_003E3938(func_L01_003E3F08, moby);
    }
}
/* localdecomp:end func_L01_003E3938 */

/* localdecomp:start func_L01_003E3F08 */
#include "vu0.h"
extern void func_L01_004C7D98(void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_L01_0040A8C0(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Draw callback: draws a scrolling beam from the moby 1.9 units along the level's up. */
void func_L01_003E3F08(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    vu0_v4 beam_end;
    vu0_v4 beam_start;

    if (vars != 0) {
        *(f32 *)(vars + 0x28) -= 0.021f;
        if (*(f32 *)(vars + 0x28) <= -8.0f) {
            *(f32 *)(vars + 0x28) += 8.0f;
        }
        func_L01_004C7D98(moby + 0x10, &beam_end);
        func_0038CE20(&beam_end, &beam_end, 1.9f);
        vec_add_ba(&beam_end, moby + 0x10, &beam_end);
        beam_start = *(vu0_v4 *)(moby + 0x10);
        func_L01_0040A8C0(&beam_start, &beam_end, 0x1A, 1, 0x53FF7F40, 0x53FF7F40, 0xFF7F40, 0xFF7F40, 0.55f, 1.0f, *(f32 *)(vars + 0x28));
    }
}
/* localdecomp:end func_L01_003E3F08 */

/* localdecomp:start func_L01_003E4008 */
extern void func_003C2880_003E4008();
 
/* Removes a moby; the arguments are passed straight on to moby_remove. */
void func_L01_003E4008(void) {
    func_003C2880_003E4008();
}
/* localdecomp:end func_L01_003E4008 */

/* localdecomp:start func_L01_003E4028 */
extern Ent1120 D_L01_001E2BD0[];

/* Copies the hero's position, from the camera record of the player whose index is at
   camera+0x94, to out. */
void func_L01_003E4028(u8 *camera, u128_t *out) {
    *out = *(u128_t *)&D_L01_001E2BD0[*(s32 *)(camera + 148)];
}
/* localdecomp:end func_L01_003E4028 */

/* localdecomp:start func_L01_003E4050 */
#include "vu0.h"
typedef vu0_v4 Vec_003E4050;
extern u8 *D_L01_001E0124;
extern Vec_003E4050 D_L01_001EAA30[];
/* Looks for a camera collision shape holding the point (with the given margin). If there is one,
   writes the contact on its bounding sphere to D_L01_001EAA30 - 1 and the point pushed out by
   the margin to D_L01_001EAA30, and returns 1; else returns 0. */
s32 func_L01_003E4050(q128 *position, f32 margin) {
    extern s32 func_L01_003F7350(q128 *, f32);
    extern f32 func_0038CEA8(f32 *);
    extern void func_0038CE20(void *, void *, f32);
    struct { q128 copy; Vec_003E4050 delta; } local;
    u8 *collider;
    u8 *shape;
    f32 radius, inverse;
    local.copy = *position;
    collider = (u8 *)func_L01_003F7350(&local.copy, margin);
    if (collider) {
        shape = D_L01_001E0124 + (*(s32 *)(collider + 0x14) << 7);
        vec_sub_ba(&local.delta, position, shape + 0x30);
        radius = func_0038CEA8((f32 *)shape);
        inverse = 1.0f / func_0038CEA8((f32 *)&local.delta);
        func_0038CE20(D_L01_001EAA30, &local.delta, (radius + margin) * inverse);
        func_0038CE20(D_L01_001EAA30 - 1, &local.delta, radius * inverse);
        vec_add_ba(D_L01_001EAA30, D_L01_001EAA30, shape + 0x30);
        vec_add_ba(D_L01_001EAA30 - 1, D_L01_001EAA30 - 1, shape + 0x30);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_003E4050 */

/* localdecomp:start func_L01_003E4168 */
extern s32 func_L01_003F7350(q128 *, f32);

/* Returns 1 if a camera collision shape holds the point, with no margin. */
s32 func_L01_003E4168(q128 *point) {
    q128 copy = *point;
    return func_L01_003F7350(&copy, 0.0f) != 0;
}
/* localdecomp:end func_L01_003E4168 */

/* localdecomp:start func_L01_003E4198 */
#include "vu0.h"

extern u128_t D_L01_001EAA20;
extern void fe_func_0038CE20(void *, void *, f32);
extern int fe_func_003D3CB0(void *, void *, int, int, int);

/* Finds the ground under the hero. Writes his position when on the ground, or lowered by his
   height above it; when that height is 30 or more, or mode is 0, casts a ray 30 units down
   instead. Returns 1, or 0 when the ray hit (out is the hit point), or -1 when it missed (out is
   his position). */
s32 func_L01_003E4198(u8 *record, void *out_ptr, s32 mode) {
    u128_t *out = out_ptr;
    vu0_v4 position;
    vu0_v4 ray_start;
    vu0_v4 ray_end;
    vu0_v4 offset;
    u8 *hero_info = record + 0x150;
    f32 height_above_ground;

    if (*(s16 *)(hero_info + 0x120) == 0) {
        func_L01_003E4028(*(u8 **)(record + 0x50), out);
    } else {
    func_L01_003E4028(*(u8 **)(record + 0x50), (u128_t *)&position);
    height_above_ground = *(f32 *)(hero_info + 0x114);
    if (30.0f <= height_above_ground || mode == 0) {
        fe_func_0038CE20(&offset, record + 0x90, 0.2f);
        vec_add_ab(&ray_start, &position, &offset);
        fe_func_0038CE20(&offset, record + 0x90, -30.0f);
        vec_add_ab(&ray_end, &position, &offset);
        if (fe_func_003D3CB0(&ray_start, &ray_end, 0x12, *(s32 *)(hero_info + 0xF0), 0)) {
            *out = D_L01_001EAA20;
            return 0;
        }
        *out = *(u128_t *)&position;
        return -1;
    }
    fe_func_0038CE20(&ray_start, record + 0x90, -height_above_ground);
    vec_add_ab(out, &position, &ray_start);
    }
    return 1;
}
/* localdecomp:end func_L01_003E4198 */

/* localdecomp:start func_L01_003E42E8 */
#include "vu0.h"
extern Entry_3E6C58 D_L01_001E2A40[];
/* Resets the camera's follow data to the ground under the hero: splits that point into
   horizontal and height parts, places the look points above it and clears the vertical mode,
   blend and velocity values. */
void func_L01_003E42E8(u8 *camera) {
    extern s32 func_L01_003E4198(u8 *, void *, s32);
    extern f32 func_0038CE68(void *, void *);
    extern void func_0038CE20(void *, void *, f32);
    vu0_v4 ground, height_part, offset;
    u8 *follow = *(u8 **)(camera + 0x70);
    Entry_3E6C58 *record = &D_L01_001E2A40[*(s32 *)(camera + 0x94)];
    u8 *vertical = follow + 0x60;
    u8 *look_data = follow + 0x180;
    vu0_v4 *up;
    vu0_v4 *forward = (vu0_v4 *)((u8 *)record + 0x80);
    func_L01_003E4198((u8 *)record, &ground, 0);
    up = (vu0_v4 *)((u8 *)record + 0x90);
    {
        f32 dot = func_0038CE68((f32 *)&ground, (f32 *)up);
        func_0038CE20(&height_part, up, dot);
    }
    vec_sub_ba((vu0_v4 *)(follow + 0x60), &ground, &height_part);
    *(vu0_q *)(follow + 0x70) = *(vu0_q *)&height_part;
    vec_add_ba((vu0_v4 *)(follow + 0x60), (vu0_v4 *)(follow + 0x60), (vu0_v4 *)(follow + 0x70));
    func_0038CE20(&offset, forward, *(f32 *)(vertical + 0xD0));
    vec_add_ba((vu0_v4 *)(follow + 0xA0), &offset, (vu0_v4 *)(follow + 0x60));
    vec_add_ba((vu0_v4 *)(follow + 0x110), &offset, (vu0_v4 *)(follow + 0x60));
    qzero(follow + 0x120);
    *(f32 *)(vertical + 0xE8) = 1.0f;
    vertical[0xE5] = 0;
    *(s16 *)(vertical + 0xE6) = 0;
    vertical[0xE4] = 0;
    qzero(follow + 0xF0);
    qzero(follow + 0x100);
    *(vu0_q *)(follow + 0xC0) = *(vu0_q *)(follow + 0x60);
    func_0038CE20(&offset, forward, *(f32 *)(look_data + 0x30));
    vec_add_ba((vu0_v4 *)(follow + 0xB0), &offset, (vu0_v4 *)(follow + 0x60));
}
/* localdecomp:end func_L01_003E42E8 */

/* localdecomp:start func_L01_003E4428 */
#include "vu0.h"
/* vu0_s_003E4428: 128-bit struct with TImode, so "m" operands are TImode MEMs (per-offset stack deps) */
typedef struct { vu0_q q; } vu0_s_003E4428;

/* lqc2 / sqc2 with a TImode (vu0_s_003E4428) or BLKmode (vu0_v4) memory operand */
static __inline__ vu0_q vec_load_003E4428(void *s) { vu0_q q; __asm__("lqc2 %0, %1" : "=j"(q) : "m"(*(vu0_s_003E4428 *)s)); return q; }
static __inline__ vu0_q vec_load_v_003E4428(void *s) { vu0_q q; __asm__("lqc2 %0, %1" : "=j"(q) : "m"(*(vu0_v4 *)s)); return q; }
static __inline__ void vec_store_003E4428(void *d, vu0_q q) { __asm__("sqc2 %1, %0" : "=m"(*(vu0_s_003E4428 *)d) : "j"(q)); }
static __inline__ void vec_store_v_003E4428(void *d, vu0_q q) { __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)d) : "j"(q)); }

/* vec_add_lr_003E4428(): x + *b, b loaded and added in one statement; x listed twice so the result takes its register */
static __inline__ vu0_q vec_add_lr_003E4428(vu0_q x, void *b) {
    vu0_q t, r;
    __asm__("lqc2 %1, %3\n\tvadd.xyz %0, %2, %1" : "=j"(r), "=&j"(t) : "j"(x), "m"(*(vu0_v4 *)b), "j"(x));
    return r;
}

/* vec_sub_bs_003E4428(): d = a - b, b loaded first, result in a's register */
static __inline__ void vec_sub_bs_003E4428(void *d, void *a, void *b) {
    vu0_q qa, qb;
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_s_003E4428 *)b));
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_s_003E4428 *)a));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_s_003E4428 *)d) : "j"(qa));
}

/* vec_sub_n_003E4428(): d = a - b, a loaded first, result in a new value */
static __inline__ void vec_sub_n_003E4428(void *d, void *a, void *b) {
    vu0_q qa, qb, qr;
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_s_003E4428 *)a));
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_s_003E4428 *)b));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_s_003E4428 *)d) : "j"(qr));
}

extern Ent1120 D_L01_001E2AA0[];
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038CEA8(void *);
extern f32 func_0038D0C8(f32);

/* Returns the signed angle, in radians, between the camera's view axis and the line to a point
   look_height above the hero, measured in the camera's vertical plane; positive is toward the
   camera's up. */
f32 func_L01_003E4428(u8 *camera, f32 look_height) {
    vu0_v4 pos, head, to_head, side_part, c40, c50;
    u8 *track = (u8 *)&D_L01_001E2AA0[*(s32 *)(camera + 0x94)];
    f32 dot, len, angle;

    func_L01_003E4028(camera, (u128_t *)&pos);
    func_0038CE20(&head, track + 0x20, look_height);
    {
        vu0_q qp = vec_load_003E4428(&pos);
        vu0_q qf = vec_load_003E4428(&head);
        vec_store_003E4428(&c50, qp);
        vec_store_v_003E4428(&c40, vec_load_v_003E4428(camera + 0x30));
        qf = vec_add_lr_003E4428(qf, &c50);
        vec_store_v_003E4428(&head, qf);
    }
    vec_sub_bs_003E4428(&to_head, &head, &c40);
    dot = func_0038CE68(&to_head, camera + 0x10);
    func_0038CE20(&side_part, camera + 0x10, dot);
    vec_sub_n_003E4428(&to_head, &to_head, &side_part);
    dot = func_0038CE68(&to_head, camera);
    len = func_0038CEA8(&to_head);
    if (len == 0.0f) {
        return 0.0f;
    }
    angle = 1.5707964f - func_0038D0C8(dot / len);
    if (func_0038CE68(&to_head, camera + 0x20) < 0.0f) {
        angle = -angle;
    }
    return angle;
}
/* localdecomp:end func_L01_003E4428 */

/* localdecomp:start func_L01_003E4580 */
#include "vu0.h"
typedef union { u128_t q; f32 f[4]; } V_003E4580;
typedef struct { u8 bytes[0xC0]; } Memory_003E4580;
typedef struct { u8 p0[0x30]; V_003E4580 pos; u8 p40[0x30]; u8 *follow; u8 p74[0x20]; s32 player; } O_003E4580;

extern Entry_3E6C58 D_L01_001E2A40[];
extern s32 D_L01_001D673C;
/* Carries the camera and its follow points along with a move of the hero, such as a moving
   platform's. While he stands on one, a rise of the ground is added to the move; in hero states
   11 and 12 the horizontal part is replaced by his tracked horizontal movement. */
void func_L01_003E4580(O_003E4580 *camera,V_003E4580 *move) {
    extern f32 func_0038CE68(void *, void *);
    extern void func_0038CE20(void *,void *,f32);
    V_003E4580 delta,vertical_move,correction,horizontal_move,old_position,correction_copy;
    u8 *vertical,*hero_info,*record,*track,*follow,*platform;
    f32 platform_rise, dot;
    V_003E4580 *dv=&delta;
    *dv=*move;
    record=(u8 *)&D_L01_001E2A40[camera->player];
    follow=camera->follow;
    vertical=follow+0x60;
    hero_info=record+0x150;
    track=record+0x60;
    platform=*(u8 **)(hero_info+0xF8);
    if(platform && !D_L01_001D673C) {
        s16 busy;
        do { busy=*(s16 *)(hero_info+0x124); } while(0);
        if(!busy) {
            if(platform==*(u8 **)(vertical+0x118)) {
                platform_rise=*(f32 *)(platform+0x18)-*(f32 *)(vertical+0x11C);
                if(0.0f<platform_rise) {
                    if(dv->f[2]<platform_rise) dv->f[2]=platform_rise;
                }
            } else *(u8 **)(vertical+0x118)=platform;
            *(f32 *)(vertical+0x11C)=*(f32 *)(*(u8 **)(hero_info+0xF8)+0x18);
        } else *(s32 *)(vertical+0x118)=0;
    } else *(s32 *)(vertical+0x118)=0;
    {
        vu0_q a, b, c, t;
        __asm__("lqc2 %0, %1" : "=j"(a) : "m"(camera->pos));
        __asm__("lqc2 %0, %1" : "=j"(b) : "m"(*dv));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(b) : "j"(b), "j"(a));
        __asm__("lqc2 %0, %1" : "=j"(c) : "m"(*dv));
        __asm__("sqc2 %1, %0" : "=m"(camera->pos) : "j"(b));
        __asm__("lqc2 %0, %1" : "=j"(t) : "m"(*(V_003E4580 *)(vertical + 0x60)));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(c) : "j"(c), "j"(t));
        __asm__("sqc2 %1, %0" : "=m"(*(V_003E4580 *)(vertical + 0x60)) : "j"(c));
    }
    __asm__("lqc2 $vf2,%0\n\tlqc2 $vf1,%1\n\tvadd.xyz $vf1,$vf1,$vf2\n\tsqc2 $vf1,%0" : "+m"(*(V_003E4580 *)(vertical)) : "m"(*dv) : "vf1","vf2");
    __asm__("lqc2 $vf1,%0\n\tlqc2 $vf2,%1\n\tvadd.xyz $vf2,$vf2,$vf1\n\tsqc2 $vf2,%0" : "+m"(*(V_003E4580 *)(vertical+0xB0)) : "m"(*dv) : "vf1","vf2");
    __asm__("lqc2 $vf2,%0\n\tlqc2 $vf1,%1\n\tvadd.xyz $vf1,$vf1,$vf2\n\tsqc2 $vf1,%0" : "+m"(*(V_003E4580 *)(vertical+0x30)) : "m"(*dv) : "vf1","vf2");
    __asm__("lqc2 $vf1,%0\n\tlqc2 $vf2,%1\n\tvadd.xyz $vf2,$vf2,$vf1\n\tsqc2 $vf2,%0" : "+m"(*(V_003E4580 *)(follow)) : "m"(*dv) : "vf1","vf2");
    dot=func_0038CE68(dv->f,(f32 *)(track+0x30));
    func_0038CE20(&vertical_move,track+0x30,dot);
    __asm__("lqc2 $vf1,%0\n\tlqc2 $vf2,%1\n\tvadd.xyz $vf1,$vf1,$vf2\n\tsqc2 $vf1,%0" : "+m"(*(V_003E4580 *)(vertical+0x10)) : "m"(vertical_move) : "vf1","vf2");
    if(!*(s16 *)(hero_info+0x124) && (!*(u8 **)(hero_info+0xF8) || *(s16 *)(*(u8 **)(hero_info+0xF8)+0xAA)!=0x22D || *(s32 *)(record+0x454)>=26))
        *(f32 *)(camera->follow+0x200)=dv->f[3];
    if((u32)(*(s32 *)(hero_info+0x100)-11)<2) {
        u8 *follow_data=camera->follow;
        *(s16 *)(follow_data+0x10)=0;
        func_0038CE20(&correction,track+0x80,*(f32 *)(track+0xA4));
        dot=func_0038CE68((f32 *)(track+0x30),dv->f);
        func_0038CE20(&horizontal_move,track+0x30,dot);
        __asm__("lqc2 $vf1,%0\n\tlqc2 $vf2,%2\n\tvsub.xyz $vf2,$vf2,$vf1\n\tlqc2 $vf1,%3\n\tsqc2 $vf1,%1\n\tsqc2 $vf2,%0" : "+m"(horizontal_move),"=m"(old_position) : "m"(*dv),"m"(camera->pos) : "vf1","vf2");
        __asm__("lqc2 $vf2,%1\n\tlqc2 $vf1,%0\n\tvsub.xyz $vf1,$vf1,$vf2\n\tsqc2 $vf1,%0" : "+m"(correction) : "m"(horizontal_move) : "vf1","vf2");
        __asm__("lqc2 $vf1,%2\n\tlqc2 $vf2,%2\n\tsqc2 $vf1,%0\n\tlqc2 $vf1,%3\n\tvadd.xyz $vf2,$vf2,$vf1\n\tsqc2 $vf2,%1" : "=m"(correction_copy),"=m"(camera->pos) : "m"(correction),"m"(old_position) : "vf1","vf2");
        __asm__("lqc2 $vf2,%1\n\tlqc2 $vf1,%0\n\tvadd.xyz $vf1,$vf2,$vf1\n\tsqc2 $vf1,%0" : "+m"(*(V_003E4580 *)(vertical+0x60)) : "m"(correction_copy) : "vf1","vf2");
        __asm__("lqc2 $vf2,%0\n\tlqc2 $vf1,%1\n\tvadd.xyz $vf1,$vf1,$vf2\n\tsqc2 $vf1,%0" : "+m"(*(V_003E4580 *)(vertical)) : "m"(correction) : "vf1","vf2");
        __asm__("lqc2 $vf1,%0\n\tlqc2 $vf2,%1\n\tvadd.xyz $vf2,$vf2,$vf1\n\tsqc2 $vf2,%0" : "+m"(*(V_003E4580 *)(vertical+0xB0)) : "m"(correction) : "vf1","vf2");
        __asm__("lqc2 $vf1,%1\n\tlqc2 $vf2,%0\n\tvadd.xyz $vf1,$vf1,$vf2\n\tsqc2 $vf1,%0" : "+m"(*(V_003E4580 *)(follow_data)) : "m"(correction) : "vf1","vf2");
    }
}
/* localdecomp:end func_L01_003E4580 */

/* localdecomp:start func_L01_003E4828 */
#include "vu0.h"
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038CE68(void *, void *);
extern s32 func_L01_003E4198(u8 *, void *, s32);

/* Computes the target of a timed camera rise: the height part, along the hero's up, of the point
   height units above the ground under him (or above the hero himself when from_ground is 0). */
void func_L01_003E4828(Entry_3E6C58 *record, q128 *target, f32 height, s32 from_ground) {
    u8 *bytes = (u8 *)record;
    u8 *track = bytes + 0x60;
    vu0_q points[2];
    func_0038CE20(&points[0], bytes + 0x80, height);
    if (from_ground != 0) {
        func_L01_003E4198(bytes, &points[1], 1);
    } else {
        func_L01_003E4028(*(u8 **)(bytes + 0x50), &points[1]);
    }
    vec_add_ab(&points[0], &points[0], &points[1]);
    func_0038CE20(target, track + 0x30, func_0038CE68(track + 0x30, &points[0]));
}
/* localdecomp:end func_L01_003E4828 */

/* localdecomp:start func_L01_003E48D8 */
typedef int q128_3E48D8 __attribute__((mode(TI)));

/* CameraFollow from +0x60 */
typedef struct {
    u8 pad0[0x10];
    q128_3E48D8 height;         /* +0x70: the follow point's height, set by the mode */
    q128_3E48D8 height_start;   /* +0x80: the height when a timed rise starts */
    q128_3E48D8 rise_target;    /* +0x90 */
    u8 pad40[0xE4 - 0x40];
    u8 mode;                    /* +0x144: the vertical mode, 0-11 */
    u8 old_mode;                /* +0x145: and the one it blends from */
    s16 blend_frames;           /* +0x146: the blend only changes the spring of a third point */
    f32 blend_rate;
    f32 rise_rate;              /* +0x14C: a timed rise's step, 1 / its frames */
    f32 rise_height;
    s16 rise_frames;            /* +0x154: also the frames mode 10 waits */
    u8 padF6;
    u8 rise_tick;               /* +0x157 */
} Vertical_3E48D8;

typedef struct {
    u8 pad0[0x20];
    s16 view_ease_frames;       /* the view direction eases back over these frames */
    u8 pad22[0x44 - 0x22];
    f32 view_ease_rate;
    u8 pad48[0x60 - 0x48];
    Vertical_3E48D8 v;
} Follow_3E48D8;

typedef struct {
    q128_3E48D8 position;
    u8 pad10[0x40 - 0x10];
    q128_3E48D8 view_from;
    u8 pad50[0x70 - 0x50];
    Follow_3E48D8 *follow;
    u8 pad74[0x94 - 0x74];
    s32 player;
} Cam_3E48D8;

typedef struct {
    u8 pad0[0x104];
    f32 right_y;
} Pad_3E48D8;

typedef struct {
    u8 pad0[0x100];
    s32 state;                  /* the hero's state and state type (2 fall, 4 jump, 30 jet) */
    s32 type;
    u8 pad108[0x120 - 0x108];
    s16 air_frames;
    u8 pad122[0x126 - 0x122];
    s16 strafing;
    u8 pad128[0x12A - 0x128];
    u8 past_apex;
    u8 pad12B[0x134 - 0x12B];
    Pad_3E48D8 *pad;
} Hero_3E48D8;

__asm__(".extern D_L01_001DF67C, 4");
extern s32 D_L01_001DF67C;
extern Entry_3E6C58 D_L01_001E2A40[];
extern void func_L01_003E4828(Entry_3E6C58 *entry, q128_3E48D8 *target, f32 height, s32 from_ground);
extern s32 func_0038CB00(u8 *);

/* camera_vertical_modes: the follow point's vertical mode (follow +0x144) by the hero's
   state: 1 falls, 2 jump hold, 3 heli (15), 5 rocket and double jump (13, 14), 6/7 flip (11),
   8 crouch flip (12), 9/10 jump attack (20); 3, 5, 6 and 7 are timed rises. */
void func_L01_003E48D8(Cam_3E48D8 *cam) {
    Follow_3E48D8 *follow = cam->follow;
    Vertical_3E48D8 *vertical = &follow->v;
    Entry_3E6C58 *record = &D_L01_001E2A40[cam->player];
    Hero_3E48D8 *hero = (Hero_3E48D8 *)((u8 *)record + 0x150);

    if (D_L01_001DF67C != 0) { /* skip one frame */
        D_L01_001DF67C = 0;
        return;
    }
    if (vertical->mode == 0) {
        if (hero->type == 2 || hero->type == 30) {
            vertical->old_mode = vertical->mode;
            vertical->mode = 1;
            vertical->blend_frames = 10;
            vertical->blend_rate = 1.0f / vertical->blend_frames;
        } else if (hero->state == 15) {
            vertical->old_mode = vertical->mode;
            vertical->rise_tick = 0;
            vertical->mode = 3;
            vertical->rise_frames = 71;
            vertical->rise_rate = 1.0f / vertical->rise_frames;
            vertical->blend_frames = 30;
            vertical->blend_rate = 1.0f / vertical->blend_frames;
            vertical->rise_height = 3.0f;
            func_L01_003E4828(record, &follow->v.rise_target, 3.0f, 1);
            follow->v.height_start = follow->v.height;
        } else if (hero->state == 12) {
            vertical->old_mode = vertical->mode;
            vertical->mode = 8;
            vertical->blend_frames = 30;
            vertical->blend_rate = 1.0f / vertical->blend_frames;
        } else if (hero->state == 11) {
            /* not while strafing with the right stick's y above 0.3 */
            if (hero->strafing == 0 || hero->pad->right_y <= 0.3f) {
                vertical->old_mode = vertical->mode;
                vertical->rise_tick = 0;
                vertical->mode = 6;
                vertical->rise_frames = 29;
                vertical->rise_rate = 1.0f / vertical->rise_frames;
                vertical->blend_frames = 30;
                vertical->blend_rate = 1.0f / vertical->blend_frames;
                vertical->rise_height = 1.0f;
                func_L01_003E4828(record, &follow->v.rise_target, 1.0f, 0);
                follow->v.height_start = follow->v.height;
            }
        } else if (hero->state == 13 || hero->state == 14) {
            vertical->old_mode = vertical->mode;
            vertical->rise_tick = 0;
            vertical->mode = 5;
            vertical->rise_frames = 37;
            vertical->rise_rate = 1.0f / vertical->rise_frames;
            vertical->blend_frames = 30;
            vertical->blend_rate = 1.0f / vertical->blend_frames;
            vertical->rise_height = 3.5f;
            func_L01_003E4828(record, &follow->v.rise_target, 3.5f, 1);
            follow->v.height_start = follow->v.height;
        } else if (hero->type == 4) {
            vertical->old_mode = vertical->mode;
            vertical->mode = 2;
            vertical->blend_frames = 30;
            vertical->blend_rate = 1.0f / vertical->blend_frames;
        }
        return;
    }
    if (vertical->mode == 2 && (hero->state == 134 || hero->state == 95)) {
        vertical->old_mode = vertical->mode;
        vertical->mode = 1;
        vertical->blend_frames = 10;
        vertical->blend_rate = 1.0f / vertical->blend_frames;
        return;
    }
    if (vertical->mode != 9 && vertical->mode != 1 && hero->state == 20) {
        vertical->old_mode = vertical->mode;
        vertical->mode = 9;
        vertical->blend_frames = 0;
        vertical->rise_tick = 0;
        vertical->rise_frames = 25;
        vertical->rise_rate = 1.0f / vertical->rise_frames;
        vertical->blend_rate = 1.0f;
        vertical->rise_height = 1.5f;
        func_L01_003E4828(record, &vertical->rise_target, 1.5f, 1);
        vertical->height_start = vertical->height;
        return;
    }
    if ((vertical->mode == 1 || vertical->mode == 2) && hero->type != 4 && hero->type != 2 && hero->type != 30 &&
        hero->state != 134) {
        vertical->mode = 0;
        vertical->blend_frames = 0;
        vertical->blend_rate = 1.0f;
        return;
    }
    if (vertical->mode == 7) { /* a flip's way back down */
        if (hero->past_apex == 0) {
            goto flip;
        }
        if (hero->type == 2) {
            vertical->old_mode = vertical->mode;
            vertical->mode = 1;
            vertical->blend_frames = 17;
            vertical->blend_rate = 1.0f / vertical->blend_frames;
            return;
        }
    }
    if (vertical->mode == 4 && hero->type != 4) {
        if (hero->type == 2) {
            vertical->old_mode = 4;
            vertical->mode = 1;
            vertical->blend_frames = 17;
            vertical->blend_rate = 1.0f / vertical->blend_frames;
        } else {
            vertical->old_mode = 4;
            vertical->mode = 0;
            vertical->blend_frames = 17;
            vertical->blend_rate = 1.0f / vertical->blend_frames;
        }
        return;
    }
    if (vertical->mode == 3 && hero->state == 11) {
    flip:
        vertical->old_mode = vertical->mode;
        vertical->rise_tick = 0;
        vertical->mode = 6;
        vertical->rise_frames = 29;
        vertical->rise_rate = 1.0f / vertical->rise_frames;
        vertical->blend_frames = 30;
        vertical->blend_rate = 1.0f / vertical->blend_frames;
        vertical->rise_height = 1.0f;
        func_L01_003E4828(record, &vertical->rise_target, 1.0f, 1);
        vertical->height_start = vertical->height;
        return;
    }
    if (vertical->mode == 5 && hero->state == 12) {
        vertical->old_mode = vertical->mode;
        vertical->mode = 8;
        vertical->blend_frames = 30;
        vertical->blend_rate = 1.0f / vertical->blend_frames;
        return;
    }
    if (vertical->mode == 8 && hero->state != 12) {
        vertical->old_mode = vertical->mode;
        vertical->mode = 0;
        vertical->blend_frames = 17;
        vertical->blend_rate = 1.0f / vertical->blend_frames;
        return;
    }
    if (vertical->mode == 6 && hero->state != 11) {
        vertical->old_mode = vertical->mode;
        vertical->mode = 0;
        vertical->blend_frames = 17;
        vertical->blend_rate = 1.0f / vertical->blend_frames;
        return;
    }
    if ((vertical->mode == 3 || vertical->mode == 5) && hero->type != 4) {
        vertical->old_mode = vertical->mode;
        vertical->mode = 0;
        vertical->blend_frames = 17;
        vertical->blend_rate = 1.0f / vertical->blend_frames;
        return;
    }
    /* a jump attack ends falling or after 46 frames off the ground */
    if ((vertical->mode == 9 && (hero->type == 2 || hero->air_frames >= 46)) ||
        (vertical->mode == 10 && (hero->type == 2 || hero->air_frames >= 46))) {
        vertical->old_mode = vertical->mode;
        vertical->mode = 1;
        vertical->blend_frames = 17;
        vertical->blend_rate = 1.0f / vertical->blend_frames;
        {
            Follow_3E48D8 *f = cam->follow;
            f->view_ease_frames = 75;
            f->view_ease_rate = 1.0f / f->view_ease_frames;
        }
        cam->view_from = cam->position;
        return;
    }
    if (vertical->mode == 9 && hero->state != 20) {
        vertical->old_mode = vertical->mode;
        vertical->mode = 10;
        vertical->blend_frames = 30;
        vertical->blend_rate = 1.0f / vertical->blend_frames;
        return;
    }
    if (vertical->mode == 10 && func_0038CB00((u8 *)&vertical->rise_frames)) {
        vertical->old_mode = vertical->mode;
        vertical->mode = 0;
        vertical->blend_frames = 17;
        vertical->blend_rate = 1.0f / vertical->blend_frames;
    }
}
/* localdecomp:end func_L01_003E48D8 */

/* localdecomp:start func_L01_003E4F20 */
#include "vu0.h"
extern s32 D_L01_001DF658, D_L01_001DF660;
__asm__(".extern D_L01_001DF658, 4");
__asm__(".extern D_L01_001DF660, 4");
static __inline__ void vsubst_3E4F20(void *d, vu0_q a, vu0_q b) {
    __asm__("vsub.xyz %0, %1, %2" : "=j"(a) : "j"(a), "j"(b));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)d) : "j"(a));
}
extern s32 D_L01_001D673C;
extern Entry_3E6C58 D_L01_001E2A40[];
/* camera vertical follow step: per-frame update of the follow point's vertical motion
   (cam->follow + 0x60, mode byte +0xE4) from the hero's state; writes the follow point to *out */
void func_L01_003E4F20(u8 *camera, u128_t *follow_point) {
    extern s32 func_L01_003E4198(u8 *, void *, s32);
    extern void func_L01_003E4028(u8 *, u128_t *);
    extern f32 func_L01_003E4428(u8 *, f32);
    extern f32 func_0038CE68(void *, void *);
    extern void func_0038CE20(void *, void *, f32);
    extern f32 func_0038CEA8(void *);
    extern void func_0038CDF8(void *, void *, void *, f32);
    extern s32 func_L01_003FB640(void *, s32, void *, f32);
    vu0_v4 hero_position, scratch;
    u8 *record = (u8 *)&D_L01_001E2A40[*(s32 *)(camera + 0x94)];
    u8 *vertical = *(u8 **)(camera + 0x70) + 0x60;
    u8 *hero_info = record + 0x150;
    u8 *track = record + 0x60;
    u8 *up;
    s32 mode, flag, lim, n;
    f32 dot, a, b, ang;

    if (func_0038CE68(record + 0x80, record + 0x90) < 0.99900001f || D_L01_001D673C != 0) {
        vertical[0x10E] = 1;
        if (D_L01_001D673C != 0) {
            vertical[0x10F] = (D_L01_001DF660 * 5 + 2) / 6;
        } else {
            n = vertical[0x10F];
            if ((s8)vertical[0x10F] <= 0) {
                vertical[0x10F] = (D_L01_001DF658 * 5 + 2) / 6;
            } else {
                n += 2;
                vertical[0x10F] = n;
                lim = (D_L01_001DF658 * 5 + 2) / 6;
                if (lim < (s8)n) vertical[0x10F] = lim;
            }
        }
    }
    if (*(s16 *)(hero_info + 0x124) != 0 || D_L01_001D673C != 0 ||
        (vertical[0x10E] != 0 && *(s16 *)(hero_info + 0x122) != 0)) {
        dot = func_0038CE68(vertical, track + 0x30);
        func_0038CE20(vertical + 0x10, track + 0x30, dot);
        *(u128_t *)(vertical + 0x20) = *(u128_t *)(vertical + 0x10);
        *follow_point = *(u128_t *)(vertical + 0x10);
        mode = vertical[0xE4];
        if ((u32)(mode - 5) < 3 || mode == 3)
            func_L01_003E4828((Entry_3E6C58 *)record, (void *)(vertical + 0x30), 1.5f, 1);
    }
    up = track + 0x30;
    func_L01_003E4028(camera, (u128_t *)&hero_position);

    if (*(s32 *)(hero_info + 0x100) == 0x79) {
        dot = func_0038CE68(vertical, up);
        func_0038CE20(follow_point, up, dot);
        {
            vu0_q qa, qb;
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(follow_point)));
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)(vertical)));
            vsubst_3E4F20(vertical, qa, qb);
        }
        dot = func_0038CE68(up, vertical + 0x60);
        func_0038CE20(follow_point, up, dot);
        *(u128_t *)(vertical + 0x10) = *follow_point;
        if (vertical[0xE4] != 0xB) {
            u8 *follow;
            vertical[0xE4] = 0xB;
            *(u128_t *)(camera + 0x40) = *(u128_t *)camera;
            follow = *(u8 **)(camera + 0x70);
            *(s16 *)(follow + 0x20) = 0x4B;
            *(f32 *)(follow + 0x44) = 0.013333334f;
        }
        return;
    }
    switch (vertical[0xE4]) {
    case 2:
        if (*(s32 *)(hero_info + 0x100) == 17 ||
            (hero_info[0x12A] != 0 && 0.2f < *(f32 *)(hero_info + 0x114) &&
             ((ang = func_L01_003E4428(camera, *(f32 *)(vertical + 0xD0))) < -0.01f || 1.57079637f < ang))) {
            vertical[0xE4] = 1;
            *(s16 *)(vertical + 0xE6) = 10;
            *(f32 *)(vertical + 0xE8) = 0.1f;
        }
        flag = 0;
        if (*(s16 *)(hero_info + 0x120) != 0 && (hero_info[0x12A] == 0 || *(s16 *)(hero_info + 0x128) >= 16)) {
            flag = 1;
        } else {
            if (func_L01_003E4198(record, &scratch, 1) != 1) {
                flag = 1;
            } else {
                a = func_0038CE68(&scratch, up);
                b = func_0038CEA8(vertical + 0x10);
                if (a < b) flag = 1;
            }
        }
        if (flag) {
            *follow_point = *(u128_t *)(vertical + 0x10);
            dot = func_0038CE68(&hero_position, up);
            func_0038CE20(&scratch, up, dot);
            {
                vu0_q qa, qb;
                __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)(&hero_position)));
                __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(&scratch)));
                vsubst_3E4F20(vertical, qa, qb);
            }
        } else {
            func_L01_003E4198(record, &scratch, 1);
            dot = func_0038CE68(&scratch, up);
            func_0038CE20(follow_point, up, dot);
            {
                vu0_q qa, qb;
                __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(follow_point)));
                __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)(&scratch)));
                vsubst_3E4F20(vertical, qa, qb);
            }
        }
        break;
    case 3: case 5: case 6: case 7:
        func_0038CDF8(vertical + 0x10, vertical + 0x30, vertical + 0x20, (f32)*(s16 *)(vertical + 0xF4) * *(f32 *)(vertical + 0xEC));
        if (vertical[0xF7] == 0) {
            if (func_L01_003FB640(camera + 0x30, 18, 0, 0.2f)) {
                vertical[0xF7] = 1;
                *(u128_t *)(vertical + 0x30) = *(u128_t *)(vertical + 0x10);
            }
        }
        *follow_point = *(u128_t *)(vertical + 0x10);
        dot = func_0038CE68(&hero_position, up);
        func_0038CE20(&scratch, up, dot);
        {
            vu0_q qa, qb;
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)(&hero_position)));
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(&scratch)));
            vsubst_3E4F20(vertical, qa, qb);
        }
        if (func_0038CB00(vertical + 0xF4)) {
            mode = vertical[0xE4];
            if (mode == 9) {
                u128_t q = *(u128_t *)(vertical + 0x10);
                vertical[0xE4] = 10;
                *(s16 *)(vertical + 0xF4) = 0x19;
                *(u128_t *)(vertical + 0x20) = q;
                func_0038CE20(&scratch, up, *(f32 *)(vertical + 0xF0));
                {
                    vu0_q qa, qb;
                    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)(vertical + 0x20)));
                    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(&scratch)));
                    vsubst_3E4F20(vertical + 0x30, qa, qb);
                }
            } else if (mode == 6) {
                u128_t old20 = *(u128_t *)(vertical + 0x20);
                u128_t cur10 = *(u128_t *)(vertical + 0x10);
                vertical[0xE4] = 7;
                *(s16 *)(vertical + 0xF4) = 0x1D;
                *(u128_t *)(vertical + 0x30) = old20;
                *(u128_t *)(vertical + 0x20) = cur10;
            } else {
                vertical[0xE4] = 4;
                *(s16 *)(vertical + 0xE6) = 20;
                *(f32 *)(vertical + 0xE8) = 0.05f;
            }
        }
        break;
    case 8:
        *follow_point = *(u128_t *)(vertical + 0x10);
        dot = func_0038CE68(&hero_position, up);
        func_0038CE20(&scratch, up, dot);
        {
            vu0_q qa, qb;
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)(&hero_position)));
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(&scratch)));
            vsubst_3E4F20(vertical, qa, qb);
        }
        break;
    case 9: case 10:
        dot = func_0038CE68(&hero_position, up);
        func_0038CE20(follow_point, up, dot);
        {
            vu0_q qa, qb;
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)(&hero_position)));
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(follow_point)));
            vsubst_3E4F20(vertical, qa, qb);
        }
        func_0038CDF8(follow_point, follow_point, vertical + 0x20, 0.5f);
        break;
    default:
        dot = func_0038CE68(&hero_position, up);
        func_0038CE20(follow_point, up, dot);
        {
            vu0_q qa, qb;
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(follow_point)));
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)(&hero_position)));
            vsubst_3E4F20(vertical, qa, qb);
        }
        break;
    }
}
/* localdecomp:end func_L01_003E4F20 */

/* localdecomp:start func_L01_003E5578 */
extern f32 func_00382BC8(f32 *, f32, f32, f32, f32, f32);
/* Moves each of the three components of value toward target with the camera's damped spring,
   keeping the per-axis speeds in the follow data at +0x120. */
void func_L01_003E5578(O_3E3730 *camera, f32 *value, f32 *target, f32 stiffness, f32 damping, f32 max_speed) {
    V_3E3730 *follow = camera->x70;
    value[0] = func_00382BC8(&follow->x120[0], value[0], target[0], stiffness, damping, max_speed);
    value[1] = func_00382BC8(&follow->x120[1], value[1], target[1], stiffness, damping, max_speed);
    value[2] = func_00382BC8(&follow->x120[2], value[2], target[2], stiffness, damping, max_speed);
}
/* localdecomp:end func_L01_003E5578 */
