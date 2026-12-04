/* NTSC-U counterpart of func_L01_003CEE90 (src/levels/shared/L01_003CCB58.c). */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[32];
    u8 state;
    u8 pad21[16];
    u8 unk31;
    u8 pad32[2];
    u16 unk34;
} M3C7568;
typedef struct Moby Moby;
typedef struct {
    char pad0[0x550];
    Moby *child;
} Vars;
struct Moby {
    char pad0[0x42];
    unsigned char anim;
    char pad43[0x48 - 0x43];
    float animSpeed;
    char pad4C[0x68 - 0x4C];
    Vars *vars;
};
typedef int u128_3C9E88 __attribute__((mode(TI)));
typedef struct { u8 pad[0x10]; u128_3C9E88 pos; u8 pad20[0xE0]; } M_3C9E88;
typedef struct { u8 pad[0x30]; u128_3C9E88 x30; u8 pad40[0x40]; } E_3C9E88;
typedef struct { u8 pad[0x60]; s32 x60; s32 x64; } T_3C9E88;
typedef struct { u8 pad[0x47C]; s32 x47C; u8 pad480[0x10]; u8 x490; u8 x491; u8 pad492[0x4A0 - 0x492]; u128_3C9E88 x4A0; } V_3C9E88;
typedef struct O_3C9E88 O_3C9E88;
struct O_3C9E88 { u8 pad[0x20]; u8 x20; u8 pad21[0x68 - 0x21]; void *x68; u8 pad6C[0xB8 - 0x6C]; O_3C9E88 *xB8; u8 xBC; };
typedef struct M_3CC220 M_3CC220;
typedef struct {
    u8 pad0[0xB0];
    u8 bB0[0xC4 - 0xB0];
    M_3CC220 *tgt;
    u8 padC8[0xD4 - 0xC8];
    f32 fD4;
} V_3CC220;
struct M_3CC220 {
    u8 pad0[0x10];
    u8 pos[0x10];
    u8 b20;
    u8 pad21[0x34 - 0x21];
    u16 h34;
    u8 pad36[0x68 - 0x36];
    V_3CC220 *vars;
    u8 pad6C[0xAA - 0x6C];
    s16 hAA;
};
typedef struct {
    u8 pad0[0x18];
    u8 b18;
    u8 b19;
    u16 h1A;
    u8 pad1C[0x30 - 0x1C];
} L_3CC220;
typedef struct {
    u8 pad0[0x18];
    M_3CC220 *m18;
} G_3CC220;
typedef struct {
    u8 pad0[44];
    s32 w2C;
    u8 pad1[64 - 48];
    s32 w40;
} Obj3CEDD0;
typedef struct {
    u8 pad0[32];
    u8 b20;
    u8 pad1[170 - 33];
    s16 hAA;
} Moby3CEDD0;
typedef struct {
    void (*f0)(Moby3CEDD0 *);
    s32 pad;
    s32 (*f8)(Moby3CEDD0 *);
} Vt3CEDD0;
typedef int s128 __attribute__((mode(TI)));
typedef struct S_3CF0C0o {
    u8 pad0[0x10];
    s128 x10;
    u8 x20;
    u8 pad21[0xAA - 0x21];
    s16 xAA;
    u8 padac[0xF8 - 0xAC];
    f32 xF8;
    u8 padfc[4];
} S_3CF0C0o;
typedef struct S_3CF0C0f {
    u8 pad0[8];
    s32 (*x8)(S_3CF0C0o *);
    u8 padc[8];
    void (*x14)(S_3CF0C0o *, s32, s128 *, f32 *);
} S_3CF0C0f;
typedef struct S_3CF0C0p {
    u8 pad0[0x28];
    s32 x28;
    s32 x2C;
    u8 pad30[0x10];
    s32 x40;
    u8 pad44[0xE8 - 0x44];
    s32 xE8;
    s32 xEC;
} S_3CF0C0p;

