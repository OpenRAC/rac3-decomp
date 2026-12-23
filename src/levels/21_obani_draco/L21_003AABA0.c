#include "common.h"

/* declared by functions of L21_003AA740.c, which this file was cut from */
extern void func_L21_003AABA0(void *);

/* localdecomp:start func_L21_003AABA0 */
#include "vu0.h"
typedef struct {
    vu0_v4 v[4];
    u32 col[4];
    f32 uv[4][2];
    unsigned long u70;
    unsigned long u78;
    unsigned long u80;
    unsigned long gif;
} Q_003AABA0;

typedef struct {
    s32 pad0;
    f32 sweep;
    f32 sweep_speed;
    s32 padC;
    s32 texture_id;
    f32 v_start;
    f32 v_end;
} P_003AABA0;

typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 pad20[0x68 - 0x20];
    P_003AABA0 *pvars;
    u8 pad6C[0xAA - 0x6C];
    s16 moby_class;
    u8 padAC[0xF4 - 0xAC];
    f32 rot_y;
    f32 rot_z;
} M_003AABA0;

extern vu0_v4 D_L21_001DE140[] __attribute__((section(".sdata")));
__asm__(".extern D_L21_001DE140, 4");
extern vu0_v4 D_L21_001D9B80 __attribute__((section(".sdata")));
extern vu0_v4 D_L21_001D9BA0 __attribute__((section(".sdata")));
extern long func_00389598(s32);
extern f32 func_0038DAB8(f32, f32);
extern void func_0038D890(void *, void *, void *, f32);
extern void func_0038CE20(void *, void *, f32);
extern void func_003D2DA0(void *, s32, s32);

/* Draws the screen as up to three stacked quads: a band 0.1 tall with its own tint sweeps up the
   1.4 unit tall picture, with the normal picture below and above it. Then advances the sweep
   position by its speed, wrapping at 1. The moby class (0x1BCC to 0x1BCE) sets the size. */
