#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/vehicles/scene_ship_draw_flares.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
typedef int u128_t __attribute__((mode(TI)));
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);


/* `scene_ship_draw_flares`: from the US C of func_003B98B8 (rac3-uya-decomp, commit 13cf5c5), matched here with
   this file's flags. */


/* localdecomp:start func_003BEDB0 */
extern s32 glow_draw_requested_003BEDB0;
__asm__(".extern D_001D9348_003BEDB0, 16");
typedef struct { u8 b[8]; } ShipFlareJointIds;
typedef struct { u128_t q[4]; } ShipFlareQuadData;
extern ShipFlareJointIds scene_ship_flare_joints[];
extern ShipFlareQuadData D_001D8D90[];
__asm__(".extern D_001D8DD0, 1");
extern u8 D_001D8DD0;
extern s32 glow_draw_requested;
/* Retail writes this address through lui $at/lo, not through $gp: the store
   goes through an alias declared sized with an `.extern X, 16` hint (docs/wiki/Matching-Patterns.md: gcc leaves the access to the assembler as one macro, which the hint makes it expand with lui, as SN's single-pass Ps2EeAs did); the read keeps the sized global, through $gp. */
extern void moby_get_joint_matrices();
extern void fx_quad_build();
extern void fx_quad_draw();
/* Draw callback that renders one effect sprite at each of two joints of a moby (probably engine
   flares). */
void scene_ship_draw_flares(void *moby) {
    ShipFlareJointIds joints;
    u8 joint_xforms[0x80];
    ShipFlareQuadData m;
    u8 packet[0x90];
    s32 i;
    u8 *r;
    u8 *b = joint_xforms;
    joints = scene_ship_flare_joints[0];
    moby_get_joint_matrices(moby, 2, &joints, b);
    r = b;
    m = D_001D8D90[0];
    for (i = 1; i >= 0; i--) {
        fx_quad_build(packet, 0x16, 0x80808080, &D_001D8DD0, &m, 1);
        fx_quad_draw(packet, r, 0);
        r += 0x40;
    }
    glow_draw_requested_003BEDB0 = glow_draw_requested | 1;
}
/* localdecomp:end func_003BEDB0 */
