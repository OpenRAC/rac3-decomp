/* func_L01_0038EB80 (w12g, 2026-12-02). Honest best: 492 diff (level 01; same at 02/17/36), one nudge loop.
 * Counterpart: rac2 src/pal/levels/shared/L05_003D5D90-g8.c (DrawAnimatedMeshAndGlowEffect_pal) is this function's
 * ancestor (same 0.0001f/8.0f uv scroll, i % 5 == 0 && i > 5 nudge, 0x53001/0x5360B GS writes, 0x7F204080 quad).
 * rac3 dropped its group timer test, the alpha fade and the per-quad draw; rac2's `inactive` flag explains
 * retail's two nudge loops (plain / * 0.25f) behind `bnez` on a register that is always 0.
 * Taken from rac2 here: rotation copy before the two angle calls (retail loads 0xF4/0xF8), the Quad layout
 * {f32 v[4][4]; u32 color[4]; f32 uv[4][2]; unsigned long gs[4]} (gives retail's separate sp+0x54 uv pointer),
 * the flash-quad store order (color, uv, v[][2], v[][1], v[][0]: phase-2 stores now match), phase 3 as two ifs.
 * D_L01_0029EE60 typed vu0_v4[][4] with .x/.y/.z as the file's later decl (-25 rows).
 * Flag findings: gcse's last cprop folds any flag that is 0 on every path (checked: -fno-gcse keeps both loops
 * with `s32 f = 0;` + `if (f == 0)`). A flag left uninitialised at entry and set to 0 at the end of the strand
 * loop keeps both loops and gives retail's bnez, but the flag gets $s1 instead of being rematerialised
 * (retail: move $a3,$zero just before bnez = pseudo with REG_EQUIV 0 and no hard reg). That form is a dead
 * flag (steering), so it is reported separately: the flag form is final_flag.c (same dir), 457.
 * Still differs: nudge loops hoist 0x2240 and (s*0x890 + D_L01_00291750) where retail keeps both in the loop
 * and adds the base last ((i*16 + (idx*0x2240 + s*0x890)) + base); loop.c moves life-1 invariants only while
 * the loop has <= ~43 insns, so retail's loops were larger at loop time. Spill-slot order of the hoisted stack
 * addresses (retail: 0x104 matrix, 0x108 s+1, 0x10C angles, 0x110 tmp, 0x114-0x11C v[1..3], 0x120/0x124 uv).
 * Tried without gain: pt computed after the call (closer i*16 reuse, 480-502), asm "m" on the array element
 * (base last but i*16+s*0x890 becomes a giv), pointer-arith/2-D/f32[..][4] decls of D_L01_00291750, an inline
 * helper with param copies (stops 0x2240 hoist, base still hoisted), rac2 `+=` uv scroll and [q][k][0] index
 * decl (worse), rac2 blend |= form and colour chain (no change). */
#include "common.h"

