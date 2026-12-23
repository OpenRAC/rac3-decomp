#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} G391938A;
typedef struct {
    u8 pad0[336];
    s16 unk150;
    s16 unk152;
} G391938B;
typedef struct {
    u8 pad0[36];
    s32 unk24;
} V391938;
typedef struct {
    u8 pad0[104];
    V391938 *pVars;
} M391938;
typedef int s128 __attribute__((mode(TI)));
typedef union {
    s128 q;
    f32 f[4];
} V_003919E0;
typedef struct { u8 pad0[48]; s32 id; u8 pad1[28]; } Ent_00312A80;
typedef struct {
    u8 pad0[52];
    f32 f34;
    u8 pad38[72 - 56];
    f32 f48;
    u8 pad4C[96 - 76];
    s32 w60;
    u8 pad64[104 - 100];
    s32 w68;
    u8 pad6C[112 - 108];
    s32 w70;
    u8 pad74[124 - 116];
    s32 w7C;
} S_393258;

/* func_L01_0038EB80: glow-strand draw, after rac2's DrawAnimatedMeshAndGlowEffect_pal
 * (src/pal/levels/shared/L05_003D5D90-g8.c): one vertex counter for both loops, matrix then colour then
 * blend, the s16 [][4][3] corner table and the block-declared strand counter `s`.
 * - `inactive` has one set (`= 0`, at the end of the strand loop) and is read uninitialised on the first
 *   strand: retail's flag is a REG_EQUIV-0 pseudo with no hard reg (reload's `daddu $a3,$0,$0` before bnez).
 *   Every initialised spelling is folded by cse1 or by gcse's last cprop. rac2 precedent for reading an
 *   uninitialised scalar local: func_003116E8 (src/game/0030F7B0.c, `member` on the group==255 path).
 * - The trail address is built as a byte offset in the helper call so 0x2240 stays inside the 0.25 loop
 *   (loop.c lowers its hoist threshold by 3 per move).
 * - Spill slots of gcse's PRE'd stack addresses follow its hash order, so the table size (half the insn
 *   count) must be one of retail's; the two trail stores share one asm block for that count. */
/* localdecomp:start func_L01_0038EB80 */
#include "vu0.h"
typedef struct { f32 v[4][4]; u32 color[4]; f32 uv[4][2]; unsigned long gs[4]; } Packet_0038EB80;
typedef struct { u8 pad0[0x140]; f32 pos[4]; } Camera_0038EB80;
typedef struct { s32 index; f32 scale; s32 pad8; s32 stamp; } Vars_0038EB80;
typedef struct { f32 f[4]; } __attribute__((aligned(16))) Vec_0038EB80;
extern Camera_0038EB80 D_L01_001E2880;
extern s32 D_L01_001DFB40;
extern s32 D_L01_001DDFC8_sda, D_L01_001DDFCC_sda, D_L01_001DDFD0_sda, D_L01_001DDFD4_sda;
extern f32 D_L01_001DDFD8_sda, D_L01_001DDFDC_sda;
__asm__(".extern D_L01_001DDFC8_sda, 4");
__asm__(".extern D_L01_001DDFCC_sda, 4");
__asm__(".extern D_L01_001DDFD0_sda, 4");
__asm__(".extern D_L01_001DDFD4_sda, 4");
__asm__(".extern D_L01_001DDFD8_sda, 4");
__asm__(".extern D_L01_001DDFDC_sda, 4");
extern f32 D_L01_002B62E0[][4];
extern vu0_v4 D_L01_002B4990[];
extern s16 D_L01_002B5220[][4][3];
extern f32 D_L01_002B5E20[][2];
extern s32 D_L01_001E1FF8[] __attribute__((section(".sdata")));
extern vu0_v4 D_L01_0029EE60[][4];
extern s32 D_L01_0029ED60[][4];
extern vu0_q D_L01_00291750[][4][137];
extern f32 D_L01_0029C290[][4][137];
extern f32 D_L01_001E1F50[] __attribute__((section(".sdata")));
extern s32 D_L01_001E1F68[] __attribute__((section(".sdata")));
extern s32 D_L01_001E1FE0[] __attribute__((section(".sdata")));
extern s32 D_L01_001E1F98[] __attribute__((section(".sdata")));
static inline void nudge_0038EB80(vu0_q *pt, Vec_0038EB80 *t, vu0_v4 *sum) {
    vu0_q qa, qb;
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*t));
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*pt));
    __asm__("vadd.xyz %0, %0, %1" : "+j"(qa) : "j"(qb));
    __asm__("sqc2 %2, %0\n\tsqc2 %2, %1" : "=m"(*pt), "=m"(*sum) : "j"(qa));
}
void func_L01_0038EB80(u8 *moby) {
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
    Vars_0038EB80 *vars = *(Vars_0038EB80 **)(moby + 0x68);
    s32 i, k;
    s32 inactive; /* read before its first set, as rac2 func_003116E8 (src/game/0030F7B0.c) passes `member` */
    packet.gs[1] = func_00389598(0x39);
    packet.gs[2] = 0xFF9000000260UL;
    packet.gs[0] = 0;
    func_003A9440(0x47, 0x53001);
    angles.f[0] = *(f32 *)(moby + 0xF0);
    angles.f[1] = *(f32 *)(moby + 0xF4);
    angles.f[2] = *(f32 *)(moby + 0xF8);
    angles.f[3] = 0.0f;
    angles.f[2] = func_0038D160(D_L01_001E2880.pos[0] - *(f32 *)(moby + 0x10), D_L01_001E2880.pos[1] - *(f32 *)(moby + 0x14));
    angles.f[1] = -func_0038D160(func_0038CF38((f32 *)(moby + 0x10), D_L01_001E2880.pos), D_L01_001E2880.pos[2] - *(f32 *)(moby + 0x18));
    /* phase 1: per strand, retail rebuilds the camera matrix, nudges every 5th
     * point of the strand's trail (i = 10..40) and walks the 42 quads writing
     * the scrolling u coordinate back to the table; the packet it fills here is
     * overwritten before the only draw in phase 2. */
    {
        s32 s;
    for (s = 0; s < 4; s++) {
        func_0038D328(matrix, angles.f);
        matrix[12] = D_L01_0029EE60[vars->index][s].x;
        matrix[13] = D_L01_0029EE60[vars->index][s].y;
        matrix[14] = D_L01_0029EE60[vars->index][s].z;
        matrix[15] = 1.0f;
        color = (D_L01_0029ED60[vars->index][s] << 24) | 0x808080;
        packet.color[0] = packet.color[1] = packet.color[2] = packet.color[3] = color;
        packet.gs[3] = (unsigned long)D_L01_001DDFC8_sda | ((unsigned long)D_L01_001DDFCC_sda << 2) |
            ((unsigned long)D_L01_001DDFD0_sda << 4) | ((unsigned long)D_L01_001DDFD4_sda << 6) | 0x8000000000UL;
        if (inactive == 0) {
        for (i = 0; i < 45; i++) {
            if (i % 5 == 0 && i >= 6) {
                vu0_v4 *pt;
                vu0_q qa, qb;
                func_0038CE20(tmp.f, D_L01_002B62E0[i], D_L01_0029C290[vars->index][s][i]);
                nudge_0038EB80((vu0_q *)((u8 *)D_L01_00291750 + (i * 16 + (vars->index * 0x2240 + s * 0x890))), &tmp, &sum);
            }
        }
        } else {
        for (i = 0; i < 45; i++) {
            if (i % 5 == 0 && i >= 6) {
                vu0_v4 *pt;
                vu0_q qa, qb;
                func_0038CE20(tmp.f, D_L01_002B62E0[i], D_L01_0029C290[vars->index][s][i] * 0.25f);
                nudge_0038EB80((vu0_q *)((u8 *)D_L01_00291750 + (i * 16 + (vars->index * 0x2240 + s * 0x890))), &tmp, &sum);
            }
        }
        }
        inactive = 0;
        for (i = 0; i < 42; i++) {
            for (k = 0; k < 4; k++) {
                s32 vi = D_L01_002B5220[i][k][0];
                s32 ui = D_L01_002B5220[i][k][1];
                vu0_v4 *pt = (vu0_v4 *)((u8 *)D_L01_00291750 + (vi * 16 + (vars->index * 0x2240 + s * 0x890)));
                f32 u, nu;
                vec_add_ab(&tmp, &D_L01_002B4990[vi], pt);
                func_0038CE20(packet.v[k], tmp.f, D_L01_001DDFD8_sda * vars->scale);
                u = D_L01_002B5E20[ui][0];
                packet.uv[k][0] = u;
                packet.uv[k][1] = D_L01_002B5E20[ui][1];
                nu = u + 0.0001f;
                D_L01_002B5E20[ui][0] = nu;
                if (8.0f < nu) D_L01_002B5E20[ui][0] = nu - 8.0f;
            }
        }
    }
    }
    /* phase 2: the one billboard quad at the object */
    packet.gs[1] = func_00389598(0x39);
    packet.gs[2] = 0xFF9000000260UL;
    packet.gs[0] = 0;
    packet.gs[3] = (unsigned long)D_L01_001DDFC8_sda | ((unsigned long)D_L01_001DDFCC_sda << 2) |
        ((unsigned long)D_L01_001DDFD0_sda << 4) | ((unsigned long)D_L01_001DDFD4_sda << 6) |
        ((unsigned long)D_L01_001E1F68[vars->index] << 32);
    packet.color[0] = packet.color[1] = packet.color[2] = packet.color[3] = 0x7F204080;
    packet.uv[0][0] = 0; packet.uv[0][1] = 0; packet.uv[1][0] = 1; packet.uv[1][1] = 0;
    packet.uv[2][0] = 0; packet.uv[2][1] = 1; packet.uv[3][0] = 1; packet.uv[3][1] = 1;
    packet.v[0][2] = -2; packet.v[1][2] = 2; packet.v[2][2] = -2; packet.v[3][2] = 2;
    packet.v[0][1] = -2; packet.v[1][1] = -2; packet.v[2][1] = 2; packet.v[3][1] = 2;
    packet.v[0][0] = 0; packet.v[1][0] = 0; packet.v[2][0] = 0; packet.v[3][0] = 0;
    func_0038D328(matrix, angles.f);
    func_0038CE20(packet.v[0], packet.v[0], D_L01_001E1F50[vars->index] * vars->scale);
    func_0038CE20(packet.v[1], packet.v[1], D_L01_001E1F50[vars->index] * vars->scale);
    func_0038CE20(packet.v[2], packet.v[2], D_L01_001E1F50[vars->index] * vars->scale);
    func_0038CE20(packet.v[3], packet.v[3], D_L01_001E1F50[vars->index] * vars->scale);
    matrix[12] = *(f32 *)(moby + 0x10);
    matrix[13] = *(f32 *)(moby + 0x14);
    matrix[14] = *(f32 *)(moby + 0x18);
    matrix[15] = 1.0f;
    func_003D2DA0(&packet, matrix, 0);
    /* phase 3: grow/fade once per frame stamp, destroy when faded out */
    if (vars->stamp != D_L01_001DFB40) {
        D_L01_001E1F50[vars->index] += 0.4f;
        D_L01_001E1F68[vars->index] -= 5;
        if (D_L01_001E1F68[vars->index] < 0) D_L01_001E1F68[vars->index] = 0;
    }
    if (vars->stamp != D_L01_001DFB40 && func_0038CAD0(&D_L01_001E1FE0[vars->index])) {
        D_L01_001E1F98[vars->index] -= 8;
        if (D_L01_001E1F98[vars->index] < 0) {
            D_L01_001E1F98[vars->index] = 0;
            D_L01_001E1FF8[vars->index] = 0;
            D_L01_001DDFDC_sda -= 1.0f;
            func_003C2880(moby);
            return;
        }
    }
    func_003A9440(0x47, 0x5360B);
    vars->stamp = D_L01_001DFB40;
}
/* localdecomp:end func_L01_0038EB80 */

