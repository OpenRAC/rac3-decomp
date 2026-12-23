#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005665D0 */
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

extern u8 D_L39_00242960[8];
extern void flutter_pieces_draw(void *);
extern void draw_callback2_add(void *, void *);
extern void moby_remove(void *);
extern void moby_set_state(void *, s32, s32);
extern f32 fast_atan2(f32, f32);
extern f32 fast_sin(f32);
extern f32 angle_wrap(f32);
extern f32 rand_range_mp(f32, f32);
extern s32 rand_int_mp(s32, s32);
extern s32 timer_tick(void *);
extern void vec_scale(void *, void *, f32);

/* Update function for a burst of up to 10 pieces: each flies out with drag, then flutters down
   swaying, fades for 50 frames and ends. The moby is removed once all pieces are done, and draws
   through a callback until then. */
void flutter_pieces_update_mp(FlutterPiecesMobyMp *moby) {
    vu0_v4 w;
    vu0_v4 t;
    FlutterPiecesVarsMp *pvars;
    s32 i;
    s32 finished;
    f32 a, b, c, ang, sn, sn2, r, e, f, g;

    pvars = moby->s;
    w = moby->pos;
    w.w = pvars->f3D8 * 3.0f;
    finished = 0;
    for (i = 0; i < pvars->count && i < 10; i++) {
        FlutterPieceMp *h = &pvars->p[i];
        a = h->f0C;
        b = h->f4C;
        c = h->f1C;
        switch (h->state) {
        case 0: {
            FlutterPieceMp *q = &pvars->p[i];
            q->f48 = fast_atan2(q->vel[0], q->vel[1]);
            q->f44 = 3.1415927f;
            q->state = 1;
            q->timer = (rand_int_mp(10, 20) * 5 + 2) / 6;
            break;
        }
        case 1: {
            FlutterPieceMp *q;
            vec_add_ab(pvars->p[i].pos, pvars->p[i].pos, pvars->p[i].vel);
            q = &pvars->p[i];
            vec_scale(q->vel, q->vel, 0.90400004f);
            if (timer_tick(&q->timer)) {
                vec_scale(&t, q->f30, -b);
                vec_add_ab(q->acc, &t, q->pos);
                q->f58 = 1.5707964f;
                q->acc[2] -= b * 0.5f;
                q->f5C = 3.1415927f / (a + a);
                q->state = 2;
                q->timer = 1000;
            }
            break;
        }
        case 2: {
            FlutterPieceMp *q;
            FlutterPieceMp *u = &pvars->p[i];
            f32 k;
            u->acc[2] -= c;
            ang = angle_wrap(u->f5C * a);
            sn = fast_sin(ang);
            g = sn * 3.0f;
            if (sn >= 0.0f) {
                e = b * (sqrt_asm(sn) + g) * 0.25f;
            } else {
                e = b * (-sqrt_asm(-sn) + g) * 0.25f;
            }
            k = 1.5707964f;
            f = b * sn;
            f = f * sn;
            q = &pvars->p[i];
            q->f44 = -(q->f58 * sn + k);
            f = f * (q->f58 / k);
            f = f * 0.5f;
            sn2 = fast_sin(angle_wrap(2.0f * (q->f5C * a)));
            q->f48 = -(q->f58 * sn2 + k);
            vec_scale(&t, D_L39_00242960, f);
            vec_add_ab(q->pos, &t, q->acc);
            vec_scale(&t, q->f30, e);
            vec_add_ab(q->pos, &t, q->pos);
            if (fabs_asm(ang) < 0.1f) {
                q->f58 = rand_range_mp(30.0f, 60.0f) * 0.017453292f;
            }
            if (q->pos[2] < pvars->f3D4 || timer_tick(&q->timer)) {
                q->state = 3;
                q->timer = 50;
            }
            break;
        }
        case 3: {
            FlutterPieceMp *q = &pvars->p[i];
            q->f44 = (q->f44 + 1.5707964f) * 0.94f - 1.5707964f;
            q->b55 = (s32)((f32)q->timer / 50.0f * 127.0f);
            if (timer_tick(&q->timer)) {
                q->timer = 0;
                q->state = 4;
            }
            break;
        }
        case 4:
            finished++;
            break;
        }
        {
            FlutterPieceMp *z = &pvars->p[i];
            z->f0C = a;
            z->f4C = b;
            z->f1C = c;
            z->f5C += 1.0f;
        }
    }
    moby_set_state(moby, 1, -1);
    if (finished == pvars->count) {
        moby_set_state(moby, 4, -1);
        moby_remove(moby);
    } else if (moby->b20 != 0 && moby->b20 != 4) {
        draw_callback2_add(flutter_pieces_draw, moby);
    }
}
/* localdecomp:end func_L39_005665D0 */
