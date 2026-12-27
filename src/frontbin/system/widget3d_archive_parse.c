#include "common.h"
#include "names/frontbin.h"
#include "structs/frontbin_records.h"
#include "structs/system_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 widget3d_archive_find(u8 *, s32);
extern void pool_free();
extern void *widget_pool_alloc();
/* --- end of declarations from other files --- */

/* localdecomp:start func_003ABD38 */
extern void kprintf();
extern void *widget3d_fix_up();
extern char widget3d_parse_begin_text[];
extern char widget3d_parse_count_format[];
extern char widget3d_parse_end_text[];
extern s32 widget3d_archive_model_count;

typedef struct {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ s32 count;
} Widget3dArchiveParseArchive;

/* Parses a loaded 3D widget archive: turns each entry's offset into a pointer, prepares that
   model and counts it in `widget3d_archive_model_count`, logging before and after. */
void widget3d_archive_parse(s32 *archive)
{
  s32 *entry;
  s32 count;
  s32 *entries;
  entries = archive + 7;
  kprintf(widget3d_parse_begin_text);
  entry = entries;
  count = archive[6];
  kprintf(widget3d_parse_count_format, entry, count);
  if (count > 0)
  {
    do
    {
      entry[1] += (s32) archive;
      widget3d_fix_up(entry[1]);
      entry += 2;
      widget3d_archive_model_count = widget3d_archive_model_count + 1;
      count--;
    }
    while (count != 0);
  }
  kprintf(widget3d_parse_end_text);
}
/* localdecomp:end func_003ABD38 */

/* localdecomp:start func_003ABDD8 */
/* Returns the model stored under id `model_id` in a widget archive, or 0 when there is none. */
s32 widget3d_archive_find(u8 *archive, s32 model_id) {
    s32 count = ((Widget3dArchiveParseArchive *)archive)->count;
    Widget3dArchiveParseWidgetArchiveEntry *entries = (Widget3dArchiveParseWidgetArchiveEntry *)(archive + 0x1C);
    s32 i;
    s32 model = 0;
    for (i = 0; i < count; i++) {
        if (entries[i].id == model_id) {
            model = entries[i].model;
            break;
        }
    }
    return model;
}
/* localdecomp:end func_003ABDD8 */

/* localdecomp:start func_003ABE28 */
/* Returns its argument unchanged (the empty constructor of the memory pool). */
void *pool_construct(void *pool) {
    return pool;
}
/* localdecomp:end func_003ABE28 */

void assert_fail(void *, s32, void *);
extern u8 gui_memory_management_source_path[];
extern u8 pool_block_size_assert_text[];
/* localdecomp:start func_003ABE30 */
/* Initializes a fixed-size block pool over the buffer `buffer` of `buffer_size` bytes with
   blocks of `block_size` bytes; asserts that a block can hold a free-list link. */
void widget_pool_init(Widget3dArchiveParseView *pool, u32 block_size, s32 buffer, s32 buffer_size) {
    if (block_size < 4U) {
        assert_fail(gui_memory_management_source_path, 0x26, pool_block_size_assert_text);
    }
    pool->base = buffer;
    pool->size = buffer_size;
    pool->block_size = block_size;
    pool->free_list = 0;
    pool->used = 0;
    pool->count = 0;
}
/* localdecomp:end func_003ABE30 */

LINKER_REMNANT("asm/remnants", func_003ABEB0);

void assert_fail(void *, s32, void *);
extern u8 pool_full_assert_text[];
/* localdecomp:start func_003ABEB8 */
/* Takes a block from the pool, from the free list first and otherwise from the unused space;
   asserts and returns 0 when the pool is full. */
void *widget_pool_alloc(Widget3dArchiveParseWidgetBlockPool *pool) {
    void **block;
    u32 offset;
    u32 new_used;

    block = pool->free_list;
    if (block != 0) {
        pool->free_list = *block;
        pool->count++;
        return block;
    }
    offset = pool->used;
    new_used = offset + pool->block_size;
    if (pool->size < new_used) {
        assert_fail(gui_memory_management_source_path, 0x54, pool_full_assert_text);
        return 0;
    }
    { u8 *r = pool->base + offset; pool->used = new_used; pool->count++; return r; }
}
/* localdecomp:end func_003ABEB8 */

/* localdecomp:start func_003ABF48 */
/* Returns block `block` to the pool `pool`: links it into the free list and lowers the live
   count. */
