#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* declared by functions of L39_00629DE0.c, which this file was cut from */
extern u8 hero_value_decode_table[];

/* localdecomp:start func_L39_0062A4C0 */
#include "vu0.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_0062A4C0;
typedef struct {
    u8 pad0[0xA0];
    V_0062A4C0 pos;
    u8 padB0[0x120 - 0xB0];
    V_0062A4C0 intended_vel;
    V_0062A4C0 push;
    V_0062A4C0 v140;
    V_0062A4C0 v150;
    V_0062A4C0 v160;
    V_0062A4C0 v170;
    V_0062A4C0 v180;
    V_0062A4C0 pad190;
    f32 f1A0;
    f32 f1A4;
    f32 f1A8;
    f32 f1AC;
    f32 f1B0;
    f32 f1B4;
    u8 pad1B8[0x1F4 - 0x1B8];
    f32 radius;
    u8 pad1F8[4];
    s32 ground_moby;
    u8 pad200[0x216 - 0x200];
    u8 on_ground;
    u8 pad217[0x2AC - 0x217];
    f32 f2AC;
    u8 pad2B0[0x313 - 0x2B0];
    u8 b313;
    u8 pad314[0x15A0 - 0x314];
    V_0062A4C0 carry;
    u8 pad15B0[0x19E4 - 0x15B0];
    u8 state_handle;
    u8 pad19E5;
    u8 state_type_handle;
} HeroMp;
typedef union {
    u8 b[16];
    u32 w[4];
    u16 h[8];
} HandleDecodeBuf;
extern f32 hero_flat_length_mp(void *, void *);
extern void hero_set_flat_length_mp(void *, void *, void *, f32);
extern f32 hero_up_component_mp(void *, void *);
extern void hero_set_up_component_mp(void *, void *, void *, f32);
extern void hero_remove_up_component_mp(void *, void *, void *);
extern f32 hero_forward_component_mp(void *, void *);
extern void hero_collide_or_rewind_mp(void *);
extern void hero_l39_ground_probe_mp(void *);
extern void hero_ground_settle_mp(void *);
extern f32 vec_length(void *);
extern void vec_scale(void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern f32 vec3_dot(void *, void *);

/* the obfuscated-value getters: a byte key at q decodes to a 32-bit or a 16-bit value */
static __inline__ u32 get32_0062A4C0(u8 *handle) {
    HandleDecodeBuf buf;
    s32 slot, rotation, column, j;
    u8 *out;
    if (*handle == 0) {
        return 0;
    }
    slot = *handle;
    rotation = ((u32)handle - slot) & 7;
    column = slot + 1;
    out = buf.b;
    for (j = 0; j < 40; j += 5) {
        *out++ = hero_value_decode_table[column + ((rotation + j) & 7) * 255];
    }
    buf.w[0] ^= (u32)handle;
    buf.w[1] ^= buf.w[0];
    return buf.w[1];
}

/* Reads a protected 16-bit value from the pool; the value is stored twice and copies that
   disagree are divided away. An unused handle reads as 0. */
static __inline__ s16 get16_0062A4C0(u8 *handle) {
    HandleDecodeBuf buf;
    s32 slot, rotation, column, j;
    u8 *out;
    u32 key, word;
    if (*handle == 0) {
        return 0;
    }
    slot = *handle;
    rotation = ((u32)handle - slot) & 7;
    column = slot + 1;
    out = buf.b;
    for (j = 0; j < 24; j += 3) {
        *out++ = hero_value_decode_table[column + ((rotation + j) & 7) * 255];
    }
    key = buf.w[0] ^ (u32)handle;
    word = buf.w[1] ^ key;
    buf.w[0] = key;
    buf.w[1] = (word >> 16) / (((word ^ (word >> 16)) << 16) + 1);
    return buf.h[2];
}

/* Moves the hero for one tick: limits his intended velocity, adds it and the carry to his
   position, resolves collision (again after any extra push) and records the resulting velocity,
   speeds and slope. */
void hero_move_mp(u8 *hero_arg) {
    HeroMp *ratchet = (HeroMp *)hero_arg;
    V_0062A4C0 start_pos;
    f32 max_speed;
    f32 up_speed;

    max_speed = ratchet->radius - 0.02f;
    start_pos = ratchet->pos;
    if ((get32_0062A4C0(&ratchet->state_handle) ^ 0x14) == 0 || (get32_0062A4C0(&ratchet->state_handle) ^ 0x83) == 0) {
        if (get16_0062A4C0(&ratchet->b313) == 0) {
            if (max_speed < hero_flat_length_mp(ratchet, &ratchet->intended_vel)) {
                hero_set_flat_length_mp(ratchet, &ratchet->intended_vel, &ratchet->intended_vel, max_speed);
            }
        }
        up_speed = hero_up_component_mp(ratchet, &ratchet->intended_vel);
        if (up_speed < 0.0f) {
            f32 m = -ratchet->f2AC;
            if (up_speed < m) {
                f32 up_floor = m - 0.1f;
                if (up_speed < up_floor) {
                    up_speed = up_floor;
                }
                if (up_speed > 0.0f) {
                    up_speed = 0.0f;
                }
                hero_set_up_component_mp(ratchet, &ratchet->intended_vel, &ratchet->intended_vel, up_speed);
            }
        }
        {
            f32 speed = vec_length(&ratchet->intended_vel);
            if (max_speed < speed) {
                vec_scale(&ratchet->intended_vel, &ratchet->intended_vel, max_speed / speed);
            }
        }
    } else if ((get32_0062A4C0(&ratchet->state_type_handle) ^ 0xD) != 0 && (get32_0062A4C0(&ratchet->state_type_handle) ^ 0xE) != 0) {
        if (get16_0062A4C0(&ratchet->b313) == 0) {
            if (max_speed < vec_length(&ratchet->intended_vel)) {
                vec_set_length(&ratchet->intended_vel, &ratchet->intended_vel, max_speed);
            }
        }
    }
    {
        V_0062A4C0 tmp;
        V_0062A4C0 flat_velocity;
        vec_add_ab(&ratchet->pos, &ratchet->pos, &ratchet->intended_vel);
        vec_add_ab(&ratchet->pos, &ratchet->pos, &ratchet->carry);
        ratchet->on_ground = 0;
        qzero(&ratchet->carry);
        ratchet->ground_moby = 0;
        if (vec_length(&ratchet->push) <= 0.0001f) {
            hero_collide_or_rewind_mp(ratchet);
            hero_l39_ground_probe_mp(ratchet);
            vec_sub_ab(&ratchet->v140, &ratchet->pos, &start_pos);
            hero_ground_settle_mp(ratchet);
        } else {
            hero_l39_ground_probe_mp(ratchet);
        }
        vec_sub_ba(&ratchet->v150, &ratchet->pos, &start_pos);
        ratchet->v170 = ratchet->v150;
        ratchet->v160 = ratchet->v150;
        vec_set_length(&ratchet->v150, &ratchet->v150, 1.0f);
        {
            f32 t = vec3_dot(&ratchet->v150, &ratchet->intended_vel);
            if (t < 0.0f) {
                t = 0.0f;
            }
            vec_set_length(&ratchet->v150, &ratchet->intended_vel, t);
        }
        tmp = ratchet->intended_vel;
        {
            hero_remove_up_component_mp(ratchet, &tmp, &tmp);
            hero_remove_up_component_mp(ratchet, &ratchet->v170, &ratchet->v170);
            vec_set_length(&ratchet->v170, &ratchet->v170, 1.0f);
            {
                f32 t = vec3_dot(&ratchet->v170, &tmp);
                if (t < 0.0f) {
                    t = 0.0f;
                }
                vec_set_length(&ratchet->v170, &tmp, t);
            }
            {
                V_0062A4C0 *up_speed = &ratchet->v160;
                flat_velocity = ratchet->intended_vel;
                hero_set_flat_length_mp(ratchet, &flat_velocity, &flat_velocity, 0.0f);
                hero_set_flat_length_mp(ratchet, up_speed, up_speed, 0.0f);
                vec_set_length(up_speed, up_speed, 1.0f);
                {
                    f32 t = vec3_dot(up_speed, &flat_velocity);
                    if (t < 0.0f) {
                        t = 0.0f;
                    }
                    vec_set_length(up_speed, &flat_velocity, t);
                }
            }
        }
        ratchet->f1A0 = vec_length(&ratchet->v150);
        ratchet->f1A4 = hero_flat_length_mp(ratchet, &ratchet->v150);
        tmp = ratchet->v150;
        ratchet->f1A8 = hero_forward_component_mp(ratchet, &tmp);
        ratchet->f1B0 = hero_up_component_mp(ratchet, &ratchet->v150);
        if (ratchet->f1A8 < 0.0f) {
            ratchet->f1A8 = 0.0f;
        }
        tmp = ratchet->pos;
        {
            if (vec_length(&ratchet->push) > 0.0001f) {
                vec_add_ba(&ratchet->pos, &ratchet->pos, &ratchet->push);
                {
                    f32 w = ratchet->push.w;
                    qzero(&ratchet->push);
                    ratchet->push.w = w;
                }
                hero_collide_or_rewind_mp(ratchet);
                hero_l39_ground_probe_mp(ratchet);
                vec_sub_ab(&ratchet->v140, &ratchet->pos, &start_pos);
                hero_ground_settle_mp(ratchet);
            }
            vec_sub_ba(&ratchet->v180, &ratchet->pos, &tmp);
        }
        ratchet->f1B4 = vec_length(&ratchet->v180);
        ratchet->v180.w = ratchet->push.w;
        ratchet->push.w = 0.0f;
        vec_sub_ba(&ratchet->v140, &ratchet->pos, &start_pos);
        ratchet->f1AC = 0.0f;
        if (ratchet->f1A4 > 0.004f) {
            f32 r = ratchet->v140.z / ratchet->f1A4;
            ratchet->f1AC = r;
            if (r > 0.5f) {
                ratchet->f1AC = 0.5f;
            } else if (r < -0.5f) {
                ratchet->f1AC = -0.5f;
            }
        }
        if (ratchet->f1A0 > 1.0400001f) {
            vec_scale(&ratchet->v140, &ratchet->v140, 1.0400001f / ratchet->f1A0);
            ratchet->f1A0 = 1.0400001f;
        }
    }
}
/* localdecomp:end func_L39_0062A4C0 */
