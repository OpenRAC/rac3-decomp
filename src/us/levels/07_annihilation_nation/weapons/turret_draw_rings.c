#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "vu0.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_003AE398 */
extern void copy_memory_aligned_us(void *, void *, s32);
extern void vec_scale_us(void *, void *, f32);
extern void fx_ring_fan_us(void *, s32, s32, s32, s32, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0xE0];
    /* 0xE0 */ f32 unk_E0;
} TurretDrawRingsData;


/* Advances a scroll value on the moby's vars (wrapping at 7) and draws two fan rings (fx_ring_fan,
 * parts 0x15 and 0x2B, colour 0x20FF8080) from its matrix scaled by 2.2. */
void turret_draw_rings_us(struct Moby *a0) {
    f32 m[16] __attribute__((aligned(16)));
    TurretDrawRingsData *d;

    d = a0->pvar;
    d->unk_E0 += 0.055f;
    if (d->unk_E0 >= 7.0f) {
        d->unk_E0 -= 7.0f;
    }
    copy_memory_aligned_us(m, &a0->matrix[0], 0x30);
    *(vu0_q *)&m[12] = *(vu0_q *)&a0->position;
    vec_scale_us(&m[0], &m[0], 2.2f);
    vec_scale_us(&m[4], &m[4], 2.2f);
    vec_scale_us(&m[8], &m[8], 2.2f);
    fx_ring_fan_us(m, 0x15, 0x20FF8080, 8, 1, d->unk_E0);
    fx_ring_fan_us(m, 0x2B, 0x20FF8080, 8, 1, d->unk_E0);
}
/* localdecomp:end func_L07_003AE398 */
