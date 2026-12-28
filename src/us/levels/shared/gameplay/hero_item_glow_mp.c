#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L39_00641328 */

extern u8 hero_value_decode_table_us[];
extern f32 angle_add_us(f32, f32);
extern f32 fast_sin_us(f32);
extern s32 colour_lerp_us(s32, s32, f32);
extern void particle_spawn_on_moby(void *, s32, s32, s32, s32, s32, f32, f32, s32, s32, f32, s32, s32);

/* An empty handle gives 0. */
static __inline__ s32 Dec_00643B98(u8 *q) {
    ItemGlowScrambleBuf buf;
    
    u8 *d;
    long t;
    s32 x = 0;
    s32 n;
    s32 m;
    s32 k;
    s32 i;

    t = *q;
    if (t != 0) {
        n = *q;
        m = n + 1;
        k = ((s32)q - n) & 7;
        d = buf.b;
        for (i = 0; i < 40; i += 5) {
            *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
        }
        buf.w[0] ^= (u32)q;
        buf.w[1] ^= buf.w[0];
        x = buf.w[1];
    }
    return x;
}

/* Returns whether the protected value at handle equals value. */
static __inline__ s32 DecEq_00643B98(u8 *q, s32 v) {
    return Dec_00643B98(q) == v;
}

/* Pulses the glow color of the moby in item slot 0 and adds glow particles to it, with colors and
   rates that depend on the item id. It fades in from slot time 0x17 and does nothing in hero
   state 0x63. */
void hero_item_glow_mp_us(struct HeroEquipItemsRecord *a0) {
    HeroItemGlowView *a = (HeroItemGlowView *)a0;
    GlowItemMoby *obj;
    s32 color;

    if (a->obj != 0 && !DecEq_00643B98(&a->state, 0x63)) {
        obj = a->obj;
        if ((obj->unk_34 ^ 1) & 1) {
            if (a->unk_470 >= 0x17) {
                vu0_v4 vec;
                vu0_v4 unused;
                color = a->unk_470 - 15;
                if (color > 0x40) color = 0x40;
                if (color < 0) color = 0;
                color = (color << 24) | 0xFFFFFF;
                switch (a->item_in_hand) {
                case 5:
                    a->unk_47C = angle_add_us(a->unk_47C, DEG_TO_RAD(180.0f) * NTSC_FRAME_TIME);
                    obj->color = colour_lerp_us(0xFF00FFFF, 0xFF104080, fast_sin_us(a->unk_47C) * 0.5f + 0.5f);
                    *(vu0_q *)&vec = 0;
                    vec.x = 0.333f;
                    vec.y = -0.05f;
                    particle_spawn_on_moby(&vec, (s32)obj, obj->color & 0x35FFFFFF, -1, 1, 2, 73500.0f, 0.15f, 0, -1, 1.0f, 0, 0);
                    break;
                case 1:
                    *(vu0_q *)&vec = 0;
                    vec.x = 0.195f;
                    vec.y = -0.317f;
                    if (a->firing != 0) {
                        s32 r, m;
                        a->unk_47C = angle_add_us(a->unk_47C, DEG_TO_RAD(400.0f) * NTSC_FRAME_TIME);
                        r = colour_lerp_us(obj->color, colour_lerp_us(0xFF0040FF, 0xFF10BEBE, fast_sin_us(a->unk_47C) * 0.5f + 0.5f), 0.22f);
                        obj->color = r;
                        m = 0x32FFFFFF;
                        if (color < m) m = color;
                        particle_spawn_on_moby(&vec, (s32)obj, r & m, -1, 1, 2, 50400.0f, 0.15f, 0, -1, 1.0f, 0, 0);
                    } else {
                        s32 r, m;
                        a->unk_47C = angle_add_us(a->unk_47C, DEG_TO_RAD(140.0f) * NTSC_FRAME_TIME);
                        r = colour_lerp_us(obj->color, colour_lerp_us(0xFF0028C8, 0xFF10B4B4, fast_sin_us(a->unk_47C) * 0.5f + 0.5f), 0.15f);
                        obj->color = r;
                        m = 0x38FFFFFF;
                        if (color < m) m = color;
                        particle_spawn_on_moby(&vec, (s32)obj, r & m, -1, 1, 2, 50400.0f, 0.15f, 0, -1, 1.0f, 0, 0);
                    }
                    break;
                case 2:
                    a->unk_47C = angle_add_us(a->unk_47C, DEG_TO_RAD(200.0f) * NTSC_FRAME_TIME);
                    obj->color = colour_lerp_us(0xFFDFDFDF, 0xFF20205F, fast_sin_us(a->unk_47C) * 0.5f + 0.5f);
                    break;
                case 4:
                    break;
                }
            }
        }
    }
}
/* localdecomp:end func_L39_00641328 */
