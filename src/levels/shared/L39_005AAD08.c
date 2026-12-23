#include "common.h"

/* localdecomp:start func_L39_005AAD08 */
typedef struct E_5A8E28 E_5A8E28;
typedef struct { u8 pad[0x1C]; u8 **x1C; } T_5A8E28;
typedef struct { u8 pad[0x24]; T_5A8E28 *x24; u8 pad28[0x50 - 0x28]; E_5A8E28 *x50; } O_5A8E28;
struct E_5A8E28 { s16 x0; s16 x2; u8 x4; u8 pad5[7]; u8 *xC; s32 x10; T_5A8E28 *x14; u8 pad18[4]; E_5A8E28 *x1C; u8 pad20[0x20]; };
extern E_5A8E28 D_L39_00268F00[];
/* Takes a free record of the 24 animation layers, points it at joint list list_index of the
   moby's class and links it into the moby's layer list (+0x50). Returns the record, or 0 when
   all are in use. */
E_5A8E28 *func_L39_005AAD08(O_5A8E28 *moby, s32 list_index, s32 joint_buffer) {
    s32 i;
    E_5A8E28 *layer;
    u8 *joint_list;
    for (i = 0; i < 24; i++) {
        if (D_L39_00268F00[i].x4 == 0) {
            break;
        }
    }
    if (i == 24) {
        return 0;
    }
    layer = &D_L39_00268F00[i];
    layer->x4 = 2;
    layer->x10 = joint_buffer;
    layer->x0 = list_index;
    layer->x14 = moby->x24;
    joint_list = moby->x24->x1C[(s16)list_index + 1];
    layer->x2 = joint_list[2];
    layer->xC = joint_list + (joint_list[0] + 4);
    layer->x1C = moby->x50;
    moby->x50 = layer;
    return layer;
}
/* localdecomp:end func_L39_005AAD08 */
