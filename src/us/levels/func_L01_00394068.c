/* NTSC-U counterpart of func_L01_003954E0 (src/levels/shared/L01_00391F98.c). */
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

extern G391938B D_001CFEC0;
extern void fe_func_0038AF30(s32, s32, s32, s32, s32);
extern f32 func_L01_004451A8(f32);
extern void func_L01_00391EC8(void *);
extern void fe_func_0038CE20(f32 *, f32 *, f32);
#include "vu0.h"
typedef struct { u8 pad[0x140]; f32 x_140, y_144, z_148, w_14C; } Camera_00392130;
extern Camera_00392130 D_L01_001E2880_00392130;
extern void func_L01_00392040_00392130(u8 *pkt);
extern unsigned long fe_func_00389598(s32);
extern float fe_func_0038D160(float a, float b);
extern f32 fe_func_0038CF38(void *, void *);
extern void fe_func_0038D328(float *matrix, float *quat);
extern void fe_func_0038CF68(void *dst, void *src, f32 scale);
extern void fe_func_003D2DA0(void *pkt, f32 *matrix, s32 mode);
extern void func_L01_003920C8(f32 *m, f32 s);
typedef struct {
    u8 p0[0x10];
    f32 f10;
    s32 f14;
    f32 f18;
    s32 f1C;
    u8 p20[4];
    s32 f24;
    s32 f28;
} St_392328;
typedef struct {
    u8 p0[0x10];
    vu0_v4 pos;
    u8 b20;
    u8 p21[0x34 - 0x21];
    u16 h34;
    u8 p36[0x68 - 0x36];
    St_392328 *s;
    u8 p6C[0xAA - 0x6C];
    s16 hAA;
} Mb_392328;
typedef struct {
    u8 p0[0x30];
    s32 f30;
    u8 p34[4];
    s32 f38;
} G_392328;
typedef struct {
    u8 p0[0x7C];
    s32 f7C;
} Pt_392328;
typedef struct {
    vu0_v4 v;
    u8 p10[8];
    u8 b18;
    u8 b19;
    u16 h1A;
    u8 p1C[4];
    s32 f20;
} Info_392328;
typedef struct {
    u8 p0[0x25C0];
    Mb_392328 *f25C0;
} H_392328;
typedef struct {
    u8 p0[0x20];
    f32 f20;
    u8 p24[4];
    s32 f28;
    s32 f2C;
} T_392328;
extern void func_L01_004C6EC8(void *, void *);
extern s32 func_L01_004572B0(void *, s32, void *);
extern char *func_L01_00457480(s32, s32);
extern void fe_func_003C5180(void *, void *, s32);
extern void func_L01_0044BB30(void *, void *, f32, f32, s32);
extern void func_L01_00392A90_00392328(void *, void *);
extern s32 fe_func_003D4D00(void *, s32, void *, void *, f32);
extern s32 fe_func_0038CAD0(void *);
extern void *fe_func_00382348(void *);
extern void fe_func_0038CF68(void *, void *, f32);
extern void func_L01_00443628(void *, void *, s32, void *, f32);
extern void func_L01_0031AC38(void *, s32, s32);
typedef struct { u8 pad[0x6C]; f32 damage; u8 pad70[0x80]; } Gun_392328;
extern Gun_392328 D_L01_002C5600_00392328[];
extern u8 D_001425C0_00392328[];
extern void func_L01_00443840(void *, void *);
extern void func_L01_00404A10_00392328(void *, void *);
extern void func_L01_00393DA8(s32);
extern s32 func_L01_00454168(s32, s32);
extern void func_L01_00392A80(void);
extern void fe_func_003C2880(u8 *);
extern s32 func_L01_00459590(V_003919E0 *, s32, f32);
extern void func_L01_00392E28(u8 *);
extern void func_L01_00393C80(u8 *, s32, V_003919E0 *, V_003919E0 *, f32);
extern u8 *D_L01_001E2018_00392328_b;
extern G_392328 *D_L01_001E2018_00392328;
extern Pt_392328 *D_L01_001E201C_00392328;
extern s32 *D_L01_001E2020_00392328;
extern T_392328 D_L01_001E2A40_00392328;
extern Mb_392328 *D_L01_001EEA80_00392328[];
extern u8 D_001A4BE0[];
extern f32 D_L01_001DDFFC_00392328;
extern f32 D_L01_001DDFF8_00392328;
typedef int u128_392908 __attribute__((mode(TI)));
typedef struct {
    u128_392908 origin;
} DreadVars_392908;
typedef struct {
    u8 pad_0[0x10];
    u128_392908 position;
    s8 state;
    u8 pad_21[0x30 - 0x21];
    u8 update_dist;
    u8 drawn;
    u16 draw_dist;
    u16 mode_flags;
    u8 pad_36[0x68 - 0x36];
    DreadVars_392908 *vars;
    u8 pad_6C[0xC0 - 0x6C];
    u128_392908 matrix[3];
    u128_392908 rotation;
} Moby_392908;
extern s32 D_L01_001DE000;
extern u8 *D_001A71A0[];
extern void *fe_func_003C24B0(s32 class_id, s32 flags);
extern void fe_func_0038D308(u8 *, u8 *);
extern void fe_func_003C5180(void *position, void *normal, s32 flags);
extern void fe_func_0038CF68(void *out, void *in, f32 length);
extern void fe_func_0038CE90(f32 *, f32 *, f32 *);
extern f32 fe_func_0038CE68(f32 *, f32 *);
extern f32 fe_func_0038D0B0(f32 angle);
extern void fe_func_0038CE20(f32 *, f32 *, f32);
extern f32 fe_func_0038D098(f32);
extern void fe_func_0038D810(void *quat, void *matrix);
extern void fe_func_0038D5F0(void *a0, void *a1, void *a2);
extern void fe_func_003C2880(u8 *);
extern s32 D_L01_001DE000;
extern u8 *D_L01_001E2018;
#include "vu0.h"
extern vu0_v4 D_L01_001E2A40;
extern G391938A D_001A1ED0;
extern G391938B D_001CFEC0;
extern void fe_func_003A9440(s32, unsigned long);
extern void fe_func_0038AF30(s32, s32, s32, s32, s32);
extern void func_L01_00393E90(s32 id);
extern void func_L01_00392D80(M391938 *m);
extern s32 func_L01_00454168(s32, s32);
extern void func_L01_00392A80(void);
extern void fe_func_003C2880(u8 *);
extern s32 func_L01_00459590(V_003919E0 *, s32, f32);
extern void func_L01_00392F08(u8 *);
extern void func_L01_00393150(u8 *);
extern void func_L01_00393390(u8 *);
extern void func_L01_003937E8(u8 *);
#include "vu0.h"
typedef struct {
    vu0_v4 m[4];
    s32 c40, c44, c48, c4C;
    f32 uv[4][2];
    long x70, x78, x80, x88;
} S_311DE8_00392F08;
extern unsigned long fe_func_00389598(s32);
extern void fe_func_003C5180(void *, void *, s32);
extern void fe_func_0038CE20_00392F08(void *, void *, f32);
extern void fe_func_0038D000(void *, void *, void *);
extern void fe_func_0038CF68(void *, void *, f32);
extern void fe_func_003D2DA0(void *, f32 *, s32);
extern s32 D_L01_001DE004_00392F08, D_L01_001DE008_00392F08, D_L01_001DE00C_00392F08, D_L01_001DE010_00392F08, D_L01_001DE014_00392F08, D_L01_001DE018_00392F08, D_L01_001DE01C_00392F08;
extern f32 D_L01_001DE020_00392F08;
extern s16 D_L01_002B7070_00392F08[][4][2];
extern vu0_v4 D_L01_002B6B70_00392F08[];
extern f32 D_L01_002B7470_00392F08[][2];
#include "vu0.h"
typedef struct {
    vu0_v4 m[4];
    s32 c40, c44, c48, c4C;
    f32 uv[4][2];
    long x70, x78, x80, x88;
} S_312030_00393150;
extern unsigned long fe_func_00389598(s32);
extern void fe_func_003C5180(void *, void *, s32);
extern void fe_func_0038CE20_00393150(void *, void *, f32);
extern void fe_func_0038D000(void *, void *, void *);
extern void fe_func_0038CF68(void *, void *, f32);
extern void fe_func_003D2DA0(void *, f32 *, s32);
extern s32 D_L01_001DE004_00393150, D_L01_001DE008_00393150, D_L01_001DE00C_00393150, D_L01_001DE010_00393150, D_L01_001DE014_00393150, D_L01_001DE018_00393150, D_L01_001DE01C_00393150;
extern f32 D_L01_001DE020_00393150;
extern s16 D_L01_002B7070_00393150[][4][2];
extern vu0_v4 D_L01_002B6B70_00393150[];
extern f32 D_L01_002B7470_00393150[][2];
#include "vu0.h"
typedef struct {
    vu0_v4 m[4];
    s32 c[4];
    f32 uv[4][2];
    long x70, x78, x80, x88;
} S_312270_00393390;
extern unsigned long fe_func_00389598(s32);
extern void fe_func_0038CE20_00393390(void *, void *, f32);
extern void fe_func_0038D000(void *, void *, void *);
extern void fe_func_0038CF68(void *, void *, f32);
extern void fe_func_003D2DA0(void *, f32 *, s32);
extern f32 fe_func_0038D098(f32);
extern void fe_func_0038CE90_00393390(void *, void *, void *);
extern f32 fe_func_0038CE68_00393390(void *, void *);
extern s32 D_L01_001DE024_00393390, D_L01_001DE028_00393390, D_L01_001DE02C_00393390, D_L01_001DE030_00393390, D_L01_001DE034_00393390, D_L01_001DE038_00393390, D_L01_001DE03C_00393390;
extern f32 D_L01_001DE040_00393390, D_L01_001DDFF8_00393390, D_L01_001DDFFC_00393390;
extern s16 D_L01_002B8400_00393390[][4][2];
extern vu0_v4 D_L01_002B7720_00393390[];
extern f32 D_L01_002B9180_00393390[][2];
extern vu0_v4 D_L01_001E2A40_00393390;
#include "vu0.h"
typedef struct {
    vu0_v4 m[4];
    s32 c[4];
    f32 uv[4][2];
    long x70, x78, x80, x88;
} S_3126C8_003937E8;
extern unsigned long fe_func_00389598(s32);
extern void fe_func_0038CE20_003937E8(void *, void *, f32);
extern void fe_func_0038D000(void *, void *, void *);
extern void fe_func_0038CF68(void *, void *, f32);
extern void fe_func_003D2DA0(void *, f32 *, s32);
extern f32 fe_func_0038CED8(void *);
extern f32 func_L01_004451A8_003937E8(f32);
extern void fe_func_0038CE90_003937E8(void *, void *, void *);
extern f32 fe_func_0038CE68_003937E8(void *, void *);
extern u8 *func_L01_00393EF8_003937E8(s32, s32, f32, f32, void *);
extern s32 D_L01_001DE044_003937E8, D_L01_001DE048_003937E8, D_L01_001DE04C_003937E8, D_L01_001DE050_003937E8, D_L01_001DE054_003937E8, D_L01_001DE058_003937E8, D_L01_001DE05C_003937E8;
extern f32 D_L01_001DE060_003937E8, D_L01_001DDFFC_003937E8;
extern s16 D_L01_002BA0E0_003937E8[][4][2];
extern vu0_v4 D_L01_002B9880_003937E8[];
extern f32 D_L01_002BA9E0_003937E8[][2];
extern vu0_v4 D_L01_001E2A40_003937E8;
extern s32 D_L01_001E2018_003937E8;
extern u8 **D_L01_001E2020_003937E8;
#include "vu0.h"
extern u8 *D_L01_001E2018;
extern u8 *D_L01_001E2018;
extern s32 fe_func_0038CAD0(void *);
extern s32 func_0013D3E0(void);
extern u8 *func_L01_00393EF8(void *, s32, f32, f32, void *);
extern void func_L01_00394390(void *);
extern void func_L01_003946B8(s32 id);
extern u8 *D_L01_001E2018;
#include "vu0.h"
typedef vu0_v4 V_00393EF8;
typedef vu0_q Q_00393EF8;
typedef struct { V_00393EF8 axis,dir,pos; char p30[8]; int active; float size; int n0,n1; } Source_00393EF8;
typedef struct { V_00393EF8 pos,dir; float f20,f24,f28,f2c,f30,f34,f38,f3c,f40,f44,f48,f4c; int f50,f54,f58,f5c,f60,color64,color68,color6c,mode,f74,type; Source_00393EF8 *owner; } Particle_00393EF8;
extern Particle_00393EF8 *D_L01_001E201C_00393EF8;
extern int fe_func_00382498(int,int);
extern float fe_func_00382538(void),fe_func_003824E0(float,float),func_L01_00443A18(float,float);
extern void fe_func_0038D890(void *,void *,void *,float),fe_func_0038CF68(void *,void *,float);
#include "vu0.h"
typedef struct {
    vu0_v4 pos, velocity;
    f32 f20,scale,spin_start,spin,spin_end,angle,length_start,length,length_end,size_start,size,size_end;
    s32 f50,timer,duration,count_start,count,color_start,color,color_end,f70,state,mode;
    u8 *owner;
} Particle_00394390;
extern S_393258 *D_L01_001E201C;
extern S_393258 *D_L01_001E201C;
extern void func_L01_00394828(S_393258 *a0, f32 f12, s32 a1, s32 a2, f32 f13, s32 a3, s32 t0, f32 f14);
extern void fe_func_0038CE20(f32 *, f32 *, f32);
#include "vu0.h"
typedef struct {
    f32 m[16];
    u32 c40[4];
    u8 pad50[0x70 - 0x50];
    unsigned long d70;
    unsigned long d78;
    unsigned long d80;
    unsigned long d88;
} Packet_00394828;
extern f32 D_L01_001E2A40_00394828[];
extern void func_L01_00394738_00394828(u8 *);
extern unsigned long fe_func_00389598(s32);
extern f32 fe_func_0038D160(f32, f32);
extern f32 fe_func_0038CF38(void *, void *);
extern void fe_func_0038D328(f32 *, f32 *);
extern void fe_func_0038CF68(void *dst, void *src, f32 s);
extern void func_L01_003947C0_00394828(f32 *m, f32 s);
extern void fe_func_003D2DA0(void *, f32 *, s32);
typedef struct { s128 direction; s128 origin; u8 pad20[0x10]; f32 random; s32 timer; s32 owner; f32 value; s32 kind; s32 zero44; s32 zero48; s32 effect; } Vars_003949E8;
typedef struct { u8 pad0[0x10]; s128 position; u8 state; u8 pad21[0xf]; u8 update; u8 pad31; u16 distance; u16 flags; u8 pad36[0x32]; Vars_003949E8 *vars; u8 pad6c[0x2c]; s32 zero98; } Moby_003949E8;
extern void *fe_func_003C24B0(s32 class_id, s32 flags);
extern f32 fe_func_00382538(void);
extern s32 func_L01_004C85C8(void *moby, void *a1, f32 a2, f32 a3, f32 a4);
extern void func_L01_004AA7E8(void *, s32);
#include "vu0.h"
extern s32 D_L01_001DFB40;
extern u8 D_0014263F[];
extern u8 D_L01_002C5600_00394AF0[][240];
typedef struct { u8 pad[0x20]; f32 strength; s32 pad24; s32 frames, timer; } Effect_00394AF0;
extern Effect_00394AF0 D_L01_001E2A40_00394AF0;
extern s32 D_L01_001D673C;
extern vu0_q D_L01_001EAA20;
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_395020;
typedef struct { u8 pad0[0xD4]; u8 *puff_tex; u8 pad1[0x184 - 0xD8]; u8 *rock_tex; } S_221098_395020;
extern f32 D_L01_001DE088;
extern f32 D_L01_001DE08C;
extern S_221098_395020 D_L01_00221098_00395020;
extern s32 D_001D545C;
extern void func_L01_00443B88(V4_395020 *v, f32 a, f32 b);
extern f32 fe_func_003824E0(f32 a, f32 b);
extern f32 func_L01_00443A18(f32 a, f32 b);
extern s32 fe_func_00382468(s32 a);
extern u8 *func_L01_004713C8(void *pos, V4_395020 *vel, s32 life, s32 col, s32 d, s32 e, s32 f, f32 a, f32 b, s32 g, f32 c);
extern S_221098_395020 D_L01_00221098_00395288;
extern s32 D_L01_001DE090;
extern f32 D_L01_001DE094;
extern f32 D_L01_001DE098;
extern f32 D_L01_001DE09C;
extern s32 fe_func_00382498(s32 a, s32 b);


