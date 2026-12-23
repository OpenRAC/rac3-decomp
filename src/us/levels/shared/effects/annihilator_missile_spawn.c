#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00397A28 (src/levels/shared/L01_00396B78.c). */
#include "common.h"
#include "vu0.h"
typedef struct {
    f32 v[4];
} __attribute__((aligned(16))) Vec4;
#include "vu0.h"
#include "vu0.h"

/* localdecomp:start func_L01_003965B0 */
typedef struct {
    f32 aim[3];         /* 0x00 */
    void *owner;        /* 0x0C */
    void *target;       /* 0x10 */
    u8 pad14[4];
    f32 speed;          /* 0x18 */
    u8 pad1C[4];
    f32 f20;            /* 0x20 */
    s16 timer;          /* 0x24 */
    u8 armed;           /* 0x26 */
    u8 frames;          /* 0x27 */
    f32 f28;            /* 0x28 */
    s32 trail;          /* 0x2C */
    vu0_v4 dir;         /* 0x30 */
    u8 pad40[0x10];
    s32 sound;          /* 0x50 */
} MissileSpawnVars;

typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;         /* 0x10 */
    u8 state;           /* 0x20 */
    u8 pad21[0xB];
    f32 scale;          /* 0x2C */
    u8 b30;             /* 0x30 */
    u8 b31;             /* 0x31 */
    s16 h32;            /* 0x32 */
    u16 flags;          /* 0x34 */
    u8 pad36[0x32];
    MissileSpawnVars *vars; /* 0x68 */
    u8 pad6C[0x50];
    u8 bBC;             /* 0xBC */
    u8 padBD[3];
    vu0_v4 mat[3];      /* 0xC0 */
} MissileSpawnMoby;

typedef struct {
    u8 pad0[0x16B0];
    s32 f16B0;          /* 0x16B0 */
    u8 pad16B4[0x25C0 - 0x16B4];
    MissileSpawnMoby *moby; /* 0x25C0 */
    u8 pad25C4[0x2874 - 0x25C4];
    s16 f2874;          /* 0x2874 */
} MissileSpawnHeroView;

typedef struct {
    u8 b0;
    u8 level;           /* 0x01 */
    u8 pad2[0x4A];
    f32 f4C;            /* 0x4C */
    u8 pad50[0xA0];
} MissileSpawnStats;

extern s32 annihilator_missile_next_trail_us;
__asm__(".extern D_L01_001DE110, 4");
extern u8 item_weapon_rows_us[];
extern MissileSpawnStats weapon_table_l01_us[];
extern MissileSpawnHeroView hero_us;
extern u8 hero_aim_dir_us[];
extern s32 level_custom_gravity_us;
extern vu0_q coll_hit_point_us_l01;
extern u8 annihilator_missile_trails_us[];
extern u8 D_L01_001E01C0_003965B0[8];
extern void func_00388830(void *, void *, f32);

