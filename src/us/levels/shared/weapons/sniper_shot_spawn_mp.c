#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_00550700 (src/levels/shared/L39_00550700.c) */
typedef int u128_t __attribute__((mode(TI)));
extern s32 *D_001D5A10_sda_0054FDD8;
extern f32 vec_distance_squared(void *, void *);

/* localdecomp:start func_L39_0054FDD8 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x21];
    s8 b21;
    u8 pad22[2];
    f32 f24;
    u8 pad28[0x80 - 0x28];
} E_00550700;

typedef struct {
    u8 pad0[0x1A14];
    u8 b1A14;
} G_00550700;

typedef struct {
    u128_t v0;
    u128_t v10;
    u128_t v20;
    s16 h30;
    s16 h32;
    f32 f34;
    u8 b38;
    u8 b39;
    u8 b3A;
    u8 pad3B;
    G_00550700 *g;
    s16 h40;
    s16 h42;
    f32 f44;
    u8 pad48[4];
    s32 w4C;
    f32 f50;
} P_00550700;

typedef struct {
    u8 pad0[0x10];
    u128_t pos;
    u8 b20;
    u8 pad21[0x30 - 0x21];
    u8 b30;
    u8 b31;
    s16 h32;
    u16 h34;
    u8 pad36[0x68 - 0x36];
    P_00550700 *p;
    u8 pad6C[0x90 - 0x6C];
    s32 w90;
    u8 pad94[4];
    s32 w98;
} O_00550700;

extern E_00550700 mp_weapon_table_us[];
extern s32 D_L39_0024B260 __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B260, 4");
extern u8 *func_003BCFB0(s32, s32);
extern f32 vec_distance_squared(void *, void *);
extern s32 hero_weapon_upgraded_mp(u8 *, s32);
extern void moby_sounds_stop_mp(void *, s32);
extern void gravity_up_at_mp(void *, void *, s32);
extern void func_003886E8(void *, void *, f32);
extern void flux_shot_orient(void *, void *);
extern void sniper_beam_init_mp(void *);
extern s32 sniper_shot_collide_mp(void *, void *);
extern void func_003886C0(void *, void *, void *, f32);
extern void sniper_trail_add_point_mp(void *, void *);
extern void sniper_shot_effects_update_mp(void *);

O_00550700 *sniper_shot_spawn_mp(u128_t *a0, u128_t *a1, G_00550700 *a2, s32 a3, s32 a4, s32 a5, u128_t *a6) {
    O_00550700 *o;
    P_00550700 *p;
    E_00550700 *e;
    s32 n;
    s32 k;
    s32 i;
    u128_t *pv;
    vu0_v4 dir;
    vu0_v4 save;
    vu0_v4 t;

    o = (O_00550700 *)func_003BCFB0(0x1097, 0x60);
    if (o != 0) {
        p = o->p;
        pv = &p->v10;
        p->g = a2;
        o->b30 = 0xFF;
        o->h32 = 0xFF;
        o->b31 = 1;
        o->pos = *a0;
        o->b20 = 0;
        p->v0 = *a1;
        *pv = *a0;
        if (a6 != 0) {
            p->h40 = 1;
            p->v20 = *a6;
            p->f50 = vec_distance_squared(pv, &p->v20);
        }
        if (hero_weapon_upgraded_mp((u8 *)a2, 3)) {
            E_00550700 *tbl = mp_weapon_table_us;
            e = &tbl[tbl[3].b21];
        } else {
            E_00550700 *tbl = mp_weapon_table_us;
            e = &tbl[3];
        }
        k = 190.0f / (e->f24 * 0.016666668f);
        p->h32 = 0x28;
        p->f34 = 0.025f;
        p->b39 = a5;
        p->w4C = a3;
        p->h30 = 0;
        p->b38 = a4;
        p->h42 = k;
        p->f44 = 1.0f / p->h42;
        o->w90 = *(s32 *)a2;
        o->h34 = (o->h34 | 0x41) & ~0x1000;
        o->w98 = 0;
        moby_sounds_stop_mp(o, 1);
        gravity_up_at_mp(&o->pos, &dir, 1);
        func_003886E8(&dir, &dir, -1.0f);
        flux_shot_orient(o, &dir);
        if ((u32)D_L39_0024B260 >= 10)
            D_L39_0024B260 = 0;
        p->b3A = D_L39_0024B260;
        n = 10;
        D_L39_0024B260 = (D_L39_0024B260 + 1) % n;
        sniper_beam_init_mp(o);
        if (a4 == 1 || (a2 != 0 && a2->b1A14 == 0)) {
            save = *(vu0_v4 *)a0;
            vec_add_ab(&o->pos, a0, a1);
            if (sniper_shot_collide_mp(o, &save))
                o->b20 = 2;
            if (p->b38 != 1 && *D_001D5A10_sda_0054FDD8 == 1) {
                for (i = 0; i < 10; i++) {
                    func_003886C0(&t, &save, &o->pos, (f32)i / n);
                    sniper_trail_add_point_mp(o, &t);
                }
            }
            sniper_shot_effects_update_mp(o);
        }
    }
    return o;
}
/* localdecomp:end func_L39_0054FDD8 */
