#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/mp_hero.h"
#include "structs/moby.h"

/* declared by functions of L39_0063EE68.c, which this file was cut from */
extern s32 hero_moby_is_wrench_mp(void *, void *);
extern void clear_moby_transform_history(void *);
extern void moby_remove(void *);

/* localdecomp:start func_L39_00644448 */

typedef struct {
    u8 pad0[0x450];
    struct Moby *obj;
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

extern void vec4_set_ones(void *);

/* Empties one of the hero's item slots: marks it leaving, calls the item moby's update once,
   clears the slot and deletes its mobys (the second moby of slot 3 is kept). The last argument
   is stored at the slot's +0x464, probably a time. */
void hero_item_slot_remove_mp(struct MpHero *ratchet, s32 slot_index, s32 remove_time) {
    s32 previous_item;
    s32 item_id;

    ((HeroItemSlotRemoveView *)((u8 *)ratchet + slot_index * 0x50))->x14 = remove_time;
    previous_item = ((HeroItemSlotRemoveView *)((u8 *)ratchet + slot_index * 0x50))->x28;
    if (((HeroItemSlotRemoveView *)((u8 *)ratchet + slot_index * 0x50))->x24 != 3) {
        struct Moby *obj = ((HeroItemSlotRemoveView *)((u8 *)ratchet + slot_index * 0x50))->obj;
        ((HeroItemSlotRemoveView *)((u8 *)ratchet + slot_index * 0x50))->x24 = 3;
        if (obj != 0) {
            if (obj->state != 0xFE) {
                if (obj->state != 0xFD) {
                    void (*update)(struct Moby *) = *(void (**)(struct Moby *))(&obj->update);
                    if (update != 0) {
                        update(obj);
                    }
                }
            }
        }
    }
    ((HeroItemSlotRemoveView *)((u8 *)ratchet + slot_index * 0x50))->x24 = 0;
    ((HeroItemSlotRemoveView *)((u8 *)ratchet + slot_index * 0x50))->x28 = 0;
    ((HeroItemSlotRemoveView *)((u8 *)ratchet + slot_index * 0x50))->b8 = 0;
    if (ratchet->is_local != 0) {
        if (slot_index == 0) {
            ratchet->unk_1DAC = 0;
        }
    }
    if (((HeroItemSlotRemoveView *)((u8 *)ratchet + slot_index * 0x50))->obj != 0) {
        if (hero_moby_is_wrench_mp(ratchet, ((HeroItemSlotRemoveView *)((u8 *)ratchet + slot_index * 0x50))->obj) != 0) {
            ((HeroItemSlotRemoveView *)((u8 *)ratchet + slot_index * 0x50))->b1A = 0;
            clear_moby_transform_history(ratchet->item_trail);
        }
        moby_remove(((HeroItemSlotRemoveView *)((u8 *)ratchet + slot_index * 0x50))->obj);
        ((HeroItemSlotRemoveView *)((u8 *)ratchet + slot_index * 0x50))->obj = 0;
    }
    if (((HeroItemSlotRemoveView *)((u8 *)ratchet + slot_index * 0x50))->obj2 != 0) {
        if (slot_index != 3) {
            moby_remove(((HeroItemSlotRemoveView *)((u8 *)ratchet + slot_index * 0x50))->obj2);
            ((HeroItemSlotRemoveView *)((u8 *)ratchet + slot_index * 0x50))->obj2 = 0;
        }
    }
    if (slot_index == 0) {
        s32 hit;
        item_id = previous_item;
        if (item_id == -1) {
            s32 t = -1;
            if (ratchet->unk_474 == 2) {
                t = ratchet->item_in_hand;
            }
            item_id = t;
        }
        if (item_id == 6 || item_id == 0xC) {
            hit = 1;
        } else {
            hit = 0;
        }
        if (hit) {
            vec4_set_ones(ratchet->unk_F10);
            return;
        }
    }
    if (slot_index == 1) {
        vec4_set_ones(ratchet->unk_A40);
        vec4_set_ones(ratchet->unk_AF0);
    }
}
/* localdecomp:end func_L39_00644448 */
