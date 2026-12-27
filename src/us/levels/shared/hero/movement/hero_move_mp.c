#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/hero_types.h"

extern u8 hero_value_decode_table_us[];

/* localdecomp:start func_L39_00627CE8 */
#include "vu0.h"

typedef struct {
    u8 pad0[0xA0];
    vu0_v4 position;
    u8 padB0[0x120 - 0xB0];
    vu0_v4 dir;
    vu0_v4 push;
    vu0_v4 outside_push;
    vu0_v4 dir2;
    vu0_v4 dir3;
    vu0_v4 dir22;
    vu0_v4 unk_180;
    vu0_v4 pad190;
    f32 length;
    f32 flat_speed;
    f32 unk_1A8;
    f32 unk_1AC;
    f32 unk_1B0;
    f32 length2;
    u8 pad1B8[0x1F4 - 0x1B8];
    f32 radius;
    u8 pad1F8[4];
    s32 ground_moby;
    u8 pad200[0x216 - 0x200];
    u8 wall_hit;
    u8 pad217[0x2AC - 0x217];
    f32 ground_distance;
    u8 pad2B0[0x313 - 0x2B0];
    u8 unk_313;
    u8 pad314[0x15A0 - 0x314];
    vu0_v4 carry;
    u8 pad15B0[0x19E4 - 0x15B0];
    u8 state;
    u8 pad19E5;
    u8 state_type_handle;
} HeroMoveHeroMp;
extern f32 hero_flat_length_mp(void *, void *);
extern void hero_set_flat_length_mp(void *, void *, void *, f32);
extern f32 hero_up_component_mp(void *, void *);
extern void hero_set_up_component_mp(void *, void *, void *, f32);
extern void hero_remove_up_component_mp(void *, void *, void *);
extern f32 hero_forward_component_mp(void *, void *);
extern void hero_collide_or_rewind_mp(void *);
extern void hero_l39_ground_probe_mp(void *);
extern void hero_ground_settle_mp_us(void *);
extern f32 vec_length_us(void *);
extern void vec_scale_us(void *, void *, f32);
extern void vec_set_length_us(void *, void *, f32);
extern f32 vec3_dot_us(void *, void *);

