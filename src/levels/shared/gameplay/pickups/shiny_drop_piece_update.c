#include "common.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e29e0.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L01_003000F8 */
extern s32 debris_moby_physics(struct Moby *);
extern s32 rand_below(s32);
extern void moby_set_state(struct Moby *, s32, s32);
extern void moby_remove(void *);
extern f32 vec3_dot(void *, void *);
extern s32 colour_lerp(s32, s32, f32);
extern void moby_set_colour(struct Moby *, s32, s32, s32);
extern f32 frame_load;
extern u8 camera_forward[];
/* Update of a shiny loose piece: falls with drop physics and fades out like other pieces, and
   tints itself from the color word at pvar +0x50 toward white by how squarely it faces
   `camera_forward` (probably a camera axis), with an occasional 20-frame glint (timer at moby
   +0x96). */
void shiny_drop_piece_update(struct Moby *moby) {
    struct ShinyDropPieceVars *pvars;
    f32 shine;
    s32 tint;
    u32 base_color;
    s32 glint_frames;
    u32 opacity;
    pvars = moby->pvar;
    switch (moby->state) {
    case 0:
        if (debris_moby_physics(moby) != 0 || (0.8f < frame_load && rand_below(10) == 0)) {
            moby_set_state(moby, 1, -1);
            moby->mode_flags |= 0x2800;
        }
        break;
    case 1:
        debris_moby_physics(moby);
        opacity = moby->opacity;
        if (opacity < 2) {
            moby_remove(moby);
            return;
        }
        moby->opacity = opacity - 2;
        break;
    }
    shine = fabs_asm(vec3_dot(moby->matrix, camera_forward));
    shine = shine * (shine * shine * shine * shine);
    if (moby->state_time != 0) {
        glint_frames = moby->state_time;
        shine = (f32)(10 - abs_asm(glint_frames - 10)) * 0.1f;
        moby->state_time -= 1;
    } else if (rand_below(45) == 0) {
        moby->state_time = 20;
    }
    base_color = pvars->base_color;
    if ((base_color >> 24) != 0)
        shine = shine * 0.8f;
    tint = colour_lerp(base_color, -1, shine);
    {
        s32 blue = (tint >> 16) & 255;
        moby_set_colour(moby, tint & 255, (tint >> 8) & 255, blue);
    }
}
/* localdecomp:end func_L01_003000F8 */
