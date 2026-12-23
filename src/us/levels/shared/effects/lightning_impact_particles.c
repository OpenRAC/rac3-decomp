/* NTSC-U counterpart of func_L01_0039AB60 (src/levels/shared/L01_00396B78.c). */
#include "common.h"
#include "vu0.h"

typedef int s128_003985C0 __attribute__((mode(TI)));
typedef struct {
    u8 pad[112];
    f32 f112;
    u8 pad2[124];
} Ent_003985C0;
typedef struct {
    f32 v[4];
} __attribute__((aligned(16))) Vec4;

#include "vu0.h"
typedef int u128_00396B78 __attribute__((mode(TI)));
typedef struct { s32 v[2]; } Pair8_00396B78;
extern void fe_func_003A52A0(s32, s32, void *);
extern void fe_func_0038CF68_00396B78(void *, void *, f32);
extern void fe_func_0038CE90(void *, void *, void *);
extern f32 fe_func_00382538(void);
extern s32 func_0013D3E0(void);
extern f32 func_00389380(f32, f32);
extern s32 fe_func_00382498(s32, s32);
extern void func_L01_00472238(void *, void *, s32, s32, f32);
extern s32 func_L01_00472560(void *, void *, s32, f32, s32);
extern Pair8_00396B78 D_L01_001DE0C8_00396B78[];
typedef struct {
    u8 pad0[0x10];
    Vec4 vector;
    u8 pad20[0x40 - 0x20];
    Vec4 vector40;
    u8 pad50[0x5C - 0x50];
    s32 timer;
    u8 pad60[0x6C - 0x60];
    s32 disabled;
} Data_00396E08;
typedef struct {
    u8 pad0[0x10];
    Vec4 position;
    u8 state;
    u8 pad21[0x2C - 0x21];
    f32 scale;
    u8 pad30[0x68 - 0x30];
    Data_00396E08 *data;
} Object_00396E08;
extern void func_L01_003973F8(Vec4 *, Vec4 *, f32, u32, s32, f32, f32);
extern s32 fe_func_00382498(s32, s32);
extern f32 fe_func_00382538(void);
extern void func_L01_003970C8_00396E08(Vec4 *, u32, f32, s32, s32, s32, f32, f32);
extern void func_L01_00397278_00396E08(Vec4 *, u32, s32, f32, f32, s32, s32, Vec4 *);
extern void func_003886E8(f32 *, f32 *, f32);
typedef struct { f32 x, y, z; } V3_003970C8;
typedef struct {
    f32 verts[4][4];
    u32 color[4];
    f32 uv[8];
    unsigned long f70;
    unsigned long tex;
    unsigned long reg80;
    unsigned long prim;
} Quad_003970C8;
extern f32 D_L01_001E2880[];
extern void func_L01_00396FD8_003970C8(u8 *p);
extern void func_L01_00397060_003970C8(f32 *m, f32 s);
extern unsigned long fe_func_00389598(int tex);
extern f32 func_00388A28(f32 a, f32 b);
extern f32 fe_func_0038CF38(void *, void *);
extern void fe_func_0038D328(f32 *mat, f32 *rot);
extern void fe_func_0038CF68_003970C8(f32 *dst, f32 *src, f32 s);
extern void fe_func_003D2DA0_003970C8(Quad_003970C8 *quad, f32 *mat, int a);
typedef struct { f32 x, y, z; } V3_00397278;
typedef struct {
    f32 verts[4][4];
    u32 color[4];
    f32 uv[8];
    unsigned long f70;
    unsigned long tex;
    unsigned long reg80;
    unsigned long prim;
} Quad_00397278;
extern void func_L01_00396FD8_00397278(u8 *p);
extern void func_L01_00397060_00397278(f32 *m, f32 s);
extern unsigned long fe_func_00389598(int tex);
extern f32 func_00388A28(f32 a, f32 b);
extern f32 fe_func_0038CED8(f32 *v);
extern void fe_func_0038D328(f32 *mat, f32 *rot);
extern void fe_func_0038CF68_00397278(f32 *dst, f32 *src, f32 s);
extern void fe_func_003D2DA0(Quad_00397278 *quad, f32 *mat, int a);
#include "vu0.h"
typedef union { vu0_q q; f32 f[4]; } V_310DB8;
typedef struct {
    V_310DB8 pos[4];
    u32 color[4];
    f32 uv[4][2];
    u8 tail[0x20];
} Poly_310DB8;
extern vu0_v4 D_L01_001E2A40_00399680;
typedef struct {
    f32 aim[3];
    void *owner;
    void *target;
    u8 pad14[4];
    f32 speed;
    u8 pad1C[4];
    f32 f20;
    s16 timer;
    u8 armed;
    u8 frames;
    f32 f28;
    s32 trail;
    vu0_v4 dir;
    u8 pad40[0x10];
    s32 sound;
} Vars_00397A28;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 pad21[0xB];
    f32 scale;
    u8 b30;
    u8 b31;
    s16 h32;
    u16 flags;
    u8 pad36[0x32];
    Vars_00397A28 *vars;
    u8 pad6C[0x50];
    u8 bBC;
    u8 padBD[3];
    vu0_v4 mat[3];
} Moby_00397A28;
typedef struct {
    u8 pad0[0x16B0];
    s32 f16B0;
    u8 pad16B4[0x25C0 - 0x16B4];
    Moby_00397A28 *moby;
    u8 pad25C4[0x2874 - 0x25C4];
    s16 f2874;
} Hero_00397A28;
typedef struct {
    u8 b0;
    u8 level;
    u8 pad2[0x4A];
    f32 f4C;
    u8 pad50[0xA0];
} Row_00397A28;
extern s32 D_L01_001DE0D0;
extern u8 D_001425C0_00397A28[];
extern Row_00397A28 D_L01_002C5600_00397A28[];
extern Hero_00397A28 D_001A4BE0_00397A28;
extern u8 D_001A52D0[];
extern s32 D_L01_001D673C;
extern vu0_q D_L01_001EAA20;
extern u8 D_L01_002A19F0[];
extern u8 D_L01_001E0140[8];
extern void fe_func_0038CF68_00396B78(void *, void *, f32);
typedef struct {
    f32 target[3];
    s32 owner;
    u8 *moby;
    u8 pad14[4];
    f32 speed;
    u8 pad1C[8];
    s16 timer;
    u8 armed;
    u8 frames;
    u8 pad28[4];
    s32 trail;
    vu0_v4 dir;
    u8 pad40[0x10];
    s32 sound;
} Vars_00397E98;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 pad21[0x47];
    Vars_00397E98 *vars;
    u8 pad6C[0x3E];
    s16 oclass;
    u8 padAC[0xC];
    s32 bB8;
    u8 kind;
    u8 padBD[3];
    vu0_v4 mat[3];
} Moby_00397E98;
typedef struct {
    vu0_v4 vel;
    Moby_00397E98 *moby;
    u32 flags;
    u8 b18;
    u8 b19;
    u16 oclass;
    f32 f1C;
    s32 i20;
} Hit_00397E98;
typedef struct {
    u8 pad0[0x18];
    Moby_00397E98 *object;
    s32 count;
    vu0_v4 hit;
    u8 pad30[0x10];
    vu0_v4 normal;
} Coll_00397E98;
typedef struct {
    u8 b0;
    u8 level;
    u8 pad2[0x6A];
    f32 f6C;
    u8 pad70[0x80];
} Row_00397E98;
extern Coll_00397E98 D_L01_001EAA00;
extern s32 D_L01_001D673C;
extern Moby_00397E98 *D_001A71A0[];
extern s32 D_001A6290[];
extern u8 D_L01_002A19F0[];
extern u8 D_001425C0_00397E98[];
extern Ent_003985C0 D_L01_002C5600[];
extern Row_00397E98 D_L01_002C5600_00397E98[];
extern u8 D_L01_001E2A40[];
typedef struct { f32 x, y, z, w; u8 pad[0x450]; } Pl_00397E98;
extern Pl_00397E98 D_L01_001E2A40_00397E98[];
extern s32 D_001D52F0;
extern u8 *D_L01_00221098_00397E98[];
extern vu0_v4 D_L01_001E2A40_00399680;
extern u8 D_L01_001D66B0[8];
extern u8 D_L01_001E0140[8];
extern u8 D_001A4C60[];
extern void fe_func_003C5180(void *, void *, s32);
extern void func_L01_004471A8(void *, f32);
extern s32 func_L01_004CB2D8(void);
extern void func_L01_004CAB30(void *, void *);
extern f32 *fe_func_00382348_00397E98(void *);
extern void func_003886E8(f32 *, f32 *, f32);
extern f32 fe_func_0038CEA8(void *);
extern f32 fe_func_0038CE68(void *, void *);
extern f32 fe_func_0038D0C8(f32);
extern void fe_func_0038CE90(void *, void *, void *);
extern f32 fe_func_0038D0B0(f32);
extern f32 fe_func_0038D098(f32);
extern void fe_func_0038CF68_00397E98(void *, void *, f32);
extern void fe_func_003C4840(void *, void *, f32);
extern void fe_func_0038D850(void *, void *, void *);
extern f32 fe_func_0038CF00(void *, void *);
extern s32 fe_func_003D3CB0_00397E98(void *, void *, s32, void *, void *);
extern void func_L01_004C8688(s32, void *, s32);
extern void func_L01_00399D78(u8 *a0, u8 *a1);
extern void func_L01_00404A10_00397E98(void *, void *);
extern void func_L01_00399DE8(u8 *a0);
extern void func_L01_00399B18();
extern void func_L01_00446978(void *, void *);
extern s32 func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern f32 func_00388A28(f32, f32);
extern f32 func_L01_00440918(f32, f32);
extern f32 func_00389380(f32, f32);
extern f32 func_0037E250(f32, f32);
extern u8 *func_L01_00344A88(void *, void *, u8, u8, u8, u8, u16, f32, f32, f32, f32, void *, s32, s32);
extern f32 fe_func_00382538(void);
extern void func_0037E4B8(void *, f32, f32, f32);
extern s32 fe_func_00382498(s32, s32);
extern void func_L01_003298C8(void *, void *, s32, s32, s32, u32, s32, s32, s32, s32, f32, f32);
extern u8 *func_L01_004713C8_00397E98(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern s32 fe_func_00382468(s32);
extern void fe_func_003A52A0(s32, s32, void *);
extern void fe_func_003C3D30(void *, s32, s32, f32);
extern void func_L01_004C7D98(void *, void *);
extern u8 *func_L01_0046B458(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);
extern void func_L01_00470C78(void *, s32, f32, f32, s32, s32, s32, void *, s32, s32, s32, s32);
extern void fe_func_0038D000(void *, void *, void *);
extern u8 *func_L01_0031E788(u8 *, float *, s32, s32, s32);
extern void func_L01_00399A50();
extern void func_L01_0044BEC8(void *, void *);
extern void func_L01_004C8668(s32);
extern void fe_func_003C2880(void *);
extern s32 fe_func_0038CB00(void *);
extern f32 fe_func_0038CF38(void *, void *);
extern void func_003886E8(f32 *, f32 *, f32);
extern u8 D_001425FF[];
extern Ent_003985C0 D_L01_002C5600[];
extern u8 D_L01_001EEA80[];
extern s32 fe_func_003D4D00(void *, s32, void *, s32, f32);
extern void func_L01_00447718(void *, void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
typedef struct {
    f32 v[4];
} __attribute__((aligned(16))) Vec4_00399B18;
typedef struct { u8 pad[0x5C]; u8 *type; } State_00399B18;
extern State_00399B18 D_L01_00221098;
extern f32 D_001A4EC0[];
extern void fe_func_0038D000(void *, void *, void *);
extern u8 D_L01_002A19F0[];
extern void func_L01_00399D78(u8 *a0, u8 *a1);
extern void func_L01_00409B08(u8 *a0, s32 a1, s32 a2);
extern void func_L01_00409E70(u8 *a0, u8 *a1, s32 a2, s32 a3, f32 f12, f32 f13);
#include "vu0.h"
typedef struct {
    vu0_v4 push;
    u8 *owner;
    s32 flags;
    u8 active, kind;
    u16 class_id;
    f32 damage;
    s32 enabled;
} Query_0039A320;
typedef struct {
    vu0_v4 initial, starting, direction, previous, axis;
    Query_0039A320 query;
    vu0_v4 temporary;
} Scratch_0039A320;
typedef struct { u8 pad[0x25c0]; u8 *moby; } Hero_0039A320;
extern Hero_0039A320 D_001A4BE0_0039A320;
typedef struct { u8 pad[0x6c]; f32 damage; } Gun_0039A320;
extern f32 D_L01_001DE0E4;
extern s32 D_L01_001DE0E0;
extern u8 D_00142607[];
extern vu0_v4 D_L01_001EAA20_0039A320;
typedef struct { u8 pad0[0x64]; u8 *first; u8 pad68[0x1a0-0x68]; u8 *second; } Settings_0039A320;
extern Settings_0039A320 D_L01_00221098_0039A320;
extern u8 D_L01_001D66B0[8];
extern u8 D_L01_002A1BF0[];


/* localdecomp:start func_L01_00399680 */
extern vu0_v4 D_L01_001E2A40_00399680;
extern f32 D_001A4EC0[];
typedef struct { u8 pad[0x184]; u8 *p184; } T_0039AB60;
extern T_0039AB60 D_L01_00221118[1];
void func_L01_00399680(f32 *origin) {
    extern f32 func_00388A28(f32, f32);
    extern f32 func_0037E250(f32, f32);
    extern f32 func_L01_00440918(f32, f32);
    extern f32 func_00389380(f32, f32);
    extern void func_0037E4B8(void *, f32, f32, f32);
    extern u8 *func_L01_004633E8(void *, f32, f32, f32, f32, s32, void *, u32, s32);
    extern u8 *func_L01_00466F98(void *, void *, s32, s32, u32, s32, f32, f32, f32, f32, f32);
    vu0_v4 delta, velocity, position;
    f32 angle, lifetime, radius, pitch, yaw;
    s32 i, size;
    s32 alpha = 0x7F;
    s32 color;
    s32 flags = 0x44;
    u8 *p, *d;
    vec_sub_ab(&delta, &D_L01_001E2A40_00399680, origin);
    angle = func_00388A28(delta.x, delta.y);
    for (i = 0; i < 20; i++) {
        color = (alpha << 24) | 0xFF8040;
        func_003886E8((f32 *)&velocity, D_001A4EC0, -(func_0037E250(0.2f, 3.0f) * 0.0166666675f));
        size = func_L01_00440918(1.0f, 2.0f);
        lifetime = func_0037E250(0.3f, 0.75f) * 210000.0f;
        position.x = origin[0] + func_L01_00440918(0.0f, 0.2f);
        position.y = origin[1] + func_L01_00440918(0.0f, 0.2f);
        position.z = origin[2] + func_L01_00440918(0.0f, 0.2f);
        p = func_L01_004633E8(&position, 0.0f, 1.0f, 1.01f, lifetime, size, &velocity, 0x7F202020, 0);
        if (p != 0) {
            *(u16 *)(p + 0xA) = 90;
            d = p + 0x20;
            p[3] = flags;
            p[9] = flags;
            *(f32 *)(d + 0x1C) = 5.0f;
            *(s32 *)(d + 4) = 3;
            d[0xA] = 0x30;
            d[0xB] = p[0xA];
        }
        radius = func_0037E250(1.0f, 2.0f);
        pitch = func_0037E250(0.0f, 1.39626336f);
        yaw = func_L01_00440918(0.0f, 1.39626336f);
        yaw = func_00389380(angle, yaw);
        func_0037E4B8(&velocity, radius * 0.0166666675f, yaw, pitch);
        position.x = origin[0] + func_L01_00440918(0.0f, 0.1f);
        position.y = origin[1] + func_L01_00440918(0.0f, 0.1f);
        position.z = origin[2] + func_L01_00440918(0.0f, 0.1f);
        lifetime = func_0037E250(0.1f, 0.3f) * 210000.0f;
        p = func_L01_00466F98(&position, &velocity, 30, alpha, color, size, lifetime, 500.0f, 1.0f, 0.0f, 0.0f);
        if (p != 0) p[2] = D_L01_00221118[0].p184[6];
    }
}
/* localdecomp:end func_L01_00399680 */
