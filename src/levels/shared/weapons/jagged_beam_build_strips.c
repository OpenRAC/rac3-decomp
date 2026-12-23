#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_17.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/weapons/jagged_beam_build_strips.h"

/* localdecomp:start func_L17_003B8400 */
#include "vu0.h"

extern void mat3_from_euler_vu0(void *, void *);
extern f32 vec_length(void *);
extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
extern void vec_set_length(void *, void *, f32);
extern void draw_callback_add(void *, void *);
extern s32 light_add(void *, s32, f32, f32);
extern void jagged_beam_reset_points(u8 *);
extern void jagged_beam_build_strips(u8 *);
extern void func_L17_003B8B18(u8 *);
extern s32 level_current;
extern f32 jagged_beam_segment_length;
__asm__(".extern D_L17_001DE5C4, 4");
extern s32 jagged_beam_point_count;
__asm__(".extern D_L17_001DE560, 4");
extern s32 jagged_beam_halo_colour;
__asm__(".extern D_L17_001DE5A8, 4");
extern s32 jagged_beam_core_colour;
__asm__(".extern D_L17_001DE5A4, 4");
typedef int Q_003B8400 __attribute__((mode(TI)));
static __inline__ void qcopy_003B8400(void *d, void *s) { *(Q_003B8400 *)d = *(Q_003B8400 *)s; }
extern u8 jagged_beam_points[];

/* Update of what is probably an electric beam. It sets the start and end points and the number
   of segments, rebuilds the jagged points, stores the last few straight ahead of the moby,
   queues the draw callback and adds its light on the first frame. */
void jagged_beam_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *parent;
    s32 i;
    vu0_v4 tmp;
    vu0_v4 point;

    mat3_from_euler_vu0(moby + 0xC0, moby + 0xF0);
    *(vu0_v4 *)(pvars + 0x10) = *(vu0_v4 *)pvars = *(vu0_v4 *)(moby + 0x10);
    parent = *(u8 **)(moby + 0xB8);
    if (parent != 0 && *(s16 *)(parent + 0xAA) == 0x1AF1) {
        vec_sub_ba(&tmp, *(u8 **)(parent + 0x68) + 0xD50, parent + 0x10);
        jagged_beam_segment_length = vec_length(&tmp) / 15.0f;
    }
    *(f32 *)(pvars + 0x20) += (6.0f - *(f32 *)(pvars + 0x20)) * 0.084000006f + 12.0f;
    tmp.x = 0.0f;
    tmp.y = *(f32 *)(pvars + 0x20);
    tmp.z = 0.0f;
    vec_add_ab(pvars + 0x10, pvars, &tmp);
    tmp = *(vu0_v4 *)(pvars + 0x10);
    if (*(u8 **)(moby + 0xB8) != 0 && *(s16 *)(*(u8 **)(moby + 0xB8) + 0xAA) == 0x1AF1) {
        jagged_beam_point_count = rand_int(0xD, 0x14);
        jagged_beam_halo_colour = 0x800030;
        jagged_beam_core_colour = 0x7F007F;
    } else {
        switch (level_current) {
        default:
            jagged_beam_point_count = rand_below(20);
            break;
        case 4:
            jagged_beam_point_count = 20;
            break;
        case 11:
            jagged_beam_point_count = 20;
            break;
        }
    }
    jagged_beam_reset_points(moby);
    jagged_beam_build_strips(moby);
    for (i = jagged_beam_point_count - 4; i < jagged_beam_point_count; i++) {
        vec_set_length(&point, moby + 0xC0, jagged_beam_segment_length * (f32)i);
        vec_add_ab(&point, &point, moby + 0x10);
        qcopy_003B8400(jagged_beam_points + *(s32 *)(pvars + 0x38) * 0x280 + i * 16, &point);
    }
    draw_callback_add(func_L17_003B8B18, moby);
    if (moby[0x20] == 0) {
        *(s32 *)(pvars + 0x24) = light_add(pvars, 0, 0.0f, 0.0f);
        moby[0x20] = 1;
        *(s32 *)(pvars + 0x2C) = jagged_beam_point_count;
        *(s32 *)(pvars + 0x30) = -1;
    }
}
/* localdecomp:end func_L17_003B8400 */

