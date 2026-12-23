#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003C88E0 (src/levels/shared/L01_003C7560.c). */
#include "common.h"

extern s32 D_L01_001DFB40_003C7560;
extern s32 D_L01_001DEC34;
extern f32 D_L01_001DEC28_003C7560;
extern f32 D_L01_001DEC2C_003C7560;
extern f32 D_L01_001DEC24_003C7560;
extern f32 D_L01_001DEC44_003C7560;
extern f32 D_L01_001DEC48_003C7560;
extern f32 D_L01_001DEC40_003C7560;
extern s32 func_L01_003C7000(void *, void *);
extern f32 func_L01_00448890(void *, f32, void *, s32, f32, f32, f32);
extern f32 fe_func_003C41A0(f32 *, void *, f32, f32, f32, f32);
typedef struct { char p0[0xC8]; f32 timer; char p1[0x5F0]; s32 index; char p2[0x10]; s32 a[8]; s32 b[8]; s32 c[4]; s32 d[8]; } ShipDestinationVars;
extern void func_L01_003C6EF0_003C76A0(void *, ShipDestinationVars *);
extern s32 func_L01_003C6860_003C76A0(void *);
extern void func_L01_003C7810_003C76A0(void *, ShipDestinationVars *, s32, s32, s32);
extern void func_L01_004450F0_003C76A0(void *, s32, s32);
extern void func_L01_003C54E8_003C76A0(void *, ShipDestinationVars *);
extern void func_L01_003C57B0_003C76A0(void *, ShipDestinationVars *, s32);
extern void func_L01_003C6E78_003C76A0(void *, ShipDestinationVars *);
extern void func_L01_003C5290_003C76A0(void *, ShipDestinationVars *);
extern f32 D_L01_001DEC80_003C76A0;
#include "vu0.h"
typedef struct { s32 count; s32 pad[3]; vu0_v4 pts[1]; } ShipPath;
extern ShipPath *D_L01_0021F6C0_003C7810[];
extern u8 *D_L01_001E0100_003C7810;
extern f32 D_L01_001DEC70_003C7810;
extern f32 fe_func_0038CF00(void *, void *);
extern void fe_func_0038CF68(void *, void *, f32);
extern f32 fe_func_0038D160(f32, f32);
extern void func_L01_003C5728_003C7810(void *, void *, void *, void *);
extern void func_L01_00477ED0(int, int, float, float, float);
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    s32 count;
    u128_t e[1];
} L_003C7BC0;
extern void fe_func_0038CDF8(u8 *, u128_t *, u128_t *);
extern f32 fe_func_0038CEA8(void *);
extern f32 fe_func_0038CE68(void *, void *);
extern f32 D_L01_001DECC8;
extern f32 D_L01_001DECCC;
extern f32 D_L01_001DECD0;
extern f32 D_L01_001DEC74_003C7D38;
extern f32 D_L01_001DEC7C_003C7D38;
extern f32 D_L01_001DEC80_003C7D38;
extern f32 D_L01_001DEC84_003C7D38;
extern f32 D_L01_001DEC88_003C7D38;
extern f32 D_L01_001DEC90_003C7D38;
extern f32 D_L01_001DEC94_003C7D38;
extern f32 D_L01_001DEC98_003C7D38;
extern f32 D_L01_001DEC9C_003C7D38;
extern f32 D_L01_001DECA0_003C7D38;
extern f32 D_L01_001DECA4_003C7D38;
extern f32 D_L01_001DECA8_003C7D38;
extern f32 D_L01_001DECAC_003C7D38;
extern f32 D_L01_001DECB0_003C7D38;
extern f32 D_L01_001DECB4_003C7D38;
extern f32 D_L01_001DECB8_003C7D38;
extern f32 D_L01_001DECBC_003C7D38;
extern f32 D_L01_001DECC0_003C7D38;
extern s32 D_L01_001DECD4_003C7D38;
extern f32 func_L01_003C7A68_003C7D38(void *, char *, float);
extern f32 func_L01_003C7A98_003C7D38(u8 *, ShipPath *, s32 *, f32, f32);
extern void func_L01_003C7BC0_003C7D38(u8 *, ShipPath *, s32, u8 *, f32);
extern void func_L01_003C7C80_003C7D38(u8 *, void *, vu0_v4, f32 *, f32 *);
extern ShipPath *D_L01_0021F6C0_003C7D38[];
extern u8 *D_L01_001E0100_003C7D38;
extern f32 fe_func_0038CED8(void *);
extern f32 fe_func_0038DAB8(f32, f32);
extern f32 fe_func_0038DBA0(f32, f32);
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003C8400;
typedef struct { f32 x, y; } ShipExhaustUv;
typedef struct { f32 v[3]; } ShipExhaustPos;
typedef struct { u8 pad[8]; u8 b8; } ShipGlowParticle;
typedef struct { u8 pad[0x58]; ShipGlowParticle *tab[6]; } ShipExhaustVars;
extern s32 D_L01_001DEE78;
extern s32 D_L01_001DEE7C;
extern s32 D_L01_001DEE90;
extern s32 D_L01_001DEE5C;
extern s32 D_L01_001DEE60;
extern s32 ship_exhaust_haze_strength;
extern f32 D_L01_001DEE80;
extern s32 ship_exhaust_quad_corners_l01;
extern f32 D_L01_001DEE70;
extern f32 D_L01_001DEE74;
extern s32 D_L01_001DEE64;
extern s32 D_L01_001DEE68;
extern s32 D_L01_001DEF10;
extern s32 D_L01_001DEEA0_003C8400;
extern V4_003C8400 D_L01_002BB450[];
extern s32 D_L01_001E2240_003C8400;
extern ShipExhaustUv D_L01_001E2280_003C8400;
extern s32 D_L01_001E2270_003C8400;
extern V4_003C8400 D_L01_001E29E0_003C8400[];
extern V4_003C8400 D_L01_001E29C0_003C8400[];
extern s32 D_L01_001DFB40_003C8400;
extern void func_003A3EF0(s32, unsigned long);
extern void fe_func_0038C750(void);
extern s32 fe_func_00382468();
extern void func_003888C8(void *, void *, void *);
extern void func_003886E8(f32 *, void *, f32);
extern s32 func_003894A0(s32, s32, f32);
extern void fe_func_0038CC88();
extern long fe_func_00389598(s32);
extern void fe_func_003D3A24();
extern f32 fe_func_0038CF00(void *, void *);
extern void fe_func_00389478();


