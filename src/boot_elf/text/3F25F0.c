#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_003F2740(s32, s32);
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern s32 func_003F2738();
extern s32 func_003F2740();
extern s32 *func_003F2748(s32 *);
extern s32 func_003F2760(s32 *);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003F25F0 */
extern u8 D_001D9858[];
/* Destructor of the class with virtual table D_001D9858, probably the pool's base class:
   restores the table and frees the object when bit 0 of flags is set. */
void func_003F25F0(u8 *object, s32 flags) { *(u8 **)object = D_001D9858; if (flags & 1) func_003F2738(object); }
/* localdecomp:end func_003F25F0 */

/* localdecomp:start func_003F2620 */
typedef struct { s32 f0; u8 *base; u32 size; s32 block_size; u32 used_bytes; s32 live_blocks; void **freelist; } P_3ECCA0;
/* Takes one block from the pool: the last one freed if there is one, else the next unused one.
   Returns 0 when the buffer is used up. */
void *func_003F2620(P_3ECCA0 *pool) {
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
extern void * func_003F2620();
 
/* Allocates a block from the pool for a request of size bytes; returns 0 if the request is
   larger than the pool's block size. */
s32 func_003F2688(void *pool, u32 size) {
    if (*(u32 *)((u8 *)pool + 0xC) < size) {
        return 0;
    }
    return (s32)func_003F2620(pool);
}
/* localdecomp:end func_003F2688 */

/* localdecomp:start func_003F26C0 */
/* Returns a block to the pool: pushes it on the free list and lowers the live block count. */
void func_003F26C0(s32 *pool, s32 *block) {
    *block = pool[6];
    pool[6] = (s32)block;
    pool[5]--;
}
/* localdecomp:end func_003F26C0 */

/* localdecomp:start func_003F26E0 */
extern u8 D_001D9858_g;
extern s32 func_003F2738();
/* Destructor that restores virtual table D_001D9858 and frees the object when bit 0 of flags is
   set. */
void func_003F26E0(u8 *object, s32 flags) {
    *(u8 **)object = &D_001D9858_g;
    if (flags & 1) func_003F2738(object);
}
/* localdecomp:end func_003F26E0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003F2710);

/* localdecomp:start func_003F2738 */
/* The deallocation function that destructors call. It does nothing: objects here are not
   returned to a heap this way. */
s32 func_003F2738(void) {
}
/* localdecomp:end func_003F2738 */

/* localdecomp:start func_003F2740 */
/* Placement new: ignores the size and returns the address it is given. */
s32 func_003F2740(s32 size, s32 address) {
    return address;
}
/* localdecomp:end func_003F2740 */

/* localdecomp:start func_003F2748 */
/* Clears the first word of the object and returns the object. */
s32 *func_003F2748(s32 *object) {
    *object = 0;
    return object;
}
/* localdecomp:end func_003F2748 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003F2758);

/* localdecomp:start func_003F2760 */
/* Returns 1 if the first word of the object is nonzero, else 0. */
s32 func_003F2760(s32 *object) {
    return *object != 0;
}
/* localdecomp:end func_003F2760 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003F2770);