/* localdecomp:start func_L17_003B8658 */
#include "vu0.h"
extern s32 jagged_beam_point_count;
__asm__(".extern D_L17_001DE560, 4");
extern s32 jagged_beam_reset_pending;
__asm__(".extern D_L17_001DE564, 4");
extern f32 D_L17_001DE568;
__asm__(".extern D_L17_001DE568, 4");
extern s32 D_L17_001DE56C;
__asm__(".extern D_L17_001DE56C, 4");
extern s32 jagged_beam_wave_phase;
__asm__(".extern D_L17_001DE570, 4");
extern s32 jagged_beam_height_phase;
__asm__(".extern D_L17_001DE580, 4");
extern u8 jagged_beam_points[];
extern void vec_set_length(void *, void *, f32);

/* When the reset flag is set, lays the beam's points out in an even straight line from start to
   end and clears the wave phases. */
void jagged_beam_reset_points(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 span;
    vu0_v4 step;
    s32 i;
    u32 points;

    if (jagged_beam_reset_pending != 0) {
        jagged_beam_reset_pending = 0;
        vec_sub_ab(&span, pvars + 0x10, pvars);
        vec_set_length(&step, &span, D_L17_001DE568 / (f32)jagged_beam_point_count);
        points = *(s32 *)(pvars + 0x38) * 640;
        points += (u32)jagged_beam_points;
        *(vu0_q *)points = *(vu0_q *)pvars;
        for (i = 1; i < jagged_beam_point_count; i++) {
            vec_add_ba(&((vu0_v4 *)(jagged_beam_points + *(s32 *)(pvars + 0x38) * 640))[i],
                       &((vu0_v4 *)(jagged_beam_points + *(s32 *)(pvars + 0x38) * 640))[i - 1], &step);
        }
        D_L17_001DE56C = 0;
        jagged_beam_wave_phase = 0;
        jagged_beam_height_phase = 0;
    }
}
/* localdecomp:end func_L17_003B8658 */

