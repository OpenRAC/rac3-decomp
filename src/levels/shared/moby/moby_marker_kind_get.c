#include "common.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L12_003D90A8 */
extern s32 moby_pool_link(void);

typedef struct {
    /* 0x000 */ u8 pad_00[0x174];
    /* 0x174 */ s32 unk_174;
} MobyMarkerKindGetVars;

/* Returns 0 if the word at pvars +0x174 is set. Otherwise returns byte +0xD of the moby's pool
   link block, or 2 when that byte is 255. */
u8 moby_marker_kind_get(struct Moby *moby) {
    u8 *link;
    if (((MobyMarkerKindGetVars *)moby->pvar)->unk_174 != 0) {
        return 0;
    }
    link = moby_pool_link();
    if (link[13] != 255) {
        return link[13];
    }
    return 2;
}
/* localdecomp:end func_L12_003D90A8 */
