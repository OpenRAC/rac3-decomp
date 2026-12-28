#include "common.h"
#include "names/us/levels/level_30.h"
#include "names/us/levels/shared.h"
#include "structs/enemy.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"

/* localdecomp:start func_L30_0034A7E8 */
typedef struct {
    /* 0x000 */ char  unk_00[0x50];
    /* 0x050 */ struct DamageRecord damage;
    /* 0x090 */ struct WalkerRecord walker;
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

    p->damage.aim_height = 0.75f;
    p->walker.turn_accel = D_001DD480_sda * DEG_TO_RAD(1.0f) * 0.00027777778f;
    p->walker.turn_brake = D_001DD484_sda * DEG_TO_RAD(1.0f) * 0.00027777778f;
    p->walker.max_turn_speed = D_001DD488_sda * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME;
    a0->mode_flags |= 0x100;
    moby_set_state(a0, 1, -1);
}
/* localdecomp:end func_L30_0034A7E8 */
