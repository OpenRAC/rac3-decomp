#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L03_004117D8 */
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    s16 life;
    s16 pad2;
    f32 w;
    f32 h;
    f32 spin;
    s32 i10;
    s32 c0;
    s32 c1;
    s32 n;
} SceneExhaustParams;
typedef struct { u8 pad[0x1A0]; u8 *list[1]; } PlayingSceneMobyList;
extern PlayingSceneMobyList phoenix_playing_scene;
extern SceneExhaustParams phoenix_scene_exhaust_params __attribute__((section(".sdata")));
__asm__(".extern D_L03_001D6A90, 4");
extern s32 rand_below(s32);
extern void moby_joint_matrix(u8 *, s32, f32 *);
extern f32 vec_length(void *);
extern void vec_scale(void *, void *, f32);
extern void vec4_transform(void *, void *, void *);
extern void vec_jitter(f32 *, f32);
extern u8 *particle_spawn_smoke_puff(f32 *, f32 *, s32, s32, s32, s32, s32, s32);

/* Emits particles at a point in the frame of joint 1 of a moby in the playing scene's list: two
   large ones plus two smaller, randomly tinted ones, all scaled with the joint matrix. Probably
   engine exhaust. */
void phoenix_scene_exhaust_spawn(s32 scene_index, void *offset) {
    f32 vb[4];
    f32 *v = vb;
    SceneExhaustParams main_params;
    SceneExhaustParams extra_params;
    f32 angles[4];
    f32 position[4];
    f32 local_offset[4];
    f32 joint_matrix[16];
    u8 *moby;
    s32 r;
    s32 i;
    f32 scale;
    f32 end_size;
    f32 start_size;
    moby = phoenix_playing_scene.list[scene_index];
    *(u128_t *)vb = *(u128_t *)offset;
    main_params = phoenix_scene_exhaust_params;
    main_params.w = 300.0f;
    main_params.c0 = 0x40505570;
    main_params.c1 = 0x202020;
    main_params.life = 0x78;
    main_params.h = 200.0f;
    main_params.spin = 0.026f;
    extra_params = phoenix_scene_exhaust_params;
    extra_params.c1 = 0x20;
    extra_params.c0 = 0x80102080;
    extra_params.life = 0x19;
    extra_params.w = 200.0f;
    extra_params.spin = 0.026f;
    extra_params.n = 2;
    extra_params.h = 100.0f;
    r = rand_below(100);
    moby_joint_matrix(moby, 1, joint_matrix);
    scale = vec_length(joint_matrix);
    vec_scale(local_offset, local_offset, scale);
    vec4_transform(local_offset, v, joint_matrix);
    vec_add_ab(position, local_offset, joint_matrix + 12);
    qzero(angles);
    vec_jitter(angles, main_params.spin);
    start_size = scale * main_params.h + (f32)r;
    end_size = scale * main_params.w + (f32)r;
    particle_spawn_smoke_puff(position, angles, main_params.c0, main_params.c1, (s32)(scale * (f32)main_params.life), (s32)start_size, (s32)end_size, rand_below(2));
    particle_spawn_smoke_puff(position, angles, extra_params.c0, extra_params.c1, (s32)(scale * 0.5f * (f32)main_params.life), (s32)start_size, (s32)end_size, 0);
    for (i = 0; i < extra_params.n; i++) {
        qzero(angles);
        vec4_transform(local_offset, v, joint_matrix);
        vec_add_ab(position, local_offset, joint_matrix + 12);
        r = rand_below(0x32);
        vec_jitter(angles, main_params.spin);
        extra_params.c0 = ((rand_below(100) + 0x3C) << 8) | 0xFF1400FF;
        start_size = scale * extra_params.h + (f32)r;
        end_size = scale * extra_params.w + (f32)r;
        particle_spawn_smoke_puff(position, angles, extra_params.c0, extra_params.c1, (s32)(scale * (f32)extra_params.life - scale * 0.5f * (f32)rand_below(extra_params.life)), (s32)start_size, (s32)end_size, 1);
    }
}
/* localdecomp:end func_L03_004117D8 */

/* localdecomp:start func_L03_00411BD0 */
typedef struct { float x, y, z, w; } SceneExhaustOffset;
extern void phoenix_scene_exhaust_spawn(s32, void *);

/* Runs `phoenix_scene_exhaust_spawn` on a scene moby at two points mirrored either side of it, probably its
   two engines. */
void phoenix_scene_exhaust_pair_spawn(s32 scene_index) {
    SceneExhaustOffset left_offset, right_offset;
    *(u128_t *)&left_offset = 0;
    *(u128_t *)&right_offset = 0;
    left_offset.x = -2.0f;
    left_offset.y = 0.6f;
    right_offset.x = -2.0f;
    right_offset.y = -0.6f;
    phoenix_scene_exhaust_spawn(scene_index, &left_offset);
    phoenix_scene_exhaust_spawn(scene_index, &right_offset);
}
/* localdecomp:end func_L03_00411BD0 */
