#include "common.h"
#include "names/levels/shared.h"
#include "structs/shared_network_records.h"

typedef void (*Fn_33CA98)(u8 *);


/* localdecomp:start func_L01_0033E040 */
/* Fills a textured quad packet with defaults: a unit square's four corners, matching texture
   coordinates, clamp 0 and the alpha word 0xFF9000000260. */
void quad_packet_init(struct QuadPacketRecord *packet)
{
    packet->unk_80 = 0xFF9000000260;
    packet->unk_70 = 0;
    packet->unk_50 = 0.0f;
    packet->unk_54 = 0.0f;
    packet->unk_58 = 1.0f;
    packet->unk_5C = 0.0f;
    packet->unk_60 = 0.0f;
    packet->unk_64 = 1.0f;
    packet->unk_68 = 1.0f;
    packet->unk_6C = 1.0f;
    packet->unk_08 = -1.0f;
    packet->unk_18 = 1.0f;
    packet->unk_28 = -1.0f;
    packet->unk_38 = 1.0f;
    packet->unk_04 = -1.0f;
    packet->unk_24 = 1.0f;
    packet->unk_34 = 1.0f;
    packet->unk_00 = 0.0f;
    packet->unk_10 = 0.0f;
    packet->unk_20 = 0.0f;
    packet->unk_30 = 0.0f;
    packet->unk_0C = 1.0f;
    packet->unk_1C = 1.0f;
    packet->unk_14 = -1.0f;
    packet->unk_2C = 1.0f;
    packet->unk_3C = 1.0f;
}
/* localdecomp:end func_L01_0033E040 */
