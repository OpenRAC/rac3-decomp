#include "structs/mp_dme_item.h"
#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void peer_return_audio_queue(u32, void *);
extern void peer_return_codec(u32, void *);
extern void peer_free_media_pool();
extern void peer_return_codec(u32 address, void *item);
extern void *peer_acquire_decoder(void *cache, s32 type);
extern void *peer_acquire_encoder(void *pool, s32 type, s32 size);
extern void peer_clear_links(ChannelChain *);
extern void *peer_acquire_audio_queue();
extern s32 peer_media_capacity(void *);
extern s32 peer_active_queue_count(void *);
extern void peer_remove_link(ChannelChain *, s32);
/* --- end of declarations from other files --- */

extern ChannelLink *peer_find_member_link(ChannelChain *, s32);
extern void peer_free_member_link(void *);
typedef struct {
    s32 peer;
    s32 capacity;
    u8 pad08[0x28];
} MediaPool_17B840;
extern s32 dme_heap_calloc(void *, unsigned long);

/* localdecomp:start peer_remove_link */
/* peer_remove_link: Remove id from chain, repair its head and decrement the count. */
void peer_remove_link(ChannelChain *chain, s32 id) {
    ChannelLink *link = peer_find_member_link(chain, id);

    if (link) {
        if (link == chain->head) {
            chain->head = link == link->next ? 0 : link->next;
        }
        link->prev->next = link->next;
        link->next->prev = link->prev;
        peer_free_member_link(link);
        chain->count--;
    }
}
/* localdecomp:end peer_remove_link */

/* localdecomp:start peer_clear_links */
/* peer_clear_links: Remove all member links from chain. */
void peer_clear_links(ChannelChain *chain) {
    while (chain->head) {
        peer_remove_link(chain, chain->head->info->payload.params.id);
    }
}
/* localdecomp:end peer_clear_links */
TEXT_FILL(1);

/* localdecomp:start peer_allocate_media_pool */
/* peer_allocate_media_pool: Create the media pool for peer with the specified capacity. Return
 * the pool or null. */
MediaPool_17B840 *peer_allocate_media_pool(s32 peer, s32 capacity) {
    MediaPool_17B840 *link = 0;

    dme_heap_calloc(&link, sizeof(*link));
    if (link) {
        link->peer = peer;
        link->capacity = capacity;
    }
    return link;
}
/* localdecomp:end peer_allocate_media_pool */

/* A node of the resource's circular lists. */
typedef struct MediaPoolLink_17B898 {
    struct MediaPoolLink_17B898 *next;
    struct MediaPoolLink_17B898 *prev;
    u32 pad08;
    void *data;
} MediaPoolLink_17B898;

typedef struct {
    u32 pad00[2];
    s32 activeQueues;
    s32 idleQueues;
    MediaPoolLink_17B898 *activeQueueList;
    MediaPoolLink_17B898 *idleQueueList;
    s32 activeDecoders;
    s32 idleDecoders;
    s32 encoderBusy;
    MediaPoolLink_17B898 *activeDecoderList;
    MediaPoolLink_17B898 *idleDecoderList;
    void *encoder;
} MediaPool_17B898;

extern void peer_free_codec(void *);
extern void peer_free_audio_ring(void *);
extern s32 dme_heap_free(void *);

/* localdecomp:start peer_free_media_pool */
/* The second and fourth lists decrement their counts after unlinking. The others do so between
 * link updates. The retail loads differ. */
/* peer_free_media_pool: Free the cached encoder and the active and idle lists in resource.
 * Release each audio queue with func_0017C538 and each decoder with func_00178538 before freeing
 * its node and the pool. */
