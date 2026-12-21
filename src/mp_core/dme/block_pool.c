#include "structs/mp_dme_item.h"
#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 dme_heap_free(void *);
extern void *func_0011D534(void *, s32, u32);

/* localdecomp:start dme_block_pool_destroy */
/* dme_block_pool_destroy: Free the packet pool's storage and clear its cursor if initialized. */
void dme_block_pool_destroy(DmeWriteCursor *pool) {
    if (!pool) {
        return;
    }
    if (!pool->data) {
        return;
    }
    if (!pool->field) {
        return;
    }
    if (!pool->size) {
        return;
    }
    dme_heap_free(&pool->data);
    func_0011D534(pool, 0, sizeof(*pool));
}
/* localdecomp:end dme_block_pool_destroy */

extern s32 dme_block_init_head(DmeWriteCursor *cursor);

/* localdecomp:start dme_block_pool_reset */
/* dme_block_pool_reset: Discard all records in a live pool and restore its initial empty block
 * without freeing storage. */
void dme_block_pool_reset(DmeWriteCursor *pool) {
    if (pool && pool->data && pool->field && pool->size) {
        pool->minimum = 0;
        pool->offset = 0;
        pool->used = 0;
        dme_block_init_head(pool);
    }
}
/* localdecomp:end dme_block_pool_reset */

/* localdecomp:start dme_block_insert */
extern s32 dme_block_contiguous_space();
extern s32 dme_block_make_room(DmeWriteCursor *buffer, DmeBlock **selected, u32 size);
extern void *func_0011D380(void *, const void *, u32);

/* dme_block_insert: Reserve a payload of the given size and copy data if supplied. Fill an
 * empty block or insert after the selected block. Return zero or a pool error. */
s32 dme_block_insert(DmeWriteCursor *pool, DmeBlock *after, const void *data, u32 size) {
    u32 available = 0;
    DmeBlock *block;
    s32 status;

    if (pool == 0 || pool->data == 0 || pool->field == 0 || pool->size == 0) {
        return 2;
    }
    if (after == 0) {
        return 2;
    }
    if (size == 0) {
        return 2;
    }
    if (after->size == 0) {
        status = dme_block_contiguous_space(pool, &available);
        if (status != 0) {
            return status;
        }
        if (available < size) {
            status = 3;
            goto end;
        }
        after->size = size;
        after->next = 0;
        if (data != 0) {
            func_0011D380((u8 *)after + 8, data, size);
        }
        /* Round payload storage to four bytes. The empty block already has its header. */
        pool->offset += (size + 3) & ~3;
        pool->used += (size + 3) & ~3;
    } else {
        status = dme_block_make_room(pool, &after, size + 8);
        if (status != 0) {
            return status;
        }
        block = (DmeBlock *)(pool->data + pool->offset);
        block->next = after->next;
        block->size = size;
        if (data != 0) {
            func_0011D380((u8 *)block + 8, data, size);
        }
        pool->offset += ((size + 3) & ~3) + 8;
        pool->used += ((size + 3) & ~3) + 8;
        after->next = block;
    }
    if (pool->offset == pool->size) {
        pool->offset = 0;
    }
    return 0;
end:
    return status;
}
/* localdecomp:end dme_block_insert */

extern DmeBlock *dme_block_head(DmeWriteCursor *);
extern s32 dme_block_insert(DmeWriteCursor *, DmeBlock *, const void *, u32);

extern s32 dme_block_predecessor(DmeWriteCursor *, DmeBlock *, DmeBlock **);
extern s32 dme_block_init_head(DmeWriteCursor *);
extern s32 dme_block_find_minimum(DmeWriteCursor *);
extern s32 dme_block_find_end(DmeWriteCursor *);

/* localdecomp:start dme_block_prepend */
/* dme_block_prepend: Insert the given data and size at the front of the packet pool. Return
 * zero or a pool error. */
