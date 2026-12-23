#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/render/dma_moby_textures.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void front_shrubs_draw(void);
extern void shrub_patch_packet_textures(void);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003DED18 */
extern u32 *front_dma_cursor;
extern u32 *shrub_texture_chain_slot_003DED18;
extern s32 shrub_texture_size_peak;
extern s32 front_vram_next_free;
extern s32 build_tie_texture_dma(s32);
extern void packet_add_texflush_tex0(void);
/* Builds the texture upload chain for this frame and links it into the display list with DMA
   next tags, keeping the largest result of `build_tie_texture_dma` in `shrub_texture_size_peak`. */
void shrub_build_texture_dma(void) {
    u32 *skip_tag = front_dma_cursor;
    s32 size;
    front_dma_cursor += 4;
    shrub_texture_chain_slot_003DED18[0] = 0x20000000;
    shrub_texture_chain_slot_003DED18[1] = (u32)front_dma_cursor;
    shrub_texture_chain_slot_003DED18[2] = 0;
    shrub_texture_chain_slot_003DED18[3] = 0;
    size = build_tie_texture_dma(front_vram_next_free);
    packet_add_texflush_tex0();
    if (shrub_texture_size_peak < size) { shrub_texture_size_peak = size; }
    front_dma_cursor[0] = 0x20000000;
    front_dma_cursor[1] = (u32)(shrub_texture_chain_slot_003DED18 + 4);
    front_dma_cursor[2] = 0;
    front_dma_cursor[3] = 0;
    front_dma_cursor += 4;
    skip_tag[0] = 0x20000000;
    skip_tag[1] = (u32)front_dma_cursor;
    skip_tag[2] = 0;
    skip_tag[3] = 0;
}
/* localdecomp:end func_003DED18 */

typedef struct { s16 h0; s16 h2; } S_98T;
extern s32 shrub_patch_classes[];
extern u8 *D_003059C0_003DEE20[];
extern S_98T shrub_texture_addresses[];
/* localdecomp:start func_003DEE20 */
/* For every shrub class listed in `shrub_patch_classes`, rewrites the low 14 bits of two GS register words
   in each of its texture entries with the VRAM addresses that `shrub_texture_addresses` holds for the entry's
   texture index (zero means leave as is). */
void shrub_patch_packet_textures(void) {
    s32 *class_id = shrub_patch_classes;
    u8 *shrub_class;
    u8 *mesh;
    u8 *e;
    u8 *entry; u8 *meshes;
    s32 j, k, off;
    S_98T *addresses;
    while (*class_id >= 0) {
        shrub_class = D_003059C0_003DEE20[*class_id];
        j = 0;
        if (*(s16 *)(shrub_class + 0x28) > 0) {
            meshes = shrub_class + 0x40;
            do {
                off = j * 8;
                mesh = *(u8 **)(meshes + off);
                e = mesh + 0x10;
                entry = e + *(s32 *)(e + 4) * 16 + 0x10;
                for (k = 0; k < *(s32 *)e; k++, entry += 0x40) {
                    addresses = &shrub_texture_addresses[entry[0x13]];
                    if (addresses->h0 != 0) *(u32 *)(entry + 0x30) = (*(u32 *)(entry + 0x30) & 0xFFFFC000) | addresses->h0;
                    if (addresses->h2 != 0) *(u32 *)(entry + 0x20) = (*(u32 *)(entry + 0x20) & 0xFFFFC000) | addresses->h2;
                }
                j++;
            } while (j < *(s16 *)(shrub_class + 0x28));
        }
        class_id++;
    }
}
/* localdecomp:end func_003DEE20 */

/* localdecomp:start func_003DEF28 */
extern s32 front_vram_next_free;
extern s32 front_vram_free_start;
void spr_dma_from_start(s32 *, s32, s32);
void shrub_proc();
void flush_cache_syscall(s32);
extern s32 front_dma_cursor_003DEF28;
extern s32 shrub_texture_chain_slot;
extern u8 shrub_draw_buffer[];

/* Starts the shrub display list: reserves 4 words at the cursor `front_dma_cursor` (remembered in
   `shrub_texture_chain_slot`), restarts `front_vram_next_free` from `front_vram_free_start`, runs ShrubProc and links the texture
   uploads. */
void front_shrubs_draw(void) {
    s32 cursor = front_dma_cursor_003DEF28;
    shrub_texture_chain_slot = cursor;
    cursor += 0x10;
    front_vram_next_free = front_vram_free_start;
    front_dma_cursor_003DEF28 = cursor;
    flush_cache_syscall(0);
    shrub_proc();
    spr_dma_from_start(shrub_draw_buffer, 0x3200, 0x40);
    shrub_build_texture_dma();
}
/* localdecomp:end func_003DEF28 */
