#include "common.h"
#include "names/levels/data_02.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"

typedef struct EmitterSplash {
    f32 x;
    f32 y;
    u8 pad08[0xC];
    s32 state;
    f32 t18;
    f32 t1C;
} EmitterSplash;
typedef struct SplashStage {
    f32 thr;
    f32 pad[6];
} SplashStage;
typedef struct O_L02_003532F0 {
    u8 pad00[0x20];
    s32 count;
    u8 pad24[0xC];
    f32 vx;
    f32 vy;
} O_L02_003532F0;

typedef struct SplashEmitterVars {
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
} SplashEmitterVars;
typedef struct SplashEmitterMoby {
    u8 pad00[0x20];
    u8 b20;
    u8 pad21[0x47];
    SplashEmitterVars *sub;
} SplashEmitterMoby;

/* declared by functions of L02_00352C80.c, which this file was cut from */
extern SplashStage splash_emitter_stages[];
extern void splash_emitter_splashes_draw(s32);

/* localdecomp:start func_L02_003536D8 */
#include "vu0.h"
typedef struct { f32 u; f32 v; } SplashUv;
typedef struct { f32 x; f32 y; f32 z; } V3_003536D8;
typedef struct { vu0_v4 pos; f32 size; s32 stage; f32 time; f32 time_step; } P_003536D8;
typedef struct { u8 pad0[0xa]; u8 half; u8 padb[0xd]; s32 tex; u8 pad1c[4]; s32 splash_max; u8 pad24[0x3c]; P_003536D8 splashes[1]; } SplashDrawVars;
extern void packet_set_gs_register(s32, unsigned long);
extern long fx_tex0(s32);
extern void fx_strip_vu1_setup(void);
extern void vec3_cross(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 lerp(f32, f32, f32);
extern void fx_strip(s32, void *, void *, void *, s32);
extern vu0_v4 camera_position;
__asm__(".extern D_L02_001DCFCC, 4");
extern f32 splash_emitter_small_scale;
__asm__(".extern D_L02_001DCFD0, 8");
extern SplashUv splash_emitter_strip_uvs[] __attribute__((section(".sdata")));
__asm__(".extern D_L02_001DD000, 4");
extern f32 splash_emitter_strip_width_scale;
__asm__(".extern D_L02_001DD004, 4");
extern f32 splash_emitter_strip_base_height;
__asm__(".extern D_L02_001DD008, 4");
extern f32 splash_emitter_strip_mid_scale;
__asm__(".extern D_L02_001DD00C, 4");
extern f32 splash_emitter_strip_top_scale;
extern u32 splash_emitter_strip_colors[] __attribute__((section(".sdata")));
extern SplashUv splash_emitter_strip_vertex_uvs[] __attribute__((section(".sdata")));
extern V3_003536D8 splash_emitter_strip_positions[];

/* Draws each live splash as an upright, camera-facing strip of two quads, with its width and the
   two heights interpolated over the current animation stage. */
void splash_emitter_splashes_draw(s32 pvars_addr) {
    SplashDrawVars *pvars = (SplashDrawVars *)pvars_addr;
    P_003536D8 *splash;
    s32 i;
    s32 j;
    f32 across;
    f32 height;
    f32 progress;
    SplashStage *stage_info;
    vu0_v4 up;
    vu0_v4 to_camera;
    vu0_v4 side;
    f32 dims[3];

    qzero(&up);
    up.z = 1.0f;
    packet_set_gs_register(8, 5);
    height = 0.0f;
    packet_set_gs_register(0x14, 0xFF9000000260);
    across = height;
    packet_set_gs_register(0x47, 0x513F1);
    packet_set_gs_register(6, fx_tex0(pvars->tex + 0x64));
    fx_strip_vu1_setup();
    packet_set_gs_register(0x42, 0x8000000044);
    splash = pvars->splashes;
    for (i = 0; i < pvars->splash_max; i++, splash++) {
        if (splash->stage == -1) continue;
        vec_sub_ba(&to_camera, &camera_position, &splash->pos);
        vec3_cross(&side, &to_camera, &up);
        vec_set_length(&side, &side, 1.0f);
        stage_info = &splash_emitter_stages[splash->stage];
        progress = splash->time / stage_info->thr;
        dims[0] = lerp(stage_info->pad[0], stage_info->pad[1], progress) * splash->size;
        dims[1] = lerp(stage_info->pad[2], stage_info->pad[3], progress) * splash->size;
        dims[2] = lerp(stage_info->pad[4], stage_info->pad[5], progress) * splash->size;
        if (pvars->half) {
            dims[2] *= splash_emitter_small_scale;
            dims[0] *= splash_emitter_small_scale;
            dims[1] *= splash_emitter_small_scale;
        }
        for (j = 0; j < 6; j++) {
            splash_emitter_strip_colors[j] = 0x80808080;
            splash_emitter_strip_vertex_uvs[j].u = splash_emitter_strip_uvs[j].u;
            splash_emitter_strip_vertex_uvs[j].v = splash_emitter_strip_uvs[j].v;
            switch (j) {
            case 0: case 2: case 4: across = dims[0] * -splash_emitter_strip_width_scale; break;
            case 1: case 3: case 5: across = dims[0] * splash_emitter_strip_width_scale; break;
            }
            switch (j) {
            case 0: case 1: height = splash_emitter_strip_base_height; break;
            case 2: case 3: height = splash_emitter_strip_mid_scale * dims[1]; break;
            case 4: case 5: height = splash_emitter_strip_mid_scale * dims[1] + (splash_emitter_strip_top_scale - splash_emitter_strip_mid_scale) * dims[2]; break;
            }
            splash_emitter_strip_positions[j].x = splash->pos.x + side.x * across + up.x * height;
            splash_emitter_strip_positions[j].y = splash->pos.y + side.y * across + up.y * height;
            splash_emitter_strip_positions[j].z = splash->pos.z + side.z * across + up.z * height;
        }
        fx_strip(6, splash_emitter_strip_positions, splash_emitter_strip_colors, splash_emitter_strip_vertex_uvs, 1);
    }
    packet_set_gs_register(0x47, 0x5360B);
}
/* localdecomp:end func_L02_003536D8 */
