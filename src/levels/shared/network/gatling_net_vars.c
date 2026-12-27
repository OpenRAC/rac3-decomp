#include "common.h"
#include "names/levels/shared.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x68];
    /* 0x68 */ u8 *unk_68;
} GatlingNetVarsTurret;


/* localdecomp:start func_L40_004259E0 */
/*
 * A net-sync callback: returns the turret's network block (pVar +0x220: target UID, event time,
 * flags; 16 bytes) in *out_vars and its size in *out_size.
 * @return 0.
 */
s32 gatling_net_vars(GatlingNetVarsTurret *turret, u8 **out_vars, s32 *out_size) {
    u8 *vars = turret->unk_68;
    *out_size = 16;
    *out_vars = vars + 544;
    return 0;
}
/* localdecomp:end func_L40_004259E0 */
