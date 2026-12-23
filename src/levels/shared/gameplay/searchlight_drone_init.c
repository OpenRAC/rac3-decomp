#include "common.h"
#include "names/levels/shared.h"

/* declared by functions of L19_003AB7D0.c, which this file was cut from */
typedef struct { f32 x; f32 y; f32 z; f32 w; } SearchlightPoint;
typedef struct {
    u8 p0[0x10]; SearchlightPoint pos; u8 b20; u8 p21[0x47]; void *w68; u8 p6C[0x29]; u8 b95; u8 p96[0x14]; s16 hAA;
} SearchlightSenseMoby;
extern void searchlight_drone_init(SearchlightSenseMoby *);

/* localdecomp:start func_L19_003AB928 */
typedef int Q_003AB928 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x30];
    f32 f30;
    s16 h34;
    u8 pad36[3];
    u8 b39;
    u8 pad3A[4];
    u8 b3E;
    u8 pad3F;
    f32 f40;
    u8 pad44[0x14];
    u8 b58;
    u8 pad59;
    u8 b5A;
    u8 pad5B[0x15];
    f32 f70;
    f32 f74;
    f32 f78;
    f32 f7C;
    f32 f80;
    u8 pad84[0x18];
    s32 w9C;
    f32 fA0;
    u8 padA4[0xCC];
    u8 b170;
    u8 pad171[0x1F];
    f32 f190;
    f32 f194;
    u8 pad198[4];
    f32 f19C;
    u8 pad1A0[8];
    u8 b1A8;
    u8 pad1A9[0x2E];
    u8 b1D7;
    u8 b1D8;
    u8 b1D9;
    u8 b1DA;
    u8 b1DB;
    u8 pad1DC[0x64];
    s32 w240;
    u8 pad244[4];
    s32 w248;
    s32 w24C;
    s32 w250;
    s32 w254;
    u8 pad258[0xC];
    s32 w264;
    s32 w268;
    s32 w26C;
    u8 pad270[4];
    s32 w274;
    s32 w278;
    s32 w27C;
    u8 pad280[0x10];
    Q_003AB928 q290;
    u8 b2A0[0x10];
} SearchlightInitVars;

extern void walker_set_params(void *, f32, f32, f32, f32);
extern void joint_layer_hook(void *, s32, void *);
extern void moby_set_state(void *, s32, s32);

/* Initializes the searchlight enemy's pvars: walker speeds, health (100 unless preset), cleared
   timers and sound slot, its starting position and a joint layer, then enters state 1. */
void searchlight_drone_init(SearchlightSenseMoby *moby) {
    SearchlightInitVars *pvars = moby->w68;
    s32 seven;
    pvars->b1D7 = 1;
    pvars->b1D8 = 0;
    seven = 7;
    pvars->b1D9 = 0;
    pvars->b1A8 = 3;
    pvars->b1DA = 0;
    pvars->w9C = 0;
    pvars->b170 = seven;
    pvars->f19C = 0.15f;
    pvars->b1DB = 0xFF;
    pvars->f70 = 0.7f;
    pvars->f190 = 0.5f;
    pvars->f194 = 0.5f;
    pvars->f74 = 0.5f;
    pvars->f78 = 0.5f;
    pvars->f7C = 1.0f;
    pvars->f80 = 1.5707964f;
    pvars->fA0 = 0.34906584f;
    walker_set_params(moby, 0.0024f, 0.060000002f, 0.0033510325f, 0.12566371f);
    pvars->b58 = 20;
    pvars->b5A = 14;
    if (pvars->h34 == 0) {
      pvars->h34 = 100;
      pvars->f30 = 100.0f;
    }
    pvars->b3E = 1;
    pvars->f40 = 2.0f;
    pvars->b39 = 0;
    *(u16 *)((u8 *)moby + 0x34) |= 0x10;
    pvars->w278 = -1;
    pvars->w240 = 0;
    pvars->w248 = 0;
    pvars->w250 = 0;
    pvars->w254 = 0;
    pvars->w274 = 0;
    pvars->w24C = 0;
    pvars->w264 = 0;
    pvars->w26C = 0;
    pvars->w268 = 0;
    pvars->w27C = 0;
    pvars->q290 = *(Q_003AB928 *)&moby->pos;
    joint_layer_hook(moby, 0, pvars->b2A0);
    moby_set_state(moby, 1, 1);
}
/* localdecomp:end func_L19_003AB928 */