/* localdecomp:start func_L01_003C7060 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003C88E0;
typedef struct { u8 pad[0x70]; u8 *a[4]; u8 *b[4]; } ShipFlameVars;
extern f32 ship_flight_top_speed_us;
__asm__(".extern D_L01_001DECB4, 4");
extern f32 D_L01_001DEDF0_003C7060;
__asm__(".extern D_L01_001DEDF0_003C7060, 4");
extern f32 ship_flame_view_range_us;
__asm__(".extern D_L01_001DEDF4, 4");
extern f32 ship_flame_thrust_low_us;
__asm__(".extern D_L01_001DEFA8, 4");
extern f32 ship_flame_thrust_high_us;
__asm__(".extern D_L01_001DEFAC, 4");
extern f32 ship_flame_front_length_start_us;
__asm__(".extern D_L01_001DEF80, 4");
extern f32 ship_flame_front_length_end_us;
__asm__(".extern D_L01_001DEF84, 4");
extern f32 ship_flame_front_width_start_us;
__asm__(".extern D_L01_001DEF88, 4");
extern f32 ship_flame_front_width_end_us;
__asm__(".extern D_L01_001DEF8C, 4");
extern f32 ship_flame_rear_length_start_us;
__asm__(".extern D_L01_001DEF98, 4");
extern f32 ship_flame_rear_length_end_us;
__asm__(".extern D_L01_001DEF9C, 4");
extern f32 ship_flame_rear_width_start_us;
__asm__(".extern D_L01_001DEFA0, 4");
extern f32 ship_flame_rear_width_end_us;
__asm__(".extern D_L01_001DEFA4, 4");
extern s32 ship_flame_spin_period_frames_us;
__asm__(".extern D_L01_001DEF74, 4");
extern s32 ship_flame_ring_period_frames_us;
__asm__(".extern D_L01_001DEF78, 4");
extern s32 ship_flame_ring_count_us;
__asm__(".extern D_L01_001DEF7C, 4");
extern s32 ship_flame_colour_start_us;
__asm__(".extern D_L01_001DEF90, 4");
extern s32 ship_flame_colour_end_us;
__asm__(".extern D_L01_001DEF94, 4");
extern s32 ship_flame_texture_l01_us;
__asm__(".extern D_L01_001DEF70, 4");
extern s32 D_L01_001DEDE0_003C7060;
__asm__(".extern D_L01_001DEDE0_003C7060, 4");
extern s32 ship_flame_view_centre;
__asm__(".extern D_L01_001DEDA0, 4");
extern s32 D_L01_001DBCE0_001DBCA0;
__asm__(".extern D_L01_001DBCE0_001DBCA0, 4");
extern s32 D_L01_001DFBC0_003C7060;
extern s32 D_L01_001DBCE0;
__asm__(".extern D_L01_001DBCE0, 16");
extern s32 func_0037E1D8(s32);
extern void func_003888C8(void *, void *, void *);
extern s32 func_003894A0(s32, s32, f32);
extern s32 func_003894E8(f32, void *);
extern void func_003D41E0(void *, s32, s32, s32, s32, f32);
void ship_engine_flames_draw(u8 *cam, u8 *o) {
    V4_003C88E0 q;
    V4_003C88E0 m0[3];
    V4_003C88E0 m30;
    V4_003C88E0 m40[3];
    V4_003C88E0 m70;
    f32 k, ph, t, s, w;
    s32 i, j, n, col, al, lo;
    u8 ob;
    for (i = 0; i < 4; i++) {
        if (((ShipFlameVars *)o)->a[i] != 0) ((ShipFlameVars *)o)->a[i][8] = func_0037E1D8(0xFF);
        if (((ShipFlameVars *)o)->b[i] != 0) ((ShipFlameVars *)o)->b[i][8] = func_0037E1D8(0xFF);
    }
    k = *(f32 *)(o + 0xC8) / (ship_flight_top_speed_us * 0.0166666675f);
    func_003888C8(&q, &D_L01_001DEDE0_003C7060, cam + 0xC0);
    vec_add_ab(&q, &q, cam + 0x10);
    q.w = D_L01_001DEDF0_003C7060;
    if (func_003894E8(ship_flame_view_range_us, &q) != -1) {
        k = (k - ship_flame_thrust_low_us) / (ship_flame_thrust_high_us - ship_flame_thrust_low_us);
        D_L01_001DBCE0_001DBCA0 = D_L01_001DBCE0 | 1;
        if (1.0f < k) k = 1.0f;
        else if (k < 0.1f) k = 0.1f;
        ph = (f32)(D_L01_001DFBC0_003C7060 % ship_flame_spin_period_frames_us) / (f32)ship_flame_spin_period_frames_us;
        func_003A3EF0(8, 0);
        func_003A3EF0(0x47, 0x513F1);
        for (i = 0; i < 4; i++) {
            if (((ShipFlameVars *)o)->a[i] != 0) ((ShipFlameVars *)o)->a[i][8] = func_0037E1D8(0xFF);
            if (((ShipFlameVars *)o)->b[i] != 0) ((ShipFlameVars *)o)->b[i][8] = func_0037E1D8(0xFF);
            m0[0] = *(V4_003C88E0 *)(cam + 0xD0);
            m0[1] = *(V4_003C88E0 *)(cam + 0xE0);
            m0[2] = *(V4_003C88E0 *)(cam + 0xC0);
            func_003888C8(&m30, &((V4_003C88E0 *)&ship_flame_view_centre)[i], cam + 0xC0);
            vec_add_ab(&m30, &m30, cam + 0x10);
            for (j = 0; j < ship_flame_ring_count_us; j++) {
                n = ship_flame_ring_period_frames_us;
                t = (f32)((D_L01_001DFBC0_003C7060 + n / ship_flame_ring_count_us * j) % n) / (f32)n;
                ob = i & 1;
                if (ob) {
                    t += 0.5f;
                    if (1.0f < t) t -= 1.0f;
                }
                t = t * t;
                if (i < 2) {
                    w = (ship_flame_front_length_end_us - ship_flame_front_length_start_us) * t * k + ship_flame_front_length_start_us;
                    s = (ship_flame_front_width_end_us - ship_flame_front_width_start_us) * t + ship_flame_front_width_start_us;
                } else {
                    w = (ship_flame_rear_length_end_us - ship_flame_rear_length_start_us) * t * k + ship_flame_rear_length_start_us;
                    s = (ship_flame_rear_width_end_us - ship_flame_rear_width_start_us) * t + ship_flame_rear_width_start_us;
                }
                col = func_003894A0(ship_flame_colour_start_us, ship_flame_colour_end_us, t);
                lo = col & 0xFFFFFF;
                al = (s32)((f32)((u32)(col & 0xFF000000) >> 24) * k);
                col = lo | (al << 24);
                func_003886E8(&m40[0], &m0[0], s);
                func_003886E8(&m40[1], &m0[1], s);
                func_003886E8(&m40[2], &m0[2], w);
                vec_sub_ab(&m70, &m30, &m40[2]);
                func_003D41E0(m40, ship_flame_texture_l01_us, col, 4, 1, ph + t + (f32)(i & 1) * 0.5f);
            }
        }
    }
}
/* localdecomp:end func_L01_003C7060 */
