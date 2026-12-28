#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/moby.h"
extern void moby_point_position_us(void *, s32, void *);
extern f32 angle_add_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);


/* localdecomp:start func_L01_003075F8 */
__asm__(".extern D_L01_001DC64C, 4");
extern f32 storm_gun_glow_angle_a_us;
__asm__(".extern D_L01_001DC650_003075F8, 4");
extern f32 D_L01_001DC650_003075F8;
__asm__(".extern D_L01_001DC634, 4");
extern f32 D_L01_001DC634;
extern f32 storm_gun_glow_offsets_us[];
extern u8 D_L01_0026FBB0[];
extern vu0_v4 storm_gun_core_position_us __attribute__((section(".sdata")));
extern void moby_pose_chain_us(void *, s32, void *, void *);
extern void random_point_near_us(int, long);
extern s32 random_next_us(void);

typedef struct {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ f32 unk_0C;
} StormGunGlowDrawData;

void storm_gun_arc_wobble(s32 a0, f32 *e, s32 n);
void storm_gun_arc_draw(s32 owner, vu0_v4 *start, vu0_v4 *end, u8 *controls);
void moby_ring_normal(u8 *object, vu0_v4 *origin, vu0_v4 *out, f32 radius);
void storm_gun_glow_billboard(s32 unused, s32 target, u32 color, s32 n, f32 scale);
void moby_joint_offset_point(u8 *obj, s32 idx, f32 *out, f32 *off);
void storm_gun_sparks_spawn_us(vu0_v4 *position, s32 count, f32 scale);

/* Draw callback of the Plasma Storm gun: draws the glows at its joints, an orange core that
   trails behind them and grows with the spin speed, and jittering arcs from the core to the
   prongs, with a few sparks now and then. */
