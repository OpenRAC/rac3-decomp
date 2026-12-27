#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005AAD08 */
typedef struct MobyAnimLayer MobyAnimLayer;
typedef struct {
    /* 0x00 */ u8 pad[0x1C];
    /* 0x1C */ u8 **unk_1C;
} AnimLayerMobyClass;
typedef struct {
    /* 0x00 */ u8 pad[0x24];
    /* 0x24 */ AnimLayerMobyClass *pclass;
    /* 0x28 */ u8 pad28[0x50 - 0x28];
    /* 0x50 */ MobyAnimLayer *layer;
} AnimLayeredMoby;
struct MobyAnimLayer {
    /* 0x00 */ s16 list_index;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ u8 unk_04;
    /* 0x05 */ u8 pad5[7];
    /* 0x0C */ u8 *unk_0C;
    /* 0x10 */ s32 joint_buffer;
    /* 0x14 */ AnimLayerMobyClass *pclass;
    /* 0x18 */ u8 pad18[4];
    /* 0x1C */ MobyAnimLayer *layer;
    /* 0x20 */ u8 pad20[0x20];
};
extern MobyAnimLayer moby_anim_layers[];
/*
 * Takes a free record of the 24 animation layers, points it at joint list list_index of the moby's
 * class and links it into the moby's layer list. Returns the record, or 0 when all are in use.
 */
MobyAnimLayer *moby_anim_layer_add_mp(AnimLayeredMoby *moby, s32 list_index, s32 joint_buffer) {
    s32 i;
    MobyAnimLayer *layer;
    u8 *joint_list;
    for (i = 0; i < 24; i++) {
        if (moby_anim_layers[i].unk_04 == 0) {
            break;
        }
    }
    if (i == 24) {
        return 0;
    }
    layer = &moby_anim_layers[i];
    layer->unk_04 = 2;
    layer->joint_buffer = joint_buffer;
    layer->list_index = list_index;
    layer->pclass = moby->pclass;
    joint_list = moby->pclass->unk_1C[(s16)list_index + 1];
    layer->unk_02 = joint_list[2];
    layer->unk_0C = joint_list + (joint_list[0] + 4);
    layer->layer = moby->layer;
    moby->layer = layer;
    return layer;
}
/* localdecomp:end func_L39_005AAD08 */
