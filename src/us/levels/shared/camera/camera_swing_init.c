#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/shared_camera_records.h"

/*
 * NTSC-U version of `camera_swing_init` in src/levels/shared/camera/camera_scripted_init.c.
 * Constants changed from PAL to NTSC-U: 100 -> 120; 50 -> 60.
 */
#include "vu0.h"
#include "structs/camera_types.h"
typedef struct {
    u8 pad0[512];
    u8 unk_200[48];
    vu0_q unk_230;
    u8 pad240[675 - 576];
    u8 unk_2A3;
    u8 pad2A4[696 - 676];
    f32 unk_2B8;
    u8 pad2BC[712 - 700];
    f32 unk_2C8;
    u8 pad2CC[1120 - 716];
} Ent003EC730;

/* localdecomp:start func_L01_003EA090 */
typedef struct {
    u8 pad0[0x54];
    CameraSwingInitView *unk_54;
    u8 pad58[0x150 - 0x58];
    CameraSwingHeroData b;
    u8 pad290[0x2A0 - 0x290];
    s16 unk_2A0;
    u8 pad2A2;
    u8 unk_2A3;
    u8 pad2A4[0x324 - 0x2A4];
    s32 unk_324;
} E_3EBF40;
extern Ent003EC730 D_L01_001E2AC0_003EA090[];
extern f32 func_00388960_003EA090(f32);
extern f32 func_00388978_003EA090(f32);
extern void func_00388830_003EA090(void *, void *, f32);
extern f32 func_00388A28_003EA090(f32, f32);

/* Init for the swing and grapple camera (mode 7): sets spring and follow settings, takes over the
   current game camera's position and matrix, and aims the yaw along the hero's swing (states 43
   and 44) or towards the anchor. */
void camera_swing_init_us(struct CameraSwingRecord *mp) {
    CameraSwingCamera *m = (CameraSwingCamera *)mp;
    E_3EBF40 *e = (E_3EBF40 *)&D_L01_001E2AC0_003EA090[m->unk_94];
    CameraSwingVars *pv = m->pv;
    CameraSwingAim *q = &pv->swing;
    CameraSwingHeroData *b = &e->b;
    CameraSwingVars *pv2;
    CameraSwingAnchor *t;
    CameraSwingFollow *a;
    CameraSwingPositionSpring *p0;
    CameraSwingAngleSpring *s;
    CameraSwingVars *pb;

    q->unk_4C = 1.5f;
    q->unk_48 = DEG_TO_RAD(12.0f);
    q->unk_58 = DEG_TO_RAD(0.1f);
    q->unk_5C = -DEG_TO_RAD(0.25f);
    q->unk_40 = 0;
    q->unk_44 = b->unk_F0;
    a = &m->pv->a;
    a->unk_00 = 4.64f;
    a->unk_04 = 0.5f;
    a->unk_10 = 2.0f;
    a->unk_14 = 0.05f;
    p0 = &m->pv->position_spring;
    qzero(&p0->unk_00);
    p0->unk_10 = 0.01f;
    p0->unk_14 = 0.3f;
    p0->unk_1E = 120;
    p0->unk_1C = 0;
    p0->unk_18 = 0;
    pb = m->pv;
    s = &pb->position_spring.swing_spring;
    s->unk_04 = 0.02f;
    s->unk_08 = 0.2f;
    s->unk_0C = 0;
    pb->position_spring.swing_spring.unk_00 = 0;
    pv2 = m->pv;
    t = &pv2->t;
    t->unk_04 = 0;
    m->unk_30 = e->unk_54->unk_30;
    m->unk_00 = e->unk_54->unk_00;
    m->unk_10 = e->unk_54->unk_10;
    m->unk_20 = e->unk_54->unk_20;
    m->unk_40 = m->unk_00;
    m->unk_7E = 0;
    if ((u32)(b->unk_100 - 0x2B) < 2) {
        pv2->t.angle = b->angle;
        t->unk_08 = b->unk_138;
        q->unk_30 = func_00388960_003EA090(pv2->t.angle);
        q->unk_34 = func_00388978_003EA090(pv2->t.angle);
        q->unk_38 = 0;
    } else {
        vec_sub_ba(&q->unk_30, b->unk_138 + 0x10, &m->unk_30);
        q->unk_38 = 0;
        q->unk_3C = 0;
        func_00388830_003EA090(&q->unk_30, &q->unk_30, 1.0f);
        pv2->t.angle = func_00388A28_003EA090(q->unk_30, q->unk_34);
        t->unk_08 = b->unk_138;
    }
    e->unk_2A3 = 2;
    e->unk_2A0 = 1;
    ((E_3EBF40 *)&D_L01_001E2AC0_003EA090[m->unk_94])->unk_324 = 60;
}
/* localdecomp:end func_L01_003EA090 */