void storm_gun_glow_draw_us(struct Moby *self) {
    extern void vec4_transform_us(f32 *, f32 *, f32 *);
    extern void vec3_cross_us(void *, void *, void *);
    extern void vec_set_length_us(f32 *, f32 *, f32);
    extern void func_L01_00445208_003075F8(void *, void *, s32 *, f32, f32, f32);
    vu0_v4 v[5];
    vu0_v4 pts[5];
    vu0_v4 m[4];
    vu0_v4 rows[4];
    s32 id;
    s32 junk;
    StormGunGlowDrawData *p;
    s32 i;
    s32 r;

    random_point_near_us(0x47, 0x53001);
    p = self->pvar;
    storm_gun_arc_wobble((s32)self, (f32 *)D_L01_0026FBB0, 4);
    id = 0;
    moby_pose_chain_us(self, 1, &id, m);
    m[3].w = 1.0f;
    m[3].x = 0.0f;
    m[3].y = 0.0f;
    m[3].z = 0.0f;
    storm_gun_glow_offsets_us[4] = fast_sin_us(storm_gun_glow_angle_a_us) * 0.015f + 0.4f;
    storm_gun_glow_offsets_us[6] = fast_cos_us(storm_gun_glow_angle_a_us) * 0.0149f;
    storm_gun_glow_offsets_us[5] = -fast_cos_us(D_L01_001DC650_003075F8) * 0.0151f;
    storm_gun_glow_angle_a_us = angle_add_us(storm_gun_glow_angle_a_us, DEG_TO_RAD(1440.0f) * NTSC_FRAME_TIME);
    D_L01_001DC650_003075F8 = angle_add_us(D_L01_001DC650_003075F8, DEG_TO_RAD(1420.0f) * NTSC_FRAME_TIME);
    for (i = 0; i < 5; i++) {
        vec4_transform_us((f32 *)&pts[i], &storm_gun_glow_offsets_us[i * 4], (f32 *)m);
    }
    moby_joint_offset_point(self, 0, (f32 *)&v[0], (f32 *)&pts[0]);
    storm_gun_glow_billboard((s32)self, (s32)&v[0], 0x7F7F2020, 0x40, 0.11f);
    storm_gun_glow_billboard((s32)self, (s32)&v[0], 0x7FFF4040, 0x78, 0.05f);
    moby_joint_offset_point(self, 0, (f32 *)&v[1], (f32 *)&pts[1]);
    if (storm_gun_core_position_us.w == -1.0f) {
        storm_gun_core_position_us = v[1];
        storm_gun_core_position_us.w = 0.0f;
    } else {
        junk = 0;
        func_L01_00445208_003075F8(&storm_gun_core_position_us, &v[1], &junk, 0.25f, 0.200000018f, 0.5f);
    }
    storm_gun_glow_billboard((s32)self, (s32)&storm_gun_core_position_us, 0x7F00397F, 0x40, p->unk_0C * 2.25f * 0.082499996f);
    storm_gun_glow_billboard((s32)self, (s32)&storm_gun_core_position_us, 0x7F0072FF, 0x78, p->unk_0C * 2.25f * 0.0375f);
    moby_joint_offset_point(self, 1, (f32 *)&v[2], (f32 *)&pts[2]);
    storm_gun_glow_billboard((s32)self, (s32)&v[2], 0x7F7F2020, 0x40, 0.055f);
    storm_gun_glow_billboard((s32)self, (s32)&v[2], 0x7FFF4040, 0x78, 0.025f);
    moby_joint_offset_point(self, 2, (f32 *)&v[3], (f32 *)&pts[3]);
    storm_gun_glow_billboard((s32)self, (s32)&v[3], 0x7F7F2020, 0x40, 0.055f);
    storm_gun_glow_billboard((s32)self, (s32)&v[3], 0x7FFF4040, 0x78, 0.025f);
    moby_joint_offset_point(self, 3, (f32 *)&v[4], (f32 *)&pts[4]);
    storm_gun_glow_billboard((s32)self, (s32)&v[4], 0x7F7F2020, 0x40, 0.055f);
    storm_gun_glow_billboard((s32)self, (s32)&v[4], 0x7FFF4040, 0x78, 0.025f);
    storm_gun_arc_draw((s32)self, &v[0], &storm_gun_core_position_us, D_L01_0026FBB0);
    moby_ring_normal(self, &storm_gun_core_position_us, &rows[0], p->unk_0C * 0.35f);

    vec_sub_ba(&rows[1], &storm_gun_core_position_us, &v[2]);
    vec_set_length_us((f32 *)&rows[1], (f32 *)&rows[1], 1.0f);
    vec3_cross_us(&rows[1], &rows[1], &rows[0]);
    vec_set_length_us((f32 *)&rows[1], (f32 *)&rows[1], 1.0f);
    vec3_cross_us(&rows[1], &rows[1], &rows[0]);
    vec_set_length_us((f32 *)&rows[1], (f32 *)&rows[1], p->unk_0C * 0.45f);
    vec_add_ab(&rows[2], &rows[1], &storm_gun_core_position_us);
    storm_gun_arc_draw((s32)self, &v[2], &rows[2], D_L01_0026FBB0 + 0x80);
    storm_gun_glow_billboard((s32)self, (s32)&rows[2], 0x7F7F2020, 0x40, 0.055f);
    storm_gun_glow_billboard((s32)self, (s32)&rows[2], 0x7FFF4040, 0x78, 0.025f);
    if (random_next_us() % 11 == 0 && p->unk_0C > D_L01_001DC634) {
        storm_gun_sparks_spawn_us(&rows[2], 1, 0.0f);
    }

    vec_sub_ba(&rows[1], &storm_gun_core_position_us, &v[3]);
    vec_set_length_us((f32 *)&rows[1], (f32 *)&rows[1], 1.0f);
    vec3_cross_us(&rows[1], &rows[1], &rows[0]);
    vec_set_length_us((f32 *)&rows[1], (f32 *)&rows[1], 1.0f);
    vec3_cross_us(&rows[1], &rows[1], &rows[0]);
    vec_set_length_us((f32 *)&rows[1], (f32 *)&rows[1], p->unk_0C * 0.45f);
    vec_add_ab(&rows[2], &rows[1], &storm_gun_core_position_us);
    storm_gun_arc_draw((s32)self, &v[3], &rows[2], D_L01_0026FBB0 + 0x100);
    storm_gun_glow_billboard((s32)self, (s32)&rows[2], 0x7F7F2020, 0x40, 0.055f);
    storm_gun_glow_billboard((s32)self, (s32)&rows[2], 0x7FFF4040, 0x78, 0.025f);
    if (random_next_us() % 11 == 0 && p->unk_0C > D_L01_001DC634) {
        storm_gun_sparks_spawn_us(&rows[2], 1, 0.0f);
    }

    vec_sub_ba(&rows[1], &storm_gun_core_position_us, &v[4]);
    vec_set_length_us((f32 *)&rows[1], (f32 *)&rows[1], 1.0f);
    vec3_cross_us(&rows[1], &rows[1], &rows[0]);
    vec_set_length_us((f32 *)&rows[1], (f32 *)&rows[1], 1.0f);
    vec3_cross_us(&rows[1], &rows[1], &rows[0]);
    vec_set_length_us((f32 *)&rows[1], (f32 *)&rows[1], p->unk_0C * 0.45f);
    vec_add_ab(&rows[2], &rows[1], &storm_gun_core_position_us);
    storm_gun_arc_draw((s32)self, &v[4], &rows[2], D_L01_0026FBB0 + 0x180);
    storm_gun_glow_billboard((s32)self, (s32)&rows[2], 0x7F7F2020, 0x40, 0.055f);
    storm_gun_glow_billboard((s32)self, (s32)&rows[2], 0x7FFF4040, 0x78, 0.025f);
    if (random_next_us() % 11 == 0 && p->unk_0C > D_L01_001DC634) {
        storm_gun_sparks_spawn_us(&rows[2], 1, 0.0f);
    }

    moby_point_position_us(self, 1, &rows[3]);
    storm_gun_arc_draw((s32)self, &rows[3], &v[2], D_L01_0026FBB0 + 0x180);
    storm_gun_glow_billboard((s32)self, (s32)&rows[3], 0x7F7F2020, 0x40, 0.055f);
    storm_gun_glow_billboard((s32)self, (s32)&rows[3], 0x7FFF4040, 0x78, 0.025f);
    moby_point_position_us(self, 2, &rows[3]);
    storm_gun_arc_draw((s32)self, &rows[3], &v[3], D_L01_0026FBB0 + 0x100);
    storm_gun_glow_billboard((s32)self, (s32)&rows[3], 0x7F7F2020, 0x40, 0.055f);
    storm_gun_glow_billboard((s32)self, (s32)&rows[3], 0x7FFF4040, 0x78, 0.025f);
    moby_point_position_us(self, 3, &rows[3]);
    storm_gun_arc_draw((s32)self, &rows[3], &v[4], D_L01_0026FBB0 + 0x80);
    storm_gun_glow_billboard((s32)self, (s32)&rows[3], 0x7F7F2020, 0x40, 0.055f);
    storm_gun_glow_billboard((s32)self, (s32)&rows[3], 0x7FFF4040, 0x78, 0.025f);
    if (random_next_us() % 11 == 0) {
        r = random_next_us();
        storm_gun_sparks_spawn_us(&v[1 + r % 4], 1, 0.001f);
    }
    random_point_near_us(0x47, 0x5360B);
}
/* localdecomp:end func_L01_003075F8 */