void pool_free(struct PoolFreePool *pool, void *block) {
    *(s32 *)block = pool->unk_14;
    pool->unk_14 = (s32)block;
    pool->unk_10 = pool->unk_10 - 1;
}
/* localdecomp:end func_003ABF48 */

LINKER_REMNANT("asm/remnants", func_003ABF68);

extern u8 *widget3d_construct_front(u8 *);
/* localdecomp:start func_003ABF70 */
/* Constructor of a message box: constructs its two 3D model widgets. */
struct Widget2 *message_box_construct(struct Widget2 *box) {
    widget3d_construct_front(box->unk_10);
    widget3d_construct_front(box->unk_4C);
    return box;
}
/* localdecomp:end func_003ABF70 */

/* localdecomp:start func_003ABFA8 */
extern s32 gui_memory_map;
extern u8 message_box_bracket_name[], message_box_top_name[];
extern s32 mem_set(s32, s32, s32);
extern s32 operator_new_placement(s32, s32);
extern void widget3d_init();
extern void widget3d_set_model(u8 *, u8 *, s32);
extern void widget3d_set_anim_time(void *, f32);
extern void widget_set_visible(void *, s32);
extern s32 widget_get_color(void *);
/* Initializes a message box: default state, its own position, color and visibility blocks from
   pool `pool`, and the two frame pieces ('aTxBrack' and 'aTxTop') with their models. */
void message_box_init(GuiMessageBox *box, s32 pool) {
    s32 *t;
    box->unk_88 = 0;
    box->half_height = 0;
    box->half_width = 0;
    box->unk_1A8 = 0;
    box->unk_1A4 = 1;
    box->unk_1AC = 0;
    box->text_width = 0x28;
    box->line_count = 1;
    mem_set((s32)box->unk_1B8, 0, 0x78);
    if (pool != 0) {
        {
            struct MessageBoxPosition2 *position = (struct MessageBoxPosition2 *)operator_new_placement(0x10, (s32)widget_pool_alloc(pool));
            position->unk_00 = 255.0f;
            position->unk_04 = 108.0f;
            position->unk_08 = 0;
            position->unk_0C = 0;
            box->position = position;
        }
        {
            struct MessageBoxPosition2 *fill_color = (struct MessageBoxPosition2 *)operator_new_placement(0x10, (s32)widget_pool_alloc(pool));
            fill_color->unk_00 = 0.0f;
            fill_color->unk_04 = 0.0f;
            *(s32 *)&fill_color->unk_00 = 0x600E5092;
            fill_color->unk_08 = 0;
            fill_color->unk_0C = 0;
            box->fill_color = fill_color;
        }
        {
            struct MessageBoxTextColor2 *visibility = (struct MessageBoxTextColor2 *)operator_new_placement(0x10, (s32)widget_pool_alloc(pool));
            box->visibility = visibility;
            visibility->unk_04 = 0;
            visibility->unk_08 = 0;
            visibility->unk_0C = 0;
            visibility->unk_00 = 0;
        }
        {
            struct MessageBoxTextColor2 *text_color = (struct MessageBoxTextColor2 *)operator_new_placement(0x10, (s32)widget_pool_alloc(pool));
            box->text_color = text_color;
            text_color->unk_04 = 0;
            text_color->unk_08 = 0;
            text_color->unk_0C = 0;
            text_color->unk_00 = 0;
        }
    }
    widget3d_init(box->bracket, message_box_bracket_name, pool);
    widget3d_set_model(box->bracket, (u8 *)gui_memory_map + 0x7090, 0xC);
    widget3d_set_anim_time(box->bracket, 0.02f);
    widget_set_visible(box->bracket, 1);
    *(s32 *)widget_get_color(box->bracket) = 0x332299DE;
    widget3d_init(box->top_piece, message_box_top_name, pool);
    widget3d_set_model(box->top_piece, (u8 *)gui_memory_map + 0x7090, 0xD);
    widget_set_visible(box->top_piece, 1);
    *(s32 *)widget_get_color(box->top_piece) = 0x332299DE;
    *box->text_color = 0x8066CCFF;
    box->show_frames = 0;
    *box->visibility = 0;
}
/* localdecomp:end func_003ABFA8 */

LINKER_REMNANT("asm/remnants", func_003AC1B0);
