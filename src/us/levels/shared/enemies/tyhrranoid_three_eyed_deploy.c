#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/enemies_types.h"
#include "structs/moby.h"

extern void mat3_from_euler_vu0_us(void *, void *);
extern void moby_attach_to_joint(void *, void *, s32, s32);
extern void vec_scale_us(void *, void *, f32);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_cut_us(void *, s32, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x23];
    /* 0x23 */ u8 unk_23;
} TyhrranoidThreeEyedDeployData;

typedef struct {
    /* 0x00 */ u8 pad_00[0x23];
    /* 0x23 */ u8 unk_23;
} TyhrranoidDeployVarsPart;



/* localdecomp:start func_L04_003619A0 */
typedef struct TyhrranoidDeployMoby {
    /* 0x00 */ char unk_00[0x20];
    /* 0x20 */ u8 unk_20[3];
    /* 0x24 */ TyhrranoidDeployClass *pclass;
    /* 0x28 */ char unk_28[4];
    /* 0x2C */ f32 f2c;
    /* 0x30 */ char unk_30[4];
    /* 0x34 */ u16 mode_flags;
    /* 0x36 */ char unk_36[0x32];
    /* 0x68 */ struct TyhrranoidDeployVars *pvar;
    /* 0x6C */ char p6c[0x2c];
    /* 0x98 */ s32 collision;
    /* 0x9C */ u8 unk_9C[0x24];
    /* 0xC0 */ vu0_v4 unk_C0;
} TyhrranoidDeployMoby;
typedef struct TyhrranoidDeployVars {
    /* 0x00 */ u8 unk_00[0xC0];
    /* 0xC0 */ u8 unk_C0[0x38];
    /* 0x0F8 */ s32 unk_F8;
    /* 0x0FC */ s32 unk_FC;
    /* 0x100 */ s32 unk_100;
    /* 0x104 */ char p1[0x14];
    /* 0x118 */ f32 unk_118;
    /* 0x11C */ char p2[4];
    /* 0x120 */ f32 unk_120;
    /* 0x124 */ char p3[0x24];
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ char p4[0x1B0];
    /* 0x2FC */ TyhrranoidDeployMoby *part;
    /* 0x300 */ char p5[0x78];
    /* 0x378 */ s32 unk_378;
    /* 0x37C */ f32 unk_37C;
} TyhrranoidDeployVars;
extern f32 D_001DD790_sda; __asm__(".extern D_001DD790_sda, 4");
extern f32 D_001DD788_sda; __asm__(".extern D_001DD788_sda, 4");
extern f32 D_001DD78C_sda; __asm__(".extern D_001DD78C_sda, 4");
extern f32 D_001DD7A0_sda; __asm__(".extern D_001DD7A0_sda, 4");
extern f32 D_001DD77C_sda; __asm__(".extern D_001DD77C_sda, 4");
extern s32 D_001DD778_sda; __asm__(".extern D_001DD778_sda, 4");

/* Initialises a moby at a given position and z rotation: copies class fields and flags from its
 * definition, sets scale and vars, handles an optional child moby, then sets state 0x1B and cuts
 * its animation. */
void tyhrranoid_three_eyed_deploy_us(struct Moby *a0, vu0_v4 *a1, f32 f, s32 a2) {
    vu0_v4 v;
    TyhrranoidDeployVars *p;
    s32 c;
    qzero(&v);
    p = a0->pvar;
    v.z = f;
    ((TyhrranoidDeployTransform *)a0)->unk_10 = *a1;
    ((TyhrranoidDeployTransform *)a0)->angles = v;
    mat3_from_euler_vu0_us(&a0->matrix[0], &v);
    a0->mode_flags = (a0->mode_flags & 0xFFBE);
    a0->mode_flags |= a0->pclass->mode_flags & 0x1000;
    a0->collision = a0->pclass->collision;
    p->unk_37C = D_001DD790_sda;
    a0->scale = a0->pclass->scale * p->unk_37C;
    if (p->part) {
        moby_attach_to_joint(a0, p->part, 0, 0);
        p->part->mode_flags &= 0xFFBE;
        p->part->mode_flags |= p->part->pclass->unk_44 & 0x1000;
        p->part->collision = p->part->pclass->collision;
        p->part->f2c = p->part->pclass->unk_24 * p->unk_37C;
    }
    p->unk_378 = a2;
    vec_scale_us((char *)p + 0x110, &a0->matrix[0], D_001DD788_sda * 0.016666668f);
    p->unk_120 = D_001DD788_sda * 0.016666668f;
    p->unk_118 = D_001DD78C_sda * 0.016666668f;
    p->unk_148 = -1;
    p->unk_100 = 0;
    p->unk_F8 = 0;
    p->unk_FC = 0;
    qzero(p->unk_C0);
    c = (s32)(D_001DD7A0_sda * 0.016666668f * 127.0f);
    ((TyhrranoidThreeEyedDeployData *)a0)->unk_23 = c;
    a0->mode_flags |= 0x2800;
    if (p->part) {
        ((TyhrranoidDeployVarsPart *)p->part)->unk_23 = c;
        p->part->mode_flags |= 0x2800;
    }
    moby_set_state(a0, 0x1B, 8);
    moby_anim_cut_us(a0, D_001DD778_sda, (s32)D_001DD77C_sda);
}
/* localdecomp:end func_L04_003619A0 */
