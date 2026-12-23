#include "common.h"

typedef struct Ent_00573C58 {
    u8 pad0[0x18];
    u8 f18;
    u8 pad19[7];
} Ent_00573C58;

/* declared by functions of L39_00573208.c, which this file was cut from */
typedef struct {
    u8 pad0[0xFC];
    s32 wFC;
    s32 w100;
    s32 w104;
} Sub_00573208;
typedef struct {
    u8 pad0[0x150];
    Sub_00573208 sub;
    u8 pad25C[0x2A3 - 0x150 - 0x108];
    u8 b2A3;
    u8 pad2A4[0x2B8 - 0x2A4];
    f32 f2B8;
    u8 pad2BC[0x2C8 - 0x2BC];
    f32 f2C8;
    u8 pad2CC[0x458 - 0x2CC];
    s32 w458;
    u8 pad45C[4];
} Cam_00573208;
extern Cam_00573208 D_L39_0024DE80[];
extern s32 D_L39_00241128;
typedef struct {
    u8 pad0[0x1C];
    u8 *p1C;
    u8 pad20[0x20 - 0x20];
} Slot_005732E0;
extern Slot_005732E0 *D_L39_0024B850;
extern void func_0038CC88(void *, void *, s32);

/* localdecomp:start func_L39_00573580 */
/* LOG: matches (instruction for instruction; only branch offsets differ) with --flags="-mvu0-use-vf0-vf2 -O2 -G8 -fopt-stack -mno-check-zero-division" plus a config/levels/divs_nops.txt row `func_L39_00573580 2 2` (retail has 2 nops before each div.s).
   Levers: D_B9D0 declared as an unsized sdata array (keeps the lhu decrement after the swc1), two float temps v/w (second block gets its own reg), o->h48++ before func_00382810, struct-field store p->h34 |= 1. */
typedef struct {
    u8 pad0[0x40];
    u8 f40[8];
    f32 f48;
    u8 pad4C[0x84 - 0x4C];
    s16 h84;
    u8 pad86[0x94 - 0x86];
    s32 w94;
} Obj_00573580;


typedef struct {
    u8 pad0[0x44];
    s16 fade_in_frames;
    s16 fade_out_frames;
    u16 frames_run;
} Sub_00573580;

typedef struct {
    u8 pad0[0x34];
    u16 mode_bits;
    u8 pad36[0xAA - 0x36];
    s16 moby_class;
    u8 padAC[0x100 - 0xAC];
} Ent_00573580;

extern Ent_00573580 *D_L39_0024BF5C;
extern Ent_00573580 *D_L39_0024BF64;
extern f32 D_L39_0024B9D0[] __attribute__((section(".sdata")));
extern f32 func_0038DAB8(f32, f32);
extern void func_00382810(s32, s32, s32, f32, f32, f32, f32);
extern void func_0038D328(void *, void *);
extern void func_0038CC88(void *, void *, s32);

/* Update of the class 0x21 camera: hides a fixed list of moby classes (sets mode bit 1), slowly
   turns, applies the fade-in or fade-out level and rebuilds the camera basis from its angles. */
