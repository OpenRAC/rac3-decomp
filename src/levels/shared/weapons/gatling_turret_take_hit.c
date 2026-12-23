#include "common.h"

/* localdecomp:start func_L40_004271E0 */
typedef struct {
    u8 pad0[0x1C];
    u8 (*f1C)(void *, s32);
} VT_004271E0;

typedef struct {
    u8 pad0[0x14];
    VT_004271E0 *vt;
} O_004271E0;

extern s32 D_L40_002499F4 __attribute__((section(".data")));
extern u8 *D_001D5F30_sda;
extern s32 func_L39_0061D7B0(void *);
extern void *func_L01_00447490(void *, u32, s32);
extern f32 func_L01_004474E8(void *, void *);
extern s32 func_L39_0061CEA0(void *);
extern void func_003C4A40(void *, void *);

/* gatling_turret_take_hit: Takes the queued hit on a turret (mask 0x10000) and applies its damage; when the shooter is not on the turret's team the turret flashes (func_003C4A40). Does nothing when the turret's guber is the console's own (D_L40_002499F4).
 * @param a0 the turret moby.
 */
void func_L40_004271E0(u8 *moby) {
    u8 *pvar;
    u8 *guber;
    u8 *hit;
    O_004271E0 *shooter;
    u8 ok;

    guber = func_L39_0061D7B0(moby);
    pvar = *(u8 **)(moby + 0x68);
    if (guber == 0) {
        return;
    }
    if (*(s32 *)(guber + 4) == D_L40_002499F4) {
        return;
    }
    hit = func_L01_00447490(moby, 0x10000, 0);
    func_L01_004474E8(moby, hit);
    if (hit != 0 && *(void **)(hit + 0x20) != 0 && *(s8 *)(D_001D5F30_sda + 0x18E) == 0) {
        shooter = func_L39_0061CEA0(*(void **)(hit + 0x20));
        ok = *(s32 *)(pvar + 0x230) != 0 && *(s32 *)(pvar + 0x2A0) == 0;
        if (ok) {
            if (shooter != 0) {
                ok = shooter->vt->f1C(shooter, *(s32 *)(pvar + 0x27C)) ^ 1;
            }
            if (ok) {
                func_003C4A40(moby, pvar + 0x70);
            }
        }
    }
    *(u8 *)(moby + 0xA8) = 0xFF;
}
/* localdecomp:end func_L40_004271E0 */
