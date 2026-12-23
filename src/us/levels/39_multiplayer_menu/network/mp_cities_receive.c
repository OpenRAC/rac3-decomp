#include "common.h"
#include "names/us/levels/level_39.h"

/* NTSC-U counterpart of `mp_player_lookup_account_by_name` (src/levels/39_multiplayer_menu/L39_006D5208.c) */
extern void *mp_lobby_context_us;
extern void *mp_lobby_context_us;
extern void *mp_lobby_context_us;
extern void *mp_lobby_context_us;
extern void *mp_lobby_context_us;
extern void *mp_lobby_context_us;
extern void *mp_lobby_context_us;
extern void *mp_lobby_context_us;
extern void *mp_lobby_context_us;
extern void *mp_lobby_context_us;

/* localdecomp:start func_L39_006D49A8 */
/* NTSC-U has one default entry (0x63), replacing PAL's five fixed entries. */
void *memcpy(void *, const void *, unsigned int);
__asm__(".extern D_L39_0024D860, 16");
extern void *mp_lobby_context_us;
typedef struct {
    u8 pad0[0x18];
    s32 f18;
    char name[0x5C - 0x1C];
    s32 f5C;
    u8 f60;
    u8 pad61[3];
} ReceiveReply62;
typedef struct {
    u8 pad0[0xC];
    s32 fC;
    u8 pad10[8];
    s32 f18;
    ReceiveReply62 *f1C;
} ReceivePool63;
typedef struct {
    s32 (*cmp)(ReceiveReply62 *, ReceiveReply62 *);
    s32 count;
    ReceiveReply62 **arr;
} ReceivePage64;
typedef struct {
    u8 f0;
    u8 pad1[3];
    s32 f4;
    s32 f8;
    u8 padC;
    u8 fD;
    u8 padE[2];
    s32 f10;
    ReceivePage64 heap;
    ReceivePool63 *pool;
} ReceiveCityList;
typedef struct {
    u8 pad0[0x1D];
    u8 f1D;
    u8 pad1E[0x78 - 0x1E];
    ReceiveCityList *f78;
} ReceiveLobby66;
extern char mp_fallback_city_79_us[6] __attribute__((aligned(4), section(".data")));

/* Pushes an item onto the priority heap of the global queue: takes an item from the pool, sets its
 * value to 0x63 and copies a name, then sifts it up. Does nothing when a flag is set or the item
 * does not qualify. */
void mp_cities_receive_us(ReceiveReply62 *arg0) {
    ReceiveLobby66 *g = mp_lobby_context_us;
    ReceiveCityList *q = g->f78;
    ReceiveReply62 *item;
    ReceivePage64 *h;

    if (g->f1D != 0) {
        return;
    }
    if (arg0->f5C == 0 && (u32)(arg0->f18 - 0x28) < 0x3C) {
        ReceivePage64 *h1 = &q->heap;
        if (h1->count < q->f10) {
            {
                ReceivePool63 *pl = q->pool;
                ReceiveReply62 *aa = pl->f1C;
                ReceiveReply62 *it1;
                if (aa != 0) {
                    ReceiveReply62 *nx = *(ReceiveReply62 **)((u8 *)aa + pl->fC);
                    pl->f18--;
                    pl->f1C = nx;
                }
                it1 = aa;
                if (it1 != 0) {
                    *it1 = *arg0;
                    {
                        ReceivePage64 *ph = &q->heap;
                        s32 i = ph->count++;
                        s32 p;
                        ph->arr[i] = it1;
                        if (ph->cmp != 0) {
                            p = i / 2;
                            while (i > 0 && (u8)ph->cmp(ph->arr[p], ph->arr[i])) {
                                ReceiveReply62 *t = ph->arr[p];
                                ph->arr[p] = ph->arr[i];
                                ph->arr[i] = t;
                                i = p;
                            }
                        }
                    }
                }
            }
        }
    }
    if (arg0->f60 != 0) {
        h = &q->heap;
        if (h->count == 0 && q->f10 > 0) {
            {
                ReceivePool63 *pl = q->pool;
                ReceiveReply62 *aa = pl->f1C;
                if (aa != 0) {
                    ReceiveReply62 *nx = *(ReceiveReply62 **)((u8 *)aa + pl->fC);
                    pl->f18--;
                    pl->f1C = nx;
                }
                item = aa;
                if (item != 0) {
                    item->f18 = 0x63;
                    memcpy(item->name, mp_fallback_city_79_us, 6);
                    {
                        ReceivePage64 *ph = &q->heap;
                        s32 i = ph->count++;
                        s32 p;
                        ph->arr[i] = item;
                        if (ph->cmp != 0) {
                            p = i / 2;
                            while (i > 0 && (u8)ph->cmp(ph->arr[p], ph->arr[i])) {
                                ReceiveReply62 *t = ph->arr[p];
                                ph->arr[p] = ph->arr[i];
                                ph->arr[i] = t;
                                i = p;
                            }
                        }
                    }
                }
            }
        }
        q->fD = 1;
        q->f8 = q->f4;
        q->f0 = 0;
    }
}
/* localdecomp:end func_L39_006D49A8 */
