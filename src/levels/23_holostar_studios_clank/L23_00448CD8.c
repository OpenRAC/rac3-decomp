#include "common.h"

/* localdecomp:start func_L23_00448CD8 */
#include "vu0.h"
typedef int u128_t __attribute__((mode(TI)));
extern char *func_L01_004618E0(int);
extern int func_13D3E0(void);
extern void func_003C2F58(s32, s32, void *);
extern void func_0038CF68(void *, void *, f32);
extern unsigned char *D_L23_0021EDC0[];
extern vu0_v4 D_L23_001E19C0;

/* Spawns a type 0x1A particle tied to `moby`, at joint `joint` pulled 0.4 units toward the point
   at D_L23_001E19C0 (probably the camera), or at the moby's position if `joint` is -1. Returns
   the particle or 0. */
void *func_L23_00448CD8(u8 *moby, int color, int lifetime, int joint, float size)
{
    char *particle;
    char *data;
    vu0_v4 joint_pos;
    vu0_v4 offset;

    particle = func_L01_004618E0(0x1A);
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
            func_003C2F58(*(s32 *)(particle + 0x20), (s16)joint, &joint_pos);
            vec_sub_ba(&offset, &D_L23_001E19C0, &joint_pos);
            func_0038CF68(&offset, &offset, 0.4f);
            vec_add_ab(particle + 0x10, &joint_pos, &offset);
        }
        *(unsigned char *)(particle + 8) = func_13D3E0();
        *(int *)(particle + 4) = color;
        *(unsigned char *)(particle + 9) = 0x74;
        *(unsigned char *)(particle + 3) = 0x48;
        *(float *)(particle + 0xC) = size;
        *(unsigned char *)(particle + 1) = 0;
        *(unsigned char *)(particle + 2) = **D_L23_0021EDC0;
    }
    return particle;
}
/* localdecomp:end func_L23_00448CD8 */
