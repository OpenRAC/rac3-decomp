#include "common.h"

/* localdecomp:start func_L39_00695FC0 */
/*
 * Returns 1 and asks for screen 9 (clan lobby) when the clan record is busy, or for screen 6
 * (clan members) when the player has a clan (request word +0x288); otherwise returns 0.
 */
__asm__(".extern D_L39_0024D760, 16");
__asm__(".extern D_L39_00247914, 16");
typedef struct S_00695FC0_T { s32 clan_id; u8 pad[0x30]; u8 is_leader; } S_00695FC0_T;
typedef struct S_00695FC0_G { u8 pad[0x38]; S_00695FC0_T *f38; } S_00695FC0_G;
typedef struct S_00695FC0_O { u8 pad[0x288]; s32 f288; } S_00695FC0_O;
extern S_00695FC0_G *D_L39_0024D760;
extern S_00695FC0_O *D_L39_00247914;
extern S_00695FC0_O *D_001DC204_sda;
/* Sends a player who already has a clan off the CLAN screen: asks for screen 9 (clan lobby) when
   flagged as leader (+0x34, probably), or for screen 6 (clan members) when in a clan, and
   returns 1; otherwise returns 0. */
s32 func_L39_00695FC0(void)
{
    S_00695FC0_T *clan = D_L39_0024D760->f38;
    if (clan->is_leader != 0) {
        D_L39_00247914->f288 = 9;
        return 1;
    }
    if (clan->clan_id >= 0) {
        D_001DC204_sda->f288 = 6;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_00695FC0 */