/* localdecomp:start func_L01_0038F3F8 */
#include "vu0.h"
extern vu0_q D_L01_00291750[][4][137];
extern f32 D_L01_0029C290[][4][137];
extern vu0_v4 D_L01_0029EE60[][4];
extern s32 D_L01_0029EE00[][4];
extern s32 D_L01_0029ED60[][4];
extern s32 D_L01_0029EDB0[][4];
extern f32 D_L01_001E1F50[] __attribute__((section(".sdata")));
extern s32 D_L01_001E1F68[] __attribute__((section(".sdata")));
extern f32 D_L01_001E1F80[] __attribute__((section(".sdata")));
extern s32 D_L01_001E1FE0[] __attribute__((section(".sdata")));
extern s32 D_L01_001E1F98[] __attribute__((section(".sdata")));
extern f32 D_L01_001E1FB0[] __attribute__((section(".sdata")));
extern f32 D_L01_001E1FC8[] __attribute__((section(".sdata")));
/* Sets up a moby's four glow strands: random lengths for the 137 points of each, a jittered
   origin and random opacity, and resets the glow's size and opacity. */
void func_L01_0038F3F8(u8 *moby) {
    extern f32 func_003824E0(f32, f32);
    extern s32 func_0013D3E0(void);
    s32 *index = *(s32 **)(moby+0x68);
    s32 i,j;
    for(i=0;i<4;i++) {
        for(j=0;j<137;j++) {
            f32 length=func_003824E0(0.5f,4.0f);
            qzero(&D_L01_00291750[*index][i][j]);
            D_L01_0029C290[*index][i][j]=length;
        }
        *(vu0_q *)((u8 *)D_L01_0029EE60 + *index * 64 + i * 16)=*(vu0_q *)(moby+0x10);
        D_L01_0029EE00[*index][i]=5;
        D_L01_0029ED60[*index][i]=func_0013D3E0()%128+128;
        D_L01_0029EDB0[*index][i]=func_0013D3E0()%2+6;
        D_L01_0029EE60[*index][i].x += func_003824E0(0.0f,0.5f)+ -0.25f;
        D_L01_0029EE60[*index][i].y += func_003824E0(0.0f,0.5f)+ -0.25f;
        D_L01_0029EE60[*index][i].z += func_003824E0(0.0f,0.5f)+ -0.25f;
    }
    D_L01_001E1F50[*index]=0.01f;
    D_L01_001E1F68[*index]=128;
    D_L01_001E1F80[*index]=0.1f;
    D_L01_001E1FE0[*index]=5;
    D_L01_001E1F98[*index]=128;
    D_L01_001E1FB0[*index]=0.0f;
    D_L01_001E1FC8[*index]=0.0f;
}
/* localdecomp:end func_L01_0038F3F8 */

