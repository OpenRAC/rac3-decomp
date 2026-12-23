#include "common.h"
#include "names/levels/data_31.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* declared by functions of L31_00346798.c, which this file was cut from */
extern s32 vidcomic_cast_and_push(void *, void *, vu0_v4 *, s32, f32, f32);

/* localdecomp:start func_L31_00346838 */
#include "vu0.h"

extern s32 vidcomic_cast_and_push(void *, void *, vu0_v4 *, s32, f32, f32);

typedef struct {
    u8 pad[0x18];
    s32 x18;
} VidcomicCollResult;
__asm__(".extern D_L31_001DCFCC, 4");
__asm__(".extern D_L31_001DCFD0, 4");
extern f32 vidcomic_collision_margin;
extern f32 vidcomic_cast_moby_margin;
extern VidcomicCollResult coll_result;
extern vu0_v4 coll_hit_point_vidcomic_l31;
extern void vec_set_length(void *, void *, f32);
extern int coll_line(void *, void *, int, void *, int);
extern s32 func_L30_003445B8(s32);
extern void platform_box_edge_point(s32, void *, void *, f32);
extern f32 vec_distance(void *, void *);

/* Casts a ray from h above the position along dir for len (plus a margin). On a hit that is
   closer than len, or when force is set, moves the position so the ray origin ends len short of
   the hit. Returns 1 if the ray hit. */
s32 vidcomic_cast_and_push(void *moby, void *pos_ptr, vu0_v4 *dir, s32 force, f32 length, f32 height) {
    vu0_v4 origin;
    vu0_v4 end;
    vu0_v4 delta;
    vu0_v4 adjusted;
    vu0_v4 *pos = pos_ptr;

    *(vu0_q *)&origin = *(vu0_q *)pos;
    origin.z += height;
    vec_set_length(&delta, dir, length + vidcomic_collision_margin);
    vec_add_ab(&end, &origin, &delta);
    if (coll_line(&origin, &end, 2, moby, 0)) {
        if (coll_result.x18 != 0 && func_L30_003445B8(coll_result.x18)) {
            platform_box_edge_point(coll_result.x18, &adjusted, &origin, length + vidcomic_cast_moby_margin);
        }
        if (vec_distance(&origin, &coll_hit_point_vidcomic_l31) < length || force != 0) {
            vec_sub_ab(&delta, &origin, &coll_hit_point_vidcomic_l31);
            vec_set_length(&delta, &delta, length);
            vec_add_ba(&origin, &coll_hit_point_vidcomic_l31, &delta);
            *(vu0_q *)pos = *(vu0_q *)&origin;
            pos->z -= height;
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L31_00346838 */