void peer_free_media_pool(MediaPool_17B898 *resource) {
    MediaPoolLink_17B898 *node;
    MediaPoolLink_17B898 *other;

    if (resource->encoder != 0) {
        peer_free_codec(resource->encoder);
        resource->encoder = 0;
        resource->encoderBusy = 0;
    }
    while ((node = resource->idleQueueList) != 0) {
        node->prev->next = node->next;
        resource->idleQueues--;
        node->next->prev = node->prev;
        resource->idleQueueList = resource->idleQueueList->prev;
        if (resource->idleQueueList == node) {
            resource->idleQueueList = 0;
        }
        peer_free_audio_ring(node->data);
        dme_heap_free(&node);
    }
    while ((node = resource->activeQueueList) != 0) {
        node->prev->next = node->next;
        node->next->prev = node->prev;
        resource->activeQueues--;
        resource->activeQueueList = resource->activeQueueList->prev;
        if (resource->activeQueueList == node) {
            resource->activeQueueList = 0;
        }
        peer_free_audio_ring(node->data);
        dme_heap_free(&node);
    }
    while ((other = resource->idleDecoderList) != 0) {
        other->prev->next = other->next;
        resource->idleDecoders--;
        other->next->prev = other->prev;
        resource->idleDecoderList = resource->idleDecoderList->prev;
        if (resource->idleDecoderList == other) {
            resource->idleDecoderList = 0;
        }
        peer_free_codec(other->data);
        dme_heap_free(&other);
    }
    while ((other = resource->activeDecoderList) != 0) {
        other->prev->next = other->next;
        other->next->prev = other->prev;
        resource->activeDecoders--;
        resource->activeDecoderList = resource->activeDecoderList->prev;
        if (resource->activeDecoderList == other) {
            resource->activeDecoderList = 0;
        }
        peer_free_codec(other->data);
        dme_heap_free(&other);
    }
    dme_heap_free(&resource);
}
/* localdecomp:end peer_free_media_pool */

/* localdecomp:start peer_media_capacity */
/* peer_media_capacity: Return the concurrent stream limit of pool. */
s32 peer_media_capacity(void *pool) {
    return *(s32 *)((u8 *)pool + 0x4);
}
/* localdecomp:end peer_media_capacity */

/* localdecomp:start peer_active_queue_count */
/* peer_active_queue_count: Return the number of audio queues in use in pool. */
s32 peer_active_queue_count(void *pool) {
    return *(s32 *)((u8 *)pool + 0x8);
}
/* localdecomp:end peer_active_queue_count */

typedef struct {
    void *base;
    s32 capacity;
    s32 used;
    u8 pad0C[0x20 - 0x0C];
    s32 busy;
    u8 pad24[0x2C - 0x24];
    void *cached;
} EncoderPool_17BAD8;

typedef struct DecoderLink_17BBA8 {
    struct DecoderLink_17BBA8 *prev;
    struct DecoderLink_17BBA8 *next;
    u8 pad08[4];
    void *stream;
} DecoderLink_17BBA8;

typedef struct {
    void *base;
    s32 capacity;
    u8 pad08[0x18 - 0x08];
    s32 used;
    s32 idleCount;
    u8 pad20[4];
    DecoderLink_17BBA8 *active;
    DecoderLink_17BBA8 *idle;
} DecoderPool_17BBA8;

extern s32 peer_codec_type(void *p);
extern s32 dme_heap_calloc(void *, unsigned long);
extern s32 dme_heap_free(void *pointer);
extern void peer_free_codec(void *node);
extern void *peer_create_codec(void *base, s32 type, s32 mode);
extern s32 peer_reset_codec(void *peer);

/* localdecomp:start peer_acquire_encoder */
/* peer_acquire_encoder: Reserve the single encoder in resource for type and memberCount. Reuse a
 * matching codec. Return null if busy, over capacity or unavailable. */
