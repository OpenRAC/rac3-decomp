#include "common.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/* NTSC-U counterpart of func_L01_003D59C0 (src/levels/shared/L01_003D0D48.c), a particle record's
 * set-up at 60 Hz: its velocities a sixtieth of the speed per frame where PAL's are 0.02 of it, and
 * the record's rate 2 pi f / 60 where PAL's divides by 50.333332. The notes in the body are PAL's. */
/* localdecomp:start func_L01_003D3F18 */
typedef int s128_3D41E8 __attribute__((mode(TI)));
typedef struct {
    u8 p0[0x3C4];
    s16 x3C4;
    s16 x3C6;
    u8 p3C8[8];
    u8 x3D0;
    u8 x3D1;
    u8 x3D2;
    u8 p3D3;
    f32 x3D4;
    f32 x3D8;
    f32 x3DC;
    u8 p3E0[0xC];
    s32 x3EC;
} FlutterPiecesVarsFields;
typedef struct {
    u8 p0[0x10];
    s128_3D41E8 x10;
    u8 p20[3];
    u8 x23;
    u8 p24[0xC];
    u8 x30;
    u8 x31;
    u16 x32;
    u16 x34;
    u8 p36[0x32];
    FlutterPiecesVarsFields *x68;
    u8 p6C[0x10];
    u16 x7C;
    u8 p7E[0x42];
    u8 xC0[1];
} FlutterPiecesMoby;
/* Each record address is an inline argument built in one register (index * sizeof + vars, retail's
 * per-store mul_acc sums); record is formed after the first random call, so 0x60 lives in $s0.
 * Integer record address as entry_00319718 (func_L01_00319718); inline parameter copy as
 * qcopy_00348A98 (func_L01_00348A98). */
static __inline__ vu0_v4 *rec_vec_003D59C0(u32 addr, s32 off) { return (vu0_v4 *)(addr + off); }
typedef struct { vu0_v4 pos, vel, start, dir, col; s32 x50; u8 x54, x55; u8 p56[2]; s32 x58, x5C; } FlutterPiece;
void flutter_piece_init_us(FlutterPiecesMoby *obj, s32 index, void *position, void *matrix,
                       f32 speed, f32 radius, f32 duration, f32 size, f32 acceleration) {
    extern f32 fe_func_003824E0(f32, f32);
    extern s32 fe_func_00382468(s32);
    extern void random_vector_xy(void *, f32);
    extern void fe_func_0038D000(void *, void *, void *);
    extern void fe_func_0038CF68(vu0_v4 *, vu0_v4 *, f32);
    vu0_v4 velocity, point;
    FlutterPiecesVarsFields *vars = obj->x68;
    FlutterPiece *record;
    f32 f;
    switch (vars->x3D0) {
    case 1:
        velocity.x = fe_func_003824E0(2.0f, 4.0f) * speed * 0.016666668f;
        velocity.y = fe_func_003824E0(3.0f, vars->x3D2 + 4.0f) * speed * 0.016666668f * 0.5f;
        if (fe_func_00382468(2)) velocity.y = -velocity.y;
        velocity.z = fe_func_003824E0(0, 1.0f) * 0.016666668f;
        *(vu0_q *)&point = *(vu0_q *)position;
        break;
    case 2: case 3: case 4:
        random_vector_xy(&velocity, speed * 4.0f * 0.016666668f);
        velocity.z = fe_func_003824E0(0, 4.0f) * 0.016666668f;
        random_vector_xy(&point, radius);
        point.z = fe_func_003824E0(0, radius * 0.25f);
        vec_add_ba(&point, &point, position);
        break;
    }
    fe_func_0038D000(&velocity, &velocity, matrix);
    *rec_vec_003D59C0(index * sizeof(FlutterPiece) + (u32)vars, 0x0) = point;
    *rec_vec_003D59C0(index * sizeof(FlutterPiece) + (u32)vars, 0x20) = point;
    *rec_vec_003D59C0(index * sizeof(FlutterPiece) + (u32)vars, 0x30) = velocity;
    *rec_vec_003D59C0(index * sizeof(FlutterPiece) + (u32)vars, 0x10) = velocity;
    *rec_vec_003D59C0(index * sizeof(FlutterPiece) + (u32)vars, 0x40) = *(vu0_v4 *)((u8 *)obj + 0xF0);
    f = fe_func_003824E0(duration * 0.75f, duration * 1.25f);
    record = (FlutterPiece *)(index * sizeof(FlutterPiece) + (u32)vars);
    record->pos.w = f * 2.0f * 3.14159274f / 60.0f;
    record->vel.w = fe_func_003824E0(acceleration * 0.75f, acceleration * 2.0f);
    record->col.w = fe_func_003824E0(size * 0.5f, size * 1.5f);
    record->x50 = 0;
    record->x54 = 0;
    record->x5C = 0;
    record->x58 = 0;
    record->dir.z = 0;
    record->x55 = 0x7F;
    fe_func_0038CF68(&record->dir, &record->dir, 1.0f);
}
/* localdecomp:end func_L01_003D3F18 */