/* localdecomp:start func_L01_0038EB80 */
#include "vu0.h"
typedef struct { f32 v[4][4]; u32 color[4]; f32 uv[4][2]; unsigned long gs[4]; } Packet_0038EB80;
typedef struct { u8 pad0[0x140]; f32 pos[4]; } Camera_0038EB80;
typedef struct { s32 index; f32 scale; s32 pad8; s32 stamp; } Vars_0038EB80;
typedef struct { f32 f[4]; } __attribute__((aligned(16))) Vec_0038EB80;
extern Camera_0038EB80 D_L01_001E2880;
extern s32 D_001DFB40;
extern s32 D_001DDFC8_sda, D_001DDFCC_sda, D_001DDFD0_sda, D_001DDFD4_sda;
extern f32 D_001DDFD8_sda, D_001DDFDC_sda;
__asm__(".extern D_001DDFC8_sda, 4");
__asm__(".extern D_001DDFCC_sda, 4");
__asm__(".extern D_001DDFD0_sda, 4");
__asm__(".extern D_001DDFD4_sda, 4");
__asm__(".extern D_001DDFD8_sda, 4");
__asm__(".extern D_001DDFDC_sda, 4");
extern f32 D_L01_002B62E0[][4];
extern vu0_v4 D_L01_002B4990[];
extern s16 D_L01_002B5220[][12];
extern f32 D_L01_002B5E20[][2];
extern s32 D_L01_001E1FF8[];
extern vu0_v4 D_L01_0029EE60[][4];
extern s32 D_L01_0029ED60[][4];
extern vu0_q D_L01_00291750[][4][137];
extern f32 D_L01_0029C290[][4][137];
extern f32 D_L01_001E1F50[] __attribute__((section(".sdata")));
extern s32 D_L01_001E1F68[] __attribute__((section(".sdata")));
extern s32 D_L01_001E1FE0[] __attribute__((section(".sdata")));
extern s32 D_L01_001E1F98[] __attribute__((section(".sdata")));
void func_L01_0038EB80(u8 *obj) {
    extern unsigned long func_00389598(s32);
    extern void func_003A9440(s32, unsigned long);
    extern f32 func_0038D160(f32, f32);
    extern f32 func_0038CF38(f32 *, f32 *);
    extern void func_0038D328(f32 *, f32 *);
    extern void func_0038CE20(f32 *, f32 *, f32);
    extern void func_003D2DA0(void *, void *, s32);
    extern s32 func_0038CAD0(void *);
    extern void func_003C2880(u8 *);
    Packet_0038EB80 packet;
    f32 matrix[16];
    Vec_0038EB80 angles;
    Vec_0038EB80 tmp;
    vu0_v4 sum;
    u32 color;
    Vars_0038EB80 *v = *(Vars_0038EB80 **)(obj + 0x68);
    s32 s, i, q, k;
    packet.gs[1] = func_00389598(0x39);
    packet.gs[2] = 0xFF9000000260UL;
    packet.gs[0] = 0;
    func_003A9440(0x47, 0x53001);
    angles.f[0] = *(f32 *)(obj + 0xF0);
    angles.f[1] = *(f32 *)(obj + 0xF4);
    angles.f[2] = *(f32 *)(obj + 0xF8);
    angles.f[3] = 0.0f;
    angles.f[2] = func_0038D160(D_L01_001E2880.pos[0] - *(f32 *)(obj + 0x10), D_L01_001E2880.pos[1] - *(f32 *)(obj + 0x14));
    angles.f[1] = -func_0038D160(func_0038CF38((f32 *)(obj + 0x10), D_L01_001E2880.pos), D_L01_001E2880.pos[2] - *(f32 *)(obj + 0x18));
    /* phase 1: per strand, retail rebuilds the camera matrix, nudges every 5th
     * point of the strand's trail (i = 10..40) and walks the 42 quads writing
     * the scrolling u coordinate back to the table; the packet it fills here is
     * overwritten before the only draw in phase 2. */
    for (s = 0; s < 4; s++) {
        func_0038D328(matrix, angles.f);
        matrix[12] = D_L01_0029EE60[v->index][s].x;
        matrix[13] = D_L01_0029EE60[v->index][s].y;
        matrix[15] = 1.0f;
        matrix[14] = D_L01_0029EE60[v->index][s].z;
        packet.gs[3] = (unsigned long)D_001DDFC8_sda | ((unsigned long)D_001DDFCC_sda << 2) |
            ((unsigned long)D_001DDFD0_sda << 4) | ((unsigned long)D_001DDFD4_sda << 6) | 0x8000000000UL;
        color = (D_L01_0029ED60[v->index][s] << 24) | 0x808080;
        packet.color[0] = color;
        packet.color[3] = color;
        packet.color[2] = color;
        packet.color[1] = color;
        for (i = 0; i < 45; i++) {
            if (i % 5 == 0 && i >= 6) {
                vu0_v4 *pt = (vu0_v4 *)&D_L01_00291750[v->index][s][i];
                vu0_q qa, qb;
                func_0038CE20(tmp.f, D_L01_002B62E0[i], D_L01_0029C290[v->index][s][i]);
                __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(tmp));
                __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*pt));
                __asm__("vadd.xyz %0, %0, %1" : "+j"(qa) : "j"(qb));
                __asm__("sqc2 %1, %0" : "=m"(*pt) : "j"(qa));
                __asm__("sqc2 %1, %0" : "=m"(sum) : "j"(qa));
            }
        }
        for (q = 0; q < 42; q++) {
            for (k = 0; k < 4; k++) {
                s32 vi = D_L01_002B5220[q][k * 3];
                s32 ui = D_L01_002B5220[q][k * 3 + 1];
                vu0_v4 *pt = (vu0_v4 *)&D_L01_00291750[v->index][s][vi];
                f32 u, nu;
                vec_add_ab(&tmp, &D_L01_002B4990[vi], pt);
                func_0038CE20(packet.v[k], tmp.f, D_001DDFD8_sda * v->scale);
                u = D_L01_002B5E20[ui][0];
                packet.uv[k][0] = u;
                packet.uv[k][1] = D_L01_002B5E20[ui][1];
                nu = u + 0.0001f;
                D_L01_002B5E20[ui][0] = nu;
                if (8.0f < nu) D_L01_002B5E20[ui][0] = nu - 8.0f;
            }
        }
    }
    /* phase 2: the one billboard quad at the object */
    packet.gs[1] = func_00389598(0x39);
    packet.gs[2] = 0xFF9000000260UL;
    packet.gs[0] = 0;
    packet.gs[3] = (unsigned long)D_001DDFC8_sda | ((unsigned long)D_001DDFCC_sda << 2) |
        ((unsigned long)D_001DDFD0_sda << 4) | ((unsigned long)D_001DDFD4_sda << 6) |
        ((unsigned long)D_L01_001E1F68[v->index] << 32);
    packet.color[0] = packet.color[1] = packet.color[2] = packet.color[3] = 0x7F204080;
    packet.uv[0][0] = 0; packet.uv[0][1] = 0; packet.uv[1][0] = 1; packet.uv[1][1] = 0;
    packet.uv[2][0] = 0; packet.uv[2][1] = 1; packet.uv[3][0] = 1; packet.uv[3][1] = 1;
    packet.v[0][2] = -2; packet.v[1][2] = 2; packet.v[2][2] = -2; packet.v[3][2] = 2;
    packet.v[0][1] = -2; packet.v[1][1] = -2; packet.v[2][1] = 2; packet.v[3][1] = 2;
    packet.v[0][0] = 0; packet.v[1][0] = 0; packet.v[2][0] = 0; packet.v[3][0] = 0;
    func_0038D328(matrix, angles.f);
    func_0038CE20(packet.v[0], packet.v[0], D_L01_001E1F50[v->index] * v->scale);
    func_0038CE20(packet.v[1], packet.v[1], D_L01_001E1F50[v->index] * v->scale);
    func_0038CE20(packet.v[2], packet.v[2], D_L01_001E1F50[v->index] * v->scale);
    func_0038CE20(packet.v[3], packet.v[3], D_L01_001E1F50[v->index] * v->scale);
    matrix[12] = *(f32 *)(obj + 0x10);
    matrix[13] = *(f32 *)(obj + 0x14);
    matrix[14] = *(f32 *)(obj + 0x18);
    matrix[15] = 1.0f;
    func_003D2DA0(&packet, matrix, 0);
    /* phase 3: grow/fade once per frame stamp, destroy when faded out */
    if (v->stamp != D_001DFB40) {
        D_L01_001E1F50[v->index] += 0.4f;
        D_L01_001E1F68[v->index] -= 5;
        if (D_L01_001E1F68[v->index] < 0) D_L01_001E1F68[v->index] = 0;
    }
    if (v->stamp != D_001DFB40 && func_0038CAD0(&D_L01_001E1FE0[v->index])) {
        D_L01_001E1F98[v->index] -= 8;
        if (D_L01_001E1F98[v->index] < 0) {
            D_L01_001E1F98[v->index] = 0;
            D_L01_001E1FF8[v->index] = 0;
            D_001DDFDC_sda -= 1.0f;
            func_003C2880(obj);
            return;
        }
    }
    func_003A9440(0x47, 0x5360B);
    v->stamp = D_001DFB40;
}
/* localdecomp:end func_L01_0038EB80 */
