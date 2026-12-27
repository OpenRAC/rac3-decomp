#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L05_00328AA0 */
#include "vu0.h"

extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern void vec_scale_us(void *, void *, f32);
extern s32 rand_int_us(s32, s32);
extern f32 rand_range_us(f32, f32);
extern u8 *particle_spawn_smoke_us(void *, s32, void *, u32, s32, f32, f32, f32, f32);
extern void particle_spawn_growing_puff_us(void *, void *, s32, s32, f32, s32);
extern vu0_v4 D_L05_001DC930_00328AA0[2] __attribute__((section(".sdata")));
__asm__(".extern D_L05_001DC930_00328AA0, 8");
extern f32 D_L05_001DC95C_00328AA0;

typedef struct {
    /* 0x000 */ u8 pad_00[0x168];
    /* 0x168 */ f32 unk_168;
} HoverRideExhaustData;

__asm__(".extern D_L05_001DC95C_00328AA0, 4");

/* While the ride is flying, emits smoke and glow particles from two exhaust points; prev_pos is
   used to fill the gap moved since the last frame. */
void hover_ride_exhaust_us(struct Moby *m, HoverRideExhaustData *v, vu0_v4 src) {
    vu0_v4 vel;
    vu0_v4 pos;
    vu0_v4 off;
    s32 i;
    s32 c;
    s32 n;
    f32 sz;
    u32 color;

    if (m->state == 3 && v->unk_168 > 0.0f) {
        for (i = 0; i < 2; i++) {
            pos = m->position;
            vec_rotate_by_matrix_us(&off, &D_L05_001DC930_00328AA0[i], &m->matrix[0]);
            vec_add_ab(&pos, &pos, &off);
            vec_scale_us(&vel, &m->matrix[0], v->unk_168 * D_L05_001DC95C_00328AA0);
            c = rand_int_us(0x10, 0x20);
            color = 0x7F000000 | ((c + 8) << 16) | (c << 8) | c;
            n = rand_int_us(0, 2) - 1;
            particle_spawn_smoke_us(&pos, n, &vel, color, 0, 0.25f, 0.8f, 1.01f, rand_range_us(0.5f, 0.75f) * 210000.0f);
            vec_sub_ba(&off, &src, &m->position);
            vec_scale_us(&off, &off, 0.5f);
            vec_add_ab(&pos, &pos, &off);
            c = rand_int_us(0x20, 0x40);
            color = 0x40000000 | (c << 16) | (c << 8) | c;
            sz = rand_range_us(1.0f, 1.5f) * 210000.0f;
            particle_spawn_growing_puff_us(&pos, &vel, color, 0x101010, sz, rand_int_us(0xF, 0x14));
        }
    }
}
/* localdecomp:end func_L05_00328AA0 */
