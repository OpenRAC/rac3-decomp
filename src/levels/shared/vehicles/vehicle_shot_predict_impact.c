#include "common.h"

/* localdecomp:start func_L39_00533600 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_00533600;
typedef struct { u8 p0[0x10]; s32 x10; } X_00533600;
typedef struct {
    u8 p0[0x24]; X_00533600 *x24;
    u8 p28[0x98 - 0x28]; s32 x98;
    u8 p9C[0xAA - 0x9C]; s16 hAA;
} O_00533600;
typedef struct { u8 p0[0x2548]; s32 x2548; } P_00533600;
typedef struct {
    u8 p0[0x28]; P_00533600 *p28;
    u8 frames_to_impact; u8 recheck_timer; u8 p2E[2];
    V4_00533600 impact_point;
} V_00533600;
typedef struct { u8 p0[0x10]; V4_00533600 pos; u8 p20[0x68 - 0x20]; V_00533600 *vars; } M_00533600;

extern O_00533600 *D_L39_0025F758 __attribute__((section(".data")));
extern V4_00533600 D_L39_0025F760;
extern f32 func_0038CEA8(void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_L39_005FFDF8(s32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern f32 func_0038CF00(void *, void *);
extern void func_L39_005FFE78(void);

/* Predicts where the projectile will hit, every 8 frames: casts a ray about 21 frames ahead,
   skipping up to 4 mobys of classes 0x107C and 0x107E, and stores the hit point and the frames
   left until impact. */
void func_L39_00533600(M_00533600 *moby) {
    V_00533600 *pvars = moby->vars;
    O_00533600 *skipped[4];
    V4_00533600 ray_end;
    O_00533600 *hit_moby;
    f32 speed;
    s32 skipped_count = 0;
    s32 i;

    if (pvars->recheck_timer == 0) {
        speed = func_0038CEA8(pvars);
        func_0038CF68(&ray_end, pvars, speed * 150.0f / 7.0f);
        vec_add_ab(&ray_end, &ray_end, &moby->pos);
        func_L39_005FFDF8(pvars->p28->x2548);
    again:
        if (func_003D3CB0(&moby->pos, &ray_end, 2, 0, 0)) {
            if (skipped_count < 4 && (hit_moby = D_L39_0025F758) != 0 && (hit_moby->hAA == 0x107C || hit_moby->hAA == 0x107E)) {
                skipped[skipped_count++] = hit_moby;
                hit_moby->x98 = 0;
                goto again;
            }
            {
                f32 distance = func_0038CF00(&moby->pos, &D_L39_0025F760);
                pvars->impact_point = D_L39_0025F760;
                pvars->frames_to_impact = distance / speed;
            }
        }
        func_L39_005FFE78();
        pvars->recheck_timer = 7;
    } else {
        pvars->recheck_timer--;
    }
    for (i = 0; i < skipped_count; i++) {
        skipped[i]->x98 = skipped[i]->x24->x10;
    }
}
/* localdecomp:end func_L39_00533600 */