typedef struct {
    u8 pad0[0xF8];
    f32 xF8;
} Self_003D0850;
typedef struct {
    u8 pad0[0x2C];
    s32 w2C;
    u8 pad30[0x40 - 0x30];
    s32 w40;
    u8 pad44[0xBC - 0x44];
    s32 xBC[4];
    u8 padCC[0x130 - 0xCC];
    f32 x130;
} Obj_003D0850;
typedef struct {
    u8 pad0[32];
    u8 b20;
    u8 pad1[170 - 33];
    s16 hAA;
} Moby_003D0850;
typedef struct {
    void (*f0)(Moby_003D0850 *);
    void (*f4)(Moby_003D0850 *, f32, f32, f32);
    s32 (*f8)(Moby_003D0850 *);
} Vt_003D0850;

typedef struct {
    u8 pad0[0x68];
    u8 *vars;
} O_003CB9B0;
typedef struct {
    u8 pad0[0x491];
    u8 x491;
    u8 pad492[0x550 - 0x492];
    u8 *child;
} V_003CB9B0;

typedef int Q_3CCB58 __attribute__((mode(TI)));
extern void func_L01_003CCED8_003CCB58(M_3CC220 *, void *);
extern int fe_func_0038CAD0(void *);
extern void func_003BD360(s32);
extern void func_L01_003CD068_003CCB58(u8 *);
extern void func_L01_00404A10_003CCB58(void *, void *);
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3CCC20;
typedef struct { V4_3CCC20 dir; s32 x10; s32 x14; s32 x18; f32 x1C; void *x20; s32 x24; } D_3CCC20;
typedef struct {
    u8 pad0[0x10]; V4_3CCC20 pos; u8 x20; u8 pad21[0xF]; u8 x30; u8 pad31; s16 x32; u8 pad34[0x34];
    D_3CCC20 *x68; u8 pad6C[0x54]; V4_3CCC20 xC0; V4_3CCC20 xD0; V4_3CCC20 xE0;
} M_3CCC20;
extern f32 D_L01_001DEF90;
extern f32 D_L01_001DEF94;
extern f32 D_L01_001DEF98;
extern f32 D_L01_001DEF9C;
extern s32 D_L01_001DEFA0;
extern s32 D_L01_001DEFA4;
extern f32 D_L01_001DEFC0;
extern f32 D_L01_001DEFE0;
extern s32 D_L01_001DF000;
extern u8 D_L01_001D66B0[8];
extern void fe_func_003C5180(void *, void *, s32);
extern u8 *fe_func_003C24B0(s32, s32);
extern void func_00388830(f32 *, void *, f32);
extern void fe_func_0038CE90(void *, void *, void *);
extern void fe_func_00382580(void *, f32, f32);
extern s32 fe_func_00382498(s32, s32);
extern void func_L01_00474078(void *, void *, s32, f32, f32, f32, f32, s32, s32, s32, s32);
extern u8 *func_L01_0046B458(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 roll_kind,
                             s32 spin, void *velocity, f32 unk, s32 delay);
extern u8 *func_L01_00470C78(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 a3, s32 spin,
                             void *velocity, s32 t2, s32 t3, s16 arg8, s32 arg9);
