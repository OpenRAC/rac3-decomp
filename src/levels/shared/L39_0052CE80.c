#include "common.h"

/* localdecomp:start func_L39_0052CE80 */
typedef struct { u8 pad[0x180]; s32 f180; } G_0052CE80;
typedef struct { u8 pad[0x90]; s32 f90; } R_0052CE80;
typedef struct { u8 pad[0x1D8]; s32 f1D8; } T_0052CE80;
typedef struct { u8 pad[0x68]; T_0052CE80 *f68; } O_0052CE80;
__asm__(".extern D_L39_00241640, 16");
extern G_0052CE80 *D_L39_00241640;
extern void func_003C2F58(void *, s32, void *);
extern f32 D_L39_0024AAE0;
extern R_0052CE80 *func_L39_005422E8(f32, void *, s32, void *, s32, s32, s32, s32);

/* Replays a gun shot from a shot event: fires from muzzle joint 0 for event type 10 and joint 1
   otherwise, and gives the projectile the sender's object ID when one is supplied. */
void func_L39_0052CE80(O_0052CE80 *moby, s32 velocity, s32 target, s16 event_type, s32 style, u32 object_id) {
    T_0052CE80 *pvars = moby->f68;
    u8 muzzle_pos[16];
    R_0052CE80 *projectile;
    if (event_type == 10) {
        pvars->f1D8 = 0;
    } else {
        pvars->f1D8 = 1;
    }
    func_003C2F58(moby, pvars->f1D8, muzzle_pos);
    projectile = func_L39_005422E8(D_L39_0024AAE0, moby, velocity, muzzle_pos, 0x10001, target, 1, (D_L39_00241640->f180 != 2) ? style : 0);
    if (projectile != 0) {
        if (object_id != 0xFFFFFFFF) {
            projectile->f90 = object_id;
        }
    }
    pvars->f1D8 = pvars->f1D8 ^ 1;
}
/* localdecomp:end func_L39_0052CE80 */
