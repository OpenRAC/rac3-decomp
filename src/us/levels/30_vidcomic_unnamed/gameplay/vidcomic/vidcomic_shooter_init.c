#include "common.h"
#include "names/us/levels/level_30.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L30_0034A7E8 */
typedef struct {
    char unk_00[0x60];
    f32 unk_60;
    char unk_64[0xA4 - 0x64];
    f32 unk_A4;
    f32 unk_A8;
    f32 unk_AC;
} P_0034A7E8;

extern f32 D_001DD480_sda;
__asm__(".extern D_001DD480_sda, 4");
extern f32 D_001DD484_sda;
__asm__(".extern D_001DD484_sda, 4");
extern f32 D_001DD488_sda;
__asm__(".extern D_001DD488_sda, 4");
extern void moby_set_state(void *, s32, s32);

/* Initialises a moby's data block with a 0.75 scale and three small rotation rates converted from
 * degrees, sets flag 0x100 on the moby and switches it to state 1. */
void vidcomic_shooter_init_us(struct Moby *a0) {
    P_0034A7E8 *p = a0->pvar;

    p->unk_60 = 0.75f;
    p->unk_A4 = D_001DD480_sda * 0.017453292f * 0.00027777778f;
    p->unk_A8 = D_001DD484_sda * 0.017453292f * 0.00027777778f;
    p->unk_AC = D_001DD488_sda * 0.017453292f * 0.016666668f;
    a0->mode_flags |= 0x100;
    moby_set_state(a0, 1, -1);
}
/* localdecomp:end func_L30_0034A7E8 */