/* localdecomp:start func_L01_0038F728 */
typedef int u128_390A40 __attribute__((mode(TI)));
typedef struct {
    u128_390A40 rotation;
    s32 unk_10;
    s32 unk_14;
    s32 unk_18;
} BurstVars_390A40;
typedef struct {
    u8 pad_0[0x10];
    u128_390A40 position;
    s8 state;
    u8 pad_21[0x30 - 0x21];
    u8 unk_30;
    u8 pad_31[0x68 - 0x31];
    BurstVars_390A40 *vars;
} Moby_390A40;


typedef struct {
    vu0_q start, end, velocity;
    u8 *hit;
    s32 *options;
    s32 mode;
    f32 radius, factor0, factor1;
    s32 flags, unknown;
    u8 pad50[8];
    s32 field58;
    u8 pad5C[4];
} Move_0038F728;
extern s32 D_L01_001D673C;
__asm__(".extern D_L01_001D673C, 16");
extern u8 *D_001A71A0[];
extern vu0_q D_L01_001EAA20[];
extern u8 D_L01_001D66B0[8];
__asm__(".extern D_L01_001DDFE0_sda, 4");
__asm__(".extern D_L01_001DDFE4_sda, 4");
extern f32 D_L01_001DDFE0_sda __attribute__((section(".sdata")));
extern f32 D_L01_001DDFE4_sda __attribute__((section(".sdata")));
/* Update of the Infecto-Bomb's blob: it falls under gravity, leaves a particle trail and
   collides along its path, snapping onto a mobile target it hits. In state 2 it releases gas and
   the burst moby and is deleted; it is also deleted outside the level bounds. */
