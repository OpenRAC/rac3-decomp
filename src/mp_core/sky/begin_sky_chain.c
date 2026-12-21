#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_begin_sky_chain */
typedef struct SkyTextures {
    unsigned char padding[0xC];
    short imageCount;
    unsigned char padding2[2];
    unsigned char *images;
} SkyTextures;
extern int mp_packet_cursor;
extern SkyTextures *mp_sky_header_00292F80;
extern int mp_sky_chain_head;
extern int mp_texture_allocation_base;
extern int mp_texture_cursor;
extern int mp_effect_upload_count;
/* mp_begin_sky_chain: Reserve a DMA link for the sky uploads and clear each cached sky texture
   word for this pass. */
void mp_begin_sky_chain(void) {
    s32 index;
    s32 link = mp_packet_cursor;
    SkyTextures *sky = mp_sky_header_00292F80;
    mp_sky_chain_head = link;
    link += 0x10;
    mp_packet_cursor = link;
    mp_texture_cursor = mp_texture_allocation_base;
    mp_effect_upload_count = 0;
    for (index = 0; index < sky->imageCount; index++) {
        *(unsigned long *)(sky->images + index * 16) = 0;
    }
}
/* localdecomp:end mp_begin_sky_chain */