/* localdecomp:start func_L17_003B8748 */
#include "vu0.h"
extern f32 rand_angle(void);
extern f32 angle_add(f32, f32);
extern void vec_set_length(void *, void *, f32);
extern void vec_scale(void *, void *, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 angle_wrap(f32);
extern f32 fast_sin(f32);
extern f32 fast_cos(f32);
extern f32 fast_atan2(f32, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern u8 zero_vector_phoenix_attack;
extern f32 jagged_beam_wave_point_step;
__asm__(".extern D_L17_001DE574, 4");
extern f32 jagged_beam_wave_height;
__asm__(".extern D_L17_001DE578, 4");
extern f32 jagged_beam_wave_side_radius;
__asm__(".extern D_L17_001DE57C, 4");
extern f32 jagged_beam_height_phase_speed;
__asm__(".extern D_L17_001DE584, 4");
extern f32 jagged_beam_height_point_step;
__asm__(".extern D_L17_001DE588, 4");
extern f32 jagged_beam_jitter_min;
__asm__(".extern D_L17_001DE594, 4");
extern f32 jagged_beam_jitter_max;
__asm__(".extern D_L17_001DE598, 4");
__asm__(".extern D_L17_001DE560, 4");
__asm__(".extern D_L17_001DE568, 4");
__asm__(".extern D_L17_001DE56C, 4");
__asm__(".extern D_L17_001DE570, 4");
__asm__(".extern D_L17_001DE580, 4");
__asm__(".extern D_L17_001DE5C4, 4");
typedef struct { vu0_v4 v; u8 p10[8]; u8 b18; u8 b19; u16 h1A; u8 p1C[0x14]; } JaggedBeamDamageInfo;
typedef struct { vu0_v4 a[20]; vu0_v4 b[20]; } JaggedBeamStrips;
extern JaggedBeamStrips jagged_beam_points_003B8748[];
static __inline__ void qcopy_003B8748(void *d, void *s) { *(vu0_q *)d = *(vu0_q *)s; }

/* Rebuilds the beam's two point strips for this frame: one randomly jittered along the moby's
   direction, and a second that adds a traveling wave around it. Every other point also fills a
   damage record. */
void jagged_beam_build_strips(u8 *moby) {
    u8 *pvars;
    vu0_v4 zero;
    vu0_v4 span;
    vu0_v4 delta;
    vu0_v4 segment;
    vu0_v4 side_offset;
    vu0_v4 point;
    JaggedBeamDamageInfo damage_info;
    f32 segment_fraction;
    s32 i;
    f32 index;
    f32 dz, dx, dy;
    f32 wave_phase, wave_height, side_angle, side_radius;

    segment_fraction = D_L17_001DE568 / (f32)jagged_beam_point_count;
    pvars = *(u8 **)(moby + 0x68);
    *(f32 *)&D_L17_001DE56C = rand_angle();
    *(f32 *)&jagged_beam_wave_phase = rand_angle();
    *(f32 *)&jagged_beam_height_phase = angle_add(*(f32 *)&jagged_beam_height_phase, jagged_beam_height_phase_speed);
    qzero(&zero);
    *(s32 *)(pvars + 0x2C) = jagged_beam_point_count;
    vec_sub_ba(&span, pvars + 0x10, pvars);
    vec_set_length(&span, &span, 1.0f);
    vec_scale(&segment, &span, segment_fraction);
    qcopy_003B8748(&jagged_beam_points_003B8748[*(s32 *)(pvars + 0x38)].a[0], moby + 0x10);
    qcopy_003B8748(&jagged_beam_points_003B8748[*(s32 *)(pvars + 0x38)].b[0], moby + 0x10);
    for (i = 1; i < jagged_beam_point_count; i++) {
        index = (f32)i;
        vec_set_length(&point, moby + 0xC0, jagged_beam_segment_length * index);
        vec_add_ab(&point, &point, moby + 0x10);
        dz = rand_range_signed(jagged_beam_jitter_min, jagged_beam_jitter_max);
        dx = rand_range_signed(jagged_beam_jitter_min, jagged_beam_jitter_max);
        dy = rand_range_signed(jagged_beam_jitter_min, jagged_beam_jitter_max);
        qcopy_003B8748(&jagged_beam_points_003B8748[*(s32 *)(pvars + 0x38)].a[i], &point);
        jagged_beam_points_003B8748[*(s32 *)(pvars + 0x38)].a[i].z += dz;
        jagged_beam_points_003B8748[*(s32 *)(pvars + 0x38)].a[i].x += dx;
        jagged_beam_points_003B8748[*(s32 *)(pvars + 0x38)].a[i].y += dy;
        vec_sub_ba(&delta, &jagged_beam_points_003B8748[*(s32 *)(pvars + 0x38)].a[i],
                   &jagged_beam_points_003B8748[*(s32 *)(pvars + 0x38)].a[i - 1]);
        wave_phase = angle_wrap(*(f32 *)&jagged_beam_wave_phase + index * jagged_beam_wave_point_step);
        wave_height = jagged_beam_wave_height * fast_sin(angle_wrap(*(f32 *)&jagged_beam_height_phase + index * jagged_beam_height_point_step));
        qcopy_003B8748(&jagged_beam_points_003B8748[*(s32 *)(pvars + 0x38)].b[i],
                       &jagged_beam_points_003B8748[*(s32 *)(pvars + 0x38)].a[i]);
        dz = wave_height * fast_sin(wave_phase) + rand_range_signed(0.0f, 0.1f);
        jagged_beam_points_003B8748[*(s32 *)(pvars + 0x38)].b[i].z += dz;
        side_angle = angle_add(fast_atan2(delta.x, delta.y), 1.5707964f);
        side_radius = jagged_beam_wave_side_radius * fast_cos(wave_phase);
        side_offset.x = fast_cos(side_angle) * side_radius;
        side_offset.y = fast_sin(side_angle) * side_radius;
        side_offset.z = 0.0f;
        vec_add_ba(&jagged_beam_points_003B8748[*(s32 *)(pvars + 0x38)].b[i],
                   &jagged_beam_points_003B8748[*(s32 *)(pvars + 0x38)].b[i], &side_offset);
        if (i >= 2 && (i == jagged_beam_point_count - 1 || (i & 1) == 0)) {
            damage_info_fill(&damage_info, moby, 1, 10.0f, &zero_vector_phoenix_attack);
            damage_info.h1A = *(u16 *)(moby + 0xAA);
        }
    }
}
/* localdecomp:end func_L17_003B8748 */
