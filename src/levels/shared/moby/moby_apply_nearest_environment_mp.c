#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/mp_core/single/d_00241128.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L39_005AC128 */
#include "vu0.h"

typedef struct {
    s32 unk_00;
    u16 x, y, z;
    s16 unk_0A;
    s16 track;
    u8 unk_0E, unk_0F;
    u8 c0, c1, c2;
    u8 d0, d1, d2;
    u8 unk_16;
    u8 e0, e1, e2;
    s16 unk_1A, unk_1C;
    u8 pad[2];
} EnvironmentPoint;

typedef struct {
    u8 r, g, b, pad;
    f32 a, fog_far, c;
} FogColorDistances;

extern s32 environment_point_count_mp;
extern EnvironmentPoint *environment_points_mp;
extern FogColorDistances fog_red __attribute__((section(".sdata")));
extern f32 fog_far_intensity_mp;
extern s32 mp_current_mode;
typedef struct {
    u8 pad0[0x40];
    u8 c[3];
    u8 flags;
    u8 pad44[0x70];
    s32 unk_B4;
} MpSoundStateView;
extern MpSoundStateView mp_sound_state[];
extern f32 lensq_cc2e8(void *);
extern void moby_pack_render_fields(void *, s32, s32, s32, s32);
extern void music_play_mp(s32 a0, s32 a1, s32 a2);
extern void fog_apply(s32);

/* Finds the environment point nearest the moby (within 20 units) and applies its settings: the
   moby's color and +0x38 word, the sound mix, the music track and, when the point has a range,
   the fog color and distances. */
void moby_apply_nearest_environment_mp(struct Moby *moby)
{
    vu0_v4 point_pos;
    vu0_v4 offset;
    vu0_q qa, qb;
    s32 i;
    s32 best = -1;
    f32 best_distance_sq = 1000000.0f;
    f32 distance_sq;
    f32 fog_near, fog_far;

    for (i = 0; i < environment_point_count_mp; i++) {
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(moby->position));
        point_pos.x = environment_points_mp[i].x * 0.25f;
        point_pos.y = environment_points_mp[i].y * 0.25f;
        point_pos.z = environment_points_mp[i].z * 0.25f;
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(point_pos));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
        __asm__("sqc2 %1, %0" : "=m"(offset) : "j"(qa));
        distance_sq = lensq_cc2e8(&offset);
        if (distance_sq < best_distance_sq) {
            best_distance_sq = distance_sq;
            best = i;
        }
    }
    if (best == -1) {
        return;
    }
    if (best_distance_sq > 400.0f) {
        return;
    }
    moby_pack_render_fields(moby, (environment_points_mp[best].c2 << 16) + (environment_points_mp[best].c1 << 8) | environment_points_mp[best].c0, 0, 0, 0);
    *(s32 *)&moby->light = environment_points_mp[best].unk_00;
    if (mp_current_mode != 2) {
        if (environment_points_mp[best].unk_16 != 0) {
            mp_sound_state[0].unk_B4 = environment_points_mp[best].unk_0A;
            mp_sound_state[0].c[0] = environment_points_mp[best].d0;
            mp_sound_state[0].c[1] = environment_points_mp[best].d1;
            mp_sound_state[0].c[2] = environment_points_mp[best].d2;
            mp_sound_state[0].flags |= 7;
        }
        if (mp_current_mode != 2) {
            music_play_mp(environment_points_mp[best].track, 1, 0x400);
        }
    }
    if (environment_points_mp[best].unk_1A < environment_points_mp[best].unk_1C) {
        fog_red.r = environment_points_mp[best].e0;
        fog_red.g = environment_points_mp[best].e1;
        fog_red.b = environment_points_mp[best].e2;
        fog_near = environment_points_mp[best].unk_1A * 1024.0f;
        fog_far = environment_points_mp[best].unk_1C * 1024.0f;
        fog_red.a = fog_near;
        fog_red.fog_far = fog_far;
        fog_red.c = environment_points_mp[best].unk_0E;
        fog_far_intensity_mp = environment_points_mp[best].unk_0F;
        fog_apply(0);
    }
}
/* localdecomp:end func_L39_005AC128 */
