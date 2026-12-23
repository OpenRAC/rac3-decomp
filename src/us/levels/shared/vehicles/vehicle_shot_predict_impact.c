#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_00533600 (src/levels/shared/L39_00533600.c) */
/* localdecomp:start func_L39_00532F88 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_00533600;
typedef struct { u8 p0[0x10]; s32 x10; } ShotImpactMobyClass;
typedef struct {
    u8 p0[0x24]; ShotImpactMobyClass *x24;
    u8 p28[0x98 - 0x28]; s32 x98;
    u8 p9C[0xAA - 0x9C]; s16 hAA;
} ShotImpactSkippedMoby;
typedef struct { u8 p0[0x2548]; s32 x2548; } ShotImpactOwner;
typedef struct {
    u8 p0[0x28]; ShotImpactOwner *p28;
    u8 b2C; u8 b2D; u8 p2E[2];
    V4_00533600 q30;
} ShotImpactPvars;
typedef struct { u8 p0[0x10]; V4_00533600 pos; u8 p20[0x68 - 0x20]; ShotImpactPvars *vars; } ShotImpactMoby;

extern ShotImpactSkippedMoby *coll_hit_moby_mp_us __attribute__((section(".data")));
extern V4_00533600 coll_hit_point_mp_us;
extern f32 func_00388770(void *);
extern void func_00388830(void *, void *, f32);
extern void player_moby_lists_coll_on(s32);
extern s32 func_003CE740(void *, void *, s32, void *, s32);
extern f32 func_003887C8(void *, void *);
extern void player_moby_lists_coll_off(void);

void vehicle_shot_predict_impact(ShotImpactMoby *m) {
    ShotImpactPvars *v = m->vars;
    ShotImpactSkippedMoby *list[4];
    V4_00533600 t;
    ShotImpactSkippedMoby *o;
    f32 len;
    s32 n = 0;
    s32 i;

    if (v->b2D == 0) {
        len = func_00388770(v);
        func_00388830(&t, v, len * 180.0f * 0.125f);
        vec_add_ab(&t, &t, &m->pos);
        player_moby_lists_coll_on(v->p28->x2548);
    again:
        if (func_003CE740(&m->pos, &t, 2, 0, 0)) {
            if (n < 4 && (o = coll_hit_moby_mp_us) != 0 && (o->hAA == 0x107C || o->hAA == 0x107E)) {
                list[n++] = o;
                o->x98 = 0;
                goto again;
            }
            {
                f32 d = func_003887C8(&m->pos, &coll_hit_point_mp_us);
                v->q30 = coll_hit_point_mp_us;
                v->b2C = d / len;
            }
        }
        player_moby_lists_coll_off();
        v->b2D = 8;
    } else {
        v->b2D--;
    }
    for (i = 0; i < n; i++) {
        list[i]->x98 = list[i]->x24->x10;
    }
}
/* localdecomp:end func_L39_00532F88 */
