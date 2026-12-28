#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_weapons.h"
#include "structs/moby.h"

extern s32 *D_001D5A10_sda_0054FDD8;
extern f32 vec_distance_squared(void *, void *);

/* localdecomp:start func_L39_0054FDD8 */
#include "vu0.h"


typedef struct {
    u8 pad0[0x1A14];
    u8 unk_1A14;
} G_00550700;

typedef struct {
    vu0_q unk_00;
    vu0_q unk_10;
    vu0_q unk_20;
    s16 unk_30;
    s16 unk_32;
    f32 unk_34;
    u8 unk_38;
    u8 unk_39;
    u8 unk_3A;
    u8 pad3B;
    G_00550700 *g;
    s16 unk_40;
    s16 unk_42;
    f32 unk_44;
    u8 pad48[4];
    s32 unk_4C;
    f32 distance;
} P_00550700;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 unk_20;
    u8 pad21[0x30 - 0x21];
    u8 unk_30;
    u8 unk_31;
    s16 unk_32;
    u16 unk_34;
    u8 pad36[0x68 - 0x36];
    P_00550700 *p;
    u8 pad6C[0x90 - 0x6C];
    s32 unk_90;
    u8 pad94[4];
    s32 unk_98;
} O_00550700;

extern struct MpWeaponTable mp_weapon_table_us[];
extern s32 D_L39_0024B260 __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B260, 4");
extern struct Moby *moby_spawn_us(s32, s32);
extern s32 hero_weapon_upgraded_mp_us(u8 *, s32);
extern void moby_sounds_stop_mp(void *, s32);
extern void gravity_up_at_mp(void *, void *, s32);
extern void vec_scale_us(void *, void *, f32);
extern void flux_shot_orient(void *, void *);
extern void sniper_beam_init_mp_us(void *);
extern s32 sniper_shot_collide_mp(void *, void *);
extern void vec3_lerp_us(void *, void *, void *, f32);
extern void sniper_trail_add_point_mp_us(void *, void *);
extern void sniper_shot_effects_update_mp(void *);

/* Spawns a shot (class 0x1097, probably the sniper rifle's) at a start point with a velocity, for
   a hero and an optional locked target, with an optional end point it may not pass. Takes one of
   ten trail slots, and for a remote hero or mode 1 also advances and collides the first step at
   once. Returns the moby or 0. */
O_00550700 *sniper_shot_spawn_mp_us(vu0_q *a0, vu0_q *a1, G_00550700 *a2, s32 a3, s32 a4, s32 a5, vu0_q *a6) {
    struct Moby *o;
    P_00550700 *p;
    struct MpWeaponTable *e;
    s32 n;
    s32 k;
    s32 i;
    vu0_q *pv;
    vu0_v4 dir;
    vu0_v4 save;
    vu0_v4 t;

    o = moby_spawn_us(0x1097, 0x60);
    if (o != 0) {
        p = o->pvar;
        pv = &p->unk_10;
        p->g = a2;
        o->update_dist = 0xFF;
        o->draw_dist = 0xFF;
        o->in_view = 1;
        *(vu0_q *)&o->position = *a0;
        o->state = 0;
        p->unk_00 = *a1;
        *pv = *a0;
        if (a6 != 0) {
            p->unk_40 = 1;
            p->unk_20 = *a6;
            p->distance = vec_distance_squared(pv, &p->unk_20);
        }
        if (hero_weapon_upgraded_mp_us((u8 *)a2, 3)) {
            struct MpWeaponTable *tbl = mp_weapon_table_us;
            e = &tbl[tbl[3].mp_weapon_index2];
        } else {
            struct MpWeaponTable *tbl = mp_weapon_table_us;
            e = &tbl[3];
        }
        k = 190.0f / (e->unk_24 * 0.016666668f) ASIA_ONLY(+ 0.5f);
        p->unk_32 = 0x28;
        p->unk_34 = 0.025f;
        p->unk_39 = a5;
        p->unk_4C = a3;
        p->unk_30 = 0;
        p->unk_38 = a4;
        p->unk_42 = k;
        p->unk_44 = 1.0f / p->unk_42;
        o->guber = *(s32 *)a2;
        o->mode_flags = (o->mode_flags | 0x41) & ~0x1000;
        o->collision = 0;
        moby_sounds_stop_mp(o, 1);
        gravity_up_at_mp(&o->position, &dir, 1);
        vec_scale_us(&dir, &dir, -1.0f);
        flux_shot_orient(o, &dir);
        if ((u32)D_L39_0024B260 >= 10)
            D_L39_0024B260 = 0;
        p->unk_3A = D_L39_0024B260;
        n = 10;
        D_L39_0024B260 = (D_L39_0024B260 + 1) % n;
        sniper_beam_init_mp_us(o);
        if (a4 == 1 || (a2 != 0 && a2->unk_1A14 == 0)) {
            save = *(vu0_v4 *)a0;
            vec_add_ab(&o->position, a0, a1);
            if (sniper_shot_collide_mp(o, &save))
                o->state = 2;
            if (p->unk_38 != 1 && *D_001D5A10_sda_0054FDD8 == 1) {
                for (i = 0; i < 10; i++) {
                    vec3_lerp_us(&t, &save, &o->position, (f32)i / n);
                    sniper_trail_add_point_mp_us(o, &t);
                }
            }
            sniper_shot_effects_update_mp(o);
        }
    }
    return o;
}
/* localdecomp:end func_L39_0054FDD8 */
