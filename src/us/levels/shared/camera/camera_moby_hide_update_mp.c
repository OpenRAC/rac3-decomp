#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_00573580 (src/levels/shared/L39_00573580.c) */
typedef struct {
    u8 pad0[0x1C];
    u8 *p1C;
    u8 pad20[0x20 - 0x20];
} CameraModeRecordMp;
extern CameraModeRecordMp *level_cameras_mp_us;
extern void func_00388550(void *, void *, s32);

/* localdecomp:start func_L39_00572858 */
/* LOG: matches (instruction for instruction; only branch offsets differ) with --flags="-mvu0-use-vf0-vf2 -O2 -G8 -fopt-stack -mno-check-zero-division" plus a config/levels/divs_nops.txt row ``camera_moby_hide_update_mp_us` 2 2` (retail has 2 nops before each div.s).
   Levers: D_B9D0 declared as an unsized sdata array (keeps the lhu decrement after the swc1), two float temps v/w (second block gets its own reg), o->h48++ before func_0037E568, struct-field store p->h34 |= 1. */
typedef struct {
    u8 pad0[0x40];
    u8 f40[8];
    f32 f48;
    u8 pad4C[0x84 - 0x4C];
    s16 h84;
    u8 pad86[0x94 - 0x86];
    s32 w94;
} CameraMobyHideObjectMp;


typedef struct {
    u8 pad0[0x44];
    s16 h44;
    s16 h46;
    u16 h48;
} CameraMobyHideVarsMp;

typedef struct {
    u8 pad0[0x34];
    u16 h34;
    u8 pad36[0xAA - 0x36];
    s16 hAA;
    u8 padAC[0x100 - 0xAC];
} CameraHiddenMobyViewMp;

extern CameraHiddenMobyViewMp *mp_moby_instances_us;
extern CameraHiddenMobyViewMp *mp_moby_instances_last_us;
extern f32 screen_fade_mp_us[] __attribute__((section(".sdata")));
extern f32 func_00389380(f32, f32);
extern void func_0037E568(s32, s32, s32, f32, f32, f32, f32);
extern void func_00388BF0(void *, void *);
extern void func_00388550(void *, void *, s32);

void camera_moby_hide_update_mp_us(CameraMobyHideObjectMp *self) {
    f32 buf[16];
    CameraMobyHideVarsMp *o;
    CameraHiddenMobyViewMp *p;
    f32 v;
    f32 w;
    if (self->w94 > 0) return;
    o = (CameraMobyHideVarsMp *)level_cameras_mp_us[self->h84].p1C;
    for (p = mp_moby_instances_us; p < mp_moby_instances_last_us; p++) {
        s16 h = p->hAA;
        if (h == 0x171C || h == 0x18CB || h == 0x18CC || h == 0x18CF || h == 0x18CD ||
            h == 0x1ADC || h == 0x16DB || h == 0x1CFC || h == 0x1E68 || h == 0x1E07 ||
            h == 0x1CFB || h == 0x1E77 || h == 0x1E78 || h == 0x1CFD || h == 0x1CFE ||
            h == 0x1E4C || h == 0x1E65 || h == 0x1E4D || h == 0x1E69 || h == 0x1E59 ||
            h == 0x1E7A || h == 0x1E83 || h == 0x109D || h == 0x109A || h == 0x109E ||
            h == 0x109F || h == 0x1A1B || h == 0x1A91 || h == 0x1094 || h == 0x1087 ||
            h == 0x1096 || h == 0x1089 || h == 0x108A || h == 0x18AB || h == 0x18DF ||
            h == 0x1098 || h == 0x1099 || h == 0x10A4 || h == 0x10A5 || h == 0x10A7 ||
            h == 0x1BDD || h == 0x1BDE) {
            p->h34 |= 1;
        }
    }
    self->f48 = func_00389380(self->f48, 0.00436332356184721f);
    o->h48++;
    func_0037E568(0, 0, 0, 1.2217305f, 0.005f, 0.2f, 0.0f);
    if (o->h44 >= 0) {
        v = (f32)o->h44 / 30.0f;
        if (v > 1.0f) v = 1.0f;
        if (v < 0.0f) v = 0.0f;
        screen_fade_mp_us[0] = v;
        o->h44--;
    }
    if (o->h46 >= 0) {
        w = (f32)o->h46 / 30.0f;
        if (w > 1.0f) w = 1.0f;
        if (w < 0.0f) w = 0.0f;
        screen_fade_mp_us[0] = 1.0f - w;
        o->h46--;
    }
    func_00388BF0(buf, self->f40);
    func_00388550(self, buf, 0x30);
}
/* localdecomp:end func_L39_00572858 */
