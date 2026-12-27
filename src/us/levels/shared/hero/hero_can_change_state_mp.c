#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/hero_types.h"

extern u8 hero_value_decode_table_us[];

/* localdecomp:start func_L39_00635068 */
#include "vu0.h"
typedef struct {
    u8 unk_00[0xA8];
    f32 unk_A8;
    u8 p1[0x2C0 - 0xAC];
    f32 target;
    u8 p2[0x2F0 - 0x2C4];
    s32 unk_2F0;
    u8 p3[0x13E0 - 0x2F4];
    f32 height_offset;
    f32 height_offset_rate;
    u8 p4[4];
    f32 eased_ground_height;
    f32 unk_13F0;
    u8 p5[0x19E4 - 0x13F4];
    u8 unk_19E4;
    u8 p6[3];
    u8 unk_19E8;
    u8 p7[2];
    u8 unk_19EB;
} HeroFloatHeightView;
extern f32 approach_float_us(f32 *, f32, f32);
extern void game_spring(f32 *, f32 *, f32, f32, f32, f32);

/* the protected-byte decode the original inlined at each read (`hero_recent_state_mp` has it expanded) */
static __inline__ u32 decode_006378B0(u8 *q) {
    HeroHeightDecodeBuffer buf;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;
    u32 a;

    if (*q == 0) {
        return 0;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)q;
    buf.w[0] = a;
    buf.w[1] ^= a;
    return buf.w[1];
}

/* Probably a floating or bobbing motion. */
void hero_float_height_update_mp_us(HeroFloatHeightView *self) {
    f32 a;
    f32 b;

    if (self->unk_2F0 >= 11 || self->height_offset < 0.0f
        || (decode_006378B0(&self->unk_19E8) ^ 0x11) == 0
        || (decode_006378B0(&self->unk_19EB) ^ 0x11) == 0
        || (decode_006378B0(&self->unk_19E4) ^ 0x90) == 0) {
        b = self->height_offset;
        a = self->height_offset_rate;
        a = a - (b * 0.005f + a * 0.045f);
        self->height_offset_rate = a;
        if (fabs_asm(b) < 0.001f) {
            if (a < 0.0001f) self->height_offset_rate = 0.0f;
        }
    }
    self->height_offset = self->height_offset + self->height_offset_rate;
    if ((decode_006378B0(&self->unk_19E4) ^ 0x35) == 0 && self->height_offset > 0.0f) {
        if (self->height_offset_rate > 0.0f) self->height_offset_rate = 0.0f;
        approach_float_us(&self->height_offset, 0.0f, 0.0116666667f);
    }
    if ((decode_006378B0(&self->unk_19E4) ^ 0x7E) != 0) {
        if ((decode_006378B0(&self->unk_19E4) ^ 0x90) != 0) {
            game_spring(&self->eased_ground_height, &self->unk_13F0, self->target, 0.027f, 0.3f, 0.0f);
        }
    }
    self->unk_A8 = self->eased_ground_height + -0.12f + self->height_offset;
}
/* localdecomp:end func_L39_00635068 */
