#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/system/block_pool_destroy.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 operator_new_placement(s32, s32);
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern s32 operator_delete();
extern s32 operator_new_placement();
extern s32 *word_slot_clear(s32 *);
extern s32 word_slot_is_set(s32 *);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003F25F0 */
extern u8 block_pool_vtable[];
/* Destructor of the class with virtual table `block_pool_vtable`, probably the pool's base class:
   restores the table and frees the object when bit 0 of flags is set. */
void block_pool_destroy(u8 *object, s32 flags) { *(u8 **)object = block_pool_vtable; if (flags & 1) operator_delete(object); }
/* localdecomp:end func_003F25F0 */

/* localdecomp:start func_003F2620 */
typedef struct { s32 f0; u8 *base; u32 size; s32 block_size; u32 used_bytes; s32 live_blocks; void **freelist; } BlockPool;
/* Takes one block from the pool: the last one freed if there is one, else the next unused one.
   Returns 0 when the buffer is used up. */
void *block_pool_alloc(BlockPool *pool) {
    void **block = pool->freelist;
    u32 offset, end;
    if (block != 0) {
        pool->freelist = *block;
        pool->live_blocks++;
        return block;
    }
    offset = pool->used_bytes;
    end = offset + pool->block_size;
    if (pool->size < end) return 0;
    { u8 *fresh = pool->base + offset; pool->used_bytes = end; pool->live_blocks++; return fresh; }
}
/* localdecomp:end func_003F2620 */

/* localdecomp:start func_003F2688 */
extern void * block_pool_alloc();
 
/* Allocates a block from the pool for a request of size bytes; returns 0 if the request is
   larger than the pool's block size. */
s32 block_pool_alloc_sized(void *pool, u32 size) {
    if (*(u32 *)((u8 *)pool + 0xC) < size) {
        return 0;
    }
    return (s32)block_pool_alloc(pool);
}
/* localdecomp:end func_003F2688 */

/* localdecomp:start func_003F26C0 */
/* Returns a block to the pool: pushes it on the free list and lowers the live block count. */
void block_pool_free(s32 *pool, s32 *block) {
    *block = pool[6];
    pool[6] = (s32)block;
    pool[5]--;
}
/* localdecomp:end func_003F26C0 */

/* localdecomp:start func_003F26E0 */
extern u8 block_pool_vtable_g;
extern s32 operator_delete();
/* Destructor that restores virtual table `block_pool_vtable` and frees the object when bit 0 of flags is
   set. */
void block_pool_destroy_2(u8 *object, s32 flags) {
    *(u8 **)object = &block_pool_vtable_g;
    if (flags & 1) operator_delete(object);
}
/* localdecomp:end func_003F26E0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003F2710);

/* localdecomp:start func_003F2738 */
/* The deallocation function that destructors call. It does nothing: objects here are not
   returned to a heap this way. */
s32 operator_delete(void) {
}
/* localdecomp:end func_003F2738 */

/* localdecomp:start func_003F2740 */
/* Placement new: ignores the size and returns the address it is given. */
s32 operator_new_placement(s32 size, s32 address) {
    return address;
}
/* localdecomp:end func_003F2740 */

/* localdecomp:start func_003F2748 */
/* Clears the first word of the object and returns the object. */
s32 *word_slot_clear(s32 *object) {
    *object = 0;
    return object;
}
/* localdecomp:end func_003F2748 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003F2758);

/* localdecomp:start func_003F2760 */
/* Returns 1 if the first word of the object is nonzero, else 0. */
s32 word_slot_is_set(s32 *object) {
    return *object != 0;
}
/* localdecomp:end func_003F2760 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003F2770);