/* the obfuscated-value getters: a byte key at q decodes to a 32-bit or a 16-bit value */
static __inline__ u32 get32_0062A4C0(u8 *q) {
    HandleDecodeBuf buf;
    s32 n, k, m, j;
    u8 *bp;
    if (*q == 0) {
        return 0;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    bp = buf.b;
    for (j = 0; j < 40; j += 5) {
        *bp++ = hero_value_decode_table_us[m + ((k + j) & 7) * 255];
    }
    buf.w[0] ^= (u32)q;
    buf.w[1] ^= buf.w[0];
    return buf.w[1];
}

/* Reads a protected 16-bit value from the pool; the value is stored twice and copies that
   disagree are divided away. An unused handle reads as 0. */
static __inline__ s16 get16_0062A4C0(u8 *q) {
    HandleDecodeBuf buf;
    s32 n, k, m, j;
    u8 *bp;
    u32 a, b;
    if (*q == 0) {
        return 0;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    bp = buf.b;
    for (j = 0; j < 24; j += 3) {
        *bp++ = hero_value_decode_table_us[m + ((k + j) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)q;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return buf.h[2];
}

/* Moves the hero for one tick: limits his intended velocity, adds it and the carry to his
   position, resolves collision (again after any extra push) and records the resulting velocity,
   speeds and slope. */
void hero_move_mp_us(u8 *ratchet) {
    HeroMoveHeroMp *o = (HeroMoveHeroMp *)ratchet;
    vu0_v4 saved;
    f32 lim;
    f32 d;

    lim = o->radius - 0.02f;
    saved = o->position;
    if ((get32_0062A4C0(&o->state) ^ 0x14) == 0 || (get32_0062A4C0(&o->state) ^ 0x83) == 0) {
        if (get16_0062A4C0(&o->unk_313) == 0) {
            if (lim < hero_flat_length_mp(o, &o->dir)) {
                hero_set_flat_length_mp(o, &o->dir, &o->dir, lim);
            }
        }
        d = hero_up_component_mp(o, &o->dir);
        if (d < 0.0f) {
            f32 m = -o->ground_distance;
            if (d < m) {
                f32 lo = m - 0.1f;
                if (d < lo) {
                    d = lo;
                }
                if (d > 0.0f) {
                    d = 0.0f;
                }
                hero_set_up_component_mp(o, &o->dir, &o->dir, d);
            }
        }
        {
            f32 len = vec_length_us(&o->dir);
            if (lim < len) {
                vec_scale_us(&o->dir, &o->dir, lim / len);
            }
        }
    } else if ((get32_0062A4C0(&o->state_type_handle) ^ 0xD) != 0 && (get32_0062A4C0(&o->state_type_handle) ^ 0xE) != 0) {
        if (get16_0062A4C0(&o->unk_313) == 0) {
            if (lim < vec_length_us(&o->dir)) {
                vec_set_length_us(&o->dir, &o->dir, lim);
            }
        }
    }
    {
        vu0_v4 a;
        vu0_v4 b;
        vec_add_ab(&o->position, &o->position, &o->dir);
        vec_add_ab(&o->position, &o->position, &o->carry);
        o->wall_hit = 0;
        qzero(&o->carry);
        o->ground_moby = 0;
        if (vec_length_us(&o->push) <= 0.0001f) {
            hero_collide_or_rewind_mp(o);
            hero_l39_ground_probe_mp(o);
            vec_sub_ab(&o->outside_push, &o->position, &saved);
            hero_ground_settle_mp_us(o);
        } else {
            hero_l39_ground_probe_mp(o);
        }
        vec_sub_ba(&o->dir2, &o->position, &saved);
        o->dir22 = o->dir2;
        o->dir3 = o->dir2;
        vec_set_length_us(&o->dir2, &o->dir2, 1.0f);
        {
            f32 t = vec3_dot_us(&o->dir2, &o->dir);
            if (t < 0.0f) {
                t = 0.0f;
            }
            vec_set_length_us(&o->dir2, &o->dir, t);
        }
        a = o->dir;
        {
            hero_remove_up_component_mp(o, &a, &a);
            hero_remove_up_component_mp(o, &o->dir22, &o->dir22);
            vec_set_length_us(&o->dir22, &o->dir22, 1.0f);
            {
                f32 t = vec3_dot_us(&o->dir22, &a);
                if (t < 0.0f) {
                    t = 0.0f;
                }
                vec_set_length_us(&o->dir22, &a, t);
            }
            {
                vu0_v4 *d = &o->dir3;
                b = o->dir;
                hero_set_flat_length_mp(o, &b, &b, 0.0f);
                hero_set_flat_length_mp(o, d, d, 0.0f);
                vec_set_length_us(d, d, 1.0f);
                {
                    f32 t = vec3_dot_us(d, &b);
                    if (t < 0.0f) {
                        t = 0.0f;
                    }
                    vec_set_length_us(d, &b, t);
                }
            }
        }
        o->length = vec_length_us(&o->dir2);
        o->flat_speed = hero_flat_length_mp(o, &o->dir2);
        a = o->dir2;
        o->unk_1A8 = hero_forward_component_mp(o, &a);
        o->unk_1B0 = hero_up_component_mp(o, &o->dir2);
        if (o->unk_1A8 < 0.0f) {
            o->unk_1A8 = 0.0f;
        }
        a = o->position;
        {
            if (vec_length_us(&o->push) > 0.0001f) {
                vec_add_ba(&o->position, &o->position, &o->push);
                {
                    f32 w = o->push.w;
                    qzero(&o->push);
                    o->push.w = w;
                }
                hero_collide_or_rewind_mp(o);
                hero_l39_ground_probe_mp(o);
                vec_sub_ab(&o->outside_push, &o->position, &saved);
                hero_ground_settle_mp_us(o);
            }
            vec_sub_ba(&o->unk_180, &o->position, &a);
        }
        o->length2 = vec_length_us(&o->unk_180);
        o->unk_180.w = o->push.w;
        o->push.w = 0.0f;
        vec_sub_ba(&o->outside_push, &o->position, &saved);
        o->unk_1AC = 0.0f;
        if (o->flat_speed > 0.004f) {
            f32 r = o->outside_push.z / o->flat_speed;
            o->unk_1AC = r;
            if (r > 0.5f) {
                o->unk_1AC = 0.5f;
            } else if (r < -0.5f) {
                o->unk_1AC = -0.5f;
            }
        }
        if (o->length > 0.8666667342185974f) {
            vec_scale_us(&o->outside_push, &o->outside_push, 0.8666667342185974f / o->length);
            o->length = 0.8666667342185974f;
        }
    }
}
/* localdecomp:end func_L39_00627CE8 */
