#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L39_00565A28 */
#include "vu0.h"


extern u8 D_L39_00242AE0[8];
extern void flutter_pieces_draw(void *);
extern void draw_callback2_add(void *, void *);
extern void moby_remove_us(void *);
extern void moby_set_state(void *, s32, s32);
extern f32 fast_atan2_us(f32, f32);
extern f32 fast_sin_us(f32);
extern f32 angle_wrap(f32);
extern f32 rand_range_mp_us(f32, f32);
extern s32 rand_int_mp_us(s32, s32);
extern s32 timer_tick_us(void *);
extern void vec_scale_us(void *, void *, f32);

/*
 * Update function for a burst of up to 10 pieces: each flies out with drag, then flutters down
 * swaying, fades for 60 frames and ends. The moby is removed once all pieces are done, and draws
 * through a callback until then.
 */
void flutter_pieces_update_mp_us(struct Moby *o) {
    vu0_v4 w;
    vu0_v4 t;
    FlutterPiecesVarsMp *s;
    s32 i;
    s32 done;
    f32 a, b, c, ang, sn, e, f, g;

    s = o->pvar;
    w = o->position;
    w.w = s->unk_3D8 * 3.0f;
    done = 0;
    for (i = 0; i < s->count && i < 10; i++) {
        FlutterPieceMp *h = &s->p[i];
        a = h->unk_0C;
        b = h->swing_size;
        c = h->unk_1C;
        switch (h->state) {
        case 0: {
            FlutterPieceMp *q = &s->p[i];
            q->angle = fast_atan2_us(q->vel[0], q->vel[1]);
            q->unk_44 = 3.1415927f;
            q->state = 1;
            q->timer = rand_int_mp_us(10, 20);
            break;
        }
        case 1: {
            FlutterPieceMp *q;
            vec_add_ab(s->p[i].pos, s->p[i].pos, s->p[i].vel);
            q = &s->p[i];
            vec_scale_us(q->vel, q->vel, 0.92f);
            if (timer_tick_us(&q->timer)) {
                vec_scale_us(&t, q->unk_30, -b);
                vec_add_ab(q->acc, &t, q->pos);
                q->unk_58 = DEG_TO_RAD(90.0f);
                q->acc[2] -= b * 0.5f;
                q->unk_5C = 3.1415927f / (a + a);
                q->state = 2;
                q->timer = 1200;
            }
            break;
        }
        case 2: {
            FlutterPieceMp *q;
            FlutterPieceMp *u = &s->p[i];
            u->acc[2] -= c;
            ang = angle_wrap(u->unk_5C * a);
            sn = fast_sin_us(ang);
            g = sn * 3.0f;
            if (sn >= 0.0f) {
                e = b * (sqrt_asm(sn) + g) * 0.25f;
            } else {
                e = b * (-sqrt_asm(-sn) + g) * 0.25f;
            }
            f = b * sn;
            f = f * sn;
            q = &s->p[i];
            q->unk_44 = -(q->unk_58 * sn + DEG_TO_RAD(90.0f));
            f = f * (q->unk_58 / DEG_TO_RAD(90.0f));
            f = f * 0.5f;
            q->angle = -(q->unk_58 * (fast_sin_us(angle_wrap(2.0f * (q->unk_5C * a)))) + DEG_TO_RAD(90.0f));
            vec_scale_us(&t, D_L39_00242AE0, f);
            vec_add_ab(q->pos, &t, q->acc);
            vec_scale_us(&t, q->unk_30, e);
            vec_add_ab(q->pos, &t, q->pos);
            if (fabs_asm(ang) < 0.1f) {
                q->unk_58 = rand_range_mp_us(30.0f, 60.0f) * DEG_TO_RAD(1.0f);
            }
            if (q->pos[2] < s->unk_3D4 || timer_tick_us(&q->timer)) {
                q->state = 3;
                q->timer = 60;
            }
            break;
        }
        case 3: {
            FlutterPieceMp *q = &s->p[i];
            q->unk_44 = (q->unk_44 + DEG_TO_RAD(90.0f)) * 0.95f - DEG_TO_RAD(90.0f);
            q->unk_55 = (s32)((f32)q->timer / 60.0f * 127.0f);
            if (timer_tick_us(&q->timer)) {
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
            z->unk_0C = a;
            z->swing_size = b;
            z->unk_1C = c;
            z->unk_5C += 1.0f;
        }
    }
    moby_set_state(o, 1, -1);
    if (done == s->count) {
        moby_set_state(o, 4, -1);
        moby_remove_us(o);
    } else if (o->state != 0 && o->state != 4) {
        draw_callback2_add(flutter_pieces_draw, o);
    }
}
/* localdecomp:end func_L39_00565A28 */
