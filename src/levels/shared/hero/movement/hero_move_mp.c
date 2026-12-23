#include "common.h"

/* declared by functions of L39_00629DE0.c, which this file was cut from */
extern u8 D_L39_004997E0[];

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
} O_0062A4C0;
typedef union {
    u8 b[16];
    u32 w[4];
    u16 h[8];
} B_0062A4C0;
extern f32 func_L39_006325D8(void *, void *);
extern void func_L39_00632298(void *, void *, void *, f32);
extern f32 func_L39_00632678(void *, void *);
extern void func_L39_00632558(void *, void *, void *, f32);
extern void func_L39_00632B68(void *, void *, void *);
extern f32 func_L39_00632818(void *, void *);
extern void func_L39_0062AD60(void *);
extern void func_L39_00630548(void *);
extern void func_L39_00631100(void *);
extern f32 func_0038CEA8(void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038CE68(void *, void *);

/* the obfuscated-value getters: a byte key at q decodes to a 32-bit or a 16-bit value */
static __inline__ u32 get32_0062A4C0(u8 *handle) {
    B_0062A4C0 buf;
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
        *out++ = D_L39_004997E0[column + ((rotation + j) & 7) * 255];
    }
    buf.w[0] ^= (u32)handle;
    buf.w[1] ^= buf.w[0];
    return buf.w[1];
}

/* Reads a protected 16-bit value from the pool; the value is stored twice and copies that
   disagree are divided away. An unused handle reads as 0. */
static __inline__ s16 get16_0062A4C0(u8 *handle) {
    B_0062A4C0 buf;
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
        *out++ = D_L39_004997E0[column + ((rotation + j) & 7) * 255];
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
void func_L39_0062A4C0(u8 *hero_arg) {
    O_0062A4C0 *hero = (O_0062A4C0 *)hero_arg;
    V_0062A4C0 start_pos;
    f32 max_speed;
    f32 up_speed;

    max_speed = hero->radius - 0.02f;
    start_pos = hero->pos;
    if ((get32_0062A4C0(&hero->state_handle) ^ 0x14) == 0 || (get32_0062A4C0(&hero->state_handle) ^ 0x83) == 0) {
        if (get16_0062A4C0(&hero->b313) == 0) {
            if (max_speed < func_L39_006325D8(hero, &hero->intended_vel)) {
                func_L39_00632298(hero, &hero->intended_vel, &hero->intended_vel, max_speed);
            }
        }
        up_speed = func_L39_00632678(hero, &hero->intended_vel);
        if (up_speed < 0.0f) {
            f32 m = -hero->f2AC;
            if (up_speed < m) {
                f32 up_floor = m - 0.1f;
                if (up_speed < up_floor) {
                    up_speed = up_floor;
                }
                if (up_speed > 0.0f) {
                    up_speed = 0.0f;
                }
                func_L39_00632558(hero, &hero->intended_vel, &hero->intended_vel, up_speed);
            }
        }
        {
            f32 speed = func_0038CEA8(&hero->intended_vel);
            if (max_speed < speed) {
                func_0038CE20(&hero->intended_vel, &hero->intended_vel, max_speed / speed);
            }
        }
    } else if ((get32_0062A4C0(&hero->state_type_handle) ^ 0xD) != 0 && (get32_0062A4C0(&hero->state_type_handle) ^ 0xE) != 0) {
        if (get16_0062A4C0(&hero->b313) == 0) {
            if (max_speed < func_0038CEA8(&hero->intended_vel)) {
                func_0038CF68(&hero->intended_vel, &hero->intended_vel, max_speed);
            }
        }
    }
    {
        V_0062A4C0 tmp;
        V_0062A4C0 flat_velocity;
        vec_add_ab(&hero->pos, &hero->pos, &hero->intended_vel);
        vec_add_ab(&hero->pos, &hero->pos, &hero->carry);
        hero->on_ground = 0;
        qzero(&hero->carry);
        hero->ground_moby = 0;
        if (func_0038CEA8(&hero->push) <= 0.0001f) {
            func_L39_0062AD60(hero);
            func_L39_00630548(hero);
            vec_sub_ab(&hero->v140, &hero->pos, &start_pos);
            func_L39_00631100(hero);
        } else {
            func_L39_00630548(hero);
        }
        vec_sub_ba(&hero->v150, &hero->pos, &start_pos);
        hero->v170 = hero->v150;
        hero->v160 = hero->v150;
        func_0038CF68(&hero->v150, &hero->v150, 1.0f);
        {
            f32 t = func_0038CE68(&hero->v150, &hero->intended_vel);
            if (t < 0.0f) {
                t = 0.0f;
            }
            func_0038CF68(&hero->v150, &hero->intended_vel, t);
        }
        tmp = hero->intended_vel;
        {
            func_L39_00632B68(hero, &tmp, &tmp);
            func_L39_00632B68(hero, &hero->v170, &hero->v170);
            func_0038CF68(&hero->v170, &hero->v170, 1.0f);
            {
                f32 t = func_0038CE68(&hero->v170, &tmp);
                if (t < 0.0f) {
                    t = 0.0f;
                }
                func_0038CF68(&hero->v170, &tmp, t);
            }
            {
                V_0062A4C0 *up_speed = &hero->v160;
                flat_velocity = hero->intended_vel;
                func_L39_00632298(hero, &flat_velocity, &flat_velocity, 0.0f);
                func_L39_00632298(hero, up_speed, up_speed, 0.0f);
                func_0038CF68(up_speed, up_speed, 1.0f);
                {
                    f32 t = func_0038CE68(up_speed, &flat_velocity);
                    if (t < 0.0f) {
                        t = 0.0f;
                    }
                    func_0038CF68(up_speed, &flat_velocity, t);
                }
            }
        }
        hero->f1A0 = func_0038CEA8(&hero->v150);
        hero->f1A4 = func_L39_006325D8(hero, &hero->v150);
        tmp = hero->v150;
        hero->f1A8 = func_L39_00632818(hero, &tmp);
        hero->f1B0 = func_L39_00632678(hero, &hero->v150);
        if (hero->f1A8 < 0.0f) {
            hero->f1A8 = 0.0f;
        }
        tmp = hero->pos;
        {
            if (func_0038CEA8(&hero->push) > 0.0001f) {
                vec_add_ba(&hero->pos, &hero->pos, &hero->push);
                {
                    f32 w = hero->push.w;
                    qzero(&hero->push);
                    hero->push.w = w;
                }
                func_L39_0062AD60(hero);
                func_L39_00630548(hero);
                vec_sub_ab(&hero->v140, &hero->pos, &start_pos);
                func_L39_00631100(hero);
            }
            vec_sub_ba(&hero->v180, &hero->pos, &tmp);
        }
        hero->f1B4 = func_0038CEA8(&hero->v180);
        hero->v180.w = hero->push.w;
        hero->push.w = 0.0f;
        vec_sub_ba(&hero->v140, &hero->pos, &start_pos);
        hero->f1AC = 0.0f;
        if (hero->f1A4 > 0.004f) {
            f32 r = hero->v140.z / hero->f1A4;
            hero->f1AC = r;
            if (r > 0.5f) {
                hero->f1AC = 0.5f;
            } else if (r < -0.5f) {
                hero->f1AC = -0.5f;
            }
        }
        if (hero->f1A0 > 1.0400001f) {
            func_0038CE20(&hero->v140, &hero->v140, 1.0400001f / hero->f1A0);
            hero->f1A0 = 1.0400001f;
        }
    }
}
/* localdecomp:end func_L39_0062A4C0 */