void func_L01_0038F728(u8 *moby) {
    extern void func_L01_004471A8(void *, f32);
    extern s32 func_L01_004CB2D8(void);
    extern void func_L01_004CAB30(void *, void *);
    extern void func_L01_0038FCB8(u8 *);
    extern s32 func_00382468(s32);
    extern void func_L01_004C7D98(void *, void *);
    extern void func_0038CF68(void *, void *, f32);
    extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
    extern void func_L01_003900F8(vu0_v4 *);
    extern void func_003C5180(void *, void *, s32);
    extern void func_L01_004CAC40(void *, void *);
    extern void func_L01_004C8688(s32, void *, s32);
    extern void func_L01_004C7D40(void *, void *, f32);
    extern s32 func_L01_004C7E70(Move_0038F728 *, s32);
    extern u8 *func_00382348(void *);
    extern void func_0038CE20(f32 *, f32 *, f32);
    extern s32 func_003A52A0(s32, s32, void *);
    extern f32 func_00382538(void);
    extern f32 func_003824E0(f32, f32);
    extern s32 func_00382498(s32, s32);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern u8 *func_L01_0046B288(void *, u32, u32, f32, f32, s32);
    extern Moby_390A40 *func_L01_00390A40(u128_390A40 *, u128_390A40 *);
    extern void func_L01_004C8668(s32);
    extern void func_003C2880(u8 *);
    extern f32 func_0038DAB8(f32, f32);
    vu0_v4 old_position;
    s32 options[2];
    vu0_v4 direction;
    Move_0038F728 sweep;
    vu0_v4 point, normal, offset;
    u8 *vars = *(u8 **)(moby + 0x68);
    func_L01_004471A8(moby, 1.0f);
    if (func_L01_004CB2D8()) func_L01_004CAB30(moby + 0x10, moby + 0x10);
    switch (moby[0x20]) {
    case 0:
        moby[0x20] = 1;
    case 1:
        func_L01_0038FCB8(moby);
        if (!D_L01_001D673C && !func_L01_004CB2D8() && func_00382468(2)) {
            func_L01_004C7D98(moby + 0x10, &direction);
            func_0038CF68(&direction, &direction, -5.0f);
            vec_add_ba(&direction, (moby + 0x10), &direction);
            if (func_003D3CB0(moby + 0x10, &direction, 0, D_001A71A0[0], 0)) func_L01_003900F8((vu0_v4 *)D_L01_001EAA20);
        }
        old_position = *(vu0_v4 *)(moby + 0x10);
        func_003C5180(&old_position, &direction, 1);
        vec_add_ab((moby + 0x10), (moby + 0x10), vars);
        func_L01_004CAB30(moby + 0x10, moby + 0x10);
        func_L01_004CAC40(vars, vars);
        func_L01_004C8688(*(s32 *)(vars + 0x34), vars, 0);
        func_L01_004C7D40(moby + 0x10, vars, 0.0048f);
        options[0] = 0;
        options[1] = 0xCE3;
        sweep.start = *(vu0_q *)&old_position;
        sweep.end = *(vu0_q *)(moby + 0x10);
        sweep.velocity = *(vu0_q *)vars;
        sweep.hit = moby;
        sweep.options = options;
        sweep.mode = 2;
        sweep.radius = 0.25f;
        sweep.factor0 = D_L01_001DDFE0_sda;
        sweep.factor1 = D_L01_001DDFE4_sda;
        sweep.flags = 0;
        sweep.unknown = 0;
        sweep.field58 = 0;
        if (func_L01_004C7E70(&sweep, -1) == 2) moby[0x20] = 2;
        *(vu0_q *)(moby + 0x10) = sweep.end;
        *(vu0_q *)vars = sweep.velocity;
        *(vu0_q *)(vars + 0x20) = sweep.start;
        if (sweep.hit && ((*(u8 **)(sweep.hit + 0x24))[0x46] == 5 ||
            (*(u8 **)(sweep.hit + 0x24))[0x46] == 9 || (*(u16 *)(sweep.hit + 0x34) & 0x4000))) {
            u8 *damage_record = func_00382348(sweep.hit);
            func_L01_004C7D98(sweep.hit + 0x10, &normal);
            *(vu0_q *)&point = *(vu0_q *)(moby + 0x10);
            if (damage_record) {
                func_0038CE20((f32 *)&offset, (f32 *)&normal, *(f32 *)(damage_record + 0x10));
                vec_add_ab(&point, &point, &offset);
            }
            func_0038CE20((f32 *)&normal, (f32 *)&normal, -3.0f);
            moby[0x20] = 2;
            vec_add_ab(&normal, &normal, &point);
            *(vu0_q *)(moby + 0x10) = D_L01_001EAA20[0];
            *(vu0_q *)(vars + 0x20) = D_L01_001EAA20[2];
            func_0038CF68(vars + 0x20, vars + 0x20, 1.0f);
            if (func_003D3CB0(&point, &normal, 6, sweep.hit, 0)) {
                *(vu0_q *)(moby + 0x10) = D_L01_001EAA20[0];
                *(vu0_q *)(vars + 0x20) = D_L01_001EAA20[2];
                func_0038CF68(vars + 0x20, vars + 0x20, 1.0f);
            }
        }
        break;
    case 2:
        func_003A52A0(0, 0, moby);
        if (!D_L01_001D673C && !func_L01_004CB2D8()) {
            s32 i;
            for (i = 0; i < 1; i++) {
                f32 angle = func_00382538();
                f32 radius = func_003824E0(0, 0.6f);
                f32 size = func_003824E0(0, 1.5f);
                f32 lifetime = func_003824E0(1.5f, 5.5f);
                s32 alpha = func_00382498(100, 160);
                direction.x = func_0038D098(angle) * radius;
                direction.y = func_0038D0B0(angle) * radius;
                direction.z = 0;
                vec_add_ba(&direction, &direction, (moby + 0x10));
                func_L01_0046B288(&direction, 0x30305020, 0x182810, size, lifetime, alpha);
                }
        }
        {
            Moby_390A40 *burst = func_L01_00390A40((u128_390A40 *)(moby + 0x10), (u128_390A40 *)D_L01_001D66B0);
            *(s32 *)((u8 *)burst + 0xB8) = *(s32 *)(vars + 0x30);
        }
        func_L01_004C8668(*(s32 *)(vars + 0x34));
        func_003C2880(moby);
        return;
    }
    *(f32 *)(moby + 0xF0) = func_0038DAB8(*(f32 *)(moby + 0xF0), *(f32 *)(vars + 0x10));
    *(f32 *)(moby + 0xF4) = func_0038DAB8(*(f32 *)(moby + 0xF4), *(f32 *)(vars + 0x14));
    func_L01_004471A8(moby, 0.2f);
    if (*(f32 *)(moby + 0x10) < 2.0f || *(f32 *)(moby + 0x10) > 1021.0f ||
        *(f32 *)(moby + 0x14) < 2.0f || *(f32 *)(moby + 0x14) > 1021.0f ||
        *(f32 *)(moby + 0x18) < 2.0f || *(f32 *)(moby + 0x18) > 1021.0f) {
        func_L01_004C8668(*(s32 *)(vars + 0x34));
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L01_0038F728 */

/* localdecomp:start func_L01_0038FCA8 */
/* Sets the moby's state to 2, the state in which the Infecto-Bomb's blob bursts (probably only
   used for that moby). */
void func_L01_0038FCA8(u8 *moby) {
    moby[32] = 2;
}
/* localdecomp:end func_L01_0038FCA8 */

/* localdecomp:start func_L01_0038FCB8 */
extern u8 *D_L01_00221098[];
/* Emits the flying blob's trail for one frame: three sprite particles drifting off it and, one
   time in three, a falling spark. */
void func_L01_0038FCB8(u8 *moby) {
    extern void func_00382580(void *, f32, f32);
    extern void func_0038CE20(f32 *, f32 *, f32);
    extern s32 func_00382498(s32, s32);
    extern s32 func_00382468(s32);
    extern u8 *func_L01_004713C8(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern void func_L01_004C7D98(void *, void *);
    extern f32 func_003824E0(f32, f32);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_L01_00466F50(void *, void *, u32, f32, f32);
    vu0_v4 position, velocity, offset, normal;
    s32 i, j, k;
    u8 *particle;
    for (i = 0; i < 1; i++) {
        func_00382580(&velocity, 0.035f, 0.05f);
        func_0038CE20(&offset.x, &velocity.x, 10.0f);
        vec_add_ab(&position, &offset, moby + 0x10);
        particle = func_L01_004713C8(&position, &velocity, (func_00382498(10, 30) * 5 + 2) / 6, 0x5A182,
                     func_00382498(-1, -3), 0x20, 0, 94500.0f, 199500.0f, 0.0096f, 0);
        if (particle) {
            particle[3] = func_00382468(2) ? 0x48 : 0x44;
            particle[2] = *D_L01_00221098[0x5C / 4];
        }
    }
    for (j = 0; j < 1; j++) {
        func_00382580(&velocity, 0.01f, 0.04f);
        func_0038CE20(&offset.x, &velocity.x, 10.0f);
        vec_add_ab(&position, &offset, moby + 0x10);
        particle = func_L01_004713C8(&position, &velocity, (func_00382498(10, 30) * 5 + 2) / 6, 0x5A182,
                     func_00382498(-1, -3), 0x20, 0, 73500.0f, 52500.0f, 0.0096f, 0);
        if (particle) {
            particle[3] = func_00382468(2) ? 0x48 : 0x44;
            particle[2] = *D_L01_00221098[0x1A4 / 4];
        }
    }
    for (k = 0; k < 1; k++) {
        func_00382580(&velocity, 0.01f, 0.03f);
        func_0038CE20(&offset.x, &velocity.x, 10.0f);
        vec_add_ab(&position, &offset, moby + 0x10);
        particle = func_L01_004713C8(&position, &velocity, (func_00382498(10, 30) * 5 + 2) / 6, 0x5A182,
                     func_00382498(-1, -3), 0x20, 0, 73500.0f, 31500.001953125f, 0.0096f, 0);
        if (particle) {
            particle[3] = func_00382468(2) ? 0x48 : 0x44;
            particle[2] = *D_L01_00221098[0x88 / 4];
        }
    }
    if (func_00382468(3) == 0) {
        func_00382580(&velocity, 0.01f, 0.03f);
        func_0038CE20(&offset.x, &velocity.x, 20.0f);
        vec_add_ab(&position, &offset, moby + 0x10);
        func_L01_004C7D98(moby + 0x10, &normal);
        func_0038CF68(&normal, &normal, -func_003824E0(0.01f, 0.05f));
        func_L01_00466F50(&position, &normal, 0x4005A182, -1.0f, -0.004f);
    }
}
/* localdecomp:end func_L01_0038FCB8 */

/* localdecomp:start func_L01_003900F8 */
#include "vu0.h"
/* Spawns one gas cloud particle at a random point within 0.6 units horizontally of origin. */
void func_L01_003900F8(vu0_v4 *origin) {
    extern f32 func_00382538(void);
    extern f32 func_003824E0(f32 low, f32 high);
    extern s32 func_00382498(s32, s32);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32 angle);
    extern u8 *func_L01_0046B288(void *, u32, u32, f32, f32, s32);
    extern s32 func_00382468(s32);
    vu0_v4 position;
    f32 angle, radius, size, lifetime;
    s32 life;
    s32 i = 0;
    u8 *particle;
    do {
        i--;
        angle = func_00382538();
        radius = func_003824E0(0.0f, 0.6f);
        size = func_003824E0(0.0f, 1.5f);
        lifetime = func_003824E0(1.0f, 5.0f);
        life = func_00382498(100, 160);
        position.x = func_0038D098(angle) * radius;
        position.y = func_0038D0B0(angle) * radius;
        position.z = 0.0f;
        vec_add_ba(&position, &position, origin);
        particle = func_L01_0046B288(&position, 0x5005C162, 0x0005C162, size, lifetime, life);
        if (particle != 0) {
            particle[3] = func_00382468(3) ? 0x48 : 0x44;
        }
    } while (i >= 0);
}
/* localdecomp:end func_L01_003900F8 */

/* localdecomp:start func_L01_00390240 */
typedef int u128_390240 __attribute__((mode(TI)));
typedef struct {
    u128_390240 velocity;
    f32 spin_x;                /* 0x10: radians a frame */
    f32 spin_y;                /* 0x14 */
    s32 unk_18;
    u8 pad_1C[0x30 - 0x1C];
    void *owner;               /* 0x30 */
    s32 unk_34;                /* 0x34: from func_L01_004C85C8 */
} BombVars_390240;
typedef struct {
    u8 pad_0[0x10];
    u128_390240 position;
    s8 state;
    u8 pad_21[0x23 - 0x21];
    u8 opacity;
    u8 pad_24[0x2C - 0x24];
    f32 scale;
    u8 unk_30;
    u8 pad_31;
    u16 unk_32;
    u8 pad_34[0x68 - 0x34];
    BombVars_390240 *vars;
} Moby_390240;

extern void *func_003C24B0(s32 class_id, s32 flags);
extern f32 func_003824E0(f32 low, f32 high);
extern s32 func_L01_004C85C8(void *moby, void *a1, f32 a2, f32 a3, f32 a4);
extern void func_003C7C38(void *moby);

/* infecto_bomb_spawn: spawns the Infecto-Bomb's blob (class 0x188A) at position with velocity:
   scale 0.0165 where its class's is 0.0588, opacity 0x28, a random spin */
Moby_390240 *func_L01_00390240(void *owner, u128_390240 *position, u128_390240 *velocity) {
    Moby_390240 *bomb = func_003C24B0(0x188A, 0x80);

    if (bomb != 0) {
        BombVars_390240 *vars;

        bomb->state = 0;
        bomb->unk_32 = 0xFF;
        bomb->unk_30 = 0xFF;
        vars = bomb->vars;
        bomb->position = *position;
        vars->velocity = *velocity;
        bomb->opacity = 0x28;
        bomb->scale = 0.0165f;
        /* 2 pi / 100 to 2 pi / 50 */
        vars->spin_x = func_003824E0(0.062831856f, 0.12566371f);
        vars->spin_y = func_003824E0(0.062831856f, 0.12566371f);
        vars->owner = owner;
        vars->unk_18 = 0;
        vars->unk_34 = func_L01_004C85C8(bomb, 0, 1.0f, 1.0f, 1.0f);
        func_003C7C38(bomb);
    }
    return bomb;
}
/* localdecomp:end func_L01_00390240 */

/* localdecomp:start func_L01_00390358 */
#include "vu0.h"
typedef struct { f32 f[4]; } __attribute__((aligned(16))) Vec_00390358;
__asm__(".extern D_L01_001D7BE0, 4");
extern s32 D_L01_001D7BE0;
extern s32 D_001D545C;
__asm__(".extern D_001D545C, 4");
extern s32 D_001D545C_00390358;
__asm__(".extern D_001D545C_00390358, 16");
__asm__(".extern D_L01_001DAA34, 4");
extern f32 D_L01_001DAA34;
extern u8 D_001A4BE0[];
extern u8 D_001425C0[];
extern u8 D_L01_002C5600[];
typedef struct { u8 pad[0x6C]; f32 gun; u8 rest[240 - 0x70]; } Row_00390358;

extern u8 *D_L01_001EEA80[];
extern u8 D_00142DE0[0x100];
extern u8 D_00142660[0x80];
extern u8 D_001426E0[];
extern u8 D_001BBE90[];
extern u8 D_L01_001D60E0[] __attribute__((section(".sdata")));
extern u8 D_L01_001D60D8[] __attribute__((section(".sdata")));
extern f32 D_L01_002F1600[];
extern s32 D_L01_001D673C;
__asm__(".extern D_L01_001D673C, 16");
extern s32 func_L01_004CB2D8(void);
/* Update of the Infecto-Bomb's burst. On its first frame it damages the enemies within 5 units,
   probably marking them as infected, awards the weapon XP and starts the effects; after that it
   throws bubbles and gas (with rings at three timer values) until its timer runs out. */
void func_L01_00390358(u8 *obj) {
    extern void func_L01_004C7D98(void *, void *);
    extern void func_L01_0040E790(void *, void *, void *);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_L01_00390AB8(u8 *obj, f32 *dir1, f32 *dir2);
    extern s32 func_003D4D00(void *, s32, f32, void *, void *);
    extern u8 *func_00382348(void *);
    extern s32 func_003C4B50(void *);
    extern s32 func_L01_00444350(void);
    extern s32 func_L01_004006C8(u8 *, s32, s32);
    extern s32 func_L01_0041A4F0(void);
    extern void func_L01_00446780(void *, void *, s32, s32, s32, s32, f32, f32, f32);
    extern void func_L01_004450F0(void *, s32, s32);
    extern f32 func_003824E0(f32, f32);
    extern f32 func_00382538(void);
    extern s32 func_00382498(s32, s32);
    extern s32 func_00382468(s32);
    extern u8 *func_L01_003016B0(void *, s32, f32, f32);
    extern void func_L01_0043B9E8(void *, s32, s32, s32);
    extern u8 *func_L01_00468678(void *, void *, f32, f32, s32);
    extern u8 *func_L01_0046B288(void *, u32, u32, f32, f32, s32);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern s32 func_0038CAD0(void *);
    extern void func_003C2880(u8 *);
    Vec_00390358 a, c, b;
    u8 *vars = *(u8 **)(obj + 0x68);
    s32 i;
    u8 *particle;
    switch (obj[0x20]) {
    case 0: {
        s32 n;
        func_L01_004C7D98(obj + 0x10, &a);
        func_L01_0040E790(&c, vars, &a);
        func_0038CF68(&c, &c, 0.040000002f);
        func_L01_00390AB8(obj, (f32 *)&c, (f32 *)&a);
        n = func_003D4D00(obj + 0x10, 0, 5.0f, obj, 0);
        {
            s32 j;
            for (j = 0; j < n; j++) {
                u8 *t;
                u8 *damage_record = func_00382348(D_L01_001EEA80[j]);
                u8 *hero = D_001A4BE0;
                u8 *item_rows = D_001425C0;
                u8 *item_xp = D_00142DE0;
                f32 k600 = 600.0f;
                s32 class_id;
                if (damage_record == 0) continue;
                if (D_L01_001EEA80[j] == 0) continue;
                if (*(u8 **)(D_L01_001EEA80[j] + 0x24) == 0) continue;
                if ((*(u8 **)(D_L01_001EEA80[j] + 0x24))[0x46] != 5) continue;
                if (D_L01_001EEA80[j] == *(u8 **)(hero + 0x25C0)) continue;
                class_id = *(s16 *)(D_L01_001EEA80[j] + 0xAA);
                if (class_id == 0x188A) continue;
                if (class_id == 0x1886) continue;
                if (func_003C4B50(D_L01_001EEA80[j]) != 0) continue;
                t = D_L01_001EEA80[j];
                damage_record[0x2F] = 1;
                {
                    f32 weapon_damage = ((Row_00390358 *)(item_rows[0x37] * 0xF0 + (s32)D_L01_002C5600))->gun;
                    *(s32 *)(damage_record + 0x38) = (s32)(weapon_damage / *(f32 *)damage_record * k600);
                }
                if (damage_record[0x35] != 0) continue;
                class_id = *(s16 *)(t + 0xAA);
                if (class_id == 0x19DF || class_id == 0x19F1 || class_id == 0x1BC5 || class_id == 0x1A18 || class_id == 0x1A1C ||
                    class_id == 0x1A1F || class_id == 0x1A13 || class_id == 0x1666 || class_id == 0x1AFD || class_id == 0x1A0A ||
                    class_id == 0x16CB || class_id == 0x1BD9) continue;
                if ((u32)D_L01_001D7BE0 < 0x29) {
                    if (D_L01_001D7BE0 == 9) continue;
                    *(s32 *)(item_xp + 0xDC) += func_L01_00444350();
                } else {
                    s32 q, kill_index, r, kill_flags;
                    u8 *t2;
                    if (D_L01_001D7BE0 == 9) continue;
                    { u8 *g = D_00142660; q = (*(s32 *)(g + 0x38) + 0x31) / 0x32; }
                    t2 = D_L01_001EEA80[j];
                    kill_index = (((s32)(*(u16 *)(t2 + 0xB2) << 16)) >> 17) + (D_001D545C_00390358 << 10);
                    kill_flags = D_001BBE90[kill_index];
                    if ((*(u16 *)(t2 + 0xB2) & 1) ? ((kill_flags >> 4) & 8) : (kill_flags & 8)) {
                        s32 y = *(s16 *)(t2 + 0xB2);
                        r = func_L01_004006C8(D_L01_001D60E0, *(u16 *)(t2 + 0xB6), y);
                    } else {
                        s32 y = *(s16 *)(t2 + 0xB2);
                        r = func_L01_004006C8(D_L01_001D60D8, *(u16 *)(t2 + 0xB6), y);
                    }
                    r <<= hero[0x28C8];
                    if (func_L01_0041A4F0() != 0) {
                        s32 level = D_001D545C;
                        s32 t = (s32)((f32)r * ((level == 7 && D_001426E0[0x7B] != 0) ? D_L01_001DAA34 : D_L01_002F1600[level]));
                        r = t;
                    }
                    *(s32 *)(item_xp + 0xDC) += r + q;
                }
            }
        }
        func_L01_00446780(obj, obj + 0x10, 0x8000000, 0, 1, 0, 2.5f, 1.0f, 1.0f);
        func_L01_004450F0(obj, 1, -1);
        break;
    }
    case 1: {
        s32 k;
        s32 timer = *(s32 *)(vars + 0x18);
        if (timer == 0x39 || timer == 0x36 || timer == 0x32) {
            f32 r = func_003824E0(3.5f, 4.5f);
            u8 *q = func_L01_003016B0(obj + 0x10, 5, r, 1.05f);
            if (q != 0) func_L01_0043B9E8(q, 0x52, 0xD1, 5);
        }
        for (k = 0; k < 2; k++) {
            f32 speed;
            u8 *hero = D_001A4BE0;
            func_L01_004C7D98(obj + 0x10, &a);
            func_0038CF68(&a, &a, -1.0f);
            vec_add_ba(&a, obj + 0x10, &a);
            *(s128 *)&b = 0;
            b.f[0] = func_003824E0(-1.1f, 1.1f);
            b.f[1] = func_003824E0(-1.1f, 1.1f);
            b.f[2] = func_003824E0(0.5f, 1.0f);
            c = b;
            func_0038CF68(&c, &c, func_003824E0(0.004f, 0.012000001f));
            speed = func_003824E0(0.05f, 0.15f);
            particle = func_L01_00468678(&a, &c, speed * 210000.0f, *(f32 *)(hero + 0x88) + 1.0f, (s32)0x8810D162);
            if (particle != 0) particle[3] = func_00382468(3) ? 0x48 : 0x44;
        }
        if (D_L01_001D673C == 0 && func_L01_004CB2D8() == 0) {
            i = 0;
            do {
                f32 angle = func_00382538();
                f32 radius = func_003824E0(0.0f, 2.5f);
                f32 size = func_003824E0(0.0f, 1.5f);
                f32 life = func_003824E0(3.0f, 5.0f);
                s32 alpha = func_00382498(100, 160);
                a.f[0] = func_0038D098(angle) * radius;
                a.f[1] = func_0038D0B0(angle) * radius;
                a.f[2] = 0.0f;
                vec_add_ba(&a, &a, obj + 0x10);
                particle = func_L01_0046B288(&a, 0x5005D152, 0x5D152, size, life, alpha);
                if (particle != 0) particle[3] = func_00382468(3) ? 0x48 : 0x44;
                i--;
            } while (i >= 0);
        }
        if (func_0038CAD0(vars + 0x18) != 0) func_003C2880(obj);
        break;
    }
    }
}
/* localdecomp:end func_L01_00390358 */

/* localdecomp:start func_L01_00390A40 */
extern void *func_003C24B0(s32 class_id, s32 flags);

/* infecto_burst_spawn: spawns the Infecto-Bomb's burst (class 0x188B) where the bomb lands,
   turned by rotation (the bomb passes the zero rotation) */
Moby_390A40 *func_L01_00390A40(u128_390A40 *position, u128_390A40 *rotation) {
    Moby_390A40 *burst = func_003C24B0(0x188B, 0x80);

    if (burst != 0) {
        BurstVars_390A40 *vars;

        burst->state = 0;
        burst->unk_30 = 0xFF;
        vars = burst->vars;
        burst->position = *position;
        vars->rotation = *rotation;
        vars->unk_10 = 0x19;
        vars->unk_14 = 0;
        vars->unk_18 = 0x3A;
    }
    return burst;
}
/* localdecomp:end func_L01_00390A40 */

/* localdecomp:start func_L01_00390AB8 */
typedef struct { f32 f[4]; } __attribute__((aligned(16))) Vec_00390AB8;
typedef struct { f32 pos[4]; u8 pad10[0x10]; f32 strength; s32 pad24; s32 time; s32 mode; } Effect_00390AB8;
extern Effect_00390AB8 D_L01_001E2A40;
extern u8 *D_L01_00221098[];
extern s32 D_L01_001D673C;
__asm__(".extern D_L01_001D673C, 16");
/* Starts the Infecto burst's effects: five projectiles thrown out around the up axis, a larger
   one toward the camera, a camera shake that weakens with distance, two sprays of particles and
   some gas clouds. */
void func_L01_00390AB8(u8 *moby, f32 *drift, f32 *up) {
    extern void func_0038CE20(f32 *, f32 *, f32);
    extern f32 func_0038CEA8(void *);
    extern f32 func_0038CE68(void *, void *);
    extern void func_0038CF68(void *, void *, f32);
    extern f32 func_003824E0(f32, f32);
    extern f32 func_L01_00443A18(f32, f32);
    extern s32 func_00382498(s32, s32);
    extern f32 func_00382538(void);
    extern s32 func_00382468(s32);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern f32 func_0038D160(f32, f32);
    extern f32 func_0038DAB8(f32, f32);
    extern void *func_L01_0040E6B8(void *, void *, f32);
    extern void *func_L01_003E0058(void *, void *, s32);
    extern u8 *func_L01_0039D818(void *, void *, void *);
    extern u8 *func_L01_004713C8(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern u8 *func_L01_0046B288(void *, u32, u32, f32, f32, s32);
    extern s32 func_L01_004CB2D8(void);
    Vec_00390AB8 to_camera, along_up, shot_velocity, shot_position, particle_position, particle_velocity;
    u8 *vars = *(u8 **)(moby + 0x68);
    f32 two = 2.0f;
    f32 camera_distance, yaw;
    s32 m, i, j, k;
    func_0038CE20(drift, drift, two);
    vec_sub_ab(&to_camera, &D_L01_001E2A40, moby + 0x10);
    camera_distance = func_0038CEA8(&to_camera);
    moby[0x20] = 0;
    /* five random shots, each flattened against up (remove its component, add a random
     * multiple of it) and sent out from the object */
    for (k = 0; k < 5; k++) {
        f32 dot, k, sc;
        *(vu0_q *)&shot_position = 0;
        shot_position.f[0] = func_003824E0(-1.0f, 1.0f);
        shot_position.f[1] = func_003824E0(-1.0f, 1.0f);
        shot_velocity = shot_position;
        dot = func_0038CE68(&shot_velocity, up);
        func_0038CF68(&along_up, up, dot);
        vec_sub_ab(&shot_velocity, &shot_velocity, &along_up);
        k = func_003824E0(1.0f, 2.0f);
        func_0038CF68(&along_up, up, k);
        vec_add_ab(&shot_velocity, &shot_velocity, &along_up);
        sc = two * func_003824E0(3.5f, 5.0f);
        func_0038CF68(&shot_velocity, &shot_velocity, sc * 0.020000001f);
        vec_add_ab(&shot_velocity, &shot_velocity, drift);
        shot_position = *(Vec_00390AB8 *)(moby + 0x10);
        shot_position.f[2] = shot_position.f[2] + 0.5f;
        func_L01_003E0058(&shot_position, &shot_velocity, 0);
    }
    /* one big shot toward D_L01_001E2A40 */
    *(vu0_q *)&shot_position = 0;
    shot_position.f[0] = func_003824E0(-1.0f, 1.0f);
    shot_position.f[1] = func_003824E0(-1.0f, 1.0f);
    shot_position.f[2] = func_003824E0(-1.0f, 1.0f);
    to_camera.f[2] = to_camera.f[2] + camera_distance * 0.5f;
    shot_velocity = shot_position;
    func_0038CF68(&shot_velocity, &shot_velocity, (camera_distance / 5.0f) * 0.020000001f);
    func_0038CF68(&to_camera, &to_camera, (camera_distance + camera_distance) * 0.020000001f);
    vec_add_ab(&shot_velocity, &shot_velocity, &to_camera);
    func_L01_0040E6B8(&shot_velocity, &shot_velocity, 0.20000001788139343f);
    shot_position = *(Vec_00390AB8 *)(moby + 0x10);
    shot_position.f[2] = shot_position.f[2] + 0.5f;
    func_L01_0039D818(moby, &shot_position, &shot_velocity);
    *(s32 *)vars = 0;
    moby[0xBC] = 0;
    D_L01_001E2A40.strength = camera_distance < 20.0f ? 0.4f - camera_distance * 0.017500000074505806f : 0.050000011920928955f;
    D_L01_001E2A40.mode = 0;
    D_L01_001E2A40.time = 21;
    yaw = func_0038D160(D_L01_001E2A40.pos[0] - *(f32 *)(moby + 0x10), D_L01_001E2A40.pos[1] - *(f32 *)(moby + 0x14));
    /* two sprays of 20 particles around the yaw (second with the third asset byte) */
    for (m = 0; m < 20; m++) {
        u8 *p;
        s32 kind = (s32)func_L01_00443A18(2.0f, 5.0f);
        f32 size, speed, ang, h, vz;
        particle_position.f[0] = *(f32 *)(moby + 0x10) + func_L01_00443A18(0.0f, 0.1f);
        particle_position.f[1] = *(f32 *)(moby + 0x14) + func_L01_00443A18(0.0f, 0.1f);
        particle_position.f[2] = *(f32 *)(moby + 0x18) + func_L01_00443A18(0.0f, 0.1f);
        size = func_003824E0(0.7f, 1.4f);
        speed = func_003824E0(7.0f, 10.0f);
        ang = func_0038DAB8(yaw, func_L01_00443A18(0.0f, 1.3962634f));
        speed = speed * 0.020000001f;
        particle_velocity.f[0] = func_0038D098(ang) * speed;
        particle_velocity.f[1] = func_0038D0B0(ang) * speed;
        particle_velocity.f[2] = 0.0f;
        h = func_003824E0(0.0f, 12.0f);
        vz = h * 0.020000001f;
        particle_velocity.f[2] = vz;
        p = func_L01_004713C8(&particle_position, &particle_velocity, (func_00382498(30, 50) * 5 + 2) / 6, 0x6C182, kind, 0x30, 0x30, size * 210000.0f,
                (size * 0.1f) * 210000.0f, 0.006400000303983688f, 0);
        if (p != 0) p[2] = *D_L01_00221098[0x1A4 / 4];
    }
    for (j = 0; j < 20; j++) {
        u8 *p;
        s32 kind = (s32)func_L01_00443A18(2.0f, 5.0f);
        f32 size, speed, ang, h, vz;
        particle_position.f[0] = *(f32 *)(moby + 0x10) + func_L01_00443A18(0.0f, 0.1f);
        particle_position.f[1] = *(f32 *)(moby + 0x14) + func_L01_00443A18(0.0f, 0.1f);
        particle_position.f[2] = *(f32 *)(moby + 0x18) + func_L01_00443A18(0.0f, 0.1f);
        size = func_003824E0(0.7f, 1.4f);
        speed = func_003824E0(7.0f, 10.0f);
        ang = func_0038DAB8(yaw, func_L01_00443A18(0.0f, 1.3962634f));
        speed = speed * 0.020000001f;
        particle_velocity.f[0] = func_0038D098(ang) * speed;
        particle_velocity.f[1] = func_0038D0B0(ang) * speed;
        particle_velocity.f[2] = 0.0f;
        h = func_003824E0(0.0f, 12.0f);
        vz = h * 0.020000001f;
        particle_velocity.f[2] = vz;
        p = func_L01_004713C8(&particle_position, &particle_velocity, (func_00382498(30, 50) * 5 + 2) / 6, 0x6C182, kind, 0x30, 0x30, size * 210000.0f,
                (size * 0.05f) * 210000.0f, 0.006400000303983688f, 0);
        if (p != 0) p[2] = *D_L01_00221098[0x88 / 4];
    }
    if (D_L01_001D673C == 0 && func_L01_004CB2D8() == 0) {
        for (i = 0; i < 5; i++) {
            u8 *p;
            f32 angle = func_00382538();
            f32 radius = func_003824E0(0.5f, 2.75f);
            f32 size = func_003824E0(0.0f, 1.5f);
            f32 life = func_003824E0(3.0f, 5.0f);
            s32 alpha = func_00382498(100, 160);
            particle_position.f[0] = func_0038D098(angle) * radius;
            particle_position.f[1] = func_0038D0B0(angle) * radius;
            particle_position.f[2] = 0.0f;
            vec_add_ab(&particle_position, &particle_position, moby + 0x10);
            p = func_L01_0046B288(&particle_position, 0x5005D152, 0x5D152, size, life, alpha);
            if (p != 0) p[3] = func_00382468(3) ? 0x48 : 0x44;
        }
    }
}
/* localdecomp:end func_L01_00390AB8 */

LINKER_REMNANT("asm/levels", func_L01_003912D0);

/* localdecomp:start func_L01_003912E0 */
typedef struct {
    u8 pad0[0x1200]; u8 *moby;
    u8 pad1204[0x1228 - 0x1204]; s32 index;
    u8 pad122C[0x28C9 - 0x122C]; u8 active;
} Hero_003912E0;
typedef struct { u8 pad0[0x1A0]; u8 *table; } Table_003912E0;
extern u8 D_001A4BE0[];
extern s32 D_L01_001DDFE8;
__asm__(".extern D_L01_001DDFE8, 4");
extern u8 D_001425C0[];
typedef struct { u8 pad0; u8 kind; u8 pad2[0xEE]; } Row_003912E0;
extern u8 D_L01_002C5600[];
extern u8 *D_L01_00221098[];
extern u8 D_L01_001D66B0[] __attribute__((section(".sdata")));
/* Update of the effect attached to the hero's held weapon (class 0x188D): for 100 frames it
   spawns swirling strands, glows and particles colored by the weapon row's type, then deletes
   itself once its glows have faded. */
void func_L01_003912E0(u8 *moby) {
    extern s32 func_0038CAD0(void *);
    extern void func_003C2880(u8 *);
    extern f32 func_0038D098(f32);
    extern void func_003C2F58(u8 *, s32, void *);
    extern void func_L01_00391938(u8 *);
    extern void func_L01_003916E8(u8 *);
    extern s32 func_00382498(s32, s32);
    extern u8 *func_L01_004713C8(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern void func_L01_00424D88(s32);
    extern void func_L01_00391A80(u8 *);
    extern void func_L01_00391D88(u8 *);
    extern void func_L01_00391F98(u8 *);
    extern void func_L01_00404A10_003912E0(void (*)(u8 *), u8 *);
    f32 position[4] __attribute__((aligned(16)));
    f32 point[4] __attribute__((aligned(16)));
    Hero_003912E0 *hero = (Hero_003912E0 *)D_001A4BE0;
    u8 *vars = *(u8 **)(moby + 0x68);
    *(u8 **)(vars + 0x18) = hero->moby;
    hero->active = 1;
    if (!*(u8 **)(vars + 0x18)) { hero->active = 0; return; }
    func_003C2F58(*(u8 **)(vars + 0x18), 0, moby + 0x10);
    switch (moby[0x20]) {
    case 0:
        moby[0x20] = 3;
        *(s32 *)(vars + 4) = 100;
        *(s32 *)(vars + 0x14) = 0;
        break;
    case 3: {
        s32 colour, i;
        s32 weapon_type;
        s32 sixth;
        u8 *particle;
        if ((*(s32 *)(vars + 4) & 7) == 0) func_L01_00391938(moby);
        func_0038CAD0(vars + 4);
        func_L01_003916E8(moby);
        *(s128 *)position = *(s128 *)(hero->moby + 0x10);
        func_003C2F58(hero->moby, 0, point);
        weapon_type = ((Row_003912E0 *)(D_001425C0[hero->index] * 0xF0 + (s32)D_L01_002C5600))->kind;
        if (weapon_type == 1) colour = 0x0080FF20;
        else if (weapon_type == 2) colour = 0x00FF1010;
        else if (weapon_type == 3) colour = 0x00FF8020;
        else colour = 0x00601010;
        sixth = 6;
        i = 1;
        do {
            s32 life = (func_00382498(10, 20) * 5 + 2) / sixth;
            particle = func_L01_004713C8(point, D_L01_001D66B0, life, colour, func_00382498(-1, -3), 0x30, 0, 31500.001953125f, 157500.0f, -0.0004000000189989805f, 0);
            if (particle) {
                s32 index = func_00382498(0, 3);
                particle[2] = ((Table_003912E0 *)D_L01_00221098)->table[index];
            }
            i--;
        } while (i >= 0);
        if (*(s32 *)(vars + 4) < 34) moby[0x20] = 4;
        break;
    }
    case 4:
        if (func_0038CAD0(vars + 4) && *(s32 *)vars == 0) {
            if (*(u8 **)(vars + 8)) func_003C2880(*(u8 **)(vars + 8));
            if (*(u8 **)(vars + 12)) func_003C2880(*(u8 **)(vars + 12));
            if (*(s32 *)(vars + 16) != -1) func_L01_00424D88(*(s32 *)(vars + 16));
            hero->active = 0;
            D_L01_001DDFE8 = 0;
            func_003C2880(moby);
            return;
        }
        break;
    }
    func_0038D098((1.0f - (f32)*(s32 *)(vars + 4) / 100.0f) * 6.2831854820251465f - 3.1415927410125732f);
    func_L01_00391A80(moby);
    func_L01_00391D88(moby);
    func_L01_00404A10_003912E0(func_L01_00391F98, moby);
}
/* localdecomp:end func_L01_003912E0 */

/* localdecomp:start func_L01_00391610 */
typedef struct { u8 pad[0x1C]; s32 owner; u8 tail[0x10]; } Entry_00391610;
typedef struct { u8 pad[0x44]; s32 owner; u8 tail[8]; } EntryB_00391610;
extern s32 D_L01_001DDFE8;
__asm__(".extern D_L01_001DDFE8, 4");
extern Entry_00391610 D_L01_0029EFA0_00391610[];
extern EntryB_00391610 D_L01_0029F1E0_00391610[];
/* Spawns the held-weapon effect moby (class 0x188D) if none is active, clears its strand and
   glow tables and starts its light. */
void func_L01_00391610(void) {
    extern s32 func_L01_00424CB0(void *,f32,f32,f32,f32,f32);
    Moby_390240 *effect;
    u8 *vars;
    void *position;
    s32 i;
    if(D_L01_001DDFE8==0) {
        effect=func_003C24B0(0x188D,0x80);
        if(effect) {
            effect->unk_30=0xFF;
            effect->unk_32=0xFF;
            vars=(u8 *)effect->vars;
            effect->state=0;
            position=&effect->position;
            for(i=11;i>=0;i--)D_L01_0029EFA0_00391610[i].owner=0;
            for(i=127;i>=0;i--)D_L01_0029F1E0_00391610[i].owner=0;
            *(s32 *)(vars+0x10)=func_L01_00424CB0(position,0.0f,0.0f,0.0f,0.0f,0.0f);
            D_L01_001DDFE8=(s32)effect;
        }
    }
}
/* localdecomp:end func_L01_00391610 */

/* localdecomp:start func_L01_003916E0 */
extern s32 D_L01_001DDFE8;

/* Forgets the active held-weapon effect, so a new one can be spawned. */
void func_L01_003916E0(void) { D_L01_001DDFE8 = 0; }
/* localdecomp:end func_L01_003916E0 */