s32 dme_block_prepend(DmeWriteCursor *pool, void *data, u32 size) {
    DmeBlock *head;
    DmeBlock *successor;
    s32 status;

    if (pool == 0 || pool->data == 0 || pool->field == 0 || pool->size == 0) {
        return 2;
    }
    if (data == 0) {
        return 2;
    }
    if (size == 0) {
        return 2;
    }

    head = dme_block_head(pool);
    if (head == 0) {
        return 1;
    }
    status = dme_block_insert(pool, head, data, size);
    if (status == 0) {
        head = dme_block_head(pool);
        if (head == 0) {
            return 1;
        }
        if (head->next != 0) {
            successor = head->next;
            /* Move the inserted successor ahead of the old head. */
            pool->field = successor;
            head->next = successor->next;
            successor->next = head;
        }
        if (pool->offset == pool->size)
            pool->offset = 0;
        return 0;
    }
    return status;
}
/* localdecomp:end dme_block_prepend */

/* localdecomp:start dme_block_remove */
/* dme_block_remove: Unlink a block from the pool, reclaim its aligned storage and recompute the
 * live bounds. Return zero or a list error. */
s32 dme_block_remove(DmeWriteCursor *pool, DmeBlock *block) {
    DmeBlock *previous = 0;
    s32 result;

    if (!pool || !pool->data || !pool->field || !pool->size) {
        return 2;
    }
    if (!block) {
        return 2;
    }

    if (block != pool->field) {
        result = dme_block_predecessor(pool, block, &previous);
        if (result) {
            return result;
        }
        previous->next = block->next;
        pool->used -= ((block->size + 3) & ~3U) + 8;
    } else {
        if (!block->next) {
            pool->minimum = 0;
            pool->offset = 0;
            pool->used = 0;
            result = dme_block_init_head(pool);
            if (result) {
                return result;
            }
        } else {
            pool->field = block->next;
            pool->used -= ((block->size + 3) & ~3U) + 8;
        }
    }

    result = dme_block_find_minimum(pool);
    if (result) {
        return result;
    }
    return dme_block_find_end(pool);
}
/* localdecomp:end dme_block_remove */

/* localdecomp:start dme_block_head */
/* dme_block_head: Return the first block of an initialized pool, including its empty
 * placeholder, or null. */
DmeBlock *dme_block_head(DmeWriteCursor *pool) {
    if (pool && pool->data && pool->field && pool->size) {
        return pool->field;
    }
    return 0;
}
/* localdecomp:end dme_block_head */

/* localdecomp:start dme_block_tail */
/* dme_block_tail: Follow the pool's block links and return the last block, or null for an
 * uninitialized pool. */
DmeBlock *dme_block_tail(DmeWriteCursor *pool)
{
    DmeBlock *block = 0;
    DmeBlock *next;

    if (pool != 0 && pool->data != 0 && pool->field != 0 && pool->size != 0) {
        next = pool->field;
        do {
            block = next;
            next = 0;
            if (block != 0) {
                next = block->next;
            }
        } while (next != 0);
    }
    return block;
}
/* localdecomp:end dme_block_tail */

extern void *func_0011D534(void *, s32, u32);
extern s32 dme_block_pool_create(DmeWriteCursor *, u32);
extern void dme_block_pool_destroy(DmeWriteCursor *);
extern DmeBlock *dme_block_tail(DmeWriteCursor *);
extern s32 dme_block_insert(DmeWriteCursor *, DmeBlock *, const void *, u32);

extern void *func_0011D534(void *, s32, u32);
extern s32 dme_block_pool_create(DmeWriteCursor *, u32);
extern DmeBlock *dme_block_tail(DmeWriteCursor *);
extern s32 dme_block_insert(DmeWriteCursor *, DmeBlock *, const void *, u32);
extern void dme_block_pool_destroy(DmeWriteCursor *);

/* localdecomp:start dme_block_compact */
/* dme_block_compact: Copy live records in order into an equal-sized pool to remove gaps.
 * Retarget the optional selected block. Return zero or a setup error. */
