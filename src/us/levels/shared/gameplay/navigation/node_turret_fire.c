#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

typedef struct {
    u8 pad0[0x10];
    s32 collision;
} ObjClass;


typedef struct {
    /* 0x00 */ u8 pad0[3];
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04[0x1C];
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ u8 unk_30[0x70];
    /* 0xA0 */ vu0_v4 unk_A0;
    /* 0xB0 */ u8 unk_B0[0x1934];
    /* 0x19E4 */ u8 unk_19E4[0x10];
} TurretGuber;

extern void moby_set_state(u8 *, s32, s32);
extern s32 moby_get_guber(void *);
extern s32 ball_damage_us(void *, s32, void *, void *, f32);

/* localdecomp:start func_L39_0055E950 */
__asm__(".extern D_L39_0024B4F4, 4");
__asm__(".extern D_L39_0024B4F8_0055E950, 4");
__asm__(".extern D_L39_0024B4FC_0055E950, 4");
__asm__(".extern D_L39_0024B500_0055E950, 4");
__asm__(".extern D_L39_0024B504_0055E950, 4");
__asm__(".extern D_L39_0024B508_0055E950, 4");
extern s32 shield_alt_flash_color_mp;
extern s32 D_L39_0024B4F8_0055E950;
extern s32 D_L39_0024B4FC_0055E950;
extern s32 D_L39_0024B500_0055E950;
extern s32 D_L39_0024B504_0055E950;
extern s32 D_L39_0024B508_0055E950;
extern vu0_v4 *coll_hit_moby_mp_us __attribute__((section(".data")));
extern vu0_v4 coll_hit_point_mp_us;
extern u8 hero_value_decode_table_us[];

/* Fires the turret when its cooldown has run out and it has a target: aims a shot from the head
   joint (leading a hero in state 0x37), launches the projectile for its kind and team and
   restarts the cooldown. */
void node_turret_fire_us(struct Moby *self) {
    extern s32 timer_tick_us(void *);
    extern void moby_joint_matrix_us(void *, s32, void *);
    extern void vec_set_length_us(void *, void *, f32);
    extern void vec_scale_us(f32 *, void *, f32);
    extern f32 vec_distance_us(void *, void *);
    extern s32 coll_line_us(void *, void *, s32, void *, s32);
    extern s32 turret_is_class_107e(void *);
    extern u8 *node_turret_missile_spawn_us(s32, vu0_q *, vu0_q *, s32, s32, f32, s32, f32, s32, f32);
    extern char *bolt_spawn_mp(char *, void *, void *, s32, s32, f32, f32, f32);
    NodeTurretUpdateView *g = self->pvar;
    TurretGuber *q;
    s32 lim;
    vu0_v4 m[4];
    vu0_v4 a40;
    vu0_v4 a50;
    vu0_v4 dir;
    vu0_v4 t70;
    vu0_v4 *tgt;
    TurretGuber *e;
    s32 n;
    s32 c7;
    s32 c8;

    if (timer_tick_us(&g->timer) == 0) {
        return;
    }
    if (g->moby == 0) {
        return;
    }
    moby_set_state((u8 *)self, 5, -1);
    moby_joint_matrix_us(self, 1, m);
    vec_set_length_us(&a50, &m[1], -2.0f);
    vec_add_ab(&a50, &a50, &m[3]);
    vec_set_length_us(&a40, &m[1], -120.0f);
    vec_add_ab(&a40, &a40, &m[3]);
    self->collision = 0;
    if (ball_damage_us(&m[3], 1, 0, 0, 1.5f) != 0 && (tgt = coll_hit_moby_mp_us) != 0 && tgt == g->moby) {
        qzero(&t70);
        t70.x = tgt->x * 0.0009765625f;
        t70.y = tgt->y * 0.0009765625f;
        t70.z = tgt->z * 0.0009765625f;
        vec_sub_ab(&dir, &t70, &m[3]);
    } else if (coll_line_us(&a50, &a40, 0, 0, 0) != 0) {
        vec_sub_ba(&dir, &coll_hit_point_mp_us, &m[3]);
        q = 0;
        e = (TurretGuber *)moby_get_guber(g->moby);
        if (e != 0) {
            if ((e->unk_03 & 0xF) == 0) {
                q = e;
            }
        }
        if (q != 0) {
            u8 *c = q->unk_19E4;
            u32 w1;
            if (*c == 0) {
                w1 = 0;
            } else {
                s32 cn = *c;
                u8 *d = (u8 *)&t70;
                s32 n1 = cn + 1;
                s32 k = ((u32)c - cn) & 7;
                s32 i;
                for (i = 0; i < 40; i += 5) {
                    *d++ = hero_value_decode_table_us[n1 + ((k + i) & 7) * 255];
                }
                ((u32 *)&t70)[0] ^= (u32)c;
                ((u32 *)&t70)[1] ^= ((u32 *)&t70)[0];
                w1 = ((u32 *)&t70)[1];
            }
            if ((w1 ^ 0x37) == 0) {
                f32 fd = vec_distance_us(&a50, &q->unk_A0);
                vec_scale_us(&t70.x, &q->unk_20, fd / (g->unk_23C * NTSC_FRAME_TIME) * 0.050000004f);
                vec_add_ba(&t70, &coll_hit_point_mp_us, &t70);
                vec_sub_ab(&dir, &t70, &m[3]);
            }
        }
    } else {
        vec_sub_ab(&dir, &a40, &m[3]);
    }
    vec_set_length_us(&dir, &dir, g->unk_23C * NTSC_FRAME_TIME);
    self->collision = ((ObjClass *)self->pclass)->collision;
    if (g->unk_230 != 0) {
        lim = g->unk_248;
        if (turret_is_class_107e(g->moby) != 0) {
            n = (s32)(g->unk_25C / g->unk_23C * 60.0f) + 20;
        } else {
            n = (s32)(g->unk_250 / g->unk_23C * 60.0f) + 10;
        }
        node_turret_missile_spawn_us((s32)self, (vu0_q *)&m[3], (vu0_q *)&dir, g->damage, 0x80FFFFFF, 3.0f, (s32)g->moby,
                          (f32)g->unk_244 * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME, lim < n ? n : lim, g->blast_radius);
    } else {
        c7 = shield_alt_flash_color_mp;
        c8 = D_L39_0024B500_0055E950;
        if (g->unk_22C == 0) {
            c7 = D_L39_0024B4F8_0055E950;
            c8 = D_L39_0024B504_0055E950;
        } else if (g->unk_22C == 1) {
            c7 = D_L39_0024B4FC_0055E950;
            c8 = D_L39_0024B508_0055E950;
        }
        {
            f32 s = (f32)g->damage;
            t70 = m[3];
            bolt_spawn_mp((char *)self, &t70, &dir, c7, c8, s, 1.0f, 25.0f);
        }
    }
    g->timer = g->unk_238;
}
/* localdecomp:end func_L39_0055E950 */
