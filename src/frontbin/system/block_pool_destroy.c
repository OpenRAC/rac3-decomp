#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/system/block_pool_destroy.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 operator_new_placement(s32, s32);
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern s32 operator_delete();
extern s32 operator_new_placement();
extern s32 *word_slot_clear(s32 *);
extern s32 word_slot_is_set(s32 *);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003F2238 */
extern u8 block_pool_vtable_released[];
/* Destroys a block pool: restores its vtable and frees it if bit 0 of f is set. */
void block_pool_destroy(u8 *pool, s32 flags) { *(u8 **)pool = block_pool_vtable_released; if (flags & 1) operator_delete(pool); }
/* localdecomp:end func_003F2238 */

/* localdecomp:start func_003F2268 */
typedef struct { s32 f0; u8 *base; u32 size; s32 elem; u32 used; s32 count; void **freelist; } BlockPool;
/* Takes a block from the pool: the head of the free list if any, else the next unused block of
   the buffer. Returns 0 when the buffer is full. */
void *block_pool_alloc(BlockPool *pool) {
    void **block = pool->freelist;
    u32 offset, end;
    if (block != 0) {
        pool->freelist = *block;
        pool->count++;
        return block;
    }
    offset = pool->used;
    end = offset + pool->elem;
    if (pool->size < end) return 0;
    { u8 *fresh = pool->base + offset; pool->used = end; pool->count++; return fresh; }
}
/* localdecomp:end func_003F2268 */

/* localdecomp:start func_003F22D0 */
extern void * block_pool_alloc();
 
/* Takes a block from the pool if n bytes fit in its block size, else returns 0. */
s32 block_pool_alloc_sized(void *pool, u32 size) {
    if (*(u32 *)((u8 *)pool + 0xC) < size) {
        return 0;
    }
    return (s32)block_pool_alloc(pool);
}
/* localdecomp:end func_003F22D0 */

/* localdecomp:start func_003F2308 */
/* Returns a block to the pool's free list and lowers the used block count. */
void block_pool_free(s32 *pool, s32 *block) {
    *block = pool[6];
    pool[6] = (s32)block;
    pool[5]--;
}
/* localdecomp:end func_003F2308 */

/* localdecomp:start func_003F2328 */
extern u8 block_pool_vtable_released_g;
extern s32 operator_delete();
/* Destroys a block pool: restores its vtable and frees it if bit 0 of f is set. */
void block_pool_destroy_2(u8 *pool, s32 flags) {
    *(u8 **)pool = &block_pool_vtable_released_g;
    if (flags & 1) operator_delete(pool);
}
/* localdecomp:end func_003F2328 */

LINKER_REMNANT("asm/remnants", func_003F2358);

/* localdecomp:start func_003F2380 */
/* Does nothing. It is called to free objects from their destructors, so it is probably an empty
   operator delete. */
s32 operator_delete(void) {
}
/* localdecomp:end func_003F2380 */

/* localdecomp:start func_003F2388 */
/* Returns its second argument, ignoring the size: placement form of operator new. */
s32 operator_new_placement(s32 size, s32 memory) {
    return memory;
}
/* localdecomp:end func_003F2388 */

/* localdecomp:start func_003F2390 */
/* Clears the word at p and returns p. */
s32 *word_slot_clear(s32 *slot) {
    *slot = 0;
    return slot;
}
/* localdecomp:end func_003F2390 */

LINKER_REMNANT("asm/remnants", func_003F23A0);

/* localdecomp:start func_003F23A8 */
/* Returns whether the word at p is not zero. */
s32 word_slot_is_set(s32 *slot) {
    return *slot != 0;
}
/* localdecomp:end func_003F23A8 */

LINKER_REMNANT("asm/remnants", func_003F23B8);
