#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/camera_types.h"
#include "structs/pad.h"

/* localdecomp:start func_L39_00577308 */
typedef struct R_00577308 {
    s32 v;
    u8 b;
} R_00577308;
__asm__(".extern D_L39_00225900, 16");
extern struct Pad D_L39_00225900[8];
extern u8 D_001A5A3E[];
__asm__(".extern D_001D6C58_sda_00577308, 4");
extern s32 D_001D6C58_sda_00577308;
extern s32 rumble_mix_motors(R_00577308 *, struct Pad *);

/* For each of 8 slots in D_L39_00225900, when active accumulates a value from `rumble_mix_motors`
 * into a per-slot counter, sets flag f188 when it passes 0x100 (wrapping it) and stores a byte in
 * f189; inactive slots get both cleared. */
void rumble_slots_mix_us(void)
{
    s32 i;
    s32 *q = &D_001D6C58_sda_00577308;
    for (i = 0; i < 8; i++) {
        struct Pad *p = &D_L39_00225900[i];
        if (p->set_up != 0) {
            R_00577308 r;
            rumble_mix_motors(&r, p);
            if (D_001A5A3E[i] != 0) {
                s32 s = q[i] + r.v;
                q[i] = s;
                if (s >= 0x100) {
                    p->small_motor = 1;
                    q[i] = s - 0xFF;
                } else {
                    p->small_motor = 0;
                }
                p->large_motor = r.b;
            }
        } else {
            p->small_motor = 0;
            p->large_motor = 0;
        }
    }
}
/* localdecomp:end func_L39_00577308 */
