#include "common.h"

/* localdecomp:start func_L39_005885C8 */
typedef int u128_005885C8 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_005885C8;
typedef struct { u8 pad[0x34]; u16 flags; } O_005885C8;
typedef struct {
    u128_005885C8 camera_pos;
    f32 rx, ry, rz;
    u8 pad1C[4];
    u128_005885C8 *verts;
    f32 su, sv;
    s32 quad_count;
    s32 x30;
    u8 pad34[0xC];
    O_005885C8 *mobys[4];
} S_005885C8;
typedef struct { u8 pad[0x50]; S_005885C8 *s; } G_005885C8;
typedef struct { u128_005885C8 q[4]; } M_005885C8;
typedef struct { u128_005885C8 q; } M1_005885C8;
typedef struct { u128_005885C8 q; u8 pad[0x10]; M_005885C8 m; } C_005885C8;
typedef struct { u8 pad[0xB0]; f32 xB0; } F_005885C8;
typedef struct { u128_005885C8 pos[4]; s32 rgba[4]; f32 uv[4][2]; long a, tex, c, d; } P_005885C8;
typedef struct { u8 b[0x100]; } B_005885C8;
typedef struct { M_005885C8 m; u128_005885C8 q; } SV_005885C8;

extern G_005885C8 D_L39_0025CEC0;
extern C_005885C8 D_L39_0024DE00;
extern F_005885C8 D_L39_0025D6C0;
extern M_005885C8 D_L39_00266740;
extern long D_L39_00240380_005885C8;
extern void *D_L39_0024BF5C;
__asm__(".extern D_001D6EB0_sda, 8");
__asm__(".extern D_001D6EC0_sda, 8");
__asm__(".extern D_001D6ED0_sda, 8");
__asm__(".extern D_001D6EE0_sda, 8");
__asm__(".extern D_001D6E88_sda, 8");
__asm__(".extern D_001D6E98_sda, 8");
extern u128_005885C8 D_001D6EB0_sda __attribute__((section(".sdata")));
extern u128_005885C8 D_001D6EC0_sda __attribute__((section(".sdata")));
extern u128_005885C8 D_001D6ED0_sda __attribute__((section(".sdata")));
extern u128_005885C8 D_001D6EE0_sda __attribute__((section(".sdata")));
extern f32 D_001D6E88_sda[4] __attribute__((section(".sdata")));
extern f32 D_001D6E98_sda[4] __attribute__((section(".sdata")));
__asm__(".extern D_001D6F00_sda, 4");
extern s32 D_001D6F00_sda;

extern void func_L01_003EA9B8_005885C8(void);
extern void func_L01_003EBF38_005885C8(void);
extern void func_003C36C0(void);
extern void func_003C3638(void);
extern void func_003C3660(void);
extern void func_003C3690(void);
extern void func_003C3800(void);
extern void func_003C3860(void);
extern void func_003C6F90(void *, s32, s32, s32, s32);
extern void func_L39_005ABFE8(void *, s32);
extern void func_0038CD28(void *, void *, s32);
extern void func_003881B0(s32, s32);
extern void func_0013D5C0(void *);
extern void func_0013D708(void *, void *, f32);
extern void func_0013D7B0(void *, void *, f32);
extern void func_0013D660(void *, void *, f32);
extern void func_003861F0(void);
extern void func_L01_00423040_005885C8(void);
extern void func_L39_005872D8(void);
extern void func_003A9440(s32, unsigned long);
extern void func_L01_004C5D68(void);
extern void func_003D2DA0(void *, s32, s32);
extern void func_00388258(S_005885C8 *, u128_005885C8 *, long);

/* Draws a cutscene frame that has picture screens: the world with the screen's mobys hidden,
   then those mobys again from the screen's own camera, then textured quads for the screen
   surfaces. Probably an in-world monitor. Without screen data it takes the plain path. */
