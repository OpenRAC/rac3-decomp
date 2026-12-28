#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_30.h"
#include "vu0.h"

/* localdecomp:start func_L30_003411D0 */
typedef struct Model_341E38 {
    u8 pad0[0x24];
    f32 unk_24;
} Model_341E38;
typedef struct Obj_341E38 {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[4];
    Model_341E38 *model;
    u8 pad28[4];
    f32 scale;
    u8 pad30[0x68 - 0x30];
    u8 *vars;
    u8 pad6C[0x95 - 0x6C];
    u8 behavior;
} Obj_341E38;
typedef struct Vars_341E38 {
    u8 pad0[0x38];
    u8 team;
    u8 pad39[0x70 - 0x39];
    f32 unk_70, unk_74, unk_78, unk_7C, unk_80, unk_84, unk_88, unk_8C, unk_90, unk_94, unk_98;
    u8 pad9C[4];
    f32 unk_A0, unk_A4;
    s32 flags;
    u8 padAC[0x170 - 0xAC];
    u8 unk_170;
    u8 pad171[0x190 - 0x171];
    f32 unk_190, unk_194;
    u8 pad198[4];
    f32 unk_19C;
    u8 pad1A0[8];
    u8 behavior;
    u8 pad1A9[0x240 - 0x1A9];
    vu0_q pos;
    u8 pad250[0x298 - 0x250];
    s32 facing_positive;
    u8 pad29C[4];
    s32 unk_2A0;
    u8 pad2A4[0x2B0 - 0x2A4];
    u8 unk_2B0[0x10];
    u8 unk_2C0[0x10];
} Vars_341E38;
extern void moby_point_position_us(void *, s32, void *);
extern s32 vidcomic_beam_spawn(void *, void *, void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32);

/* Initialises a moby's state block: sets its speeds, angle limits and flags scaled from the moby's
 * size, saves its position, reads two joint positions with moby_point_position, and creates a
 * linked effect via `vidcomic_beam_spawn`. */
void vidcomic_beam_walker_init_us(Obj_341E38 *obj) {
    Vars_341E38 *vars = (Vars_341E38 *)obj->vars;
    f32 t = obj->scale / obj->model->unk_24;

    vars->unk_170 = 3;
    vars->behavior = obj->behavior;
    vars->team = 3;
    vars->unk_A4 = t * 0.05f;
    vars->unk_74 = t * 0.25f;
    vars->unk_194 = 0.5f;
    vars->unk_84 = DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME;
    vars->unk_19C = 0.4f;
    vars->unk_88 = DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME;
    vars->unk_70 = t * 0.5f;
    vars->unk_78 = 0.4f;
    vars->unk_7C = 0.4f;
    vars->unk_80 = DEG_TO_RAD(45.0f);
    vars->unk_A0 = DEG_TO_RAD(30.0f);
    vars->unk_190 = 0.5f;
    vars->pos = obj->pos;
    vars->unk_90 = t * 0.00083333335f;
    vars->unk_94 = t * 0.00083333335f;
    vars->unk_84 = DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME;
    vars->unk_98 = t * 0.20000002f;
    vars->unk_88 = DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME;
    vars->unk_8C = DEG_TO_RAD(1440.0f) * NTSC_FRAME_TIME;
    vars->flags |= 0x10;
    moby_point_position_us(obj, 2, vars->unk_2B0);
    moby_point_position_us(obj, 3, vars->unk_2C0);
    vars->unk_2A0 = vidcomic_beam_spawn(vars->unk_2B0, obj, vars->unk_2C0, 0x32, 0x32, 0x14, 5, 0xFF0808, 0xFF0808, 1, -1, 1, 0.2f, 0.22f, 0.1f, 1.3f);
    vars->facing_positive = 0;
}
/* localdecomp:end func_L30_003411D0 */
