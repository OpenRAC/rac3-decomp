#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L30_00348198 */
#include "vu0.h"

extern vu0_v4 crawler_coll_hit_point;

extern s32 coll_sphere_push(void *, s32, u8 *, f32);
extern void vec_set_length(void *, void *, f32);
extern void vec_scale(void *, void *, f32);
extern f32 fast_atan2(f32, f32);

/* If the crawler's sphere overlaps the world, pushes it out to its radius from the contact point
   and points its heading at the contact. */
void vidcomic_crawler_push_out(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 from_contact;

    if (coll_sphere_push(moby + 0x10, 0x12, moby, *(f32 *)(pvars + 0x40)) != 0) {
        vec_sub_ab(&from_contact, moby + 0x10, &crawler_coll_hit_point);
        vec_set_length(&from_contact, &from_contact, *(f32 *)(pvars + 0x40));
        vec_add_ba(moby + 0x10, &from_contact, &crawler_coll_hit_point);
        vec_scale(&from_contact, &from_contact, -1.0f);
        *(f32 *)(pvars + 0x48) = fast_atan2(from_contact.x, from_contact.z);
    }
}
/* localdecomp:end func_L30_00348198 */
