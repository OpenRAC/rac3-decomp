#include "common.h"
#include "names/levels/shared.h"
#include "structs/shared_effects_records.h"

/* localdecomp:start func_L01_00305C50 */
/* Initializes a quad packet as a square of half-size 1 centered in the y-z plane. */
void fx_quad_init_centered(struct FxQuadInitPacket *packet)
{
    packet->unk_70 = 0;
    packet->unk_08 = -1.0f;
    packet->unk_18 = 1.0f;
    packet->unk_28 = -1.0f;
    packet->unk_38 = 1.0f;
    packet->unk_04 = -1.0f;
    packet->unk_24 = 1.0f;
    packet->unk_34 = 1.0f;
    packet->unk_00 = 0;
    packet->unk_10 = 0;
    packet->unk_20 = 0;
    packet->unk_30 = 0;
    packet->unk_0C = 1.0f;
    packet->unk_1C = 1.0f;
    packet->unk_2C = 1.0f;
    packet->unk_80 = 0x0000FF9000000260L;
    packet->unk_14 = -1.0f;
    packet->unk_3C = 1.0f;
}
/* localdecomp:end func_L01_00305C50 */

/* localdecomp:start func_L01_00305CB8 */
/* Ported from rac2-decomp rac2-decomp/src/levels/shared/L00_0041ABB8.c:180-200. */

/* Initializes a quad packet as a square standing on its base: y from -1 to 1, z from 0 to 2. */
void fx_quad_init_upright(struct FxQuadInitPacket2 *packet)
{
    packet->unk_70 = 0L;
    packet->unk_08 = 0;
    packet->unk_18 = 2.0f;
    packet->unk_28 = 0;
    packet->unk_04 = -1.0f;
    packet->unk_24 = 1.0f;
    packet->unk_34 = 1.0f;
    packet->unk_00 = 0;
    packet->unk_10 = 0;
    packet->unk_20 = 0;
    packet->unk_30 = 0;
    packet->unk_0C = 1.0f;
    packet->unk_1C = 1.0f;
    packet->unk_2C = 1.0f;
    packet->unk_80 = 0x0000FF9000000260L;
    packet->unk_38 = 2.0f;
    packet->unk_14 = -1.0f;
    packet->unk_3C = 1.0f;
}

/* localdecomp:end func_L01_00305CB8 */

LINKER_REMNANT("asm/levels", func_L01_00305D28);
