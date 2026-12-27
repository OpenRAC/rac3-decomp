#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `flutter_piece_init` in src/levels/shared/camera/ride_camera_update.c, a
 * particle record's set-up at 60 Hz: its velocities a sixtieth of the speed per frame where PAL's
 * are 0.02 of it, and the record's rate 2 pi f / 60 where PAL's divides by 50.333332. The notes in
 * the body are PAL's.
 */
/* localdecomp:start func_L01_003D3F18 */
typedef struct {
    u8 unk_00[0x3C4];
    s16 unk_3C4;
    s16 unk_3C6;
    u8 unk_3C8[8];
    u8 state;
    u8 unk_3D1;
    u8 unk_3D2;
    u8 unk_3D3;
    f32 unk_3D4;
    f32 unk_3D8;
    f32 unk_3DC;
    u8 unk_3E0[0xC];
    s32 unk_3EC;
} FlutterPiecesVarsFields;
/* Each record address is an inline argument built in one register (index * sizeof + vars, retail's
 * per-store mul_acc sums); record is formed after the first random call, so 0x60 lives in $s0.
 * Integer record address as entry_00319718 (`level_up_arcs_draw`); inline parameter copy as
 * qcopy_00348A98 (`flux_trail_tube_add`). */
static __inline__ vu0_v4 *rec_vec_003D59C0(u32 addr, s32 off) { return (vu0_v4 *)(addr + off); }
typedef struct {
    /* 0x00 */ vu0_v4 pos;
    /* 0x10 */ vu0_v4 vel;
    /* 0x20 */ vu0_v4 start;
    /* 0x30 */ vu0_v4 dir;
    /* 0x40 */ vu0_v4 col;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ u8 unk_54;
    /* 0x55 */ u8 unk_55;
    /* 0x56 */ u8 unk_56[2];
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ s32 unk_5C;
} FlutterPiece;
/* Initializes piece `index`: a random launch velocity and start position (by kind: a sideways
   burst, or scattered within `radius`), and its random swing rate, fall speed and swing size. */
void flutter_piece_init_us(struct Moby *obj, s32 index, void *position, void *matrix,
                       f32 speed, f32 radius, f32 duration, f32 size, f32 acceleration) {
    extern f32 rand_range_us(f32, f32);
    extern s32 fe_func_00382468(s32);
    extern void random_vector_xy(void *, f32);
    extern void vec_rotate_by_matrix_us(void *, void *, void *);
    extern void vec_set_length_us(vu0_v4 *, vu0_v4 *, f32);
    vu0_v4 velocity, point;
    FlutterPiecesVarsFields *vars = obj->pvar;
    FlutterPiece *record;
    f32 f;
    switch (vars->state) {
    case 1:
        velocity.x = rand_range_us(2.0f, 4.0f) * speed * 0.016666668f;
        velocity.y = rand_range_us(3.0f, vars->unk_3D2 + 4.0f) * speed * 0.016666668f * 0.5f;
        if (fe_func_00382468(2)) velocity.y = -velocity.y;
        velocity.z = rand_range_us(0, 1.0f) * 0.016666668f;
        *(vu0_q *)&point = *(vu0_q *)position;
        break;
    case 2: case 3: case 4:
        random_vector_xy(&velocity, speed * 4.0f * 0.016666668f);
        velocity.z = rand_range_us(0, 4.0f) * 0.016666668f;
        random_vector_xy(&point, radius);
        point.z = rand_range_us(0, radius * 0.25f);
        vec_add_ba(&point, &point, position);
        break;
    }
    vec_rotate_by_matrix_us(&velocity, &velocity, matrix);
    *rec_vec_003D59C0(index * sizeof(FlutterPiece) + (u32)vars, 0x0) = point;
    *rec_vec_003D59C0(index * sizeof(FlutterPiece) + (u32)vars, 0x20) = point;
    *rec_vec_003D59C0(index * sizeof(FlutterPiece) + (u32)vars, 0x30) = velocity;
    *rec_vec_003D59C0(index * sizeof(FlutterPiece) + (u32)vars, 0x10) = velocity;
    *rec_vec_003D59C0(index * sizeof(FlutterPiece) + (u32)vars, 0x40) = obj->rotation;
    f = rand_range_us(duration * 0.75f, duration * 1.25f);
    record = (FlutterPiece *)(index * sizeof(FlutterPiece) + (u32)vars);
    record->pos.w = f * 2.0f * 3.14159274f / 60.0f;
    record->vel.w = rand_range_us(acceleration * 0.75f, acceleration * 2.0f);
    record->col.w = rand_range_us(size * 0.5f, size * 1.5f);
    record->unk_50 = 0;
    record->unk_54 = 0;
    record->unk_5C = 0;
    record->unk_58 = 0;
    record->dir.z = 0;
    record->unk_55 = 0x7F;
    vec_set_length_us(&record->dir, &record->dir, 1.0f);
}
/* localdecomp:end func_L01_003D3F18 */
