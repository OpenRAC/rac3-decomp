#include "common.h"
#include "names/boot_elf.h"
#include "vu0.h"
#include "structs/moby_types.h"
#include "structs/system_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void scene_ship_draw_flares();
/* --- end of declarations from other files --- */

/* declarations of 3BE710.c's earlier functions (tools/port_from_us.py) */

/* localdecomp:start func_003BF168 */
extern FlareJointIds scene_ship_flare_joints[];
extern FlareQuadCorners scene_ship_flare_corners[];
__asm__(".extern D_001D8DD0, 1");
extern u8 scene_ship_flare_uvs;
extern s32 frame_blur_request_flags;
extern void moby_get_joint_matrices();
extern void fx_quad_build();
extern void fx_quad_draw();
/* Draw callback that renders one effect sprite at each of two joints of a moby (probably engine
   flares). */
void scene_ship_draw_flares(void *moby) {
    FlareJointIds joints;
    u8 joint_xforms[0x80];
    FlareQuadCorners m;
    u8 packet[0x90];
    s32 i;
    u8 *r;
    u8 *b = joint_xforms;
    joints = scene_ship_flare_joints[0];
    moby_get_joint_matrices(moby, 2, &joints, b);
    r = b;
    m = scene_ship_flare_corners[0];
    for (i = 1; i >= 0; i--) {
        fx_quad_build(packet, 0x16, 0x80808080, &scene_ship_flare_uvs, &m, 1);
        fx_quad_draw(packet, r, 0);
        r += 0x40;
    }
    frame_blur_request_flags = frame_blur_request_flags | 1;
}
/* localdecomp:end func_003BF168 */
