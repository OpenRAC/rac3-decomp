#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_005617D8 (src/levels/shared/L39_005617D8.c) */
typedef struct {
    u8 pad0[0x18];
    s32 x18;
    u8 pad1C[0x10];
    f32 x2C;
} MpShotExplosionVars;
typedef struct {
    u8 pad0[0x68];
    MpShotExplosionVars *p68;
} MpShotExplosionMoby;

/* localdecomp:start func_L39_00560CF8 */
#include "vu0.h"

typedef struct {
    f32 x, y, z;
    u8 pad0C[0x14];
    u8 b20;
} MpHomingShotTarget;

typedef struct {
    f32 v[4];
    s16 h10;
    s16 h12;
    void *p14;
    s32 w18;
    s32 w1C;
    f32 f20;
    MpHomingShotTarget *p24;
    f32 f28;
    f32 f2C;
    s32 w30;
} MpHomingShotVars;

typedef struct {
    u8 pad0[0x10];
    f32 pos[4];
    u8 b20;
    u8 pad21[0x13];
    u16 h34;
    u8 pad36[0x32];
    MpHomingShotVars *v68;
    u8 pad6C[0x2A];
    u16 h96;
    s32 w98;
    u8 pad9C[0x1C];
    void *pB8;
    u8 padBC[4];
    f32 m[3][4];
} MpHomingShotMoby;

typedef struct {
    u8 pad0[0xD0];
    u8 bD0;
    u8 padD1[0xB];
    void *pDC;
} MpHomingShotSoundSlot;

extern u8 mp_sound_state_us[];
typedef struct {
    u8 pad0[0x18];
    void *f18;
    u8 pad1C[4];
    f32 v20[4];
} MpHomingShotCollResult;

extern MpHomingShotCollResult coll_result_mp_us;
typedef struct { u8 pad0[0x1C]; u8 *p1C; } MpHomingShotPlayerGlobals;
extern MpHomingShotPlayerGlobals D_L39_0024CF00_00560CF8 __attribute__((section(".sdata")));
__asm__(".extern D_L39_00242AB0, 16");
extern s32 zero_vector_mp_us;

