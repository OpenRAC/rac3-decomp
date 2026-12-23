#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00467B20 (src/levels/shared/L01_00465878.c). */
#include "common.h"
#include "vu0.h"
extern vu0_v4 D_L01_001E2A40_00464500;
extern void func_003C7CE0(u8 *);
#include "vu0.h"
extern void func_003C7CE0(u8 *);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern vu0_v4 D_L01_001E2A40_00464500;
extern void func_003C7CE0(u8 *);
#include "vu0.h"
#include "vu0.h"

/* localdecomp:start func_L01_00464500 */
typedef struct {
    u8 *obj;
    f32 f04;
    f32 f08;
    s16 h0C;
    s16 h0E;
    f32 f10;
    f32 f14;
} JointGlowVars;
typedef struct {
    u8 pad0[2];
    u8 b2;
    u8 pad3;
    s32 rgba;
    u8 b8;
    u8 pad9;
    s16 hA;
    f32 fC;
    vu0_v4 pos;
    JointGlowVars sub;
} JointGlowParticle;

extern u8 *particle_joint_glow_textures_us[];
extern vu0_v4 D_L01_001E2A40_00464500;
extern s32 func_003883C8(u8 *);
extern void func_003C7CE0(u8 *);
extern void func_003BDA38(void *, s32, void *);

void particle_update_joint_anim_glow_us(JointGlowParticle *p) {
    extern void func_00388830(void *, void *, f32);
    JointGlowVars *s;
    vu0_v4 a;
    vu0_v4 b;

    if (p == 0) {
        return;
    }
    s = &p->sub;
    if (func_003883C8((u8 *)&p->hA) != 0 || p->sub.obj == 0 || (s8)p->sub.obj[0x20] < 0) {
        func_003C7CE0((u8 *)p);
        return;
    }
    s->h0C = (s->h0C + 1) & 0xF;
    if (p->fC < 159600.0f) {
        p->fC += 3989.99976f;
        if (159600.0f < p->fC) {
            p->fC = 159600.0f;
        }
    } else if (159600.0f < p->fC) {
        p->fC -= 15959.999f;
        if (p->fC < 159600.0f) {
            p->fC = 159600.0f;
        }
    }
    s->f08 += 0.00100000005f;
    p->b8 = (s32)(s->f08 * 255.0f);
    p->b2 = particle_joint_glow_textures_us[0][s->h0C];
    if (p->fC <= 159600.0f || s->f10 > 0.0f) {
        s->f04 += s->f10;
    }
    if (p->fC <= 159600.0f) {
        if (0.3f < s->f04) {
            s->f10 = -s->f10;
            s->f04 += s->f10;
        } else if (s->f04 < 0.0f) {
            func_003C7CE0((u8 *)p);
            return;
        }
    } else {
        if (0.15f < s->f04) {
            s->f10 = -s->f10;
            s->f04 += s->f10;
        } else if (s->f04 < 0.0f) {
            func_003C7CE0((u8 *)p);
            return;
        }
    }
    p->rgba = (p->rgba & 0xFFFFFF) + ((s32)(s->f04 * 256.0f) << 24);
    s->f14 += (1.0f - s->f14) * 0.174999997f;
    if (s->h0E == -1) {
        return;
    }
    func_003BDA38(s->obj, s->h0E, &a);
    vec_sub_ba(&b, &D_L01_001E2A40_00464500, &a);
    func_00388830(&b, &b, s->f14);
    vec_add_ab(&p->pos, &a, &b);
}
/* localdecomp:end func_L01_00464500 */