/* localdecomp:start func_L01_00394068 */
#include "vu0.h"
typedef struct {
    vu0_v4 vel;                 /* 0x00 */
    vu0_v4 trail[3];            /* 0x10 */
    vu0_v4 normal;              /* 0x40 */
    s32 timer;                  /* 0x50 */
    f32 f54;                    /* 0x54 */
    f32 f58;                    /* 0x58 */
    s32 f5C;
    s32 f60;                    /* 0x60 */
    s32 f64;                    /* 0x64 */
    s32 effect;                 /* 0x68 */
    s32 stuck;                  /* 0x6C */
    s32 mode;                   /* 0x70 */
    void *target;               /* 0x74 */
} St_3954E0;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;                 /* 0x10 */
    u8 state;                   /* 0x20 */
    u8 pad21[0x2C - 0x21];
    f32 f2C;                    /* 0x2C */
    u8 pad30[4];
    u16 flags;                  /* 0x34 */
    u8 pad36[0x68 - 0x36];
    St_3954E0 *vars;            /* 0x68 */
    u8 pad6C[0x78 - 0x6C];
    s32 color;                  /* 0x78 */
    u8 pad7C[0xB8 - 0x7C];
    s32 fB8;                    /* 0xB8 */
    u8 padBC[4];
    u8 fC0[0x10];               /* 0xC0 */
} M_3954E0;
typedef struct {
    u8 pad0[0x18];
    u8 *obj;                    /* 0x18 */
    u8 pad1C[4];
    vu0_v4 pos;                 /* 0x20 */
    u8 pad30[0x10];
    vu0_v4 normal;              /* 0x40 */
} Hit_3954E0;
typedef struct { u8 pad0[0x6C]; f32 damage; u8 pad70[0xF0 - 0x70]; } Dmg_3954E0;
typedef struct {
    vu0_v4 dir;                 /* 0x00 */
    u8 f10[0x18 - 0x10];
    s8 kind;                    /* 0x18 */
    u8 one;                     /* 0x19 */
    u16 type;                   /* 0x1A */
    u8 pad1C[4];
    s32 f20;                    /* 0x20 */
} HitInfo_3954E0;
extern Hit_3954E0 D_L01_001EAA80;
extern Dmg_3954E0 D_L01_002C5640[];
extern u8 D_001425C0[];
extern u8 D_L01_001D66B0;
extern f32 D_L01_001DE104;
__asm__(".extern D_L01_001DE104, 4");
extern void func_L01_00395990(void *);
extern void func_L01_004C4AD8(s32, void *, s32);
extern void func_L01_004C74C0(void *, void *, s32);
extern void func_L01_004C4190(void *, void *, f32);
extern void func_L01_004C7010(void *, void *, f32, f32, f32);
extern void func_L01_004C4AB8(s32);
extern void func_L01_004026A0(void *, void *);
extern f32 fe_func_0038CEA8();
extern void fe_func_0038CDF8(void *, void *, void *, f32);
extern f32 fe_func_0038DAB8(f32, f32);
typedef struct { u8 pad0[0x16B0]; s32 f16B0; } G_3954E0;
extern G_3954E0 D_001A4BE0_003954E0;
extern s32 fe_func_003D3CB0(void *, void *, s32, void *, s32);
extern s32 func_L01_003F9498(void *, s32, void *, f32);
extern void func_L01_00443648(void *, void *, f32, f32, f32, s32, s32, s32, s32);
extern void func_L01_0032FE90(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00463938(void *, void *, s32, f32, f32);
extern void func_L01_00395700(void *, s32, void *, void *, f32);
extern u8 *func_L01_004633E8(void *, s32, void *, u32, f32, f32, f32, f32, s32);
extern void func_L01_0046F288(void *, void *, void *, s32, s32, s32, s32, s32, f32, s32, s32);
extern void func_L01_00395E00(void *, u32, f32, s32, f32, s32, s32, void *);

void func_L01_00394068(M_3954E0 *self) {
    St_3954E0 *st = self->vars;
    u8 *obj;
    vu0_v4 *pos2;
    vu0_v4 old;         /* 0x90 */
    vu0_v4 to;          /* 0xA0 */
    vu0_v4 step;        /* 0xB0 */
    union { vu0_v4 v; s32 i[4]; } c0;  /* 0xC0 */
    vu0_v4 d0;          /* 0xD0 */
    HitInfo_3954E0 info;/* 0xE0 */
    vu0_v4 v110;        /* 0x110 */
    s32 i, k, n, g, hitp;
    f32 f;
    u8 *p, *q;

    if (self->state != 0) {
        func_L01_004C6EC8(&self->pos, &self->pos);
        for (i = 0; i < 3; i++) {
            func_L01_004C6EC8(&st->trail[i], &st->trail[i]);
        }
    }

    switch (self->state) {
    case 0:
        for (i = 0; i < 3; i++) {
            *(vu0_q *)&st->trail[i] = *(vu0_q *)&self->pos;
        }
        self->state = 1;
        if (D_001A4BE0_003954E0.f16B0 != 0) {
            func_L01_004C7010(st, &self->pos, fe_func_0038CEA8(st), 30.0f, 1.39626336f);
        }
    case 1:

        {
            vu0_v4 *pos = &self->pos;
            old = *pos;
        }
        func_L01_004C4AD8(st->effect, st, 0);
        vec_add_ab(&self->pos, &self->pos, &st->vel);
        if (st->target != 0) {
            func_L01_004C74C0(&c0.v, st->target, 0);
            vec_sub_ba(&to, &c0.v, &self->pos);
            fe_func_0038CF68(&step, &to, 0.300000012f);
            vec_add_ab(&self->pos, &self->pos, &step);
        }
        func_L01_004C6EC8(&self->pos, &self->pos);
        func_L01_004C4190(&self->pos, st, D_L01_001DE104 * 0.000277777785f);
        for (i = 2; i > 0; i--) {
            fe_func_0038CDF8(&st->trail[i], &st->trail[i], &st->trail[i - 1], 0.200000003f);
        }
        *(vu0_q *)&st->trail[0] = *(vu0_q *)&self->pos;
        st->f54 = fe_func_0038DAB8(st->f54, st->f58);
        qzero(&to);
        to.y = st->f54 * 0.5f;
        to.x = st->f54 * 0.25f;
        to.z = st->f54 * 0.375f;
        fe_func_0038D308(self->fC0, (u8 *)&to);
        g = fe_func_00382498(0x7F, 0xFF);
        self->color = ((g << 16) + (g << 8) + g) | 0x7F000000;
        fe_func_0038CE20((f32 *)&step, (f32 *)st, -0.125f);
        if (func_0013D3E0() % 10 == 0) {
            qzero(&d0);
            c0.v.x = self->pos.x + fe_func_003824E0(-0.150000006f, 0.150000006f);
            c0.v.y = self->pos.y + fe_func_003824E0(-0.150000006f, 0.150000006f);
            c0.v.z = self->pos.z + fe_func_003824E0(-0.150000006f, 0.150000006f);
            d0.x = fe_func_003824E0(-0.0250000004f, 0.0250000004f);
            d0.y = fe_func_003824E0(-0.0250000004f, 0.0250000004f);
            d0.z = fe_func_003824E0(0.0f, 0.0250000004f);
            fe_func_0038CF68(&d0, &d0, 0.0500000007f);
            func_L01_00463938(&c0.v, &d0, 0, -1.0f, 0.0f);
        }
        if (fe_func_0038CAD0(&st->timer) != 0) {
            goto destroy;
        }
        if (fe_func_003D3CB0(&old, &self->pos, 0, self, 0) != 0) {
            hitp = 1;
        } else {
            hitp = func_L01_003F9498(&self->pos, 0, self, 0.0500000007f) != 0;
        }
        if (hitp) {
            obj = D_L01_001EAA80.obj;
            if (obj != 0) {
                if ((*(unsigned long *)(obj + 0x30) & 0x500000000000UL) && obj != D_001A71A0[0]
                    && *(s16 *)(obj + 0xAA) != 0x5C9) {
                    vec_sub_ba(&c0.v, obj + 0x10, D_001A71A0[0] + 0x10);
                    fe_func_0038CF68(&c0.v, &c0.v, 1.0f);
                    fe_func_0038CF68(&info, &info, 1.0f);
                    func_L01_00443628(&info, self, 0x1110000, &c0.v, (D_L01_002C5640 + D_001425C0[0x87])->damage);
                    *(vu0_q *)&info.dir = *(vu0_q *)&c0.v;
                    info.dir.w = 5627.9248f;
                    info.kind = 5;
                    info.f20 = 1;
                    info.one = 1;
                    info.type = *(u16 *)(D_L01_001EAA80.obj + 0xAA);
                    func_L01_00443840(D_L01_001EAA80.obj, &info);
                    func_L01_0031AC38(D_L01_001EAA80.obj, 0x87, self->fB8);
                    *(vu0_q *)&d0 = *(vu0_q *)(D_L01_001EAA80.obj + 0x10);
                    *(vu0_q *)&self->pos = *(vu0_q *)&D_L01_001EAA80.pos;
                    self->state = 2;
                    d0.z += 5.0f;
                    *(vu0_q *)&c0.v = *(vu0_q *)&d0;
                    c0.v.z -= 10.0f;
                    if (st->mode != 0) {
                        func_L01_00443648(self, &self->pos, 2.0f, (D_L01_002C5640 + D_001425C0[0x57])->damage, 1.0f, 0x10000, 0, 1, 0);
                        func_L01_0032FE90(&self->pos, 0, 10, 10, 10, 10, 10, 1, 0.899999976f, 0.0f, 0.0f, 2.0f,
                            1, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                    } else {
                        func_L01_0032FE90(&self->pos, 0, 10, 10, 10, 10, 10, 1, 0.899999976f, 0.0f, (D_L01_002C5640 + D_001425C0[0x87])->damage, 3.0f,
                            1, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                    }
                    self->flags |= 0x41;
                    *(vu0_q *)&st->normal = *(vu0_q *)&D_L01_001EAA80.normal;
                    st->stuck = 1;
                    for (i = 0; i < 3; i++) {
                        fe_func_0038CF68(&v110, &D_L01_001EAA80.normal, fe_func_003824E0(0.166666672f, 0.333333343f));
                        v110.x += fe_func_003824E0(-0.150000006f, 0.150000006f);
                        v110.y += fe_func_003824E0(-0.150000006f, 0.150000006f);
                        v110.z += fe_func_003824E0(-0.150000006f, 0.150000006f);
                        fe_func_0038CF68(&v110, &v110, fe_func_003824E0(0.0333333351f, 0.100000009f));
                        func_L01_00463938(&self->pos, &v110, 0, -1.0f, 0.0f);
                    }
                } else {
                    *(vu0_q *)&self->pos = *(vu0_q *)&D_L01_001EAA80.pos;
                    self->state = 2;
                    if (st->mode != 0) {
                        func_L01_00443648(self, &self->pos, 2.0f, (D_L01_002C5640 + D_001425C0[0x57])->damage, 1.0f, 0x10000, 0, 1, 0);
                        func_L01_0032FE90(&self->pos, 0, 10, 10, 10, 10, 10, 1, 0.899999976f, 0.0f, 0.0f, 2.0f,
                            1, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                    } else {
                        func_L01_0032FE90(&self->pos, 0, 10, 10, 10, 10, 10, 1, 0.899999976f, 0.0f, (D_L01_002C5640 + D_001425C0[0x8B])->damage, 3.0f,
                            1, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                    }
                    self->flags |= 0x41;
                    *(vu0_q *)&st->normal = *(vu0_q *)&D_L01_001EAA80.normal;
                    for (i = 0; i < 6; i++) {
                        fe_func_0038CF68(&c0.v, &D_L01_001EAA80.normal, fe_func_003824E0(0.166666672f, 0.333333343f));
                        c0.v.x += fe_func_003824E0(-0.150000006f, 0.150000006f);
                        c0.v.y += fe_func_003824E0(-0.150000006f, 0.150000006f);
                        c0.v.z += fe_func_003824E0(-0.150000006f, 0.150000006f);
                        fe_func_0038CF68(&c0.v, &c0.v, fe_func_003824E0(0.0333333351f, 0.100000009f));
                        func_L01_00463938(&self->pos, &c0.v, 0, -1.0f, 0.0f);
                    }
                }
            } else {
                *(vu0_q *)&self->pos = *(vu0_q *)&D_L01_001EAA80.pos;
                self->state = 2;
                if (st->mode != 0) {
                    func_L01_00443648(self, &self->pos, 2.0f, (D_L01_002C5640 + D_001425C0[0x57])->damage, 1.0f, 0x10000, 0, 1, 0);
                    func_L01_0032FE90(&self->pos, 0, 10, 10, 10, 10, 10, 1, 0.899999976f, 0.0f, 0.0f, 2.0f,
                        1, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                } else {
                    func_L01_0032FE90(&self->pos, 0, 10, 10, 10, 10, 10, 1, 0.899999976f, 0.0f, (D_L01_002C5640 + D_001425C0[0x8B])->damage, 3.0f,
                        1, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                }
                self->flags |= 0x41;
                *(vu0_q *)&st->normal = *(vu0_q *)&D_L01_001EAA80.normal;
                for (i = 0; i < 6; i++) {
                    fe_func_0038CF68(&c0.v, &D_L01_001EAA80.normal, fe_func_003824E0(0.166666672f, 0.333333343f));
                    c0.v.x += fe_func_003824E0(-0.150000006f, 0.150000006f);
                    c0.v.y += fe_func_003824E0(-0.150000006f, 0.150000006f);
                    c0.v.z += fe_func_003824E0(-0.150000006f, 0.150000006f);
                    fe_func_0038CF68(&c0.v, &c0.v, fe_func_003824E0(0.0333333351f, 0.100000009f));
                    func_L01_00463938(&self->pos, &c0.v, 0, -1.0f, 0.0f);
                }
            }
            st->timer = 15;
            func_L01_00395700(self, 15, &self->pos, &D_L01_001EAA80.normal, 0.0833333358f);
        }
        break;
    case 2: {
        f32 f1, f2, f3, f4;
        c0.i[0] = 0x44;
        c0.i[1] = 0x48;
        fe_func_0038CF68(&d0, st, 3.0f);
        pos2 = &self->pos;
        vec_add_ab(&d0, &d0, pos2);
        fe_func_0038CE90((f32 *)&info, (f32 *)pos2, (f32 *)&d0);
        fe_func_0038CF68(&info, &info, 2.0f);
        fe_func_0038D890(&info, &info, st, fe_func_00382538());
        f1 = fe_func_003824E0(0.00833333377f, 0.0500000045f);
        func_L01_0046F288(pos2, st, &info, c0.i[func_0013D3E0() % 2], fe_func_00382498(0x1e, 0x32), 0, 0, 0, f1, 0, 0);
        f2 = fe_func_003824E0(0.75f, 1.20000005f);
        func_L01_00395E00(pos2, 0x103080, f2, fe_func_00382498(0x3F, 0x5F), fe_func_00382538(), 11, 2, st);
        f3 = fe_func_003824E0(0.75f, 1.20000005f) * 0.75f;
        func_L01_00395E00(pos2, 0x103080, f3, fe_func_00382498(0x4F, 0x6F), fe_func_00382538(), 11, 2, st);
        f4 = fe_func_003824E0(0.75f, 1.20000005f) * 0.5f;
        func_L01_00395E00(pos2, 0x103080, f4, fe_func_00382498(0x5F, 0x7F), fe_func_00382538(), 11, 2, st);
        if (fe_func_0038CAD0(&st->timer) != 0) {
            goto destroy;
        }
        if (st->stuck == 0) {
            for (i = 2; i > 0; i--) {
                fe_func_0038CDF8(&st->trail[i], &st->trail[i], &st->trail[i - 1], 0.200000003f);
            }
        } else {
            for (i = 2; i > 0; i--) {
                fe_func_0038CDF8(&st->trail[i], &st->trail[i], &st->trail[i - 1], 0.5f);
            }
        }
        *(vu0_q *)&st->trail[0] = *(vu0_q *)&self->pos;
        self->f2C += 0.000500000024f;
        }
        break;
    case 5:
        goto destroy;
    }

    if (self->state == 1) {
        for (k = 0; k < 4; k++) {
            n = fe_func_00382468(5);
            p = func_L01_004633E8(&self->pos, fe_func_00382468(2) == 0 ? n : -n, &D_L01_001D66B0, 0x7F204080, 0.200000003f, 1.0f, 0.899999976f, 210000.0f, 1);
            q = p + 0x20;
            if (p != 0) {
                *(s16 *)(p + 0xA) = 5;
                p[9] = 0x44;
                *(s32 *)(q + 4) = 2;
                q[0xA] = 0x30;
                q[0xB] = p[0xA];
            }
        }
        for (k = 0; k < 3; k++) {
            n = fe_func_00382468(3);
            p = func_L01_004633E8(&self->pos, fe_func_00382468(2) == 0 ? n : -n, &D_L01_001D66B0, 0x7F4080FF, 0.0500000007f, 1.0f, 0.899999976f, 157500.0f, 1);
            q = p + 0x20;
            if (p != 0) {
                *(s16 *)(p + 0xA) = 2;
                p[9] = 0x44;
                *(s32 *)(q + 4) = 2;
                q[0xA] = 0x40;
                q[0xB] = p[0xA];
            }
        }
        for (k = 0; k < 2; k++) {
            n = fe_func_00382468(3);
            p = func_L01_004633E8(&self->pos, fe_func_00382468(2) == 0 ? n : -n, &D_L01_001D66B0, 0x7FFFFFFF, 0.0500000007f, 1.0f, 0.899999976f, 105000.0f, 1);
            q = p + 0x20;
            if (p != 0) {
                *(s16 *)(p + 0xA) = 2;
                p[9] = 0x44;
                *(s32 *)(q + 4) = 2;
                q[0xA] = 0x60;
                q[0xB] = p[0xA];
            }
        }
    }
    if (func_L01_00454168(st->f64, st->f60) == 0) {
destroy:
        func_L01_004C4AB8(st->effect);
        fe_func_003C2880((u8 *)self);
    } else {
        func_L01_004026A0(func_L01_00395990, self);
    }
}
/* localdecomp:end func_L01_00394068 */
