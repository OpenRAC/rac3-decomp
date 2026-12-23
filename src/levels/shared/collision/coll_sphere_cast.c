#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/collision/coll_sphere_cast.h"

/* localdecomp:start func_L01_00446E38 */
#include "vu0.h"

extern void vec3_lerp(void *, void *, void *, f32);
extern f32 vec_distance(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void vec_scale(void *, void *, f32);
extern void packet_wait_flags(s32);
extern s32 coll_sphere_push(void *, f32, s32, void *);
extern s32 func_L01_003FDCA0_00446E38(void *, s32, f32);
extern s32 coll_sphere_camera_groups(void *, s32, f32);
extern s32 func_L01_003FE378_00446E38(void *, void *, f32, s32);
extern s32 func_L01_003FE540_00446E38(void *, void *, f32, f32, s32);

extern s32 coll_temp_buffer;
extern s32 dma_packet_buffers_veldin[];
extern s32 dma_packet_cursor;
extern s32 dma_packet_buffer_size_veldin;
extern s32 dma_packet_buffer_index_veldin;
typedef struct { s32 w0; u8 p4[0x14]; s32 w18; u8 p1C[4]; vu0_v4 v20; vu0_v4 v30; vu0_v4 v40; } CollSphereCastResult;
extern CollSphereCastResult coll_result;

/* Sweeps a sphere from one point to another and returns the fraction of the way to the first
   contact, 1 if there is none. On contact the collision globals receive the sphere's center
   there, the contact point and the unit normal. */
f32 coll_sphere_cast(void *from, void *to, f32 radius, s32 flags, void *skip_moby) {
    vu0_v4 middle;
    f32 length;
    f32 fraction;
    f32 reach;
    s32 camera_groups;
    s32 count;
    s32 k1;
    s32 k2;
    s32 i;
    s32 piece;

    camera_groups = (flags >> 8) & 1;
    vec3_lerp(&middle, from, to, 0.5f);
    fraction = 1.0f;
    length = vec_distance(from, to);
    reach = radius + length * 0.5f;
    coll_temp_buffer = dma_packet_buffers_veldin[dma_packet_buffer_index_veldin] + dma_packet_buffer_size_veldin - 0x8000;
    if (coll_temp_buffer < dma_packet_cursor + 0x1000) {
        packet_wait_flags(1);
        coll_temp_buffer = dma_packet_buffers_veldin[1 - dma_packet_buffer_index_veldin] + dma_packet_buffer_size_veldin - 0x8000;
    }
    /* The gathering pass collects everything within reach of the segment's middle; the sweep is
       tested against that list below. */
    flags &= 0xA7;
    flags |= 0x50;
    count = coll_sphere_push(&middle, reach, flags, skip_moby);
    if (flags & 0x80) {
        k1 = func_L01_003FDCA0_00446E38(&middle, coll_temp_buffer, reach);
        count += k1;
        coll_temp_buffer -= k1 << 6;
    }
    if (camera_groups) {
        k2 = coll_sphere_camera_groups(&middle, coll_temp_buffer, reach);
        count += k2;
        coll_temp_buffer -= k2 << 6;
    }
    if (count) {
        qzero(&coll_result.v40);
        if (func_L01_003FE378_00446E38(from, to, radius, count)) {
            fraction = vec_distance(&coll_result.v20, from) / length;
            vec_set_length(&coll_result.v40, &coll_result.v40, 1.0f);
        }
        piece = coll_temp_buffer;
        for (i = 0; i < count; i++) {
            if (func_L01_003FE540_00446E38(from, to, radius, fraction, piece)) {
                fraction = vec_distance(&coll_result.v20, from) / length;
                vec_set_length(&coll_result.v40, &coll_result.v40, 1.0f);
            }
            piece += 0x40;
        }
    }
    if (fraction < 1.0f) {
        vu0_v4 *q = &coll_result.v30;
        vu0_v4 *p20 = &coll_result.v20;
        *q = *p20;
        vec_scale(p20, &coll_result.v40, -radius);
        vec_add_ba(p20, p20, q);
        if (coll_result.w18 == coll_result.w0) {
            coll_result.w18 = 0;
        }
    }
    return fraction;
}
/* localdecomp:end func_L01_00446E38 */