s32 dme_block_compact(DmeWriteCursor *pool, DmeBlock **selected) {
    DmeWriteCursor old;
    DmeBlock *entry;
    s32 result;

    if (!pool || !pool->data || !pool->field || !pool->size) {
        return 2;
    }

    old = *pool;
    func_0011D534(pool, 0, sizeof(DmeWriteCursor));
    result = dme_block_pool_create(pool, old.size);
    if (result) {
        *pool = old;
        return result;
    }

    for (entry = old.field; entry; entry = entry->next) {
        dme_block_insert(pool, dme_block_tail(pool), entry + 1, entry->size);
        if (selected && entry == *selected)
            *selected = dme_block_tail(pool);
    }

    dme_block_pool_destroy(&old);
    return 0;
}
/* localdecomp:end dme_block_compact */

/* localdecomp:start dme_block_resize */
/* dme_block_resize: Rebuild the packet pool at the new capacity while preserving record order.
 * Return one if live data would not fit or the setup status. */
s32 dme_block_resize(DmeWriteCursor *pool, u32 capacity) {
    DmeWriteCursor old;
    DmeBlock *entry;
    s32 result;

    if (!pool || !pool->data || !pool->field || !pool->size) {
        return 2;
    }
    if (capacity < pool->used) {
        return 1;
    }

    old = *pool;
    func_0011D534(pool, 0, sizeof(DmeWriteCursor));
    result = dme_block_pool_create(pool, capacity);
    if (result != 0) {
        *pool = old;
        return result;
    }

    entry = old.field;
    while (entry != 0) {
        dme_block_insert(pool, dme_block_tail(pool), entry + 1, entry->size);
        entry = entry->next;
    }
    dme_block_pool_destroy(&old);
    return 0;
}
/* localdecomp:end dme_block_resize */

/* localdecomp:start dme_block_payload */
/* dme_block_payload: Return the payload eight bytes past the block header, or null for a
 * missing block. */
u8 * dme_block_payload(u8 *block) {
    if (!block) {
        return 0;
    }
    return block + 8;
}
/* localdecomp:end dme_block_payload */

/* localdecomp:start dme_block_init_head */
/* dme_block_init_head: Place an empty head at the pool's current offset and account for its
 * header. Return zero. */
s32 dme_block_init_head(DmeWriteCursor *pool) {
    DmeBlock *block = (DmeBlock *)(pool->data + pool->offset);

    block->size = 0;
    block->next = 0;
    pool->field = block;
    pool->offset += sizeof(*block);
    pool->used += sizeof(*block);
    return 0;
}
/* localdecomp:end dme_block_init_head */

/* localdecomp:start dme_block_free_bytes */
/* dme_block_free_bytes: Subtract used bytes from capacity in the pool header and store the
 * nonnegative result. Return 2 for a missing output or zero. */
s32 dme_block_free_bytes(s32 *poolWords, s32 *freeBytes) {
    s32 remaining;

    if (!freeBytes) {
        return 2;
    }
    remaining = poolWords[2] - poolWords[3];
    *freeBytes = remaining < 0 ? 0 : remaining;
    return 0;
}
/* localdecomp:end dme_block_free_bytes */

typedef struct {
    u32 minimum;
    u32 offset;
    u32 capacity;
} BlockPoolBounds;

/* localdecomp:start dme_block_contiguous_space */
/* dme_block_contiguous_space: Write the span from the cursor to the first live block or the end
 * of the ring. Return zero or 2 for a missing output. */
s32 dme_block_contiguous_space(BlockPoolBounds *ring, u32 *freeBytes) {
    if (!freeBytes) {
        return 2;
    }
    if (ring->minimum < ring->offset) {
        *freeBytes = ring->capacity - ring->offset;
    } else if (ring->offset < ring->minimum) {
        *freeBytes = ring->minimum - ring->offset;
    } else {
        *freeBytes = 0;
    }
    return 0;
}
/* localdecomp:end dme_block_contiguous_space */

/* localdecomp:start dme_block_ring_space */
/* dme_block_ring_space: Write the free span up to the lowest live offset, including wraparound.
 * Return zero or 2 for a missing output. */
