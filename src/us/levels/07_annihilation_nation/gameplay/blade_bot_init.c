#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "structs/annihilation_nation_records.h"
#include "vu0.h"
#include "structs/gameplay_types.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_003CB0D8 */
extern void moby_set_class(void *, s32);
extern s32 arena_get_mode(void);
extern f32 annihilation_mode_scale(s32);
extern void moby_class_change(void *, s32, s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void blade_bot_deactivate(void *);

/* Initializes the bladed robot: sets its class, scales health and damage by the arena mode, fills
   in the walker tuning and resets it. */
void blade_bot_init_us(struct Moby *obj) {
    BladeBotInitBladeBotVars *vars = (BladeBotInitBladeBotVars *)*(u8 **)&obj->pvar;
    struct BladeBotStats *p;
    struct BladeBotMove *q;
    s32 height;
    s32 k;
    f32 scale;

    moby_set_class(obj, 0x1769);
    k = arena_get_mode();
    p = &vars->unk_30;
    scale = annihilation_mode_scale(k);
    height = (f32)vars->unk_34 * scale;
    p->health = height;
    vars->unk_30 = (f32)(s16)height;
    p->unk_14 = (f32)vars->unk_44 * scale;
    p->unk_15 = (f32)vars->unk_45 * scale;
    p->unk_16 = (f32)vars->unk_46 * scale;
    if (k == 1) {
        moby_class_change(obj, 0x1D8B, 0x1769);
    }
    q = vars->unk_70;
    p->unk_28 = 0x14;
    p->unk_2A = 0xE;
    p->unk_10 = 1.25f;
    p->unk_09 = 0;
    p->unk_0F = 0;
    q->unk_30 = 0.5f;
    q->unk_34 = 0.5f;
    q->unk_3C = 0.15f;
    q->unk_48 = 0xFF;
    q->unk_10 = 2;
    if (vars->unk_40C != -1) {
        q->unk_7B = 0x1A;
        q->unk_11 = 0x12;
        q->unk_78 = 0;
        q->unk_6C = 0;
        q->unk_6D = 0;
        q->unk_12 = 0x12;
        q->unk_79 = 0;
        q->unk_6E = 0;
        q->unk_6F = 0;
    }
    vars->unk_150 = 0.65f;
    vars->unk_154 = 0.15f;
    vars->unk_158 = 0.5f;
    vars->unk_15C = 1.5f;
    vars->unk_160 = DEG_TO_RAD(85.0f);
    vars->unk_180 = DEG_TO_RAD(20.0f);
    vars->unk_17C = 0.0027222224f;
    vars->unk_184 = 0.2f;
    walker_set_params(obj, 0.0022222223f, 0.041666668f, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME);
    vars->unk_400 = 0;
    vars->pos = *(vu0_q *)&obj->position;
    vars->unk_290 = *(vu0_q *)&obj->rotation;
    blade_bot_deactivate(obj);
}
/* localdecomp:end func_L07_003CB0D8 */
