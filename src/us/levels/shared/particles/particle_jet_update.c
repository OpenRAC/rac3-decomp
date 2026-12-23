#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_0046E1B8 (src/levels/shared/L01_0046A938.c). */
#include "common.h"
#include "vu0.h"
typedef struct {
    f32 target;
    f32 base;
    s32 b;
    s32 a;
    f32 scale;
} Sub;
typedef struct {
    char pad0[0x4];
    s32 result;
    char pad8[0xA - 0x8];
    s16 timer;
    f32 out;
    char vec[0x20 - 0x10];
    Sub sub;
} Obj;
extern void func_003C7CE0(Obj *);
extern void func_003C7CE0(Obj *);
extern void func_003C7CE0(Obj *);
extern void func_003C7CE0(Obj *);
extern void func_003C7CE0(Obj *);
extern void func_003C7CE0(Obj *);
#define U8(p, o) (*(u8 *)((p) + (o)))
#define S16(p, o) (*(s16 *)((p) + (o)))
#define S32(p, o) (*(s32 *)((p) + (o)))
#define F32(p, o) (*(f32 *)((p) + (o)))
extern void func_003C7CE0(Obj *);
extern void func_003C7CE0(Obj *);
#include "vu0.h"
extern void func_003C7CE0(Obj *);
extern void func_003C7CE0(Obj *);
extern void func_003C7CE0(Obj *);
#include "vu0.h"
extern void func_003C7CE0(Obj *);
extern void func_003C7CE0(Obj *);
extern void func_003C7CE0(Obj *);
extern void func_003C7CE0(Obj *);
extern void func_003C7CE0(Obj *);
extern void func_003C7CE0(Obj *);
extern void func_003C7CE0(Obj *);
extern void func_003C7CE0(Obj *);

/* localdecomp:start func_L01_0046AB08 */
typedef struct {
    s32 w0;
    s32 w4;
    s16 h8;
    s16 hA;
    s32 wC;
} JetPuffConfig;

typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 b20;
} JetPuffOwner;

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    JetPuffOwner *target;
    f32 vx, vy, vz;
    JetPuffConfig *cfg;
} Sub_0046E1B8;

typedef struct {
    u8 pad0[4];
    s32 w4;
    u8 b8;
    u8 pad9;
    s16 hA;
    f32 fC;
    vu0_v4 pos;
    Sub_0046E1B8 sub;
} JetPuffParticle;

extern s32 game_mode_current_us;
extern void func_003886E8(void *, void *, f32);
extern void func_003888C8(void *, void *, void *);
extern void func_003C7CE0(Obj *);
extern s32 func_L01_00444338(s32, s32, f32);
extern s32 func_003883C8(s16 *);

void particle_jet_update_us(JetPuffParticle *obj) {
    Sub_0046E1B8 *sub = &obj->sub;
    JetPuffConfig *cfg;
    vu0_v4 v0;
    vu0_v4 v10;
    vu0_v4 v20;
    vu0_q qa, qb, qr;

    if (sub != 0) {
        cfg = sub->cfg;
        obj->fC = (f32)((cfg->h8 * (cfg->wC - obj->hA)) / cfg->wC + cfg->hA) * 1000.0f;
        v0.x = sub->f0;
        v0.y = sub->f4;
        v0.z = sub->f8;
        func_003886E8(&v0, &v0, 0.980000019f);
        sub->f0 = v0.x;
        sub->f4 = v0.y;
        sub->f8 = v0.z;
        if (game_mode_current_us == 0 && sub->target != 0) {
            if (sub->target->b20 == 0xFE) {
                goto kill;
            }
            if (sub->target->b20 != 0xFD) {
                v10.x = sub->vx;
                v10.y = sub->vy;
                v10.z = sub->vz;
                vec_add_ba(&v10, &v10, &v0);
                sub->vx = v10.x;
                sub->vy = v10.y;
                sub->vz = v10.z;
                func_003888C8(&v20, &v10, (u8 *)sub->target + 0xC0);
                __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(v20));
                __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(sub->target->pos));
            } else {
kill:
                func_003C7CE0((Obj *)obj);
                return;
            }
        } else {
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(obj->pos));
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(v0));
        }
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
        __asm__("sqc2 %1, %0" : "=m"(obj->pos) : "j"(qr));
        obj->b8++;
        obj->w4 = func_L01_00444338(cfg->w4, cfg->w0, (f32)obj->hA / (f32)cfg->wC);
        if (func_003883C8(&obj->hA) != 0) {
            func_003C7CE0((Obj *)obj);
        }
    }
}
/* localdecomp:end func_L01_0046AB08 */
