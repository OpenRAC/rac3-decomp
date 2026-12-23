#include "common.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e29e0.h"
#include "vu0.h"

/* localdecomp:start func_L01_003000F8 */
extern s32 func_L01_003F7EE8(u8 *);
extern s32 rand_below(s32);
extern void moby_set_state(u8 *, s32, s32);
extern void moby_remove(void *);
extern f32 vec3_dot(void *, void *);
extern s32 colour_lerp(s32, s32, f32);
extern void moby_set_colour(u8 *, s32, s32, s32);
extern f32 frame_load;
extern u8 camera_forward[];
/* Update of a shiny loose piece: falls with drop physics and fades out like other pieces, and
   tints itself from the color word at pvar +0x50 toward white by how squarely it faces
   `camera_forward` (probably a camera axis), with an occasional 20-frame glint (timer at moby
   +0x96). */
void shiny_drop_piece_update(u8 *moby) {
    u8 *pvars;
    f32 shine;
    s32 tint;
    u32 base_color;
    s32 glint_frames;
    u32 opacity;
    pvars = *(u8 **)(moby + 104);
    switch (moby[32]) {
    case 0:
        if (func_L01_003F7EE8(moby) != 0 || (0.8f < frame_load && rand_below(10) == 0)) {
            moby_set_state(moby, 1, -1);
            *(u16 *)(moby + 52) |= 0x2800;
        }
        break;
    case 1:
        func_L01_003F7EE8(moby);
        opacity = moby[35];
        if (opacity < 2) {
            moby_remove(moby);
            return;
        }
        moby[35] = opacity - 2;
        break;
    }
    shine = fabs_asm(vec3_dot(moby + 192, camera_forward));
    shine = shine * (shine * shine * shine * shine);
    if (*(u16 *)(moby + 150) != 0) {
        glint_frames = *(u16 *)(moby + 150);
        shine = (f32)(10 - abs_asm(glint_frames - 10)) * 0.1f;
        *(u16 *)(moby + 150) -= 1;
    } else if (rand_below(45) == 0) {
        *(u16 *)(moby + 150) = 20;
    }
    base_color = *(u32 *)(pvars + 80);
    if ((base_color >> 24) != 0)
        shine = shine * 0.8f;
    tint = colour_lerp(base_color, -1, shine);
    {
        s32 blue = (tint >> 16) & 255;
        moby_set_colour(moby, tint & 255, (tint >> 8) & 255, blue);
    }
}
/* localdecomp:end func_L01_003000F8 */