void func_L21_003AABA0(void *moby_ptr)
{
    M_003AABA0 *moby = moby_ptr;
    P_003AABA0 *pvars = moby->pvars;
    Q_003AABA0 quad;
    vu0_v4 t;
    vu0_v4 w;
    s32 visible_parts;
    s32 skip;
    s32 i;
    f32 band_height;

    visible_parts = 0;
    band_height = (1.0f - pvars->sweep) * 1.4f;
    if (0.0f < band_height - 0.05f) {
        visible_parts = 4;
    }
    if (0.0f < band_height + 0.05f && band_height - 0.05f < 1.4f) {
        visible_parts |= 2;
    }
    if (band_height + 0.05f < 1.4f) {
        visible_parts |= 1;
    }
    for (i = 0; i < 3; i++) {
        switch (1 << i) {
        case 1: {
            s32 j;

            skip = (visible_parts & 1) == 0;
            if (skip) {
                break;
            }
            quad.u78 = func_00389598(pvars->texture_id);
            quad.u80 = 0xFF9000000260L;
            quad.u70 = 0;
            quad.gif = (0x8000L << 25) | 0x48;
            quad.col[3] = 0x82303030;
            quad.col[2] = 0x82303030;
            quad.col[1] = 0x82303030;
            quad.col[0] = 0x82303030;
            quad.uv[0][0] = 0.0f;
            quad.uv[1][0] = 1.0f;
            quad.uv[2][0] = 0.0f;
            quad.uv[3][0] = 1.0f;
            for (j = 0; j < 4; j++) {
                if (j < 2) {
                    quad.uv[j][1] = pvars->v_start;
                    func_0038D890(&t, &D_L21_001DE140[j], &D_L21_001D9B80, func_0038DAB8(moby->rot_y, 0.0f));
                } else {
                    w = D_L21_001DE140[j];
                    w.z = band_height + 0.05f - 0.7f;
                    quad.uv[j][1] = (1.0f - (band_height + 0.05f) / 1.4f) * pvars->v_end;
                    func_0038D890(&t, &w, &D_L21_001D9B80, func_0038DAB8(moby->rot_y, 0.0f));
                }
                func_0038D890(&t, &t, &D_L21_001D9BA0, func_0038DAB8(moby->rot_z, 1.5707964f));
                switch (moby->moby_class) {
                case 0x1BCC:
                    func_0038CE20(&t, &t, 1.0f);
                    break;
                case 0x1BCD:
                    func_0038CE20(&t, &t, 1.4f);
                    break;
                case 0x1BCE:
                    func_0038CE20(&t, &t, 1.7f);
                    break;
                }
                vec_add_ba(&quad.v[j], &moby->pos, &t);
            }
            func_003D2DA0(&quad, 0, 0);
            break;
        }
        case 2: {
            s32 j;
            f32 y;

            if (!(visible_parts & 2)) {
                break;
            }
            quad.u78 = func_00389598(pvars->texture_id);
            quad.u80 = 0xFF9000000260L;
            quad.u70 = 0;
            quad.gif = (0x8000L << 25) | 0x48;
            quad.col[3] = 0x7F1F1F1F;
            quad.col[2] = 0x7F1F1F1F;
            quad.col[1] = 0x7F1F1F1F;
            quad.col[0] = 0x7F1F1F1F;
            quad.uv[0][0] = 0.05f;
            quad.uv[1][0] = 0.95f;
            quad.uv[2][0] = 0.05f;
            quad.uv[3][0] = 0.95f;
            for (j = 0; j < 4; j++) {
                if (j < 2) {
                    y = band_height + 0.05f;
                    w = D_L21_001DE140[j];
                    if (1.4f < y) {
                        w.z = 0.7f;
                    } else {
                        w.z = y - 0.7f;
                    }
                    quad.uv[j][1] = (1.0f - y / 1.4f) * (pvars->v_end + 0.05f);
                    func_0038D890(&t, &w, &D_L21_001D9B80, func_0038DAB8(moby->rot_y, 0.0f));
                } else {
                    y = band_height - 0.05f;
                    w = D_L21_001DE140[j];
                    if (y < 0.0f) {
                        w.z = -0.7f;
                    } else {
                        w.z = y - 0.7f;
                    }
                    quad.uv[j][1] = (1.0f - y / 1.4f) * (pvars->v_end - 0.05f);
                    func_0038D890(&t, &w, &D_L21_001D9B80, func_0038DAB8(moby->rot_y, 0.0f));
                }
                func_0038D890(&t, &t, &D_L21_001D9BA0, func_0038DAB8(moby->rot_z, 1.5707964f));
                switch (moby->moby_class) {
                case 0x1BCC:
                    func_0038CE20(&t, &t, 1.0f);
                    break;
                case 0x1BCD:
                    func_0038CE20(&t, &t, 1.4f);
                    break;
                case 0x1BCE:
                    func_0038CE20(&t, &t, 1.7f);
                    break;
                }
                vec_add_ba(&quad.v[j], &moby->pos, &t);
            }
            func_003D2DA0(&quad, 0, 0);
            break;
        }
        case 4: {
            s32 j;

            if (!(visible_parts & 4)) {
                break;
            }
            quad.u78 = func_00389598(pvars->texture_id);
            quad.u80 = 0xFF9000000260L;
            quad.u70 = 0;
            quad.gif = (0x8000L << 25) | 0x48;
            quad.col[3] = 0x82303030;
            quad.col[2] = 0x82303030;
            quad.col[1] = 0x82303030;
            quad.col[0] = 0x82303030;
            quad.uv[0][0] = 0.0f;
            quad.uv[1][0] = 1.0f;
            quad.uv[2][0] = 0.0f;
            quad.uv[3][0] = 1.0f;
            for (j = 0; j < 4; j++) {
                if (j < 2) {
                    w = D_L21_001DE140[j];
                    w.z = band_height - 0.05f - 0.7f;
                    quad.uv[j][1] = (1.0f - (band_height - 0.05f) / 1.4f) * pvars->v_end;
                    func_0038D890(&t, &w, &D_L21_001D9B80, func_0038DAB8(moby->rot_y, 0.0f));
                } else {
                    quad.uv[j][1] = pvars->v_end;
                    func_0038D890(&t, &D_L21_001DE140[j], &D_L21_001D9B80, func_0038DAB8(moby->rot_y, 0.0f));
                }
                func_0038D890(&t, &t, &D_L21_001D9BA0, func_0038DAB8(moby->rot_z, 1.5707964f));
                switch (moby->moby_class) {
                case 0x1BCC:
                    func_0038CE20(&t, &t, 1.0f);
                    break;
                case 0x1BCD:
                    func_0038CE20(&t, &t, 1.4f);
                    break;
                case 0x1BCE:
                    func_0038CE20(&t, &t, 1.7f);
                    break;
                }
                vec_add_ba(&quad.v[j], &moby->pos, &t);
            }
            func_003D2DA0(&quad, 0, 0);
            break;
        }
        }
    }
    pvars->sweep += pvars->sweep_speed;
    if (1.0f < pvars->sweep) {
        pvars->sweep -= 1.0f;
    }
}
/* localdecomp:end func_L21_003AABA0 */
