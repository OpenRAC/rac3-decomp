#include "common.h"

/* declared by functions of L03_0032EDE0.c, which this file was cut from */
extern u8 *D_L03_001DF99C;

/* localdecomp:start func_L03_0032F038 */
#include "vu0.h"
typedef struct {
    s32 pair[4][2];
    s32 ids[4];
    s32 snd30[4][2];
    s32 snd50[4];
    u8 pad60[0x80 - 0x60];
    f32 a80[5];
    f32 a94[5];
    u8 padA8[0xF6 - 0xA8];
    u8 bF6;
    u8 bF7;
    f32 fF8;
} S_0032F038;
typedef struct { u8 pad0[0x10]; vu0_v4 pos; u8 pad20[0x48]; S_0032F038 *p68; } A_0032F038;
extern u8 *D_L03_001DF99C;
__asm__(".extern D_L03_001DF99C, 16");
extern void func_L01_00404808(void *, void *);
extern void func_L03_00330A58(void *);
extern void func_L03_00330EC8(void *);
extern void func_003C41A0(f32 *, void *, f32, f32, f32, f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038D098(f32);
extern f32 func_0038DAB8(f32, f32);
extern s32 func_L01_004AAC98(s32, s32, u8 *, s32);
extern void func_003A4F28(s32);

/* Animates the arena sections towards the open mask: four sliding door pairs and a ring of four
   pieces, with their sounds. When sections have just opened it first plays the opening effect.
   Returns 1 while anything is still moving. */
s32 func_L03_0032F038(void *console_arg) {
    A_0032F038 *console = console_arg;
    S_0032F038 *pvars = console->p68;
    s32 moving = 0;
    int i;
    vu0_v4 offset;
    vu0_v4 side;
    vu0_v4 centre;
    if (pvars->bF7 != 0 && pvars->fF8 < 2.0f) {
        pvars->fF8 = pvars->fF8 + 0.036000002f;
        moving = 1;
        func_L01_00404808(func_L03_00330A58, console);
        func_L03_00330EC8(console);
        if (pvars->fF8 < 1.0f) return 1;
    }
    for (i = 0; i < 5; i++) {
        f32 target_open = 0.0f;
        if ((pvars->bF6 >> i) & 1) target_open = 1.0f;
        if (__builtin_fabsf(target_open - pvars->a80[i]) > 1e-05f) {
            if (i == 4) {
                f32 ang;
                f32 r, z;
                int j;
                func_003C41A0(&pvars->a80[4], &pvars->a94[4], target_open, 0.0072000003f, 0.0072000003f, 0.006f);
                ang = 0.7853982f;
                r = pvars->a80[4] * 10.5f;
                z = pvars->a80[4] * -0.1f;
                for (j = 0; j < 4; j++) {
                    u8 *m = D_L03_001DF99C + (pvars->ids[j] << 8);
                    *(vu0_q *)&side = 0;
                    side.x = r * func_0038D0B0(ang);
                    side.y = r * func_0038D098(ang);
                    side.z = z;
                    offset = side;
                    vec_add_ab(m + 0x10, &console->pos, &offset);
                    ang = func_0038DAB8(ang, 1.5707964f);
                    if (pvars->snd50[j] == -1) pvars->snd50[j] = func_L01_004AAC98(0, 4, m, 0x1936);
                }
            } else {
                f32 k;
                u8 *e0, *e1;
                func_003C41A0(&pvars->a80[i], &pvars->a94[i], target_open, 0.014400001f, 0.014400001f, 0.012f);
                e0 = D_L03_001DF99C + (pvars->pair[i][0] << 8);
                e1 = D_L03_001DF99C + (pvars->pair[i][1] << 8);
                k = pvars->a80[i] * 1.7f;
                *(vu0_q *)&offset = 0;
                *(vu0_q *)&side = 0;
                {
                    f32 *p = &(&offset.x)[i % 2];
                    f32 r = *p + ((i < 2) ? 16.65f : -16.65f);
                    *p = r;
                }
                {
                    int j = 1 - i % 2;
                    f32 *q = &(&side.x)[j];
                    f32 t = *q;
                    if ((u32)(i - 1) >= 2) t -= k; else t += k;
                    *q = t;
                }
                vec_add_ba(&centre, &console->pos, &offset);
                centre.z += -0.3f;
                vec_sub_ba(e0 + 0x10, &centre, &side);
                vec_add_ab(e1 + 0x10, &centre, &side);
                if (pvars->snd30[i][0] == -1) pvars->snd30[i][0] = func_L01_004AAC98(1, 4, e1, 0x1936);
                if (pvars->snd30[i][1] == -1) pvars->snd30[i][1] = func_L01_004AAC98(1, 4, e0, 0x1936);
            }
            moving = 1;
        } else if (i == 4) {
            if (pvars->snd50[0] != -1) {
                int j;
                for (j = 0; j < 4; j++) {
                    func_003A4F28(pvars->snd50[j]);
                    pvars->snd50[j] = -1;
                }
            }
        } else if (pvars->snd30[i][0] != -1) {
            int j;
            for (j = 0; j < 2; j++) {
                func_003A4F28(pvars->snd30[i][j]);
                pvars->snd30[i][j] = -1;
            }
        }
    }
    return moving;
}
/* localdecomp:end func_L03_0032F038 */
