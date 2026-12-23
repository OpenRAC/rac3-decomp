#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L19_00335330 (src/levels/shared/L19_00331380.c). */
#include "common.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) t1v;
typedef t1v t0v;
typedef struct {
    u8 pad0[0x25C0];
    s32 w25C0;
    u8 pad25C4[0x286C - 0x25C4];
    s32 w286C;
} GadgebotHero;
#include "vu0.h"
extern GadgebotHero D_1A4BE0;
extern void moby_set_state(void *, s32, s32);
extern void moby_set_triggered(void *, s32);
extern void func_U_L19_00334958(u8 *);
#define HERO_00331380 ((u8 *)&D_1A4BE0)
extern void moby_set_state(void *, s32, s32);
extern void moby_set_triggered(void *, s32);
extern void func_U_L19_00334958(u8 *obj);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern s32 coll_sphere_push(void *, s32, u8 *, f32);
#include "vu0.h"

/* localdecomp:start func_U_L19_00334958 */
extern void moby_pick_end_point(void *, void *, void *);
extern s32 coll_sphere_push(void *, s32, u8 *, f32);
extern void moby_set_triggered(void *, s32);
extern void moby_set_state(void *, s32, s32);
extern void func_003BE4F0(u8 *, s32, s32, s32);
extern char hero_position_us[];


void func_U_L19_00334958(u8 *obj) {
    t0v t0;
    t1v t1;
    u8 *vars = *(u8 **)(obj + 0x68);
    moby_pick_end_point(*(void **)(vars + 0x358), hero_position_us, &t0);
    t1 = t0;
    t1.z += *(f32 *)(vars + 0x140) + *(f32 *)(vars + 0x144);
    if (coll_sphere_push(&t1, 0, obj, *(f32 *)(vars + 0x140)) == 0) {
        *(t0v *)(vars + 0x3C0) = t0;
        moby_set_triggered(*(void **)(vars + 0x358), 0);
        *(s32 *)(vars + 0x358) = 0;
        *(s32 *)(obj + 0x98) = (*(s32 **)(obj + 0x24))[4];
        moby_set_state(obj, 0x10, 4);
        if (obj[0x43] != 0) {
            func_003BE4F0(obj, 0, 0, 0x14);
        }
    }
}
/* localdecomp:end func_U_L19_00334958 */