extern f32 D_L01_001DF00C_003CCED8;
extern f32 D_L01_001DF010_003CCED8;
typedef struct {
    u8 pad0[0x1C];
    f32 f1C;
    M_3CC220 *tgt;
    s32 w24;
} V_3CCED8_003CCED8;
extern M_3CC220 *D_L01_001EAA18_003CCED8[];
extern G_3CC220 D_L01_001EAA00_003CCED8;
extern void func_L01_004CB320_003CCED8(void);
extern void func_L01_004CB358_003CCED8(void);
extern int func_L01_003FA5F0_003CCED8(void *, void *, int, M_3CC220 *, int);
extern void func_L01_0040E620_003CCED8(f32 *, V_3CCED8_003CCED8 *, f32);
extern void func_L01_00446A70_003CCED8(M_3CC220 *, M_3CC220 *, int, void *, f32 *, f32);
extern void func_L01_003CD248_003CCED8(void *, int, int, int, M_3CC220 *);
typedef int u128_t_3CD068 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3CD068;
extern u32 D_L01_001DF028;
extern u32 D_L01_001DF02C;
extern u32 D_L01_001DF030;
extern f32 D_L01_001DF018;
extern f32 D_L01_001DF01C;
extern f32 D_L01_001DF020;
extern u32 D_L01_001DF058;
extern u32 D_L01_001DF05C;
extern u32 D_L01_001DF060;
extern s32 D_L01_001DF068;
extern s32 D_L01_001DF06C;
extern s32 D_L01_001DF070;
extern f32 D_L01_001DF038;
extern f32 D_L01_001DF03C;
extern f32 D_L01_001DF040;
extern f32 D_L01_001DF048;
typedef struct { f32 a; f32 b; } P_3CD068;
extern P_3CD068 D_L01_001DF04C;
extern f32 fe_func_0038CEA8(void *);
extern f32 fe_func_00382538(void);
extern void fe_func_003D9508(u8 *, s32, s32, s32, f32, f32, f32);
extern void func_L01_0040A4A0(void *, void *, s32, u32, s32, s32, f32, f32, f32);
typedef int u128_t_3C41F0 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3C41F0;
extern s32 D_L01_001DF078;
extern s32 D_L01_001DF07C;
extern f32 D_L01_001DF080;
extern f32 D_L01_001DF084;
extern f32 D_L01_001DF088;
extern f32 D_L01_001DF08C;
extern f32 D_L01_001DF090;
extern f32 D_L01_001DF094;
extern f32 D_L01_001DF098;
extern V4_3C41F0 D_L01_001E29C0;
extern V4_3C41F0 D_001A4EC0;
extern u8 *D_L01_00221098[];
extern f32 func_L01_00443A18(f32, f32);
extern s32 fe_func_00382468(s32);
extern f32 fe_func_003824E0(f32, f32);
extern void fe_func_0038D890(void *, f32, void *, void *);
extern void func_00388830(f32 *, void *, f32);
extern void fe_func_0038CE20(void *, void *, f32);
extern f32 fe_func_00382538(void);
extern void fe_func_00382760(void *, f32, f32, f32);
extern s32 fe_func_00382498(s32, s32);
extern u8 *func_L01_0046B458(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 roll_kind,
                             s32 spin, void *velocity, f32 unk, s32 delay);
extern u8 *func_L01_004669B0(void *, f32, f32, f32, f32, s32, void *, u32, s32);
extern u8 *func_L01_004708C8(void *, void *, s32, s32, f32, f32, s32, s32, s32, s32, s32);
typedef int Q_3CD778 __attribute__((mode(TI)));
extern void func_L01_003CDDD8(void *, int, int, int, M_3CC220 *, int);
extern void func_L01_003CDB08(M_3CC220 *, int);
extern void func_L01_003CE2E8(u8 *);
extern int fe_func_0038CAD0(void *);
extern void func_L01_003CDCE8(u8 *);
extern void func_L01_00404A10_003CD778(void *, void *);
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3CD878;
typedef struct {
    u8 pad0[0x20];
    s32 w20;
    s32 w24;
    s32 w28;
    s32 w2C;
    u8 pad30[0x80];
    V4_3CD878 qB0;
    void *pC0;
    s32 wC4;
    s32 wC8;
    s32 wCC;
    s32 wD0;
    f32 fD4;
} D_3CD878;
typedef struct {
    u8 pad0[0x10];
    V4_3CD878 q10;
    u8 x20;
    u8 pad21[0xF];
    u8 x30;
    u8 pad31;
    s16 x32;
    u8 pad34[0x34];
    D_3CD878 *x68;
    u8 pad6C[0x54];
    V4_3CD878 qC0;
    V4_3CD878 vD0;
    V4_3CD878 vE0;
} M_3CD878;
extern s32 D_L01_001DF0F0;
extern f32 D_L01_001DF110;
extern f32 D_L01_001DF130;
extern s32 D_L01_001DF150;
extern s32 D_L01_001DF0B0;
extern s32 D_L01_001DF0A0;
extern s32 D_L01_001DF0A4;
extern s32 D_L01_001DF0A8;
extern u8 D_L01_001D66B0[8];
extern void fe_func_003C5180(void *, void *, s32);
extern u8 *fe_func_003C24B0(s32, s32);
extern void func_00388830(f32 *, void *, f32);
extern void fe_func_0038CE90(void *, void *, void *);
extern u8 *func_L01_0046B458(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 roll_kind,
                             s32 spin, void *velocity, f32 unk, s32 delay);
