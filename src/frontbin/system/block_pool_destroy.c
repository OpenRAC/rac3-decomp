#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_003F2388(s32, s32);
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern s32 func_003F2380();
extern s32 func_003F2388();
extern s32 *func_003F2390(s32 *);
extern s32 func_003F23A8(s32 *);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003F2238 */
extern u8 D_001D9858[];
/* Destroys a block pool: restores its vtable and frees it if bit 0 of f is set. */
void func_003F2238(u8 *pool, s32 flags) { *(u8 **)pool = D_001D9858; if (flags & 1) func_003F2380(pool); }
/* localdecomp:end func_003F2238 */

/* localdecomp:start func_003F2268 */
typedef struct { s32 f0; u8 *base; u32 size; s32 elem; u32 used; s32 count; void **freelist; } P_3ECCA0;
/* Takes a block from the pool: the head of the free list if any, else the next unused block of
   the buffer. Returns 0 when the buffer is full. */
void *func_003F2268(P_3ECCA0 *pool) {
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
extern void * func_003F2268();
 
/* Takes a block from the pool if n bytes fit in its block size, else returns 0. */
s32 func_003F22D0(void *pool, u32 size) {
    if (*(u32 *)((u8 *)pool + 0xC) < size) {
        return 0;
    }
    return (s32)func_003F2268(pool);
}
/* localdecomp:end func_003F22D0 */

/* localdecomp:start func_003F2308 */
/* Returns a block to the pool's free list and lowers the used block count. */
void func_003F2308(s32 *pool, s32 *block) {
    *block = pool[6];
    pool[6] = (s32)block;
    pool[5]--;
}
/* localdecomp:end func_003F2308 */

/* localdecomp:start func_003F2328 */
extern u8 D_001D9858_g;
extern s32 func_003F2380();
/* Destroys a block pool: restores its vtable and frees it if bit 0 of f is set. */
void func_003F2328(u8 *pool, s32 flags) {
    *(u8 **)pool = &D_001D9858_g;
    if (flags & 1) func_003F2380(pool);
}
/* localdecomp:end func_003F2328 */

LINKER_REMNANT("asm/remnants", func_003F2358);

/* localdecomp:start func_003F2380 */
/* Does nothing. It is called to free objects from their destructors, so it is probably an empty
   operator delete. */
s32 func_003F2380(void) {
}
/* localdecomp:end func_003F2380 */

/* localdecomp:start func_003F2388 */
/* Returns its second argument, ignoring the size: placement form of operator new. */
s32 func_003F2388(s32 size, s32 memory) {
    return memory;
}
/* localdecomp:end func_003F2388 */

/* localdecomp:start func_003F2390 */
/* Clears the word at p and returns p. */
s32 *func_003F2390(s32 *slot) {
    *slot = 0;
    return slot;
}
/* localdecomp:end func_003F2390 */

LINKER_REMNANT("asm/remnants", func_003F23A0);

/* localdecomp:start func_003F23A8 */
/* Returns whether the word at p is not zero. */
s32 func_003F23A8(s32 *slot) {
    return *slot != 0;
}
/* localdecomp:end func_003F23A8 */

LINKER_REMNANT("asm/remnants", func_003F23B8);
