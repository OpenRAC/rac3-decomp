#include "common.h"
#include "names/levels/data_23.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_23.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L23_00448CD8 */
#include "vu0.h"
typedef int u128_t __attribute__((mode(TI)));
extern char *particle_alloc(int);
extern int func_13D3E0(void);
extern void moby_point_position(s32, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern unsigned char *joint_particle_texture_holostar[];
extern vu0_v4 camera_position;

/* Spawns a type 0x1A particle tied to `moby`, at joint `joint` pulled 0.4 units toward the point
   at `camera_position` (probably the camera), or at the moby's position if `joint` is -1. Returns
   the particle or 0. */
void *particle_spawn_on_joint_holostar(u8 *moby, int color, int lifetime, int joint, float size)
{
    char *particle;
    char *data;
    vu0_v4 joint_pos;
    vu0_v4 offset;

    particle = particle_alloc(0x1A);
    if (particle != 0) {
        data = particle + 0x20;
        *(u8 **)(particle + 0x20) = moby;
        *(int *)(data + 0xC) = color >> 24;
        *(s16 *)(data + 6) = joint;
        *(int *)(data + 8) = lifetime;
        *(s16 *)(data + 4) = lifetime;
        if ((s16)joint == -1) {
            *(u128_t *)(particle + 0x10) = *(u128_t *)(moby + 0x10);
        } else {
            moby_point_position(*(s32 *)(particle + 0x20), (s16)joint, &joint_pos);
            vec_sub_ba(&offset, &camera_position, &joint_pos);
            vec_set_length(&offset, &offset, 0.4f);
            vec_add_ab(particle + 0x10, &joint_pos, &offset);
        }
        *(unsigned char *)(particle + 8) = func_13D3E0();
        *(int *)(particle + 4) = color;
        *(unsigned char *)(particle + 9) = 0x74;
        *(unsigned char *)(particle + 3) = 0x48;
        *(float *)(particle + 0xC) = size;
        *(unsigned char *)(particle + 1) = 0;
        *(unsigned char *)(particle + 2) = **joint_particle_texture_holostar;
    }
    return particle;
}
/* localdecomp:end func_L23_00448CD8 */