extern u8 *func_L01_00470C78(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 a3, s32 spin,
                             void *velocity, s32 t2, s32 t3, s16 arg8, s32 arg9);
extern void func_L01_0040C7A0(void *, void *);
extern M_3CC220 *D_L01_001EAA18[];
extern G_3CC220 D_L01_001EAA00;
extern void func_00388830(f32 *, void *, f32);
extern void func_L01_00443628(L_3CC220 *, M_3CC220 *, int, f32, f32 *);
extern void func_L01_004CB320(void);
extern void func_L01_004CB358(void);
extern int func_003CE740(int, void *, int, M_3CC220 *, L_3CC220 *);
extern void func_L01_00446978(M_3CC220 *, L_3CC220 *);
extern void func_L01_003CDDD8(void *, int, int, int, M_3CC220 *, int);
extern f32 D_L01_001DF160[2];
extern s32 D_L01_001DF170[2];
extern s32 D_L01_001DF180[2];
extern s32 D_L01_001DF190[2];
extern f32 fe_func_00382538(void);
extern void fe_func_003D9508(u8 *, s32, s32, s32, f32, f32, f32);
extern void func_L01_0040C948(u8 *, s32);
typedef int u128_003CDDD8 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003CDDD8;
extern s32 D_L01_001DF1A0;
extern s32 D_L01_001DF1A4;
extern s32 D_L01_001DF1A8;
extern f32 D_L01_001DF1AC;
extern f32 D_L01_001DF1B0;
extern f32 D_L01_001DF1B4;
extern f32 D_L01_001DF1B8;
extern f32 D_L01_001DF1BC;
extern f32 D_L01_001DF1C0;
extern f32 D_L01_001DF1C4;
extern f32 D_L01_001DF1C8;
extern f32 D_L01_001DF1CC;
extern f32 D_L01_001DF1D0;
extern f32 D_L01_001DF1D4;
extern V4_003CDDD8 D_L01_001E29C0_003CDDD8;
extern V4_003CDDD8 D_001A4EC0_003CDDD8;
extern u8 *D_L01_00221098[];
extern f32 func_L01_00443A18(f32, f32);
extern s32 fe_func_00382468(s32);
extern f32 fe_func_003824E0(f32, f32);
extern void fe_func_0038D890(void *, f32, void *, void *);
extern void func_00388830(f32 *, void *, f32);
extern void fe_func_0038CE20(void *, void *, f32);
extern f32 fe_func_00382538(void);
extern void fe_func_00382760(void *, f32, f32, f32);
extern s32 fe_func_00382498(s32, s32);
extern u8 *func_L01_0046B458(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 roll_kind,
                             s32 spin, void *velocity, f32 unk, s32 delay);
