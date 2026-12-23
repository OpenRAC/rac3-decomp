#include "common.h"

/* localdecomp:start func_L39_005CAD78 */
#include "vu0.h"
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    vu0_v4 vel;
    s32 state;
    s32 timer;
    f32 min_z;
    f32 gravity;
} V_005CAD78;
typedef struct {
    u8 pad0[4];
    s32 color;
    u8 roll;
    u8 pad9[7];
    vu0_v4 pos;
    V_005CAD78 v;
} P_005CAD78;
typedef struct { u8 pad[0x20]; vu0_v4 v; } S_005CAD78;
extern s32 func_003D3CB0(void *, void *, s32, s32, s32);
extern s32 func_003D5630(void);
extern u8 *func_L39_005CCB70(void *, f32, s32, s32, f32);
extern u8 *func_L39_005CEC38(void *, s32, f32, f32);
extern f32 func_003C3EC8(void *, s32);
extern void func_003CD250(void *);
extern u8 D_L39_0025F760[];
extern S_005CAD78 D_L39_0025F740;
extern s32 D_L39_00243264;
extern s32 D_001D7B54_sda;

/* Updates a type 35 particle according to its state: it flies freely, or ends where a line test
   hits the world or where it drops below a height (probably water), spawning a splash-like
   particle there in some cases. Gravity pulls it down, and once its timer ends or it falls below
   a floor it fades out and is freed. */
void func_L39_005CAD78(P_005CAD78 *particle) {
    V_005CAD78 *data = &particle->v;
    s32 state = data->state;
    vu0_v4 next_pos;
    f32 surface_z;

    if (state == 0) {
        vec_add_ab(&particle->pos, &particle->pos, &particle->v.vel);
    } else if (state == 1) {
        vec_add_ab(&next_pos, &particle->pos, &particle->v.vel);
        if (func_003D3CB0(&particle->pos, &next_pos, 2, 0, 0) != 0) {
            if (func_003D5630() == 0) {
                func_L39_005CCB70(&D_L39_0025F740.v, 0.2f, D_L39_00243264, -1, 5250.0f);
            }
            func_003CD250(particle);
            return;
        }
        *(u128_t *)&particle->pos = *(u128_t *)&next_pos;
    } else if (state == 3) {
        vec_add_ab(&particle->pos, &particle->pos, &particle->v.vel);
        surface_z = func_003C3EC8(&particle->pos, 0);
        if (particle->pos.z < surface_z) {
            particle->pos.z = surface_z;
            func_L39_005CCB70(&particle->pos, 0.2f, D_001D7B54_sda, -1, 5250.0f);
            func_003CD250(particle);
            return;
        }
    } else {
        vec_add_ab(&next_pos, &particle->pos, &particle->v.vel);
        if (func_003D3CB0(&particle->pos, &next_pos, 2, 0, 0) != 0) {
            if (func_003D5630() != 0) {
                D_L39_0025F740.v.z += 0.05f;
                func_L39_005CEC38(&D_L39_0025F740.v, -1, 0.25f, 3150.0f);
            }
            func_003CD250(particle);
            return;
        }
        *(u128_t *)&particle->pos = *(u128_t *)&next_pos;
    }
    data->vel.z -= data->gravity;
    particle->roll += 2;
    if (--data->timer <= 0 || particle->pos.z < data->min_z) {
        particle->color += 0xF0000000;
        if (particle->color < 0) {
            func_003CD250(particle);
        }
    }
}
/* localdecomp:end func_L39_005CAD78 */