void func_L39_005885C8(void) {
    B_005885C8 moby_copies[4];
    SV_005885C8 saved_camera;
    M_005885C8 rotation;
    P_005885C8 quad;
    S_005885C8 *screen;
    O_005885C8 *moby;
    B_005885C8 *copy;
    f32 saved_fov;
    s32 moby_count;
    s32 i;
    s32 k;
    s32 first_vertex;
    s32 quad_index;
    s32 q;

    func_L01_003EA9B8_005885C8();
    screen = D_L39_0025CEC0.s;
    if (screen != 0) {
        moby_count = 0;
        func_003C36C0();
        func_003C3638();
        func_003C3660();
        for (i = 0; i < 4; i++) {
            moby = screen->mobys[i];
            if (moby != 0) {
                func_003C6F90(moby, 0x404040, 14, 0, 0);
                moby_count++;
                moby->flags |= 1;
            } else {
                break;
            }
        }
        func_L39_005ABFE8(D_L39_0024BF5C, -1);
        for (i = 0; i < 4; i++) {
            moby = screen->mobys[i];
            if (moby != 0) {
                moby->flags &= ~1;
            } else {
                break;
            }
        }
        func_0038CD28(&saved_camera.m, &D_L39_0024DE00.m, 0x40);
        saved_camera.q = D_L39_0024DE00.q;
        saved_fov = D_L39_0025D6C0.xB0;
        ((void (*)(s32, s32, f32))func_003881B0)(8, 8, 1.0f);
        func_0013D5C0(&rotation);
        func_0013D708(&rotation, &rotation, screen->rx);
        func_0013D7B0(&rotation, &rotation, screen->ry);
        func_0013D660(&rotation, &rotation, screen->rz);
        func_0038CD28(&D_L39_0024DE00.m, &rotation, 0x40);
        D_L39_0024DE00.q = screen->camera_pos;
        func_003861F0();
        D_L39_00266740.q[0] = D_001D6EB0_sda;
        D_L39_00266740.q[2] = D_001D6EC0_sda;
        D_L39_00266740.q[1] = D_001D6ED0_sda;
        D_L39_00266740.q[3] = D_001D6EE0_sda;
        if (moby_count == 1) {
            func_L39_005ABFE8(screen->mobys[0], 1);
        } else {
            copy = moby_copies;
            for (i = 0; i < 4; i++) {
                moby = screen->mobys[i];
                if (moby != 0) {
                    func_0038CD28(copy, moby, 0x100);
                    copy++;
                }
            }
            func_L39_005ABFE8(moby_copies, moby_count);
        }
        func_L01_00423040_005885C8();
        D_L39_0025D6C0.xB0 = saved_fov;
        func_L39_005872D8();
        func_0038CD28(&D_L39_0024DE00.m, &saved_camera.m, 0x40);
        D_L39_0024DE00.q = saved_camera.q;
        func_003861F0();
        func_003A9440(0x42, 0x8000000044UL);
        func_003A9440(8, 5);
        func_L01_004C5D68();
        func_003C3690();
        func_003C3800();
        quad_index = 0;
        first_vertex = 0;
        if (D_L39_0025CEC0.s->quad_count > 0) {
            do {
                quad.c = 0xFF9000000260UL;
                quad.tex = D_L39_00240380_005885C8;
                quad.a = 5;
                quad.d = 0x8000000044UL;
                quad.rgba[3] = D_001D6F00_sda;
                quad.rgba[2] = D_001D6F00_sda;
                quad.rgba[1] = D_001D6F00_sda;
                quad.rgba[0] = D_001D6F00_sda;
                for (k = 0, q = 0; k < 4; k++, q++) {
                    quad.uv[k][0] = screen->su * D_001D6E88_sda[k] + 0.5f;
                    quad.uv[k][1] = screen->sv * D_001D6E98_sda[k] + 0.5f;
                    *(quad.pos + k) = screen->verts[first_vertex + q];
                }
                func_003D2DA0(&quad, 0, 0);
                if (screen->x30 != 0) {
                    func_00388258(screen, &screen->verts[first_vertex], D_L39_00240380_005885C8);
                }
                quad_index++;
                first_vertex += 4;
            } while (quad_index < D_L39_0025CEC0.s->quad_count);
        }
    } else {
        func_003C3860();
    }
    func_L01_003EBF38_005885C8();
}
/* localdecomp:end func_L39_005885C8 */
