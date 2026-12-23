#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_005665D0 (src/levels/shared/L39_005665D0.c) */
/* localdecomp:start func_L39_00565A28 */
#include "vu0.h"

typedef struct {
    f32 pos[3]; f32 f0C;
    f32 vel[3]; f32 f1C;
    f32 acc[3]; f32 f2C;
    f32 f30[3]; f32 f3C;
    f32 pad40; f32 f44; f32 f48; f32 f4C;
    s32 timer; u8 state; u8 b55; u8 pad56[2];
    f32 f58; f32 f5C;
} FlutterPieceMp;

typedef struct {
    FlutterPieceMp p[10];
    u8 pad[0x3D2 - 0x3C0];
    u8 count; u8 pad3D3;
    f32 f3D4; f32 f3D8;
} FlutterPiecesVarsMp;

typedef struct {
    u8 p0[0x10]; vu0_v4 pos;
    u8 b20; u8 pad21[0x68 - 0x21];
    FlutterPiecesVarsMp *s;
} FlutterPiecesMobyMp;

extern u8 D_L39_00242AE0[8];
extern void flutter_pieces_draw(void *);
extern void draw_callback2_add(void *, void *);
extern void func_003BD360(void *);
extern void moby_set_state(void *, s32, s32);
extern f32 func_00388A28(f32, f32);
extern f32 func_00388978(f32);
extern f32 angle_wrap(f32);
extern f32 rand_range_mp_us(f32, f32);
extern s32 rand_int_mp_us(s32, s32);
extern s32 func_00388398(void *);
extern void func_003886E8(void *, void *, f32);

void flutter_pieces_update_mp_us(FlutterPiecesMobyMp *o) {
    vu0_v4 w;
    vu0_v4 t;
    FlutterPiecesVarsMp *s;
    s32 i;
    s32 done;
    f32 a, b, c, ang, sn, sn2, r, e, f, g;

    s = o->s;
    w = o->pos;
    w.w = s->f3D8 * 3.0f;
    done = 0;
    for (i = 0; i < s->count && i < 10; i++) {
        FlutterPieceMp *h = &s->p[i];
        a = h->f0C;
        b = h->f4C;
        c = h->f1C;
        switch (h->state) {
        case 0: {
            FlutterPieceMp *q = &s->p[i];
            q->f48 = func_00388A28(q->vel[0], q->vel[1]);
            q->f44 = 3.1415927f;
            q->state = 1;
            q->timer = rand_int_mp_us(10, 20);
            break;
        }
        case 1: {
            FlutterPieceMp *q;
            vec_add_ab(s->p[i].pos, s->p[i].pos, s->p[i].vel);
            q = &s->p[i];
            func_003886E8(q->vel, q->vel, 0.92f);
            if (func_00388398(&q->timer)) {
                func_003886E8(&t, q->f30, -b);
                vec_add_ab(q->acc, &t, q->pos);
                q->f58 = 1.5707964f;
                q->acc[2] -= b * 0.5f;
                q->f5C = 3.1415927f / (a + a);
                q->state = 2;
                q->timer = 1200;
            }
            break;
        }
        case 2: {
            FlutterPieceMp *q;
            FlutterPieceMp *u = &s->p[i];
            f32 k;
            u->acc[2] -= c;
            ang = angle_wrap(u->f5C * a);
            sn = func_00388978(ang);
            g = sn * 3.0f;
            if (sn >= 0.0f) {
                e = b * (sqrt_asm(sn) + g) * 0.25f;
            } else {
                e = b * (-sqrt_asm(-sn) + g) * 0.25f;
            }
            k = 1.5707964f;
            f = b * sn;
            f = f * sn;
            q = &s->p[i];
            q->f44 = -(q->f58 * sn + k);
            f = f * (q->f58 / k);
            f = f * 0.5f;
            sn2 = func_00388978(angle_wrap(2.0f * (q->f5C * a)));
            q->f48 = -(q->f58 * sn2 + k);
            func_003886E8(&t, D_L39_00242AE0, f);
            vec_add_ab(q->pos, &t, q->acc);
            func_003886E8(&t, q->f30, e);
            vec_add_ab(q->pos, &t, q->pos);
            if (fabs_asm(ang) < 0.1f) {
                q->f58 = rand_range_mp_us(30.0f, 60.0f) * 0.017453292f;
            }
            if (q->pos[2] < s->f3D4 || func_00388398(&q->timer)) {
                q->state = 3;
                q->timer = 60;
            }
            break;
        }
        case 3: {
            FlutterPieceMp *q = &s->p[i];
            q->f44 = (q->f44 + 1.5707964f) * 0.95f - 1.5707964f;
            q->b55 = (s32)((f32)q->timer / 60.0f * 127.0f);
            if (func_00388398(&q->timer)) {
                q->timer = 0;
                q->state = 4;
            }
            break;
        }
        case 4:
            done++;
            break;
        }
        {
            FlutterPieceMp *z = &s->p[i];
            z->f0C = a;
            z->f4C = b;
            z->f1C = c;
            z->f5C += 1.0f;
        }
    }
    moby_set_state(o, 1, -1);
    if (done == s->count) {
        moby_set_state(o, 4, -1);
        func_003BD360(o);
    } else if (o->b20 != 0 && o->b20 != 4) {
        draw_callback2_add(flutter_pieces_draw, o);
    }
}
/* localdecomp:end func_L39_00565A28 */