void *peer_acquire_encoder(void *resource, s32 type, s32 memberCount) {
    EncoderPool_17BAD8 *pool = resource;
    void *stream;

    if (pool->busy != 0) {
        return 0;
    }
    if (pool->used >= pool->capacity && pool->capacity + 1 < memberCount) {
        return 0;
    }
    if (pool->cached != 0) {
        if (peer_codec_type(pool->cached) != type) {
            peer_free_codec(pool->cached);
            pool->cached = 0;
        }
    }
    if (pool->cached == 0) {
        pool->cached = peer_create_codec(pool->base, type, 1);
    }
    stream = pool->cached;
    if (stream != 0) {
        peer_reset_codec(stream);
        pool->busy = 1;
    }
    return stream;
}
/* localdecomp:end peer_acquire_encoder */
/* localdecomp:start peer_acquire_decoder */
/* peer_acquire_decoder: Move a matching idle decoder in resource to active or allocate one for
 * type. Return the reset decoder or null. */
void *peer_acquire_decoder(void *resource, s32 type) {
    DecoderPool_17BBA8 *cache = resource;
    DecoderLink_17BBA8 *victim;
    DecoderLink_17BBA8 *node;
    DecoderLink_17BBA8 *link;
    void *stream = 0;

    node = cache->idle;
    while (node != 0) {
        if (peer_codec_type(node->stream) == type) {
            break;
        }
        node = node->next;
        if (node == cache->idle) {
            node = 0;
        }
    }
    if (node != 0) {
        node->next->prev = node->prev;
        node->prev->next = node->next;
        if (--cache->idleCount <= 0) {
            cache->idle = 0;
        } else if (cache->idle == node) {
            cache->idle = node->next;
        }
    } else {
        while (cache->idleCount > 0 && cache->used + cache->idleCount >= cache->capacity) {
            /* Evict idle codecs of other types to stay within capacity. */
            victim = cache->idle->prev;
            cache->idleCount--;
            victim->prev->next = victim->next;
            victim->next->prev = victim->prev;
            if (cache->idleCount <= 0) {
                cache->idle = 0;
            }
            peer_free_codec(victim->stream);
            dme_heap_free(&victim);
        }
        if (cache->used < cache->capacity) {
            dme_heap_calloc(&node, sizeof(DecoderLink_17BBA8));
            if (node != 0) {
                node->stream = peer_create_codec(cache->base, type, 2);
                if (node->stream == 0) {
                    dme_heap_free(&node);
                }
            }
        }
    }
    if (node != 0) {
    if (cache->active == 0) {
        link = node;
        link->next = link;
        link->prev = link;
        cache->active = node;
    } else {
        node->next = cache->active;
        node->prev = cache->active->prev;
        node->next->prev = node;
        node->prev->next = node;
    }
    cache->used++;
    stream = node->stream;
    peer_reset_codec(stream);
    }
    return stream;
}
/* localdecomp:end peer_acquire_decoder */

typedef struct ResourceLink ResourceLink;
typedef struct PoolItem PoolItem;
struct ResourceLink {
    ResourceLink *prev;
    ResourceLink *next;
    u32 reserved08;
    PoolItem *item;
};
typedef struct {
    u8 pad00[0x18];
    s32 activeCount;
    s32 freeCount;
    s32 encoderBusy;
    ResourceLink *active;
    ResourceLink *freeList;
    PoolItem *encoder;
} ResourcePool;
extern s32 peer_codec_mode(void *);

/* localdecomp:start peer_return_codec */
/* peer_return_codec: Release the encoder reservation or move decoder item to the idle list at
 * poolAddress. */
void peer_return_codec(u32 poolAddress, void *item) {
    ResourcePool *pool = (ResourcePool *)poolAddress;
    ResourceLink *node;
    ResourceLink *head;

    if (item == 0) {
        return;
    }
    if (peer_codec_mode(item) == 1) {
        if (item == pool->encoder)
            pool->encoderBusy = 0;
        return;
    }

    node = pool->active;
    if (node == 0) {
        return;
    }
    while (node->item != item) {
        node = node->next;
        if (node == pool->active)
            node = 0;
        if (node == 0) {
            return;
        }
    }
    if (node == 0) {
        return;
    }

    node->next->prev = node->prev;
    node->prev->next = node->next;
    if (--pool->activeCount <= 0)
        pool->active = 0;
    else if (node == pool->active)
        pool->active = node->next;

    head = pool->freeList;
    if (head == 0) {
        node->next = node;
        node->prev = node;
        pool->freeList = node;
    } else {
        node->next = head;
        node->prev = pool->freeList->prev;
        head->prev = node;
        node->prev->next = node;
    }
    pool->freeCount++;
}
/* localdecomp:end peer_return_codec */

