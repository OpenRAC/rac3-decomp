#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern s32 func_003AC190(u8 *, s32);
extern void func_003AC300();
extern void *func_003AC270();
/* --- end of declarations from other files --- */

/* declarations of 3ABF50.c's earlier functions (tools/port_from_us.py) */
extern void func_00121760();
extern void *func_003AA070();
extern char D_001D8230[];
extern char D_001D8270[];
extern char D_001D82A0[];
extern s32 D_001D5C84;

/* localdecomp:start func_003AC190 */
typedef struct { s32 id, model; } E_3A6830;
/* Returns the model stored under id `model_id` in a widget archive, or 0 when there is none. */
s32 func_003AC190(u8 *archive, s32 model_id) {
    s32 count = *(s32 *)(archive + 0x18);
    E_3A6830 *entries = (E_3A6830 *)(archive + 0x1C);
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
/* localdecomp:end func_003AC190 */

/* localdecomp:start func_003AC1E0 */
/* Returns its argument unchanged (the empty constructor of the memory pool). */
void *func_003AC1E0(void *pool) {
    return pool;
}
/* localdecomp:end func_003AC1E0 */

/* localdecomp:start func_003AC1E8 */
void func_00116F98(void *, s32, void *);
extern u8 D_001D82D8[];
extern u8 D_001D82F8[];
typedef struct { s32 base; s32 size; u32 block_size; s32 used; s32 count; s32 free_list; } S_003A6888;

/* Initializes a fixed-size block pool over the buffer `buffer` of `buffer_size` bytes with
   blocks of `block_size` bytes; asserts that a block can hold a free-list link. */
void func_003AC1E8(S_003A6888 *pool, u32 block_size, s32 buffer, s32 buffer_size) {
    if (block_size < 4U) {
        func_00116F98(D_001D82D8, 0x26, D_001D82F8);
    }
    pool->base = buffer;
    pool->size = buffer_size;
    pool->block_size = block_size;
    pool->free_list = 0;
    pool->used = 0;
    pool->count = 0;
}
/* localdecomp:end func_003AC1E8 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003AC268);

/* localdecomp:start func_003AC270 */
void func_00116F98(void *, s32, void *);
extern u8 D_001D82D8[];
extern u8 D_001D8320[];
typedef struct { u8 *base; u32 size; s32 block_size; u32 used; s32 count; void **free_list; } S_003A6910;

/* Takes a block from the pool, from the free list first and otherwise from the unused space;
   asserts and returns 0 when the pool is full. */
void *func_003AC270(S_003A6910 *pool) {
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
        func_00116F98(D_001D82D8, 0x54, D_001D8320);
        return 0;
    }
    { u8 *r = pool->base + offset; pool->used = new_used; pool->count++; return r; }
}
/* localdecomp:end func_003AC270 */

/* localdecomp:start func_003AC300 */
/* Returns block `block` to the pool `pool`: links it into the free list and lowers the live
   count. */
void func_003AC300(void *pool, void *block) {
    *(s32 *)block = *(s32 *)((u8 *)pool + 0x14);
    *(s32 *)((u8 *)pool + 0x14) = (s32)block;
    *(s32 *)((u8 *)pool + 0x10) = *(s32 *)((u8 *)pool + 0x10) - 1;
}
/* localdecomp:end func_003AC300 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003AC320);

/* localdecomp:start func_003AC328 */
extern u8 *func_003AB5D0(u8 *);
/* Constructor of a message box: constructs its two 3D model widgets. */
u8 *func_003AC328(u8 *box) {
    func_003AB5D0(box + 0x10);
    func_003AB5D0(box + 0x4C);
    return box;
}
/* localdecomp:end func_003AC328 */

typedef struct {
    s32 *position; s32 *visibility; s32 *fill_color; s32 *text_color;
    u8 bracket[0x3C]; u8 top_piece[0x3C]; u8 b88; u8 pad89[0x188 - 0x89];
    s32 f188, f18C, line_count; u8 pad194[4]; s32 show_frames; u8 pad19C[8];
    s32 f1A4, f1A8, f1AC; u8 pad1B0[4]; s32 f1B4; u8 f1B8[0x78];
} O_3A6A00;
extern s32 D_001D5C78;
extern u8 D_001D8370[], D_001D8380[];
extern s32 func_0011A264(s32, s32, s32);
extern s32 func_003F2740(s32, s32);
extern void func_003AB608();
extern void func_003AB7E0(u8 *, u8 *, s32);
extern void func_003AB810(void *, f32);
extern void func_003AB2B8(void *, s32);
extern s32 func_003AB270(void *);
/* localdecomp:start func_003AC360 */
/* Initializes a message box: default state, its own position, color and visibility blocks from
   pool `pool`, and the two frame pieces ('aTxBrack' and 'aTxTop') with their models. */
void func_003AC360(O_3A6A00 *box, s32 pool) {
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
            s32 *position = (s32 *)func_003F2740(0x10, (s32)func_003AC270(pool));
            ((f32 *)position)[0] = 255.0f;
            ((f32 *)position)[1] = 108.0f;
            position[2] = 0;
            position[3] = 0;
            box->position = position;
        }
        {
            s32 *fill_color = (s32 *)func_003F2740(0x10, (s32)func_003AC270(pool));
            ((f32 *)fill_color)[0] = 0.0f;
            ((f32 *)fill_color)[1] = 0.0f;
            fill_color[0] = 0x600E5092;
            fill_color[2] = 0;
            fill_color[3] = 0;
            box->fill_color = fill_color;
        }
        {
            s32 *visibility = (s32 *)func_003F2740(0x10, (s32)func_003AC270(pool));
            box->visibility = visibility;
            visibility[1] = 0;
            visibility[2] = 0;
            visibility[3] = 0;
            visibility[0] = 0;
        }
        {
            s32 *text_color = (s32 *)func_003F2740(0x10, (s32)func_003AC270(pool));
            box->text_color = text_color;
            text_color[1] = 0;
            text_color[2] = 0;
            text_color[3] = 0;
            text_color[0] = 0;
        }
    }
    func_003AB608(box->bracket, D_001D8370, pool);
    func_003AB7E0(box->bracket, (u8 *)D_001D5C78 + 0x7090, 0xC);
    func_003AB810(box->bracket, 0.02f);
    func_003AB2B8(box->bracket, 1);
    *(s32 *)func_003AB270(box->bracket) = 0x332299DE;
    func_003AB608(box->top_piece, D_001D8380, pool);
    func_003AB7E0(box->top_piece, (u8 *)D_001D5C78 + 0x7090, 0xD);
    func_003AB2B8(box->top_piece, 1);
    *(s32 *)func_003AB270(box->top_piece) = 0x332299DE;
    *box->text_color = 0x8066CCFF;
    box->show_frames = 0;
    *box->visibility = 0;
}
/* localdecomp:end func_003AC360 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003AC568);
