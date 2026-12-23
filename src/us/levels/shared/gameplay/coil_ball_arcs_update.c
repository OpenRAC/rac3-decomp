#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_0030CB20 (src/levels/shared/L01_003068B8.c). */
#include "common.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
typedef int q128_003090E0 __attribute__((mode(TI)));
typedef struct {
    union {
        q128_003090E0 q;
        f32 f[4];
    } v;
    void *owner;
    s32 flags;
    u8 b18;
    u8 b19;
    u16 h1A;
    f32 f1C;
    s32 w20;
} Query_003090E0;
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern u8 *coil_arcs_us;

/* localdecomp:start func_L01_0030C880 */
typedef struct {
    f32 v[4];
    s32 w16;
    f32 f20;
    s32 w24;
    s32 w28;
    f32 f32_;
    s32 w36;
    f32 f40;
    f32 f44;
} S_0030CD20_CB20;
#include "vu0.h"
typedef struct {
    vu0_v4 a, b, start, end;
    f32 phase0[3], step0[3], size0[3];
    f32 phase1[3], step1[3], size1[3];
    s32 timer;
    u8 *owner, *target;
    s32 remaining, duration, done;
} CoilArcMotion;
extern u8 *coil_arcs_us;
extern u8 item_weapon_rows_us[];
extern u8 weapon_table_l01_us[];
void coil_ball_arcs_update_us(u8 *obj) {
    extern f32 func_00389380(f32, f32);
    extern f32 func_00388960(f32);
    extern f32 func_00388978(f32);
    extern u8 *func_0037E0B8(void *);
    extern void moby_gravity_up(void *, void *, s32);
    extern void func_003886E8(f32 *, f32 *, f32);
    extern void func_003886C0(void *, void *, void *, f32);
    extern s32 func_00388398(void *);
    extern void func_00388830(S_0030CD20_CB20 *, S_0030CD20_CB20 *, f32);
    extern void damage_info_fill(void *, void *, s32, f32, void *);
    extern void damage_queue(void *, void *);
    extern void coil_ball_burst_us(void *, s32, s32);
    extern void func_L01_0031AC38(void *, s32, void *);
    vu0_v4 delta;
    Query_003090E0 hit;
    u8 *vars=*(u8 **)(obj+0x68);
    CoilArcMotion *a;
    s32 i;
    u8 *rec;
    for (i=0;i<12;i++) {
        a=(CoilArcMotion *)(i*160+(s32)coil_arcs_us);
        if (a->owner != obj) continue;
        *(vu0_q *)&a->start=*(vu0_q *)(obj+0x10);
        if (a->remaining) {
            a->phase0[0]=func_00389380(a->phase0[0],a->step0[0]*100.0f);
            a->phase0[1]=func_00389380(a->phase0[1],a->step0[1]*100.0f);
            a->phase0[2]=func_00389380(a->phase0[2],a->step0[2]*100.0f);
            a->phase1[0]=func_00389380(a->phase1[0],a->step1[0]*100.0f);
            a->phase1[1]=func_00389380(a->phase1[1],a->step1[1]*100.0f);
            a->phase1[2]=func_00389380(a->phase1[2],a->step1[2]*100.0f);
        } else {
            a->phase0[0]=func_00389380(a->phase0[0],a->step0[0]);
            a->phase0[1]=func_00389380(a->phase0[1],a->step0[1]);
            a->phase0[2]=func_00389380(a->phase0[2],a->step0[2]);
            a->phase1[0]=func_00389380(a->phase1[0],a->step1[0]);
            a->phase1[1]=func_00389380(a->phase1[1],a->step1[1]);
            a->phase1[2]=func_00389380(a->phase1[2],a->step1[2]);
        }
        a->a.x=func_00388960(a->phase0[0])*a->size0[0];
        a->a.y=func_00388978(a->phase0[1])*a->size0[1];
        a->a.z=-func_00388978(a->phase0[2])*a->size0[2];
        a->b.x=func_00388960(a->phase1[0])*a->size1[0];
        a->b.y=func_00388978(a->phase1[1])*a->size1[1];
        a->b.z=-func_00388978(a->phase1[2])*a->size1[2];
        if (a->target) {
            u8 *state=func_0037E0B8(a->target);
            if (state) {
                moby_gravity_up(a->target,&delta,1);
                func_003886E8((f32 *)&delta,(f32 *)&delta,*(f32 *)(state+0x10));
                vec_add_ab(&a->end,&delta,a->target+0x10);
            } else {
                *(vu0_q *)&a->end=*(vu0_q *)(a->target+0x10);
            }
            func_003886C0(&a->end,&a->start,&a->end,1.0f-(f32)a->remaining/(f32)a->duration);
        }
        if (func_00388398(&a->remaining)) {
            if (*(s32 *)(a->target+0x98) && !a->done) {
                vec_sub_ab(&delta,&a->end,&a->start);
                func_00388830((S_0030CD20_CB20 *)&delta,(S_0030CD20_CB20 *)&delta,0.0333333351f);
                rec=weapon_table_l01_us+item_weapon_rows_us[0x10]*240;
                damage_info_fill(&hit,obj,0x410000,*(f32 *)(rec+0x70),&delta);
                hit.b18=1;
                hit.b19=3;
                hit.h1A=*(u16 *)(obj+0xAA);
                damage_queue(a->target,&hit);
                a->done=1;
                coil_ball_burst_us(&a->end,10,1);
                func_L01_0031AC38(a->target,0x10,*(void **)(obj+0xB8));
            }
            if (func_00388398(&a->timer)) {
                a->owner=0;
                --*(s32 *)(vars+0x1C);
            }
        }
    }
}
/* localdecomp:end func_L01_0030C880 */