typedef struct AudioQueueLink_17BF08 {
    struct AudioQueueLink_17BF08 *prev;
    struct AudioQueueLink_17BF08 *next;
    u8 pad08[4];
    void *stream;
} AudioQueueLink_17BF08;

typedef struct {
    u8 pad00[4];
    s32 capacity;
    s32 active;
    s32 idle;
    AudioQueueLink_17BF08 *activeList;
    AudioQueueLink_17BF08 *idleList;
} AudioQueuePool_17BF08;

extern s32 dme_heap_calloc(void *, unsigned long);
extern s32 dme_heap_free(void *pointer);
extern ChannelSet *peer_allocate_audio_ring(void);
extern void peer_reset_audio_ring(ChannelSet *set);

/* localdecomp:start peer_acquire_audio_queue */
/* peer_acquire_audio_queue: Take a reset audio ring from cache, allocating within capacity when
 * necessary. Return null if unavailable. */
void *peer_acquire_audio_queue(AudioQueuePool_17BF08 *cache) {
    AudioQueueLink_17BF08 *node = 0;
    AudioQueueLink_17BF08 *link;
    void *stream = 0;

    if (cache->idleList == 0) {
        if (cache->active < cache->capacity) {
            dme_heap_calloc(&node, sizeof(AudioQueueLink_17BF08));
            if (node != 0) {
                node->stream = peer_allocate_audio_ring();
                if (node->stream == 0) {
                    dme_heap_free(&node);
                    node = 0;
                }
            }
        }
    } else {
        node = cache->idleList->prev;
        if (node == cache->idleList) {
            cache->idleList = 0;
        } else {
            cache->idleList->prev = node->prev;
            cache->idleList->prev->next = cache->idleList;
        }
        cache->idle--;
    }
    if (node != 0) {
        if (cache->activeList == 0) {
            link = node;
            link->next = link;
            link->prev = link;
            cache->activeList = node;
        } else {
            node->next = cache->activeList;
            node->prev = cache->activeList->prev;
            node->next->prev = node;
            node->prev->next = node;
        }
        cache->active++;
        stream = node->stream;
        peer_reset_audio_ring(stream);
    }
    return stream;
}
/* localdecomp:end peer_acquire_audio_queue */
/* localdecomp:start peer_return_audio_queue */
/* peer_return_audio_queue: Move stream from the active list to the idle list of owner. */
void peer_return_audio_queue(u32 owner, void *stream) {
    AudioQueuePool_17BF08 *cache = (AudioQueuePool_17BF08 *)owner;
    AudioQueueLink_17BF08 *node;
    AudioQueueLink_17BF08 *link;

    node = cache->activeList;
    if (stream == 0) {
        return;
    }
    while (node != 0) {
        if (node->stream == stream) {
            break;
        }
        node = node->next;
        if (node == cache->activeList) {
            node = 0;
        }
    }
    if (node == 0) {
        return;
    }
    node->next->prev = node->prev;
    node->prev->next = node->next;
    if (node == cache->activeList) {
        cache->activeList = (node != node->next) ? node->next : 0;
    }
    cache->active--;
    if (cache->idleList == 0) {
        node->next = node;
        node->prev = node;
        cache->idleList = node;
    } else {
        node->next = cache->idleList;
        node->prev = cache->idleList->prev;
        node->next->prev = node;
        node->prev->next = node;
    }
    cache->idle++;
}
/* localdecomp:end peer_return_audio_queue */
