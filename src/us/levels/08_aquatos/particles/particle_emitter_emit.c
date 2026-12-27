#include "common.h"
#include "names/us/levels/level_08.h"
#include "structs/aquatos_records.h"
#include "structs/moby.h"

/* localdecomp:start func_U_L08_0037B8B8 */
#include "vu0.h"


extern u8 *D_L08_0021EBA0_0037B8B8[];

extern s32 func_U_L08_00422D38(s32);
extern f32 func_U_L08_00422DB0(f32, f32);
extern f32 func_U_L08_00422E68(void);
extern f32 func_U_L08_003EF678(f32);
extern f32 func_U_L08_003EF690(f32);
extern s32 func_U_L08_00422D68(s32, s32);
extern void func_U_L08_003EF580(void *, void *, void *);
extern u8 *func_U_L08_0044B380(void *, void *, u32, f32, s32, u8, s32, s32, s32);

/* On one frame in N (N at pvars +0x20), spawns a drifting particle at a random point of a disc
   around the moby, moving along its axes. Speed, radius, size and lifetime are each drawn from a
   min/max pair in pvars. */
void particle_emitter_emit_us(void *ov) {
    struct Moby *o = ov;
    vu0_v4 a;
    vu0_v4 b;
    struct ParticleEmitterEmitRecord *p;
    u8 *q;
    f32 ang;
    f32 s;
    f32 sz;
    s32 life;

    p = o->pvar;
    if (func_U_L08_00422D38(p->unk_20) != 0) {
        return;
    }
    qzero(&b);
    b.z = func_U_L08_00422DB0(p->unk_00, p->unk_04) * 0.0166666675f;
    func_U_L08_003EF580(&b, &b, &o->matrix[0]);
    ang = func_U_L08_00422E68();
    s = func_U_L08_00422DB0(p->unk_18, p->unk_1C);
    a.x = func_U_L08_003EF678(ang) * s;
    a.y = func_U_L08_003EF690(ang) * s;
    a.z = 0.0f;
    func_U_L08_003EF580(&a, &a, &o->matrix[0]);
    vec_add_ba(&a, &a, &o->position);
    life = func_U_L08_00422D68(p->unk_10, p->unk_14);
    sz = func_U_L08_00422DB0(p->unk_08, p->unk_0C);
    q = func_U_L08_0044B380(&a, &b, 0x4F808080, sz, life, func_U_L08_00422D38(0xFF) & 0xFF, 0, 0x40, 0);
    if (q != 0) {
        q[2] = *D_L08_0021EBA0_0037B8B8[0];
        q[9] = ((p->unk_28 >> 5) << 4) + 4;
    }
}
/* localdecomp:end func_U_L08_0037B8B8 */