s32 dme_block_ring_space(BlockPoolBounds *ring, u32 *freeBytes) {
    if (!freeBytes) {
        return 2;
    }
    if (ring->minimum < ring->offset) {
        *freeBytes = ring->capacity - ring->offset + ring->minimum;
    } else if (ring->offset < ring->minimum) {
        *freeBytes = ring->minimum - ring->offset;
    } else {
        *freeBytes = 0;
    }
    return 0;
}
/* localdecomp:end dme_block_ring_space */

/* localdecomp:start dme_block_make_room */
extern s32 dme_block_compact(DmeWriteCursor *, DmeBlock **);

/* dme_block_make_room: Find space of the requested size in the pool. Wrap or compact if needed
 * and preserve the selected block. Return zero or a pool error. */
s32 dme_block_make_room(DmeWriteCursor *pool, DmeBlock **selected, u32 size) {
    s32 result;
    u32 contiguous = 0;
    u32 available = 0;

    if ((result = dme_block_free_bytes((s32 *)pool, (s32 *)&available)) != 0) {
        return result;
    }
    if (size > available) {
        return 3;
    }
    if ((result = dme_block_contiguous_space((BlockPoolBounds *)pool, &contiguous)) != 0) {
        return result;
    }

    if (contiguous < size) {
        if ((result = dme_block_ring_space((BlockPoolBounds *)pool, &available)) != 0) {
            return result;
        }
        if (size <= available - contiguous) {
            pool->offset = 0;
        } else if ((result = dme_block_compact(pool, selected)) != 0) {
            return result;
        }
    }
    return 0;
}
/* localdecomp:end dme_block_make_room */

extern DmeBlock *dme_block_head(DmeWriteCursor *);

/* localdecomp:start dme_block_predecessor */
/* dme_block_predecessor: Find the block immediately before the target in the pool and write it
 * to the caller. Return zero, one if absent or 2 for invalid arguments. */
s32 dme_block_predecessor(DmeWriteCursor *pool, DmeBlock *target, DmeBlock **previous) {
    DmeBlock *current;

    if (target == 0) {
        return 2;
    }
    if (previous == 0) {
        return 2;
    }
    *previous = 0;
    for (current = dme_block_head(pool); current && current->next; current = current ? current->next : 0) {
        if ((current ? current->next : 0) == target) {
            *previous = current;
            return 0;
        }
    }
    return 1;
}
/* localdecomp:end dme_block_predecessor */

extern DmeBlock *dme_block_head(DmeWriteCursor *);

/* localdecomp:start dme_block_find_minimum */
/* dme_block_find_minimum: Scan all live blocks and store the lowest occupied offset in the
 * pool. Return zero. */
s32 dme_block_find_minimum(DmeWriteCursor *pool) {
    u32 minimum = pool->size;
    DmeBlock *node = dme_block_head(pool);
    while (node != 0) {
        u32 offset = (u32)((u8 *)node - pool->data);
        DmeBlock *next = 0;
        if (offset < minimum)
            minimum = offset;
        if (node != 0)
            next = node->next;
        node = next;
    }
    pool->minimum = minimum;
    return 0;
}
/* localdecomp:end dme_block_find_minimum */

/* localdecomp:start dme_block_find_end */
/* dme_block_find_end: Move the pool cursor past the highest aligned block end. Wrap at capacity
 * and return zero. */
s32 dme_block_find_end(DmeWriteCursor *pool) {
    DmeBlock *block;
    u32 maximum;
    u32 blockEnd;

    block = dme_block_head(pool);
    maximum = 0;
    while (block != 0) {
        blockEnd = (u32)((u8 *)block + ((block->size + 3) & ~3U) - pool->data) + 8;
        block = block->next;
        if (maximum < blockEnd)
            maximum = blockEnd;
    }
    pool->offset = (maximum + 3) & ~3U;
    if (pool->offset == pool->size)
        pool->offset = 0;
    return 0;
}
/* localdecomp:end dme_block_find_end */
