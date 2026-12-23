#include "common.h"

/* localdecomp:start func_L13_004429F0 */
#include "vu0.h"
typedef struct {
    u8 type;        /* 0x00 */
    s8 flags;       /* 0x01 */
    u8 texture;     /* 0x02 */
    u8 render;      /* 0x03 */
    u32 rgba;       /* 0x04 */
    u8 spin;        /* 0x08 */
    u8 render2;     /* 0x09 */
    s16 life;       /* 0x0A */
    u32 end_rgba;   /* 0x0C */
    vu0_v4 pos;     /* 0x10 */
    vu0_v4 end;     /* 0x20 */
    vu0_v4 vel;     /* 0x30 */
} P_004429F0;
extern u8 *D_L13_0021EF18[];
extern P_004429F0 *func_L01_004618E0(s32);
extern f32 func_003824E0(f32, f32);
extern void func_0038CF68(void *, void *, f32);
/* Spawns one particle of system 0 at pos, heading along vel. type 0, 1 or 2 picks how far it
   travels, how opaque it is and its texture. */
void func_L13_004429F0(vu0_v4 *pos, s32 type, vu0_v4 *vel, f32 scale) {
    vu0_v4 direction;
    vu0_v4 *direction_ptr;
    vu0_v4 offset;
    vu0_v4 end_pos;
    vu0_v4 end_tmp;
    P_004429F0 *particle;
    s32 alpha;
    s32 texture_index;
    f32 start_size;
    f32 travel;
    direction_ptr = &direction;
    direction = *vel;
    particle = func_L01_004618E0(0);
    if (particle == 0) {
        return;
    }
    alpha = 0;
    start_size = 0.0f;
    travel = start_size;
    texture_index = type;
    switch (type) {
    case 0:
        alpha = 0x14;
        start_size = 0.015f;
        travel = func_003824E0(0.01f, 1.0f);
        break;
    case 1:
        alpha = 0xD;
        start_size = 0.5f;
        travel = func_003824E0(1.0f, 5.0f);
        break;
    case 2:
        alpha = 0xD;
        texture_index = 1;
        start_size = 1.0f;
        travel = func_003824E0(20.0f, 30.0f);
        break;
    }
    offset = *direction_ptr;
    func_0038CF68(&offset, &offset, travel);
    particle->life = type;
    particle->rgba = ((alpha >> 2) << 24) | 0x606060;
    particle->end_rgba = (alpha << 24) | 0x907070;
    particle->render2 = 100;
    particle->render = 0x44;
    particle->flags = 3;
    particle->texture = D_L13_0021EF18[0][texture_index];
    particle->pos = *pos;
    vec_add_ab(&end_tmp, pos, &offset);
    end_pos = end_tmp;
    particle->end = end_pos;
    particle->pos.w = start_size;
    particle->end.w = 1.0f;
    particle->vel = *direction_ptr;
    particle->vel.w = scale;
}
/* localdecomp:end func_L13_004429F0 */
