#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* declared by functions of L39_0063EE68.c, which this file was cut from */
extern s32 hero_moby_is_wrench_mp(void *, void *);
extern void clear_moby_transform_history(void *);
extern void moby_remove(void *);

/* localdecomp:start func_L39_00644448 */
typedef struct {
    u8 pad0[0x20];
    u8 type20;
} RemovedItemMoby;

typedef struct {
    u8 pad0[0x450];
    RemovedItemMoby *obj;
    void *obj2;
    u8 b8;
    u8 pad459[0xB];
    s32 x14;
    u8 pad468[2];
    u8 b1A;
    u8 pad46B[9];
    s32 x24;
    s32 x28;
} HeroItemSlotRemoveView;

extern s32 hero_moby_is_wrench_mp(void *, void *);
extern void clear_moby_transform_history(void *);
extern void moby_remove(void *);
extern void vec4_set_ones(void *);

/* Empties one of the hero's item slots: marks it leaving, calls the item moby's update once,
   clears the slot and deletes its mobys (the second moby of slot 3 is kept). The last argument
   is stored at the slot's +0x464, probably a time. */
void hero_item_slot_remove_mp(u8 *ratchet, s32 slot_index, s32 remove_time) {
    s32 previous_item;
    s32 item_id;

    ((HeroItemSlotRemoveView *)(ratchet + slot_index * 0x50))->x14 = remove_time;
    previous_item = ((HeroItemSlotRemoveView *)(ratchet + slot_index * 0x50))->x28;
    if (((HeroItemSlotRemoveView *)(ratchet + slot_index * 0x50))->x24 != 3) {
        RemovedItemMoby *obj = ((HeroItemSlotRemoveView *)(ratchet + slot_index * 0x50))->obj;
        ((HeroItemSlotRemoveView *)(ratchet + slot_index * 0x50))->x24 = 3;
        if (obj != 0) {
            if (obj->type20 != 0xFE) {
                if (obj->type20 != 0xFD) {
                    void (*update)(RemovedItemMoby *) = *(void (**)(RemovedItemMoby *))((u8 *)obj + 0x64);
                    if (update != 0) {
                        update(obj);
                    }
                }
            }
        }
    }
    ((HeroItemSlotRemoveView *)(ratchet + slot_index * 0x50))->x24 = 0;
    ((HeroItemSlotRemoveView *)(ratchet + slot_index * 0x50))->x28 = 0;
    ((HeroItemSlotRemoveView *)(ratchet + slot_index * 0x50))->b8 = 0;
    if (ratchet[0x1A14] != 0) {
        if (slot_index == 0) {
            *(s16 *)(ratchet + 0x1DAC) = 0;
        }
    }
    if (((HeroItemSlotRemoveView *)(ratchet + slot_index * 0x50))->obj != 0) {
        if (hero_moby_is_wrench_mp(ratchet, ((HeroItemSlotRemoveView *)(ratchet + slot_index * 0x50))->obj) != 0) {
            ((HeroItemSlotRemoveView *)(ratchet + slot_index * 0x50))->b1A = 0;
            clear_moby_transform_history(ratchet + 0x1780);
        }
        moby_remove(((HeroItemSlotRemoveView *)(ratchet + slot_index * 0x50))->obj);
        ((HeroItemSlotRemoveView *)(ratchet + slot_index * 0x50))->obj = 0;
    }
    if (((HeroItemSlotRemoveView *)(ratchet + slot_index * 0x50))->obj2 != 0) {
        if (slot_index != 3) {
            moby_remove(((HeroItemSlotRemoveView *)(ratchet + slot_index * 0x50))->obj2);
            ((HeroItemSlotRemoveView *)(ratchet + slot_index * 0x50))->obj2 = 0;
        }
    }
    if (slot_index == 0) {
        s32 hit;
        item_id = previous_item;
        if (item_id == -1) {
            s32 t = -1;
            if (((HeroItemSlotRemoveView *)ratchet)->x24 == 2) {
                t = ((HeroItemSlotRemoveView *)ratchet)->x28;
            }
            item_id = t;
        }
        if (item_id == 6 || item_id == 0xC) {
            hit = 1;
        } else {
            hit = 0;
        }
        if (hit) {
            vec4_set_ones(ratchet + 0xF10);
            return;
        }
    }
    if (slot_index == 1) {
        vec4_set_ones(ratchet + 0xA40);
        vec4_set_ones(ratchet + 0xAF0);
    }
}
/* localdecomp:end func_L39_00644448 */