extern s32 sound_slot_is_playing_mp(s32, s32);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern u8 *func_0037E0B8(s32);
extern void func_00388830(void *, void *, f32);
extern f32 func_00388730(void *, void *);
extern f32 func_00388990(f32);
extern f32 func_00389410(f32);
extern void func_003BEB58(void *, void *, void *, f32);
extern void func_00388758(void *, void *, void *);
extern f32 func_00388770(void *);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void player_moby_lists_coll_on(s32);
extern void player_moby_lists_coll_off(void);
extern s32 func_003CE740(void *, void *, s32, void *, void *);
extern void moby_sounds_stop_mp(void *, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 func_003883C8(void *);
extern void func_003BDA38(void *, s32, void *);
extern void func_003886E8(void *, void *, f32);
extern f32 rand_range_mp_us(f32, f32);
extern s32 rand_below_mp_us(s32);
extern void vec_random_direction_length(void *, f32, f32);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern void sound_stop_mp(s32);
extern void func_003BD360(void *);
extern void projectile_explode_mp(MpShotExplosionMoby *a0, u8 *a1);

static __inline__ s32 collide_005617D8(s32 team, void *from, void *to, s32 flags, void *ignore, void *out) {
    s32 r;
    player_moby_lists_coll_on(team);
    r = func_003CE740(from, to, flags, ignore, out);
    player_moby_lists_coll_off();
    return r;
}

void mp_homing_shot_update_us(MpHomingShotMoby *self) {
    MpHomingShotVars *v = self->v68;
    f32 np[4] __attribute__((aligned(16)));
    f32 dir[4] __attribute__((aligned(16)));
    f32 d[4] __attribute__((aligned(16)));
    f32 t[4] __attribute__((aligned(16)));
    f32 base[4] __attribute__((aligned(16)));
    f32 step[4] __attribute__((aligned(16)));
    f32 pt[4] __attribute__((aligned(16)));

    switch (self->b20) {
    case 0: {
        MpHomingShotTarget *p;
        MpHomingShotCollResult *g;
        f32 *pos;
        s32 hit;

        self->h96++;
        if (sound_slot_is_playing_mp((s32)self, v->w30) == 0) {
            v->w30 = moby_play_sound_mp(0, 4, self);
        }
        p = v->p24;
        if (p != 0) {
            f32 *q = (f32 *)func_0037E0B8((s32)p);
            if (p->b20 == 0xFE || (p->b20 == 0xFD || (q != 0 && *q <= 0.0f))) {
                v->p24 = 0;
            } else if (self->h96 >= 6) {
                f32 a;
                f32 s;
                t[0] = p->x * 0.0009765625f;
                t[1] = p->y * 0.0009765625f;
                t[2] = p->z * 0.0009765625f;
                t[3] = 0.0f;
                vec_sub_ba(d, t, self->pos);
                func_00388830(d, d, 1.0f);
                func_00388830(dir, v, 1.0f);
                a = func_00389410(func_00388990(func_00388730(d, dir)) + 1.5707964f);
                s = 1.0f;
                if (v->f28 < a) {
                    s = v->f28 / a;
                }
                func_003BEB58(d, dir, d, s);
                {
                    f32 *r0 = self->m[0];
                    f32 *r1 = self->m[1];
                    f32 *r2 = self->m[2];
                    func_00388830(d, d, 1.0f);
                    *(vu0_q *)r0 = *(vu0_q *)d;
                    func_00388758(r1, r0, r2);
                    func_00388758(r2, r1, r0);
                }
                self->m[0][3] = 0.0f;
                self->m[1][3] = 0.0f;
                self->m[2][3] = 0.0f;
                func_00388830(v, d, func_00388770(v));
            }
        }
        vec_add_ba(np, self->pos, v);
        if (v->h12 < 12) {
            v->h12++;
        }
        if (v->f2C > 0.0f) {
            damage_info_fill(dir, self, 0x10001, 0.0f, &zero_vector_mp_us);
        } else {
            damage_info_fill(dir, self, 0x10001, (f32)v->w18, &zero_vector_mp_us);
        }
        {
            s32 team = -1;
            void *n = v->p14;
            pos = self->pos;
            if (D_L39_0024CF00_00560CF8.p1C != 0) team = *(s32 *)(D_L39_0024CF00_00560CF8.p1C + 0x2548);
            hit = collide_005617D8(team, pos, np, 0, n, dir);
        }
        if (hit != 0 && (g = &coll_result_mp_us)->f18 != self->pB8 && g->f18 != self) {
            self->w98 = 0;
            self->h34 = (self->h34 | 0x41) & 0xEFFF;
            moby_sounds_stop_mp(self, 1);
            moby_set_state(self, 1, -1);
            ((void (*)(void *, void *, s32, s32))projectile_explode_mp)(self, g->v20, 10, 1);
            moby_play_sound_mp(1, 0, self);
        } else if (func_003883C8(&v->h10)) {
            self->w98 = 0;
            self->h34 = (self->h34 | 0x41) & 0xEFFF;
            moby_sounds_stop_mp(self, 1);
            moby_set_state(self, 1, -1);
            ((void (*)(void *, void *, s32, s32))projectile_explode_mp)(self, pos, 10, 1);
            moby_play_sound_mp(1, 0, self);
        } else {
            s32 i;
            func_003BDA38(self, 1, base);
            func_003886E8(step, v, 0.2f);
            for (i = 0; i < 5; i++) {
                f32 f = rand_range_mp_us(0.1f, 0.3f) * v->f20;
                s32 c = rand_below_mp_us(0xFF);
                vec_random_direction_length(pt, 0.0f, 0.1f);
                vec_add_ba(pt, pt, base);
                particle_spawn_flame(pt, &zero_vector_mp_us, 15, v->w1C, c, 0x20, 0, f * 210000.0f, f * 0.2f * 210000.0f, 0.0f, 0);
                vec_add_ab(base, base, step);
            }
        }
        *(vu0_q *)self->pos = *(vu0_q *)np;
        break;
    }
    case 1: {
        s32 h = v->w30;
        if (h != -1) {
            MpHomingShotSoundSlot *e = (MpHomingShotSoundSlot *)(mp_sound_state_us + (h << 7));
            if (e->pDC == self && e->bD0 != 0) {
                sound_stop_mp(h);
            }
        }
        v->w30 = -1;
        if (--v->h12 == -1) {
            func_003BD360(self);
        }
        break;
    }
    }
}
/* localdecomp:end func_L39_00560CF8 */
