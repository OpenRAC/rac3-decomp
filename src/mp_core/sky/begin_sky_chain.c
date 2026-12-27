#include "common.h"
#include "structs/globals_gameplay.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start mp_begin_sky_chain */
extern int mp_packet_cursor;
extern struct MpSkyHeader *mp_sky_header_00292F80;
extern int mp_sky_chain_head;
extern int mp_texture_allocation_base;
extern int mp_texture_cursor;
extern int mp_effect_upload_count;

typedef struct {
    /* 0x00 */ unsigned long unk_00;
    /* 0x08 */ u8 pad_08[0x8];
} BeginSkyChainImageEntry;

/* Reserve a DMA link for the sky uploads and clear each cached sky texture word for this pass. */
void mp_begin_sky_chain(void) {
    s32 index;
    s32 link = mp_packet_cursor;
    struct MpSkyHeader *sky = mp_sky_header_00292F80;
    mp_sky_chain_head = link;
    link += 0x10;
    mp_packet_cursor = link;
    mp_texture_cursor = mp_texture_allocation_base;
    mp_effect_upload_count = 0;
    for (index = 0; index < sky->image_count; index++) {
        ((BeginSkyChainImageEntry *)sky->images)[index].unk_00 = 0;
    }
}
/* localdecomp:end mp_begin_sky_chain */
