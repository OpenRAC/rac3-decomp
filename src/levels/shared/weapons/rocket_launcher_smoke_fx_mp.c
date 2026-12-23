#include "common.h"

/* localdecomp:start func_L39_00548E60 */
#include "vu0.h"
extern void func_L01_0040E020(void *);
extern void func_0038CE20(void *, void *, f32);
extern s32 func_L39_005B4398(s32);
extern u8 *func_L01_004669B0(void *, f32, f32, f32, s32, void *, f32, u32, s32);

/* While the launcher's counter at +0xBC is running, counts it down and puffs smoke and flashes
   out of the muzzle. */
void func_L39_00548E60(u8 *launcher) {
    vu0_v4 pos;
    vu0_v4 muzzle_offset;
    vu0_v4 smoke_velocity;
    s32 i;
    s32 j;
    s32 spin;
    s32 life;
    f32 size;

    if (launcher[0xBC] == 0) {
        return;
    }
    func_L01_0040E020(launcher + 0xBC);
    func_0038CE20(&pos, launcher + 0xD0, 0.1f);
    vec_add_ba(&pos, &pos, launcher + 0x10);
    func_0038CE20(&muzzle_offset, launcher + 0xC0, 0.275f);
    vec_add_ab(&pos, &pos, &muzzle_offset);
    func_0038CE20(&smoke_velocity, launcher + 0xD0, 0.120000005f);
    for (i = 0; i < 4; i++) {
        u8 *particle;
        spin = func_L39_005B4398(0x10);
        if (func_L39_005B4398(2) != 0) {
            spin = -spin;
        }
        particle = func_L01_004669B0(&pos, 0.04f, 1.0f, 0.9f, spin, &smoke_velocity, 52500.0f, 0x7F204080, 0);
        if (particle != 0) {
            u8 *particle_data = particle + 0x20;
            *(s16 *)(particle + 0xA) = 7;
            particle[9] = ((*(s16 *)(launcher + 0x32) >> 5) << 4) + 4;
            *(s32 *)(particle_data + 4) = 2;
            particle_data[0xA] = 0x7F;
            particle_data[0xB] = particle[0xA];
        }
    }
    spin = 0x10;
    size = 15750.001f;
    life = 2;
    for (j = 0; j < 3; j++) {
        u8 *particle;
        particle = func_L01_004669B0(&pos, 0.02f, 1.0f, 1.0f, spin, &smoke_velocity, size, 0x7FFFFFFF, 0);
        if (particle != 0) {
            u8 *particle_data = particle + 0x20;
            particle[9] = ((*(s16 *)(launcher + 0x32) >> 5) << 4) + 4;
            *(s16 *)(particle + 0xA) = life;
            particle[8] = func_L39_005B4398(0xFF);
            *(s32 *)(particle_data + 4) = 2;
            particle_data[0xA] = 0x7F;
            particle_data[0xB] = particle[0xA];
        }
        spin = -spin;
        life <<= 1;
        size -= 3150.0f;
    }
}
/* localdecomp:end func_L39_00548E60 */

/* localdecomp:start func_L39_005490D0 */
#include "vu0.h"

extern f32 D_L39_0024AFE0;
__asm__(".extern D_L39_0024AFE0, 4");
extern f32 D_L39_0024AFE4;
__asm__(".extern D_L39_0024AFE4, 4");
extern s32 D_L39_0024AFE8;
__asm__(".extern D_L39_0024AFE8, 4");
extern s32 D_L39_0024AFEC;
__asm__(".extern D_L39_0024AFEC, 4");
extern s32 D_L39_0024AFF0;
__asm__(".extern D_L39_0024AFF0, 4");
extern f32 D_L39_0024AFF4;
__asm__(".extern D_L39_0024AFF4, 4");
extern f32 D_L39_0024AFF8;
__asm__(".extern D_L39_0024AFF8, 4");
extern f32 D_L39_0024AFFC;
__asm__(".extern D_L39_0024AFFC, 4");
extern f32 D_L39_0024B000;
__asm__(".extern D_L39_0024B000, 4");
extern f32 D_L39_0024B004;
__asm__(".extern D_L39_0024B004, 4");
extern f32 D_L39_0024B008;
__asm__(".extern D_L39_0024B008, 4");