void func_L39_00573580(Obj_00573580 *camera_object) {
    f32 matrix[16];
    Sub_00573580 *pvars;
    Ent_00573580 *moby;
    f32 fade_in;
    f32 fade_out;
    if (camera_object->w94 > 0) return;
    pvars = (Sub_00573580 *)D_L39_0024B850[camera_object->h84].p1C;
    for (moby = D_L39_0024BF5C; moby < D_L39_0024BF64; moby++) {
        s16 moby_class = moby->moby_class;
        if (moby_class == 0x171C || moby_class == 0x18CB || moby_class == 0x18CC || moby_class == 0x18CF || moby_class == 0x18CD ||
            moby_class == 0x1ADC || moby_class == 0x16DB || moby_class == 0x1CFC || moby_class == 0x1E68 || moby_class == 0x1E07 ||
            moby_class == 0x1CFB || moby_class == 0x1E77 || moby_class == 0x1E78 || moby_class == 0x1CFD || moby_class == 0x1CFE ||
            moby_class == 0x1E4C || moby_class == 0x1E65 || moby_class == 0x1E4D || moby_class == 0x1E69 || moby_class == 0x1E59 ||
            moby_class == 0x1E7A || moby_class == 0x1E83 || moby_class == 0x109D || moby_class == 0x109A || moby_class == 0x109E ||
            moby_class == 0x109F || moby_class == 0x1A1B || moby_class == 0x1A91 || moby_class == 0x1094 || moby_class == 0x1087 ||
            moby_class == 0x1096 || moby_class == 0x1089 || moby_class == 0x108A || moby_class == 0x18AB || moby_class == 0x18DF ||
            moby_class == 0x1098 || moby_class == 0x1099 || moby_class == 0x10A4 || moby_class == 0x10A5 || moby_class == 0x10A7 ||
            moby_class == 0x1BDD || moby_class == 0x1BDE) {
            moby->mode_bits |= 1;
        }
    }
    camera_object->f48 = func_0038DAB8(camera_object->f48, 0.005235988f);
    pvars->frames_run++;
    func_00382810(0, 0, 0, 1.2217305f, 0.005f, 0.2f, 0.0f);
    if (pvars->fade_in_frames >= 0) {
        fade_in = (f32)pvars->fade_in_frames / 25.0f;
        if (fade_in > 1.0f) fade_in = 1.0f;
        if (fade_in < 0.0f) fade_in = 0.0f;
        D_L39_0024B9D0[0] = fade_in;
        pvars->fade_in_frames--;
    }
    if (pvars->fade_out_frames >= 0) {
        fade_out = (f32)pvars->fade_out_frames / 25.0f;
        if (fade_out > 1.0f) fade_out = 1.0f;
        if (fade_out < 0.0f) fade_out = 0.0f;
        D_L39_0024B9D0[0] = 1.0f - fade_out;
        pvars->fade_out_frames--;
    }
    func_0038D328(matrix, camera_object->f40);
    func_0038CC88(camera_object, matrix, 0x30);
}
/* localdecomp:end func_L39_00573580 */

/* localdecomp:start func_L39_00573948 */
typedef struct {
    u8 pad0[0x7E];
    s16 ending;
    u8 pad80[4];
    s16 h84;
    u8 pad86[0xE];
    s32 player;
} Obj_00573948;



extern s32 D_L39_00242914;
extern f32 D_L39_0024B9D0_00573948;

/* Check of the class 0x21 camera: once the game mode is 0 again, restores the field of view,
   ends the camera with a cut and unhides the moby classes its update hid. */
void func_L39_00573948(Obj_00573948 *camera_object) {
    Ent_00573580 *moby;
    u8 *pvars;
    Ent_00573580 *end;
    if (camera_object->player > 0) return;
    if (D_L39_00241128 != 0) return;
    pvars = D_L39_0024B850[camera_object->h84].p1C;
    if (D_L39_00242914 != 0) {
        D_L39_0024B9D0_00573948 = 0.0f;
    } else {
        *(s16 *)(pvars + 0x44) = 0x19;
    }
    func_00382810(0, 0, 0, 1.1100293f, 0.005f, 0.2f, 0.0f);
    camera_object->ending = 4;
    (D_L39_0024DE80 + camera_object->player)->w458 = 3;
    for (moby = D_L39_0024BF5C; moby < D_L39_0024BF64; moby++) {
        s32 moby_class = moby->moby_class;
        if (moby_class == 0x171C || moby_class == 0x18CB || moby_class == 0x18CC || moby_class == 0x18CF || moby_class == 0x18CD ||
            moby_class == 0x1ADC || moby_class == 0x16DB || moby_class == 0x1CFC || moby_class == 0x1E68 || moby_class == 0x1E07 ||
            moby_class == 0x1CFB || moby_class == 0x1E77 || moby_class == 0x1E78 || moby_class == 0x1CFD || moby_class == 0x1CFE ||
            moby_class == 0x1E4C || moby_class == 0x1E65 || moby_class == 0x1E4D || moby_class == 0x1E69 || moby_class == 0x1E59 ||
            moby_class == 0x1E7A || moby_class == 0x1E83 || moby_class == 0x109D || moby_class == 0x109A || moby_class == 0x109E ||
            moby_class == 0x109F || moby_class == 0x1A1B || moby_class == 0x1A91 || moby_class == 0x1094 || moby_class == 0x1087 ||
            moby_class == 0x1096 || moby_class == 0x1089 || moby_class == 0x108A || moby_class == 0x18AB || moby_class == 0x18DF ||
            moby_class == 0x1098 || moby_class == 0x1099 || moby_class == 0x10A4 || moby_class == 0x10A5 || moby_class == 0x10A7 ||
            moby_class == 0x1BDD || moby_class == 0x1BDE) {
            if ((*(unsigned long *)((u8 *)moby + 0x30) & 0x104000000000L) != 0x4000000000L) {
                moby->mode_bits &= 0xFFFE;
            }
        }
    }
}
/* localdecomp:end func_L39_00573948 */
