#include "common.h"

typedef struct S_L02_003532F0 {
    f32 x;
    f32 y;
    u8 pad08[0xC];
    s32 state;
    f32 t18;
    f32 t1C;
} S_L02_003532F0;
typedef struct T_L02_003532F0 {
    f32 thr;
    f32 pad[6];
} T_L02_003532F0;
typedef struct O_L02_003532F0 {
    u8 pad00[0x20];
    s32 count;
    u8 pad24[0xC];
    f32 vx;
    f32 vy;
} O_L02_003532F0;

typedef struct B_L02_00352C80 {
    s32 id;
    u8 pad04[0x1C];
    s32 cnt20;
    s32 a24;
    s32 a28;
    s32 r2C;
    u8 pad30[0x10];
    s32 cnt40;
    s32 a44;
    s32 a48;
    s32 r4C;
    s32 flag50;
    f32 f54;
    f32 f58;
} B_L02_00352C80;
typedef struct A_L02_00352C80 {
    u8 pad00[0x20];
    u8 b20;
    u8 pad21[0x47];
    B_L02_00352C80 *sub;
} A_L02_00352C80;

/* declared by functions of L02_00352C80.c, which this file was cut from */
extern T_L02_003532F0 D_L02_002B0E50[];
extern void func_L02_003536D8(s32);

/* localdecomp:start func_L02_003536D8 */
#include "vu0.h"
typedef struct { f32 u; f32 v; } UV_003536D8;
typedef struct { f32 x; f32 y; f32 z; } V3_003536D8;
typedef struct { vu0_v4 pos; f32 size; s32 stage; f32 time; f32 time_step; } P_003536D8;
typedef struct { u8 pad0[0xa]; u8 half; u8 padb[0xd]; s32 tex; u8 pad1c[4]; s32 splash_max; u8 pad24[0x3c]; P_003536D8 splashes[1]; } O_003536D8;
extern void func_003A9440(s32, unsigned long);
extern long func_00389598(s32);
extern void func_0038C750(void);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_003C4088(f32, f32, f32);
extern void func_003D3A24(s32, void *, void *, void *, s32);
extern vu0_v4 D_L02_001E1280;
__asm__(".extern D_L02_001DCFCC, 4");
extern f32 D_L02_001DCFCC;
__asm__(".extern D_L02_001DCFD0, 8");
extern UV_003536D8 D_L02_001DCFD0[] __attribute__((section(".sdata")));
__asm__(".extern D_L02_001DD000, 4");
extern f32 D_L02_001DD000;
__asm__(".extern D_L02_001DD004, 4");
extern f32 D_L02_001DD004;
__asm__(".extern D_L02_001DD008, 4");
extern f32 D_L02_001DD008;
__asm__(".extern D_L02_001DD00C, 4");
extern f32 D_L02_001DD00C;
extern u32 D_L02_001E0420[] __attribute__((section(".sdata")));
extern UV_003536D8 D_L02_001E0440[] __attribute__((section(".sdata")));
extern V3_003536D8 D_L02_00282FA0[];

/* Draws each live splash as an upright, camera-facing strip of two quads, with its width and the
   two heights interpolated over the current animation stage. */
void func_L02_003536D8(s32 pvars_addr) {
    O_003536D8 *pvars = (O_003536D8 *)pvars_addr;
    P_003536D8 *splash;
    s32 i;
    s32 j;
    f32 across;
    f32 height;
    f32 progress;
    T_L02_003532F0 *stage_info;
    vu0_v4 up;
    vu0_v4 to_camera;
    vu0_v4 side;
    f32 dims[3];

    qzero(&up);
    up.z = 1.0f;
    func_003A9440(8, 5);
    height = 0.0f;
    func_003A9440(0x14, 0xFF9000000260);
    across = height;
    func_003A9440(0x47, 0x513F1);
    func_003A9440(6, func_00389598(pvars->tex + 0x64));
    func_0038C750();
    func_003A9440(0x42, 0x8000000044);
    splash = pvars->splashes;
    for (i = 0; i < pvars->splash_max; i++, splash++) {
        if (splash->stage == -1) continue;
        vec_sub_ba(&to_camera, &D_L02_001E1280, &splash->pos);
        func_0038CE90(&side, &to_camera, &up);
        func_0038CF68(&side, &side, 1.0f);
        stage_info = &D_L02_002B0E50[splash->stage];
        progress = splash->time / stage_info->thr;
        dims[0] = func_003C4088(stage_info->pad[0], stage_info->pad[1], progress) * splash->size;
        dims[1] = func_003C4088(stage_info->pad[2], stage_info->pad[3], progress) * splash->size;
        dims[2] = func_003C4088(stage_info->pad[4], stage_info->pad[5], progress) * splash->size;
        if (pvars->half) {
            dims[2] *= D_L02_001DCFCC;
            dims[0] *= D_L02_001DCFCC;
            dims[1] *= D_L02_001DCFCC;
        }
        for (j = 0; j < 6; j++) {
            D_L02_001E0420[j] = 0x80808080;
            D_L02_001E0440[j].u = D_L02_001DCFD0[j].u;
            D_L02_001E0440[j].v = D_L02_001DCFD0[j].v;
            switch (j) {
            case 0: case 2: case 4: across = dims[0] * -D_L02_001DD000; break;
            case 1: case 3: case 5: across = dims[0] * D_L02_001DD000; break;
            }
            switch (j) {
            case 0: case 1: height = D_L02_001DD004; break;
            case 2: case 3: height = D_L02_001DD008 * dims[1]; break;
            case 4: case 5: height = D_L02_001DD008 * dims[1] + (D_L02_001DD00C - D_L02_001DD008) * dims[2]; break;
            }
            D_L02_00282FA0[j].x = splash->pos.x + side.x * across + up.x * height;
            D_L02_00282FA0[j].y = splash->pos.y + side.y * across + up.y * height;
            D_L02_00282FA0[j].z = splash->pos.z + side.z * across + up.z * height;
        }
        func_003D3A24(6, D_L02_00282FA0, D_L02_001E0420, D_L02_001E0440, 1);
    }
    func_003A9440(0x47, 0x5360B);
}
/* localdecomp:end func_L02_003536D8 */