extern void func_0038D000(void *, void *, void *);
extern void func_0038D890(void *, void *, void *, f32);
extern f32 func_L39_005B4410(f32, f32);
extern f32 func_L39_005B4468(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern void func_0038CE20(void *, void *, f32);
extern u8 *func_L01_004660F8(void *, void *);
extern void func_003C4840(void *, void *, f32);
extern void func_0038D850(void *, void *, void *);
extern u8 *func_L01_0046A610(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);

/* Spawns the effects of the launcher firing: flame streaks and embers along the hero's aim, and
   starts the 5-frame muzzle smoke at +0xBC. */
void func_L39_005490D0(u8 *launcher) {
    vu0_v4 spin_quat;
    vu0_v4 dir;
    vu0_v4 aim_dir;
    vu0_v4 muzzle_pos;
    vu0_v4 velocity;
    vu0_v4 spawn_pos;
    vu0_v4 hero_drift;
    u8 *hero;
    u8 *particle;
    s32 i;
    f32 spread_angle;
    s32 life;
    s32 spin;
    f32 ember_size;
    vu0_v4 *c;
    s32 colour;

    hero = *(u8 **)(*(u8 **)(launcher + 0x68) + 0x40);
    if (hero == 0) {
        return;
    }
    *(vu0_q *)&aim_dir = 0;
    aim_dir.x = 0.3f;
    aim_dir.y = -1.0f;
    aim_dir.w = 1.0f;
    colour = 0x307F7F7F;
    func_0038D000(&aim_dir, &aim_dir, launcher + 0xC0);
    spread_angle = 0.0f;
    vec_add_ab(&muzzle_pos, launcher + 0x10, &aim_dir);
    launcher[0xBC] = 5;
    func_0038D890(&aim_dir, hero + 0x380, hero + 0x390, 0.34906584f);
    dir = aim_dir;
    for (i = 19; i >= 0; i--) {
        spread_angle = func_0038DAB8(spread_angle, func_L39_005B4410(0.0f, 0.62831855f));
        func_0038CE20(&velocity, &dir, func_L39_005B4410(0.120000005f, 0.36f));
        particle = func_L01_004660F8(&muzzle_pos, &velocity);
        if (particle != 0) {
            c = (vu0_v4 *)(particle + 0x30);
            func_0038CE20(&velocity, &dir, 0.75f);
            vec_add_ab(particle + 0x10, &muzzle_pos, &velocity);
            *(vu0_v4 *)(particle + 0x20) = muzzle_pos;
            c->w = 2.0f;
            *(f32 *)(particle + 0x1C) = 0.05f;
            *(f32 *)(particle + 0x2C) = 0.5f;
            *(s32 *)(particle + 0x4) = colour;
            *(s32 *)(particle + 0xC) = colour;
        }
        if (fabs_asm(spread_angle) > 1e-5f) {
            func_003C4840(&spin_quat, hero + 0x380, spread_angle);
            func_0038D850(&dir, &aim_dir, &spin_quat);
        }
    }
    func_0038D890(&aim_dir, hero + 0x380, hero + 0x390, D_L39_0024AFE0 * 0.017453292f);
    spread_angle = 0.0f;
    dir = aim_dir;
    qzero(&hero_drift);
    if (*(s32 *)(hero + 0x2D0) != 0) {
        func_0038CE20(&hero_drift, hero + 0x140, 1.7f);
    }
    for (i = 0; i < 20; i++) {
        spread_angle = func_0038DAB8(spread_angle, func_L39_005B4410(0.0f, 0.62831855f));
        func_0038CE20(&velocity, &dir, func_L39_005B4410(D_L39_0024AFF8 * 0.020000001f, D_L39_0024AFFC * 0.020000001f));
        vec_add_ab(&velocity, &velocity, &hero_drift);
        life = (D_L39_0024AFF0 * 5 + 2) / 6;
        spin = func_L39_005B4468(1.0f, 2.0f);
        spawn_pos.x = muzzle_pos.x + func_L39_005B4468(0.0f, D_L39_0024AFE4);
        spawn_pos.y = muzzle_pos.y + func_L39_005B4468(0.0f, D_L39_0024AFE4);
        spawn_pos.z = muzzle_pos.z + func_L39_005B4468(0.0f, D_L39_0024AFE4);
        ember_size = func_L39_005B4410(D_L39_0024B000, D_L39_0024B004);
        vec_sub_ab(&spawn_pos, &spawn_pos, &velocity);
        func_L01_0046A610(&spawn_pos, &velocity, life, D_L39_0024AFE8, D_L39_0024AFEC, spin,
                          ember_size * 210000.0f, D_L39_0024B008, D_L39_0024AFF4, 0.0f, 0.0f);
        if (fabs_asm(spread_angle) > 1e-5f) {
            func_003C4840(&spin_quat, hero + 0x380, spread_angle);
            func_0038D850(&dir, &aim_dir, &spin_quat);
        }
    }
}
/* localdecomp:end func_L39_005490D0 */

/* localdecomp:start func_L39_00549510 */
#include "vu0.h"

extern u8 D_L39_004997E0[];
extern u8 *D_L39_002637C0[];
typedef struct { u8 pad0[0x18]; u8 *f18; } D_0025F740_00549510;
extern D_0025F740_00549510 D_L39_0025F740;
typedef struct { f32 r, g, b, pad; vu0_v4 pos; } Light_00549510;
extern Light_00549510 D_L39_002667C0[];
typedef struct { u8 pad0[0x21]; s8 b21; u8 pad22[0x28 - 0x22]; f32 f28; u8 pad2C[0x80 - 0x2C]; } Cfg_00549510;
extern Cfg_00549510 D_L39_0049C890[];
extern u8 D_L39_00470500[];
typedef struct { u8 pad[0x50]; } Ent_00549510;

extern void func_L39_0061C4D0(u8 *, u8 **);
extern s32 func_L01_0040E050(void *);
extern void func_L01_00444F38(u8 *, s32, s32, s32, s32);
extern void func_L39_00674320(u8 *);
extern s32 func_L39_005FFD20(f32, f32 *, s32 *, s32);
extern void func_L01_003F6F20(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern void *func_L39_006472D0(void *, s32, s32, f32, f32, f32, f32, f32, s32);
extern u8 *func_00382348(void *);
extern s32 func_L39_00639D90(void *);
extern s32 func_0038CAD0(void *);
extern f32 func_0038CF00(void *, void *);
extern s32 func_0038DBD8(s32, s32, f32);
extern s32 func_L39_006732D0(void *, s32, s32, s32);
extern void func_003C3A10(void *, s32, s32, s32);
extern s32 func_003D4D00(void *, s32, void *, s32, f32);
extern s32 func_L39_005B8928(void *);
extern s32 func_L39_005F33E0(s32, s32, void *);
extern void func_L39_0054A028(u8 *, void *);
extern void func_L39_00621D60(void *, s32);
extern s32 func_L01_003F2058(void *, void *);
extern s32 func_L39_00648AE0(u8 *, s32);
extern void func_L01_003F2278(s32, void *);
extern void func_003C2F58(void *, s32, void *);
extern s32 func_L39_0059EBC8(void *, f32, f32, f32, f32, f32);
extern s32 func_0038CB00(void *);
extern void func_L01_00424D88(s32);

/* Decodes the scrambled byte at field through the key table D_L39_004997E0; here it reads the
   hero's state. */
static __inline__ s32 decode_00549510(u8 *field) {
    u32 buf[2];
    u8 *out;
    s32 i;
    if (*field == 0) {
        return 0;
    } else {
        s32 n = *field;
        s32 m = n + 1;
        s32 k = ((s32)field - n) & 7;
        out = (u8 *)buf;
        for (i = 0; i < 40; i += 5) {
            *out++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
        }
        buf[0] ^= (u32)field;
        buf[1] ^= buf[0];
        return buf[1];
    }
}

/* Stores the target's height offset (+0x10 of its damage record, 0.1 without one) at pvars+0x28. */
static __inline__ void radius_00549510(u8 *pvars, u8 *target) {
    u8 *damage_record = func_00382348(target);
    if (damage_record == 0) {
        *(f32 *)(pvars + 0x28) = 0.1f;
    } else {
        *(f32 *)(pvars + 0x28) = *(f32 *)(damage_record + 0x10);
    }
}

/* Returns row weapon_id of the multiplayer weapon table. */
static __inline__ Cfg_00549510 *cfgAt_00549510(s32 weapon_id) {
    return &D_L39_0049C890[weapon_id];
}

/* Sets the color and position of dynamic light slot; radius is stored as the position's w,
   probably the radius. */
static __inline__ void light_00549510(s32 slot, void *pos, f32 radius, f32 red, f32 green, f32 blue) {
    Light_00549510 *light = &D_L39_002667C0[slot];
    light->pos = *(vu0_v4 *)pos;
    light->pos.w = radius;
    light->r = red;
    light->g = green;
    light->b = blue;
}

/* Queues a reticle marker at pos, only for the local player. */
static __inline__ void sprite_00549510(u8 *hero, u8 *launcher, u32 colour, void *pos, s32 texture, f32 scale) {
    if (hero[0x1A14] != 0) {
        func_L01_003F6F20(hero[0x24C9], launcher, colour, pos, texture, -1, 4, scale, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
    }
}

/* the target search of func_L39_006472D0 with its last argument 0 */
static __inline__ u8 *aim_00549510(u8 *g, vu0_v4 *from, vu0_v4 *dir, f32 a, f32 b, f32 r, f32 c, f32 d) {
    return func_L39_006472D0(g, (s32)from, (s32)dir, a, b, r, c, d, 0);
}

/* Per-frame update of the held homing rocket launcher: finds the hero, picks and locks a target
   and draws the reticle, fires a rocket (with effects, rumble and reload timer) when the shot
   event arrives, and runs the muzzle light. */
void func_L39_00549510(u8 *launcher) {
    u8 *pvars;
    u8 *hero;
    u8 *target;
    u8 *locked_target;
    u8 *damage_record;
    u8 *locked_moby;
    s32 hero_state;
    s32 i;
    s32 shot_event;
    s32 n;
    f32 lock_strength;
    f32 range_fraction;
    f32 light_r;
    f32 light_b;
    f32 light_g;
    Cfg_00549510 *weapon_row;
    vu0_v4 *aim_ptr;

    pvars = *(u8 **)(launcher + 0x68);
    if (launcher[0x20] == 0) {
        func_L39_0061C4D0(launcher, (u8 **)(pvars + 0x40));
        launcher[0x20] = 1;
        *(s16 *)(pvars + 0x2C) = -1;
        *(s32 *)(pvars + 0x34) = 4;
        *(s32 *)(pvars + 0x3C) = -1;
        *(s16 *)(pvars + 0x2E) = 0;
        *(s32 *)(pvars + 0x20) = 0;
        *(s32 *)(pvars + 0x30) = 0;
        *(s32 *)(pvars + 0x38) = 0;
    }
    hero = *(u8 **)(pvars + 0x40);
    if (hero == 0) {
        return;
    }
    func_L39_00548E60(launcher);
    func_L01_0040E050(pvars + 0x10);
    hero_state = decode_00549510(hero + 0x19E4);
    /* State 1 (probably the first-person look) switches the hero to state 0x1D. */
    if ((hero_state ^ 1) == 0) {
        (*(void (**)(void *, s32, s32, s32, s32))(*(u8 **)(hero + 0x14) + 0x34))(hero, 0x1D, 0, 0, 1);
    }
    {
    vu0_v4 reticle_pos;
    vu0_v4 aim_dir;
    vu0_v4 aim_origin;
    Ent_00549510 shot_data;
    vu0_v4 muzzle_pos;
    vu0_v4 light_offset;
    vu0_v4 height_offset;
    if (launcher[0x42] == launcher[0x43]) {
        if (launcher[0x60] & 2) {
            func_L01_00444F38(launcher, 1, 0, 2, 0);
        }
    }
    if (*(s32 *)(hero + 0x3E0) != 0) {
        *(s32 *)(hero + 0x1078) = *(s32 *)(hero + 0x3E0);
    }
    if (hero[0x1A14] == 0) {
        func_L39_00674320(hero);
    }
    *(f32 *)(pvars + 0x44) = 0.0f;
    target = 0;
    if (*(s32 *)(hero + 0x1310) != 0) {
        if (hero[0x1A14] != 0) {
            if (*(s32 *)(pvars + 0x38) == 0) {
                *(s32 *)(pvars + 0x20) = 0;
                *(s32 *)(pvars + 0x34) = 4;
            }
            *(s32 *)(pvars + 0x38) = 1;
            lock_strength = (*(f32 *)(hero + 0x1250) - 0.85f) / 0.14999998f;
            if (lock_strength > 1.0f) {
                lock_strength = 1.0f;
            } else if (lock_strength < 0.0f) {
                lock_strength = 0.0f;
            }
            *(f32 *)(pvars + 0x44) = lock_strength;
            if (lock_strength != 0.0f) {
                sprite_00549510(hero, launcher, func_L39_005FFD20(150.0f, (f32 *)(hero + 0x1338), (s32 *)(hero + 0x133C), 1), 0, 0x27, 0.7f);
                target = *(u8 **)(hero + 0x122C);
            } else {
                sprite_00549510(hero, launcher, func_L39_005FFD20(150.0f, (f32 *)(hero + 0x1338), (s32 *)(hero + 0x133C), 0), 0, 0x27, 0.7f);
                target = 0;
            }
        }
    } else if (hero[0x1A14] != 0) {
        *(s32 *)(pvars + 0x38) = 0;
        if (hero[0x1A08] != 0) {
            func_0038CE20(&aim_dir, launcher + 0xD0, -1.0f);
        } else {
            aim_dir = *(vu0_v4 *)(hero + 0x3B0);
        }
        func_0038CE20(&aim_origin, *(u8 **)(hero + 0x2524) + 0xE0, 0.75f);
        vec_add_ab(&aim_origin, hero + 0xA0, &aim_origin);
        aim_ptr = &aim_dir;
        target = aim_00549510(hero, &aim_origin, aim_ptr, 0.31415927f, 0.29670596f, 75.0f, 0.31415927f, 0.31415927f);
        *(f32 *)(pvars + 0x44) = 0.5f;
    }
    if (hero[0x1A08] != 0) {
        func_0038CE20(&aim_dir, launcher + 0xD0, -1.0f);
        target = 0;
    }
    if (*(u8 **)(pvars + 0x20) != 0) {
        damage_record = func_00382348(*(u8 **)(pvars + 0x20));
        locked_moby = *(u8 **)(pvars + 0x20);
        if (locked_moby == 0 || locked_moby[0x20] == 0xFE || locked_moby[0x20] == 0xFD || (damage_record != 0 && *(f32 *)damage_record <= 0.0f) ||
            locked_moby[0x31] == 0 || (hero[0x1A08] != 0 && func_L39_00639D90(hero) == 0)) {
            *(u8 **)(pvars + 0x20) = 0;
            *(s32 *)(pvars + 0x34) = 4;
        } else if (target != *(u8 **)(pvars + 0x20)) {
            if (func_0038CAD0(pvars + 0x24) != 0) {
                *(u8 **)(pvars + 0x20) = 0;
                *(s32 *)(pvars + 0x34) = 4;
            }
        } else {
            *(s32 *)(pvars + 0x24) = 4;
            range_fraction = func_0038CF00(*(void **)(hero + 0x2530), target + 0x10) / 150.0f;
            radius_00549510(pvars, target);
            func_0038CE20(&reticle_pos, target + 0xE0, *(f32 *)(pvars + 0x28));
            vec_add_ab(&reticle_pos, target + 0x10, &reticle_pos);
            sprite_00549510(hero, launcher, func_0038DBD8(0xFF0FFFFF, 0xFF0F0FFF, *(f32 *)(pvars + 0x44)), &reticle_pos, 0x26, fabs_asm(0.9f - range_fraction * 0.65f));
            *(u8 **)(hero + 0x1078) = target;
        }
    } else if (hero[0x1A14] != 0 && target == *(u8 **)(pvars + 0x30)) {
        if (func_0038CAD0(pvars + 0x34) != 0) {
            *(u8 **)(pvars + 0x20) = target;
            *(s32 *)(pvars + 0x24) = 4;
            radius_00549510(pvars, target);
        }
    } else {
        *(s32 *)(pvars + 0x34) = 4;
    }
    *(u8 **)(pvars + 0x30) = target;
    locked_target = *(u8 **)(pvars + 0x20);
    shot_event = func_L39_006732D0(hero + 0x1A40, 0, 1, (s32)&shot_data);
    if (shot_event == 8) {
        if (launcher[0x43] == 0) {
            func_003C3A10(launcher, 1, 0, 3);
        }
        *(s32 *)(pvars + 0x48) = 1;
        if (locked_target == 0) {
            func_0038CE20(&muzzle_pos, launcher + 0xD0, -1.0f);
            vec_add_ab(&muzzle_pos, &muzzle_pos, launcher + 0x10);
            func_0038CE20(&light_offset, launcher + 0xC0, 0.275f);
            vec_add_ab(&muzzle_pos, &muzzle_pos, &light_offset);
            n = func_003D4D00(&muzzle_pos, 1, *(void **)(hero + 0x2524), 0, 1.0f);
            if (n != 0) {
                for (i = 0; i < n; i++) {
                    u8 *m = D_L39_002637C0[i];
                    u8 *mi = func_00382348(m);
                    u8 *t;
                    if (m[0x31] != 0 && *(s16 *)(m + 0x32) > 0 && m != 0 && m[0x20] != 0xFE && m[0x20] != 0xFD &&
                        *(s16 *)(m + 0xAA) != 0xC87 && *(s16 *)(m + 0xAA) != 0xECC && mi != 0 &&
                        (*(f32 *)mi > 0.0f || func_L39_005B8928(m) != 0)) {
                        t = *(u8 **)(m + 0x24);
                        if (t == 0 || t[0x46] != 5) {
                            locked_target = D_L39_0025F740.f18;
                            *(u8 **)(pvars + 0x20) = locked_target;
                            break;
                        }
                    }
                }
            }
        }
        func_L39_005F33E0(0, 0, launcher);
        *(s16 *)(pvars + 0x2E) = 0xC;
        func_L39_005490D0(launcher);
        func_L39_0054A028(launcher, &shot_data);
        func_L39_00621D60(hero, -1);
        func_003C3A10(launcher, 2, 0, 0);
        *(s32 *)(pvars + 0x3C) = func_L01_003F2058(D_L39_00470500, *(void **)(hero + 0x2534));
        if (func_L39_00648AE0(hero, 4) != 0) {
            weapon_row = cfgAt_00549510(D_L39_0049C890[4].b21);
        } else {
            weapon_row = cfgAt_00549510(4);
        }
        *(f32 *)(pvars + 0x10) = 1.0f / weapon_row->f28;
    } else if (shot_event == 4) {
        if (*(s32 *)(pvars + 0x48) == 1) {
            func_L39_005F33E0(1, 0, launcher);
            *(s32 *)(pvars + 0x48) = 0;
        }
    }
    if ((shot_event != 8 || hero[0x1A07] == 0) && *(s32 *)(pvars + 0x3C) >= 0) {
        func_L01_003F2278(*(s32 *)(pvars + 0x3C), *(void **)(hero + 0x2534));
        *(s32 *)(pvars + 0x3C) = -1;
    }
    if (launcher[0x42] != 2 && *(s16 *)(pvars + 0x2E) > 0) {
        n = *(s16 *)(pvars + 0x2E);
        if (n > 10) {
            f32 t = (f32)(12 - n);
            light_r = t * 0.5f;
            light_b = t * 0.5f * 0.5f;
            light_g = t * 0.8f * 0.5f;
        } else {
            f32 t = (f32)n;
            light_r = t * 0.1f;
            light_g = t * 0.8f * 0.1f;
            light_b = t * 0.5f * 0.1f;
        }
        if (hero[0x1A08] != 0) {
            func_0038CE20(&light_offset, launcher + 0xD0, -1.0f);
            func_003C2F58(launcher, 0, &muzzle_pos);
        } else {
            light_offset = *(vu0_v4 *)(hero + 0x3B0);
            func_003C2F58(launcher, 0, &muzzle_pos);
        }
        vec_add_ba(&muzzle_pos, &muzzle_pos, &light_offset);
        func_0038CE20(&height_offset, *(u8 **)(hero + 0x2524) + 0xE0, 0.3f);
        vec_add_ab(&muzzle_pos, &muzzle_pos, &height_offset);
        if (*(s16 *)(pvars + 0x2C) == -1) {
            *(s16 *)(pvars + 0x2C) = func_L39_0059EBC8(&muzzle_pos, 8.0f, 0.0f, light_r, light_g, light_b);
        } else {
            light_00549510(*(s16 *)(pvars + 0x2C), &muzzle_pos, 8.0f, light_r, light_g, light_b);
        }
        func_0038CB00(pvars + 0x2E);
    } else if (*(s16 *)(pvars + 0x2C) != -1) {
        func_L01_00424D88(*(s16 *)(pvars + 0x2C));
        *(s16 *)(pvars + 0x2C) = -1;
        *(s16 *)(pvars + 0x2E) = 0;
    }
    if (launcher[0x43] == 2) {
        if (*(s16 *)(pvars + 0x2C) != -1) {
            func_L01_00424D88(*(s16 *)(pvars + 0x2C));
        }
        *(s16 *)(pvars + 0x2C) = -1;
        *(s16 *)(pvars + 0x2E) = 0;
    }
    }
}
/* localdecomp:end func_L39_00549510 */