extern u8 *func_L01_004669B0(void *, f32, f32, f32, f32, s32, void *, u32, s32);
extern u8 *func_L01_004708C8(void *, void *, s32, s32, f32, f32, s32, s32, s32, s32, s32);
extern void func_L01_0043A778(s32, s32, u8 *);
extern s32 func_L01_0040F550(s32, s32, f32);
extern void func_L01_0040C8A0(u8 *, s32);
extern s32 D_L01_001DF0A8;
extern s32 D_L01_001DF0A0;
extern s32 D_L01_001DF0A4;
typedef int Q_3CE3D0 __attribute__((mode(TI)));
typedef struct {
    f32 v0[4];
    u8 pad10[4];
    f32 f14;
    s32 t18;
    s32 t1C;
    f32 f20;
    f32 f24;
} V_3CE3D0_003CE3D0;
typedef struct M_3CE3D0_003CE3D0 M_3CE3D0_003CE3D0;
struct M_3CE3D0_003CE3D0 {
    u8 pad0[0x10];
    u8 pos[0x10];
    u8 b20;
    u8 pad21[0x68 - 0x21];
    V_3CE3D0_003CE3D0 *vars;
    u8 pad6C[0xAA - 0x6C];
    s16 hAA;
    u8 padAC[0xB2 - 0xAC];
    s16 hB2;
    u8 padB4[0xB8 - 0xB4];
    M_3CE3D0_003CE3D0 *obj;
    u8 padBC[0xC0 - 0xBC];
    u8 rot[0x10];
};
extern f32 D_L01_001DF1DC_003CE3D0;
extern f32 D_L01_001DF1E0_003CE3D0;
extern f32 D_L01_001DF1E4_003CE3D0;
extern f32 D_L01_001DF1E8_003CE3D0;
extern f32 D_L01_001DF1EC_003CE3D0;
extern f32 D_L01_001DF1F4_003CE3D0;
extern f32 D_L01_001DF1F8_003CE3D0;
extern f32 D_L01_001DF204_003CE3D0;
extern f32 D_L01_001DF208_003CE3D0;
extern s32 D_L01_001DFB40_003CE3D0;
extern s32 D_001D545C;
extern M_3CC220 *D_L01_001EAA18_003CE3D0[];
extern void func_L01_00446760_003CE3D0(L_3CC220 *, M_3CC220 *, int, f32, f32 *);
extern void func_L01_004CB320_003CE3D0(void);
extern void func_L01_004CB358_003CE3D0(void);
extern int func_003CE740(int, void *, int, M_3CC220 *, L_3CC220 *);
extern int fe_func_0038CAD0(void *);
extern void func_003BD360(s32);
extern s32 func_L01_003FB640_003CE3D0(void *, s32, void *, f32);
extern void fe_func_003D4D00(void *, s32, void *, void *, f32);
extern s32 func_L01_003303B8_003CE3D0(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void fe_func_003A52A0(s32, s32, u8 *);
extern void func_L01_004450F0_003CE3D0(M3C7568 *, s32, s32);
extern void func_00388830(f32 *, void *, f32);
extern s32 fe_func_0038DC20(void *, f32);
extern void func_L01_003CE8A8_003CE3D0(M_3CE3D0_003CE3D0 *);
extern void func_L01_00404A10_003CE3D0(void *, void *);
typedef int W76Quad __attribute__((mode(TI)));
extern u8 *fe_func_003C24B0(int,int);
extern void func_L01_004450F0(void *,int,int);
extern float fe_func_0038CED8(void *);
extern float fe_func_0038D160(float,float);
extern void fe_func_0038D308(void *,void *);
extern float D_L01_001DF1D8;
extern int D_L01_001DF1F0;
typedef struct { W76Quad q0; int x10; float x14; int x18; int x1c; float x20; float x24; int x28; int x2c; } D_3CE780;


/* localdecomp:start func_L01_003CD580 */
typedef union Obj_3CEE90 { u8 b[0x100]; s16 h[0x80]; u16 uh[0x80]; s32 i[0x40]; f32 f[0x40]; union Obj_3CEE90 *ptr[0x40]; s128 q[0x10]; } Obj_3CEE90;
typedef union { u8 b[0x700]; s32 i[0x1C0]; f32 f[0x1C0]; } Vars_3CEE90;
typedef union { u8 b[0x2A00]; s32 i[0xA80]; Obj_3CEE90 *ptr[0xA80]; } Hero_3CEE90;
typedef struct { u8 pad[0x6C]; f32 f6C; f32 f70; u8 pad74[0xF0 - 0x74]; } Row_3CEE90;
extern Hero_3CEE90 D_001A4BE0;
extern u8 D_001D5470[8];
extern u8 D_001425C0[];
extern Row_3CEE90 D_L01_002C5640[];
__asm__(".extern D_001D5470, 16");
__asm__(".extern D_L01_001DF298, 4");
__asm__(".extern D_L01_001DF2A0, 4");
__asm__(".extern D_L01_001D6694, 4");
extern f32 D_L01_001DF298;
extern s32 D_L01_001DF2A0;
extern s32 D_L01_001D6694;
extern void func_L01_004A6DF8(void *, s32);
extern s32 func_L01_0050FF18(void);
extern void func_L01_00445CD8(void *);
extern void func_003C2868(void *);
extern void func_003BD9A0(void *, s32, void *);
extern void func_003BDA38(u8 *, s32, f32 *);
extern void func_00388E58(void *, void *);
extern void func_003BEBF8(void *, f32, f32);
extern void func_L01_00449008(void *, void *, void *, s32, f32);
extern void func_L01_00402498(void *, void *);
extern void func_L01_003CDCD0(u8 *);
extern void func_L01_003CE008(u8 *);

void func_L01_003CD580(Obj_3CEE90 *a0) {
    Vars_3CEE90 *v = (Vars_3CEE90 *)a0->ptr[0x68 / 4];
    s32 flag = 1;
    vu0_v4 m[4];
    L_3CC220 t;
    Row_3CEE90 *row;
    vu0_v4 *p1, *p3, *p70, *p80, *p90;
    L_3CC220 *tp;
    f32 rf;
    s32 n2;
    vu0_v4 q70;
    vu0_v4 q80;
    vu0_v4 q90;
    s32 i;
    u8 *p22;

    if (a0->b[0x20] == 0) {
        a0->b[0x30] = 0xFF;
        D_001A4BE0.b[0x25E6] = 1;
        if (D_001A4BE0.i[0x1228 / 4] != 9) {
            a0->i[0x98 / 4] = 0;
            a0->uh[0x34 / 2] = (a0->uh[0x34 / 2] | 0x41) & 0xEFFF;
            func_L01_004A6DF8(a0, 1);
            if ((Obj_3CEE90 *)D_001A4BE0.ptr[0x28D0 / 4] != a0) {
                a0->uh[0x96 / 2] = 0;
            } else {
                D_001A4BE0.ptr[0x28D0 / 4] = 0;
                func_003BD360((s32)a0);
                return;
            }
        } else {
            D_001A4BE0.ptr[0x1200 / 4]->uh[0x34 / 2] |= 0x80;
            a0->b[0x20] = 1;
            a0->uh[0x34 / 2] |= 0x100;
            a0->f[0x2C / 4] = a0->ptr[0x24 / 4]->f[0x24 / 4] * 0.3f * D_L01_001DF298;
            v->i[0x610 / 4] = 0x4096006B;
            v->i[0x614 / 4] = 0x450030;
            v->f[0x604 / 4] = 2.0f;
            v->f[0x608 / 4] = 2.0f;
            a0->uh[0x96 / 2] = 0;
        }
    }
    if (a0->b[0x20] != 1) {
        return;
    }
    if (a0->uh[0x96 / 2] < 200) {
        a0->uh[0x96 / 2] = a0->uh[0x96 / 2] + 1;
    }
    if (D_001A4BE0.i[0x1228 / 4] != 9) {
        a0->i[0x98 / 4] = 0;
        a0->uh[0x34 / 2] = (a0->uh[0x34 / 2] | 0x41) & 0xEFFF;
        func_L01_004A6DF8(a0, 1);
        if ((Obj_3CEE90 *)D_001A4BE0.ptr[0x28D0 / 4] == a0) {
            D_001A4BE0.ptr[0x28D0 / 4] = 0;
            func_003BD360((s32)a0);
            return;
        }
    } else {
        if (D_001A4BE0.b[0x25E4] == 1 || D_L01_001D6694 == 2 || (D_001A4BE0.b[0x25ED] != 0 && D_001A4BE0.i[0x25C4 / 4] != 0x37)) {
            a0->i[0x98 / 4] = 0;
            a0->uh[0x34 / 2] = (a0->uh[0x34 / 2] | 0x41) & 0xEFFF;
            func_L01_004A6DF8(a0, 1);
            return;
        }
        if ((func_L01_0050FF18() == 2 || D_001A4BE0.i[0x25C4 / 4] == 1 || D_001A4BE0.i[0x25C4 / 4] == 0x1D) && D_001A4BE0.b[0x121A] == 0) {
            a0->i[0x98 / 4] = 0;
            a0->uh[0x34 / 2] = (a0->uh[0x34 / 2] | 0x41) & 0xEFFF;
            func_L01_004A6DF8(a0, 1);
            flag = 0;
        } else {
            if (D_001A4BE0.b[0x25E4] == 3) {
                a0->i[0x98 / 4] = 0;
                a0->uh[0x34 / 2] = (a0->uh[0x34 / 2] | 0x41) & 0xEFFF;
                func_L01_004A6DF8(a0, 1);
                return;
            }
            if (D_001D5470[9] == 0) {
                a0->i[0x98 / 4] = 0;
                a0->uh[0x34 / 2] = (a0->uh[0x34 / 2] | 0x41) & 0xEFFF;
                func_L01_004A6DF8(a0, 1);
                D_001A4BE0.ptr[0x1200 / 4]->uh[0x34 / 2] &= 0xFF7F;
                if ((Obj_3CEE90 *)D_001A4BE0.ptr[0x28D0 / 4] == a0) {
                    D_001A4BE0.ptr[0x28D0 / 4] = 0;
                    func_003BD360((s32)a0);
                    return;
                }
            } else {
                D_001A4BE0.ptr[0x1200 / 4]->uh[0x34 / 2] |= 0x80;
                for (i = 0; i < 4; i++) {
                    if (D_001A4BE0.ptr[0x1E00 / 4 + i] != 0) {
                        D_001A4BE0.ptr[0x1E00 / 4 + i]->uh[0x34 / 2] |= 0x80;
                    }
                }
                a0->uh[0x34 / 2] &= 0xFFBE;
                a0->uh[0x34 / 2] |= a0->ptr[0x24 / 4]->uh[0x44 / 2] & 0x1000;
                a0->i[0x98 / 4] = a0->ptr[0x24 / 4]->i[0x10 / 4];
            }
        }
    }
    if (v->i[0x620 / 4] < 6) {
        v->i[0x620 / 4] = v->i[0x620 / 4] + 1;
    }
    if (D_001A4BE0.i[0x1228 / 4] == 9) {
        a0->q[0x10 / 16] = D_001A4BE0.ptr[0x1200 / 4]->q[0x10 / 16];
        a0->q[0xC0 / 16] = D_001A4BE0.ptr[0x1200 / 4]->q[0xC0 / 16];
        a0->q[0xD0 / 16] = D_001A4BE0.ptr[0x1200 / 4]->q[0xD0 / 16];
        a0->q[0xE0 / 16] = D_001A4BE0.ptr[0x1200 / 4]->q[0xE0 / 16];
        a0->q[0xF0 / 16] = D_001A4BE0.ptr[0x1200 / 4]->q[0xF0 / 16];
        func_L01_00445CD8(&a0->b[0xC0]);
        func_003C2868(a0);
    } else {
        func_003BD9A0(D_001A4BE0.ptr[0x25C0 / 4], 0, m);
        a0->q[0x10 / 16] = *(s128 *)&m[3];
        func_00388E58(&a0->b[0xC0], m);
        func_L01_00445CD8(&a0->b[0xC0]);
        func_003C2868(a0);
    }
    if ((D_001A4BE0.i[0x25C4 / 4] - 0x13 < 2U || D_001A4BE0.b[0x121A] != 0) && a0->uh[0x96 / 2] >= 11) {
        func_003BEBF8(&v->f[0x604 / 4], 3.5f, 0.100000009f);
        func_003BEBF8(&v->f[0x608 / 4], 1.5f, 0.100000009f);
        func_003BDA38((u8 *)a0, 2, (f32 *)&m[0]);
        p1 = &m[1];
        func_003BDA38((u8 *)a0, 3, (f32 *)p1);
        vec_sub_ba(&m[2], &m[0], &m[1]);
        func_00388830((f32 *)&m[2], &m[2], v->f[0x608 / 4]);
        vec_add_ba(&m[1], &m[2], &m[0]);
        p3 = &m[3];
        n2 = D_L01_001DF2A0 - 2;
        p22 = (u8 *)(((v->i[0x60C / 4] + n2) % D_L01_001DF2A0) * 16) + (s32)v;
        vec_sub_ab(&m[3], &v->b[v->i[0x60C / 4] * 16], p22);
        func_00388830((f32 *)p3, p3, 2.5f);
        m[3].z = 1.0f;
        m[3].w = 5627.9248f;
        row = &D_L01_002C5640[D_001425C0[9]];
        rf = row->f6C;
        if (D_001A4BE0.i[0x25C4 / 4] == 0x14) {
            rf = row->f70;
        }
        tp = &t;
        func_L01_00443628(tp, (M_3CC220 *)a0, 0x10000, rf, (f32 *)p3);
        t.b19 = 1;
        t.h1A = a0->h[0xAA / 2];
        t.b18 = 0;
        func_003CE740((int)&m[0], p1, 9, (M_3CC220 *)a0, tp);
        p80 = &q80;
        p90 = &q90;
        p70 = &q70;
        vec_sub_ba(&q90, p22, &D_001A4BE0.b[0x80]);
        vec_sub_ba(&q70, &m[1], &D_001A4BE0.b[0x80]);
        func_L01_00449008(p80, p90, p70, 0, 0.2f);
        vec_add_ab(&q80, &q80, &D_001A4BE0.b[0x80]);
        func_003CE740((int)&m[0], p80, 9, (M_3CC220 *)D_001A4BE0.ptr[0x25C0 / 4], tp);
        func_L01_00449008(p80, p90, p70, 0, 0.4f);
        vec_add_ab(&q80, &q80, &D_001A4BE0.b[0x80]);
        func_003CE740((int)&m[0], p80, 9, (M_3CC220 *)D_001A4BE0.ptr[0x25C0 / 4], tp);
        func_L01_00449008(p80, p90, p70, 0, 0.6f);
        vec_add_ab(&q80, &q80, &D_001A4BE0.b[0x80]);
        func_003CE740((int)&m[0], p80, 9, (M_3CC220 *)D_001A4BE0.ptr[0x25C0 / 4], tp);
        func_L01_00449008(p80, p90, p70, 0, 0.8f);
        vec_add_ba(&q80, &q80, &D_001A4BE0.b[0x80]);
        func_003CE740((int)&m[0], p80, 9, (M_3CC220 *)D_001A4BE0.ptr[0x25C0 / 4], tp);
        func_003CE740((int)&m[0], p22, 9, (M_3CC220 *)D_001A4BE0.ptr[0x25C0 / 4], tp);
    } else {
        func_003BEBF8(&v->f[0x604 / 4], 1.75f, 0.100000009f);
        func_003BEBF8(&v->f[0x608 / 4], 2.0f, 0.100000009f);
    }
    if (D_001A4BE0.i[0x1228 / 4] == 9 && flag != 0) {
        func_L01_00402498(func_L01_003CDCD0, a0);
    }
    func_L01_003CE008((u8 *)a0);
}
/* localdecomp:end func_L01_003CD580 */
