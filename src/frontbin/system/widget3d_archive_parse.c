#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/system/widget3d_archive_parse.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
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

typedef struct { s32 id, model; } WidgetArchiveEntry;
/* localdecomp:start func_003ABDD8 */
/* Returns the model stored under id `model_id` in a widget archive, or 0 when there is none. */
s32 widget3d_archive_find(u8 *archive, s32 model_id) {
    s32 count = *(s32 *)(archive + 0x18);
    WidgetArchiveEntry *entries = (WidgetArchiveEntry *)(archive + 0x1C);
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
typedef struct { s32 base; s32 size; u32 block_size; s32 used; s32 count; s32 free_list; } S_003A6888;
/* localdecomp:start func_003ABE30 */
/* Initializes a fixed-size block pool over the buffer `buffer` of `buffer_size` bytes with
   blocks of `block_size` bytes; asserts that a block can hold a free-list link. */
void widget_pool_init(S_003A6888 *pool, u32 block_size, s32 buffer, s32 buffer_size) {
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
extern u8 gui_memory_management_source_path[];
extern u8 pool_full_assert_text[];
typedef struct { u8 *base; u32 size; s32 block_size; u32 used; s32 count; void **free_list; } WidgetBlockPool;
/* localdecomp:start func_003ABEB8 */
/* Takes a block from the pool, from the free list first and otherwise from the unused space;
   asserts and returns 0 when the pool is full. */
void *widget_pool_alloc(WidgetBlockPool *pool) {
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
void pool_free(void *pool, void *block) {
    *(s32 *)block = *(s32 *)((u8 *)pool + 0x14);
    *(s32 *)((u8 *)pool + 0x14) = (s32)block;
    *(s32 *)((u8 *)pool + 0x10) = *(s32 *)((u8 *)pool + 0x10) - 1;
}
/* localdecomp:end func_003ABF48 */

LINKER_REMNANT("asm/remnants", func_003ABF68);

extern u8 *widget3d_construct_front(u8 *);
/* localdecomp:start func_003ABF70 */
/* Constructor of a message box: constructs its two 3D model widgets. */
u8 *message_box_construct(u8 *box) {
    widget3d_construct_front(box + 0x10);
    widget3d_construct_front(box + 0x4C);
    return box;
}
/* localdecomp:end func_003ABF70 */

/* localdecomp:start func_003ABFA8 */
typedef struct {
    s32 *position; s32 *visibility; s32 *fill_color; s32 *text_color;
    u8 bracket[0x3C]; u8 top_piece[0x3C]; u8 b88; u8 pad89[0x188 - 0x89];
    s32 f188, f18C, line_count; u8 pad194[4]; s32 show_frames; u8 pad19C[8];
    s32 f1A4, f1A8, f1AC; u8 pad1B0[4]; s32 f1B4; u8 f1B8[0x78];
} GuiMessageBox;
extern s32 gui_memory_map;
extern u8 message_box_bracket_name[], message_box_top_name[];
extern s32 func_0011A264(s32, s32, s32);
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
    box->b88 = 0;
    box->f18C = 0;
    box->f188 = 0;
    box->f1A8 = 0;
    box->f1A4 = 1;
    box->f1AC = 0;
    box->f1B4 = 0x28;
    box->line_count = 1;
    func_0011A264((s32)box->f1B8, 0, 0x78);
    if (pool != 0) {
        {
            s32 *position = (s32 *)operator_new_placement(0x10, (s32)widget_pool_alloc(pool));
            ((f32 *)position)[0] = 255.0f;
            ((f32 *)position)[1] = 108.0f;
            position[2] = 0;
            position[3] = 0;
            box->position = position;
        }
        {
            s32 *fill_color = (s32 *)operator_new_placement(0x10, (s32)widget_pool_alloc(pool));
            ((f32 *)fill_color)[0] = 0.0f;
            ((f32 *)fill_color)[1] = 0.0f;
            fill_color[0] = 0x600E5092;
            fill_color[2] = 0;
            fill_color[3] = 0;
            box->fill_color = fill_color;
        }
        {
            s32 *visibility = (s32 *)operator_new_placement(0x10, (s32)widget_pool_alloc(pool));
            box->visibility = visibility;
            visibility[1] = 0;
            visibility[2] = 0;
            visibility[3] = 0;
            visibility[0] = 0;
        }
        {
            s32 *text_color = (s32 *)operator_new_placement(0x10, (s32)widget_pool_alloc(pool));
            box->text_color = text_color;
            text_color[1] = 0;
            text_color[2] = 0;
            text_color[3] = 0;
            text_color[0] = 0;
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