MissileSpawnMoby *annihilator_missile_spawn_us(MissileSpawnMoby *owner, vu0_v4 *position, MissileSpawnMoby *target, s32 unused, vu0_v4 *end) {
    extern MissileSpawnMoby *func_003BCFB0(s32, s32);
    extern void func_003886E8(f32 *, f32 *, f32);
    extern void func_00388758(void *, void *, void *);
    extern void aim_bend_to_point(void *, void *, f32, f32, f32);
    extern f32 rand_range_signed(f32, f32);
    extern f32 func_0037E2A8(void);
    extern void func_003BFC18(void *, void *, s32);
    extern f32 func_00388730(void *, void *);
    extern u8 *func_0037E0B8(void *);
    extern s32 func_003CE740(Vec4 *, s32 *, s32, s32, s32);
    extern void annihilator_missile_tail_point(u8 *, u8 *);
    extern void func_003C26C8(void *);
    extern void func_L01_00448BD8(void *, void *, s32);
    extern s32 projectile_curve_acquire(void *, s32, f32, f32, f32);
    vu0_v4 destination;
    vu0_v4 normal;
    vu0_v4 projection;
    MissileSpawnMoby *obj = func_003BCFB0(0x1894, 0x80);
    MissileSpawnVars *s;
    vu0_v4 *right;
    vu0_v4 *forward;
    vu0_v4 *velocity;
    f32 speed;

    if (obj != 0) {
        obj->b30 = 0xFF;
        obj->b31 = 1;
        obj->state = 0;
        obj->h32 = 0xFF;
        obj->flags |= 0x100;
        s = obj->vars;
        if ((u32)annihilator_missile_next_trail_us >= 9) {
            annihilator_missile_next_trail_us = 0;
        }
        s->trail = annihilator_missile_next_trail_us;
        annihilator_missile_next_trail_us = (annihilator_missile_next_trail_us + 1) % 8;
        speed = (weapon_table_l01_us + item_weapon_rows_us[0x3F])->f4C * 0.0166666675f;
        *(vu0_q *)&obj->pos = *(vu0_q *)position;
        *(vu0_q *)&destination = *(vu0_q *)end;
        if (hero_us.f2874 != 0 && hero_us.f16B0 != 2) {
            func_00388830(&obj->mat[0], &owner->mat[1], -1.0f);
            func_003886E8((f32 *)&obj->mat[1], (f32 *)&owner->mat[0], -1.0f);
            *(vu0_q *)&obj->mat[2] = *(vu0_q *)&owner->mat[2];
        } else if (target != 0) {
            vec_sub_ab(&obj->mat[0], &destination, &obj->pos);
            func_00388830(&obj->mat[0], &obj->mat[0], 1.0f);
            func_00388758(&obj->mat[1], &obj->mat[0], &hero_us.moby->mat[2]);
            func_00388830(&obj->mat[1], &obj->mat[1], 1.0f);
            func_00388758(&obj->mat[2], &obj->mat[1], &obj->mat[0]);
        } else {
            u8 *camera = hero_aim_dir_us;
            *(vu0_q *)&obj->mat[0] = *(vu0_q *)camera;
            if (*(s32 *)(camera + 0xFC0) != 0) {
                aim_bend_to_point(&obj->mat[0], position, 1.0f, 75.0f, 1.3962634f);
            }
            func_00388758(&obj->mat[1], &obj->mat[0], camera - 0x10);
            func_00388830(&obj->mat[1], &obj->mat[1], 1.0f);
            func_00388758(&obj->mat[2], &obj->mat[1], &obj->mat[0]);
        }
        obj->mat[0].w = obj->mat[1].w = obj->mat[2].w = 0.0f;
        velocity = &s->dir;
        s->owner = owner;
        s->f20 = rand_range_signed(6.0f, 10.0f);
        s->speed = speed;
        s->f28 = func_0037E2A8();
        s->armed = 0;
        s->frames = 1;
        s->target = target;
        *(vu0_q *)velocity = *(vu0_q *)&obj->mat[0];
        if (level_custom_gravity_us != 0) {
            f32 d;
            func_003BFC18(&obj->pos, &normal, 1);
            d = func_00388730(&normal, velocity);
            func_003886E8((f32 *)&projection, (f32 *)&normal, d);
            vec_sub_ab(velocity, velocity, &projection);
        }
        if (target != 0) {
            u8 *damage = func_0037E0B8(target);
            if (damage != 0) {
                *(u16 *)(damage + 0x1E) |= 0x80;
                if (damage[0xB] != 0) {
                    s->armed = 0;
                }
            }
        }
        s->timer = (s32)(75.0f / speed);
        *(vu0_q *)&normal = *(vu0_q *)&owner->pos;
        normal.z = position->z;
        if (func_003CE740((Vec4 *)&normal, (s32 *)position, 0, (s32)hero_us.moby, 0)) {
            obj->bBC = 1;
            *(vu0_q *)&obj->pos = coll_hit_point_us_l01;
        }
        annihilator_missile_tail_point((u8 *)obj, annihilator_missile_trails_us + (s->trail << 6));
        func_003C26C8(obj);
        func_L01_00448BD8(obj, D_L01_001E01C0_003965B0, 31);
        if ((weapon_table_l01_us + item_weapon_rows_us[0x3F])->level >= 4) {
            obj->scale *= 4.0f;
        } else {
            obj->scale *= 2.5f;
        }
        s->sound = projectile_curve_acquire(obj, 0, 1.0f, 1.0f, 1.0f);
    }
    return obj;
}
/* localdecomp:end func_L01_003965B0 */
