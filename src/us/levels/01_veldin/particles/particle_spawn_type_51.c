#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L01_0046B5E8 */

typedef struct {
    vu0_q vec;
    s16 unk_10;
    u8 state;
    u8 unk_13;
    u8 unk_14;
    u8 unk_15;
    u8 unk_16;
    u8 unk_17;
    s32 unk_18;
    f32 unk_1C;
} __attribute__((aligned(16))) Inner;

typedef struct {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
    u8 unk_03;
    u32 unk_04;
    u8 unk_08;
    u8 unk_09;
    s16 unk_0A;
    f32 unk_0C;
    vu0_q pos;
    Inner in;
} __attribute__((aligned(16))) Part;

extern Part *particle_alloc(s32 id);
extern s32 random_next_us(void);
extern f32 rand_range_us(f32 low, f32 high);
extern f32 rand_angle_us(void);
extern void dir_from_angles_us(void *dst, f32 a, f32 b, f32 c);
extern u8 *D_L01_002211FC[];

/* Allocates a particle (id 0x51) at the given position and fills it from the arguments; the mode
 * byte picks a plain variant or a variant with a random direction, speed and tint. Returns the
 * particle or 0. */
Part *particle_spawn_type_51_us(vu0_q *pos, u8 a1, u8 a2, s16 a3, u8 t0, u8 t1, s32 t2, f32 f12, f32 f13) {
    Part *p = particle_alloc(0x51);
    Inner *in;
    s32 v;

    if (p != 0) {
        p->pos = *pos;
        in = &p->in;
        p->unk_09 = 0x70;
        p->unk_03 = 0x44;
        p->unk_01 = 0;
        p->unk_02 = D_L01_002211FC[1][random_next_us() & 7];
        p->unk_0C = 21000.0f;
        p->unk_08 = random_next_us();
        in->state = a2;
        in->unk_13 = t0;
        in->unk_18 = t2;
        in->unk_1C = f12;
        in->unk_17 = a1;
        in->unk_10 = a3;
        in->unk_15 = t1;
        switch (in->state) {
        case 0:
            p->unk_0A = a3;
            p->unk_04 = 0xFF808080;
            in->unk_14 = 0;
            break;
        case 1:
            f12 = rand_range_us(3.0f, 9.0f) * f13;
            f12 = f12 * NTSC_FRAME_TIME;
            f13 = rand_angle_us();
            dir_from_angles_us(in, f12, f13, rand_range_us(DEG_TO_RAD(77.0f), DEG_TO_RAD(103.0f)));
            p->unk_0C = 42000.0f;
            v = (random_next_us() & 0x1F) + 0x10;
            in->unk_16 = v;
            p->unk_04 = (in->unk_16 << 24) | 0x808080;
            p->unk_0A = t1;
            in->unk_14 = 1;
            break;
        }
    }
    return p;
}
/* localdecomp:end func_L01_0046B5E8 */
