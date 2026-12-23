#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"

/* localdecomp:start func_L09_004C6668 */
typedef int u128_t __attribute__((mode(TI)));

extern u8 D_0016C580[];
extern void mat3_from_euler_vu0(void *, void *);
extern void front_moby_wobble_init(void *, void *, void *, void *, void *, void *, void *, void *, void *, void *, void *);
extern void moby_update_bounds(void *);
extern void mat4_from_mat3(void *, void *);
extern s32 D_L09_001D98C0;
extern s32 D_001D9880;
extern s32 D_L09_001D9890;
extern s32 D_001D98A0;
extern s32 D_L09_001D98B0;
extern s32 D_L09_001D9870;
extern s32 D_L09_001D98D0;
extern f32 D_001D98E0;
extern u8 D_L09_00239C40[];

/* Moves the moby held in D_0016C580 to a position and yaw, rebuilds its matrix and bounds, and
   stores the three extra values and the position in that record. */
void ship_set_pose_tyhrranosis(u8 *position, f32 yaw, s32 a1, s32 a2, s32 a3) {
    u128_t new_position;

    *(u128_t *)(*(u8 **)D_0016C580 + 0x10) = *(u128_t *)position;
    *(f32 *)(*(u8 **)D_0016C580 + 0xF8) = yaw;
    mat3_from_euler_vu0(*(u8 **)D_0016C580 + 0xC0, *(u8 **)D_0016C580 + 0xF0);
    D_001D98E0 = *(f32 *)(*(u8 **)D_0016C580 + 0x18);
    front_moby_wobble_init(*(u8 **)D_0016C580, D_L09_00239C40, 0, 0, &D_001D98A0, &D_L09_001D98B0,
                  &D_L09_001D9870, &D_L09_001D98D0, &D_L09_001D98C0, &D_001D9880, &D_L09_001D9890);
    moby_update_bounds(*(u8 **)D_0016C580);
    mat4_from_mat3(D_0016C580 + 0xD0, *(u8 **)D_0016C580 + 0xC0);
    new_position = *(u128_t *)(*(u8 **)D_0016C580 + 0x10);
    *(s32 *)(D_0016C580 + 0x48) = a3;
    *(s32 *)(D_0016C580 + 0x40) = a1;
    *(s32 *)(D_0016C580 + 0x44) = a2;
    *(u128_t *)(D_0016C580 + 0x100) = new_position;
}
/* localdecomp:end func_L09_004C6668 */
