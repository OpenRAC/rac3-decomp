#include "common.h"

typedef struct {
    u8 pad0[0x4954];
    s32 f4954;
    u8 pad1[0x5628 - 0x4958];
    u8 fX[1];
} S_func_00496AB0;
typedef struct O_49A988 O_49A988;
typedef struct { u8 p0[0xC]; void (*fn)(O_49A988 *); } VT_49A988;
struct O_49A988 { s32 w0; VT_49A988 *vt; };
typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
} E_496DC0;
typedef struct {
    s32 id;
    s32 pad[3];
} Ent_497BC8;
typedef struct { s32 a; s32 b; s32 c; s32 d; } Ent_00497C30;

/* declared by functions of L01_00499C80.c, which this file was cut from */
extern s32 func_003E6FA0(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern s32 func_L01_00517918(s32);
extern void func_003A2750(s32);
extern void *func_003B42F8(s32);
extern void func_003BB468(s32);

/* localdecomp:start func_L01_0049B088 */
#include "vu0.h"

typedef int u128_0049B088 __attribute__((mode(TI)));
typedef struct {
    s32 moby_class;
    s32 item;
    s32 mode;
    s32 pad;
} Ent_0049B088;
extern f32 D_L01_001D93FC;
extern f32 D_L01_001D93F4;
extern f32 D_L01_001DC0E8;
extern f32 D_L01_001DC0EC;
extern u8 D_L01_001E7580[];
extern s32 D_L01_001D9384;
__asm__(".extern D_L01_001D9384, 4");
extern s32 D_L01_001D9380;
__asm__(".extern D_L01_001D9380, 4");
extern u8 *D_L01_001D9340[2];
__asm__(".extern D_L01_001D9340, 8");
extern u8 D_L01_001D93B0[8];
__asm__(".extern D_L01_001D93B0, 8");
extern u8 D_L01_001D93A0[8];
__asm__(".extern D_L01_001D93A0, 8");
extern u8 D_L01_001D9390[8];
__asm__(".extern D_L01_001D9390, 8");
extern f32 D_L01_001D93C8;
__asm__(".extern D_L01_001D93C8, 4");
extern f32 D_L01_001D93CC;
__asm__(".extern D_L01_001D93CC, 4");
extern s32 D_L01_001DFB94;
extern Ent_0049B088 D_L01_002EBDE8[];
extern u8 D_001426E0[];
extern u8 D_L01_001E29C0[];
extern u8 D_L01_001E2A40[];
extern void func_L01_0047E520(void);
extern void func_00392868(int, int);
extern u8 *func_003C24B0(s32, s32);
extern void func_003C25D8(u8 *, s32);
extern unsigned long func_003C6F90(u8 *, u32, u32, u32, u32);
extern void func_0038D308(u8 *, u8 *);
extern void func_00387218(void);
extern void func_0038CC88(void *, void *, s32);
extern void func_003861F0(void);
extern void func_003873C0(void);
extern void func_003C36C0(void);
extern void func_003C3638(void);
extern void func_003C3660(void);
extern void func_003C2DC0(void);
extern void func_00387F68(void);
extern void func_003A9500(s32, s32, s32, s32);
extern void func_003C6FE0(u8 *);
extern void func_003C7C38(u8 *);
extern void func_003C3780(u8 *, s32);
extern void func_003C3690(void);
extern void func_003C3800(void);
extern void func_003A9C70(u32);
extern void func_003A92F0(s32);
extern void func_003C31B0(void);

/* Post-draw callback of the model viewer: spawns the selected entry's moby on first use, resets
   its pose when the selection changes and draws it with its own view and a scissor around the
   picture area. */
void func_L01_0049B088(void) {
    u8 *view;
    u8 *view2;
    f32 old_tan;
    f32 half_height;
    f32 center_y;
    s32 top_row;
    s32 bottom_row;
    u8 *spawned;
    u8 *model;
    f32 scale;

    func_L01_0047E520();
    half_height = D_L01_001D93FC * 0.5f;
    center_y = D_L01_001D93F4;
    view = D_L01_001E7580;
    old_tan = *(f32 *)(view + 0xB0);
    top_row = (s32)(D_L01_001DC0EC * (center_y - half_height) + 2.0f);
    bottom_row = (s32)(D_L01_001DC0EC * (center_y + half_height) - 3.0f);
    if (D_L01_001D9384 < 0) {
        return;
    }
    if (D_001426E0[D_L01_002EBDE8[D_L01_001D9384].item] == 0) {
        return;
    }
    func_00392868((s32)D_L01_001DC0E8, (s32)D_L01_001DC0EC);
    if (D_L01_001D9340[D_L01_001D9384] == 0) {
        spawned = func_003C24B0(D_L01_002EBDE8[D_L01_001D9384].moby_class, 0);
        if (spawned != 0) {
            func_003C25D8(spawned, D_L01_002EBDE8[D_L01_001D9384].moby_class);
            *(s16 *)(spawned + 0x32) = 0xC0;
            func_003C6F90(spawned, 0x5669E, 0, 0, 0);
            *(u128_0049B088 *)(spawned + 0x10) = *(u128_0049B088 *)D_L01_001D93B0;
        }
        D_L01_001D9340[D_L01_001D9384] = spawned;
    }
    if (D_L01_001D9380 != D_L01_001D9384) {
        model = D_L01_001D9340[D_L01_001D9384];
        if (model != 0) {
            if (D_L01_002EBDE8[D_L01_001D9384].mode == 0) {
                qzero(model + 0xF0);
                *(f32 *)(model + 0xF0) = 3.1415927f;
                *(f32 *)(model + 0xF4) = 1.5707964f;
                scale = *(f32 *)(*(u8 **)(model + 0x24) + 0x24) * D_L01_001D93C8;
            } else {
                qzero(model + 0xF0);
                scale = *(f32 *)(*(u8 **)(model + 0x24) + 0x24) * D_L01_001D93CC * D_L01_001D93C8;
            }
            *(f32 *)(model + 0x2C) = scale;
            func_003C7C38(model);
            D_L01_001D9380 = D_L01_001D9384;
        }
    }
    view2 = D_L01_001E7580;
    func_0038D308(D_L01_001E29C0 + 0x20, D_L01_001D9390);
    D_L01_001DFB94 = 0;
    func_00387218();
    *(u128_0049B088 *)D_L01_001E2A40 = *(u128_0049B088 *)(D_L01_001E29C0);
    *(u128_0049B088 *)(D_L01_001E2A40 + 0x10) = *(u128_0049B088 *)(D_L01_001E29C0 + 0x10);
    func_0038CC88(D_L01_001E2A40 + 0x380, D_L01_001E29C0 + 0x20, 0x30);
    func_003861F0();
    *(f32 *)(view2 + 0xB0) = 0.62f;
    func_003873C0();
    func_003C36C0();
    func_003C3638();
    func_003C3660();
    *(u128_0049B088 *)(D_L01_001E29C0) = *(u128_0049B088 *)D_L01_001D93A0;
    func_003861F0();
    func_003C2DC0();
    func_00387F68();
    func_003A9500(0, (s32)D_L01_001DC0E8, top_row, bottom_row);
    func_003C6FE0(D_L01_001D9340[D_L01_001D9384]);
    func_003C7C38(D_L01_001D9340[D_L01_001D9384]);
    func_003C3780(D_L01_001D9340[D_L01_001D9384], 1);
    func_003C3690();
    func_003C3800();
    func_003A9C70(0x2080000);
    func_003A9500(0, (s32)D_L01_001DC0E8 - 1, 0, (s32)D_L01_001DC0EC - 1);
    func_003A92F0(16);
    func_003C31B0();
    *(f32 *)(view2 + 0xB0) = old_tan;
    func_003873C0();
}
/* localdecomp:end func_L01_0049B088 */
