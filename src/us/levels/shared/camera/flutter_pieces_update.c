#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_camera.h"
#include "structs/moby.h"
#include "structs/shared_camera_records.h"
#include "common.h"
#include "vu0.h"
typedef struct {
    u8 pad0[0x40];
    u8 mtx[0x15];
    u8 alpha;
    u8 pad56[0x60 - 0x56];
} FlutterPiece;
typedef struct {
    FlutterPiece elem[10];
    u8 pad[0x3C4 - 0x3C0];
    s16 unk_3C4;
    s16 unk_3C6;
    u8 pad3C8[0x3D0 - 0x3C8];
    u8 mode;
    u8 pad3D1;
    u8 count;
    u8 pad3D3[0x3D8 - 0x3D3];
    f32 w;
    f32 h;
    u8 pad3E0[0x3EC - 0x3E0];
    u32 color;
} FlutterPiecesVars;
#include "vu0.h"
#include "structs/hero.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/hero.h"
extern s32 timer_tick_us(s32 *);
extern f32 fast_atan2_us(f32, f32);
extern void moby_set_state(struct Moby *, s32, s32);
extern f32 rand_range_us(f32, f32);
extern s32 rand_int_us(s32, s32);
#include "vu0.h"
#include "vu0.h"
#include "structs/hero.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/camera_types.h"
extern void moby_remove_us(struct Moby *);
extern void moby_set_state(struct Moby *, int, int);


/* localdecomp:start func_L01_003D3818 */
extern vu0_v4 D_L01_001D66E0 __attribute__((section(".sdata")));
extern void vec_scale_us(void *, void *, f32);
extern f32 angle_wrap(f32);
extern f32 fast_sin_us(f32);
extern void flutter_hero_push(vu0_v4 *);
extern void flutter_pieces_draw(struct Moby *);
extern void draw_callback2_add(void *, void *);


/* Updates the fluttering pieces (feathers in the duck burst). Each is launched, hangs from an
   anchor swinging as it sinks, settles and fades; the moby is removed when all are done. */
void flutter_pieces_update_us(struct Moby *m) {
    vu0_v4 origin, temp;
    s32 i = 0, finished;
    struct FlutterPiecesVars *p = m->pvar;
    origin = m->position;
    origin.w = p->unk_3D8 * 3.0f;
    finished = 0;
    for (; i < p->unk_3D2 && i < 10; i++) {
        f32 w = ((RideCameraUpdateVarEntry *)p)[i].swing_rate;
        f32 radius = ((RideCameraUpdateVarEntry *)p)[i].unk_4C;
        f32 fall = ((RideCameraUpdateVarEntry *)p)[i].unk_1C;
        switch (((u8 *)p)[i * 0x60 + 0x54]) {
        case 0: {
            struct FlutterPiecesPiece *q = (u8 *)p + i * 0x60;
            q->angle = fast_atan2_us(q->unk_10.x, q->unk_10.y);
            q->unk_44 = 3.1415927f;
            q->state = 1;
            q->timer = (rand_int_us(10, 20));
            break;
        }
        case 1: {
            struct FlutterPiecesPiece *q;
            vec_add_ab((u8 *)p + i * 0x60, (u8 *)p + i * 0x60, (u8 *)p + i * 0x60 + 0x10);
            q = (u8 *)p + i * 0x60;
            vec_scale_us(&q->unk_10, &q->unk_10, 0.920000017f);
            if (timer_tick_us(&q->timer)) {
                vec_scale_us(&temp, &q->unk_30, -radius);
                vec_add_ab(&q->point, &temp, q);
                q->point.z -= radius * 0.5f;
                q->unk_58 = DEG_TO_RAD(90.0f);
                q->unk_5C = 3.1415927f / (w + w);
                q->state = 2;
                q->timer = 1200;
            }
            break;
        }
        case 2: {
            f32 angle, sine, height, vertical, linear;
            struct FlutterPiecesPiece *q;
            ((RideCameraUpdateVarEntry *)p)[i].unk_28 -= fall;
            angle = angle_wrap(((RideCameraUpdateVarEntry *)p)[i].unk_5C * w);
            sine = fast_sin_us(angle);
            linear = sine * 3.0f;
            if (sine >= 0.0f) {
                height = radius * (sqrt_asm(sine) + linear) * 0.25f;
            } else {
                height = radius * (-sqrt_asm(-sine) + linear) * 0.25f;
            }
            q = (u8 *)p + i * 0x60;
            vertical = radius * sine * sine * (q->unk_58 / DEG_TO_RAD(90.0f)) * 0.5f;
            q->unk_44 = -(q->unk_58 * sine + DEG_TO_RAD(90.0f));
            q->angle = -(q->unk_58 * fast_sin_us(angle_wrap((q->unk_5C * w) * 2.0f)) + DEG_TO_RAD(90.0f));
            if (p->unk_3D1) flutter_hero_push(&q->point);
            vec_scale_us(&temp, &D_L01_001D66E0, vertical);
            vec_add_ab(q, &temp, &q->point);
            vec_scale_us(&temp, &q->unk_30, height);
            vec_add_ab(q, &temp, q);
            if (fabs_asm(angle) < 0.1f) q->unk_58 = rand_range_us(30.0f, 60.0f) * DEG_TO_RAD(1.0f);
            if (q->unk_00.z < p->unk_3D4 || timer_tick_us(&q->timer)) {
                q->state = 3;
                q->timer = 60;
            }
            break;
        }
        case 3: {
            struct FlutterPiecesPiece *q = (u8 *)p + i * 0x60;
            q->unk_44 = (q->unk_44 + 1.5707964f) * 0.949999988f - 1.5707964f;
            q->unk_55 = ((f32)q->timer / 60.0f) * 127.0f;
            if (timer_tick_us(&q->timer)) {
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
            struct FlutterPiecesPiece *q = (u8 *)p + i * 0x60;
            q->unk_00.w = w;
            q->swing_size = radius;
            q->unk_10.w = fall;
            q->unk_5C += 1.0f;
        }
    }
    moby_set_state(m, 1, -1);
    if (finished == p->unk_3D2) {
        moby_set_state(m, 4, -1);
        moby_remove_us(m);
    } else if (m->state != 0 && m->state != 4) {
        draw_callback2_add(flutter_pieces_draw, m);
    }
}
/* localdecomp:end func_L01_003D3818 */
