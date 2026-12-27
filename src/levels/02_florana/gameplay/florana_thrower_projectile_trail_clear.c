#include "common.h"
#include "names/levels/level_02.h"
#include "names/variants/levels/02_florana/gameplay/florana_thrower_projectile_trail_clear.h"
#include "structs/florana_records.h"
#include "vu0.h"
#include "structs/moby.h"

/* localdecomp:start func_L02_003519F0 */
extern s32 zero_vector[2];

typedef struct {
    /* 0x00 */ u8 pad_00[0xB8];
    /* 0xB8 */ u8 *unk_B8;
} FloranaThrowerProjectileTrailClearProjectile;


/* Empties the 30-entry trail history that the thrown projectile keeps in its owner's pvars:
   resets the head, count and timer and zeroes the positions at the old head and in slot 0. */
void florana_thrower_projectile_trail_clear(FloranaThrowerProjectileTrailClearProjectile *projectile) {
    struct FloranaThrowerProjectileOwnerVars *owner_pvars = ((struct Moby *)projectile->unk_B8)->pvar;
    vu0_q *zero;
    s32 i;
    zero = (vu0_q *)zero_vector;
    for (i = 0x1D; i >= 0; i--) {
        ((vu0_q *)(&owner_pvars->unk_00[784]))[owner_pvars->unk_914] = *zero;
        owner_pvars->unk_914 = 0;
        owner_pvars->unk_918 = 0;
        owner_pvars->unk_910 = 0;
    }
}
/* localdecomp:end func_L02_003519F0 */
