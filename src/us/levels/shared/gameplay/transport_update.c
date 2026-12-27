#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "common.h"
#include "vu0.h"
#include "structs/pad.h"
#include "structs/shared_gameplay_records.h"
#include "structs/veldin_records.h"
#include "structs/sound.h"
#include "structs/gameplay_types.h"
#include "structs/cuboid.h"
/* localdecomp:start func_L03_00396818 */


extern void transport_l03_init(struct Moby *);
extern void moby_attachments_place(void *, void *);
extern u8 *cuboids_starship_phoenix_us;
extern u8 story_flag_08_us[], sound_slots_base_us[], hero_position_us[];
extern s32 message_slot0_owner_us[];
extern struct Pad *hero_pad_us;
extern s16 D_001A4DF2[];
extern u16 D_001A801C[], D_001A8538[];
extern s32 D_001A74A4[];
extern u8 item_owned_flags_us[] __attribute__((section(".sdata")));
extern u8 player_bolts_us[], story_flags_us[], story_flag_14_us[];
extern s32 moby_play_sound_us(s32, s32, void *);
extern void sound_stop_us(s32);
extern s32 point_in_cuboid_us(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void transport_fold_parts_us(struct Moby *, s32, s32);
extern void transport_spread_parts_us(struct Moby *, s32, s32);
extern s32 message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void hero_change_state_us(s32, s32);
extern s32 moby_state_entered(void *);
extern void camera_moby_collision_disable(s32);
extern void camera_moby_collision_restore(s32);
extern s32 timer_tick_us(void *);
extern void help_show(s32, s32);
extern f32 approach_eased_us(f32 *, void *, f32, f32, f32, f32);
extern s32 objectives_refresh_all_us(void);
extern void help_queue_add(s32, s32);
extern void transport_show_first_set(struct Moby *);
extern void transport_hide_second_set(struct Moby *);
extern void transport_set_at_far_end(struct Moby *);


/* Updates a transport that carries the hero between its start position and y = 325. The hero
   boards its cuboid and presses Triangle, the segmented parts at the departure end move, it
   travels, and the parts at the other end move. The cuboid follows it. */
void transport_update_us(struct Moby *a) {
    struct Transport2Vars *d;
    s32 i;
    transport_l03_init(a);
    d = a->pvar;
    moby_attachments_place(a, d);
    *(vu0_q *)&((Cuboid *)(cuboids_starship_phoenix_us + (d->cuboid << 7)))->position = *(vu0_q *)&a->position;
    switch (a->state) {
    case 1:
        if (story_flag_08_us[0]) {
            { s32 h = d->sound_slot; struct SoundSlot *p;
            if (h == -1 || ((p = (struct SoundSlot *)(sound_slots_base_us + (h << 7))), (p->owner != a || p->state == 0)))
                d->sound_slot = moby_play_sound_us(1, 4, a); }
            moby_set_state(a, 2, -1);
        }
        break;
    case 2:
        transport_fold_parts_us(a, 0, 3);
        break;
    case 3:
        if (point_in_cuboid_us(hero_position_us, d->cuboid, 0)) moby_set_state(a, 4, -1);
        break;
    case 4:
        if (!point_in_cuboid_us(hero_position_us, d->cuboid, 0)) {
            moby_set_state(a, 3, -1);
            break;
        }
        message_slot_show(0, 11, 0xA26, 1, 0, 0, 0);
        if (message_slot0_owner_us[0] == 11 && (hero_pad_us->pressed & 0x10)) {
            ((struct VeldinEventsHeroPosition *)hero_position_us)->unk_2844 = 1;
            hero_change_state_us(0x74, 1);
            { s32 h = d->sound_slot; struct SoundSlot *p;
            if (h == -1 || ((p = (struct SoundSlot *)(sound_slots_base_us + (h << 7))), (p->owner != a || p->state == 0)))
                d->sound_slot = moby_play_sound_us(1, 4, a); }
            moby_set_state(a, 5, -1);
        }
        break;
    case 5:
        transport_spread_parts_us(a, 0, 6);
        break;
    case 6:
        if (moby_state_entered(a)) {
            camera_moby_collision_disable(0);
            d->timer = 150;
        }
        D_001A4DF2[0] = 4;
        if (timer_tick_us(&d->timer) && !D_001A801C[0]) help_show(0xB88, 0x2B);
        approach_eased_us(&a->position.y, d->unk_4DC, 325.0f, 0.00222222228f, 0.00222222228f, 0.266666681f);
        if (a->position.y == 325.0f) {
            { s32 h = d->sound_slot; struct SoundSlot *p;
            if (h != -1 && ((p = (struct SoundSlot *)(sound_slots_base_us + (h << 7))), (p->owner == a && p->state))) sound_stop_us(h); }
            d->sound_slot = -1;
            d->sound_slot = moby_play_sound_us(1, 4, a);
            camera_moby_collision_restore(0);
            moby_set_state(a, 7, -1);
        }
        break;
    case 7:
        transport_fold_parts_us(a, 1, 9);
        break;
    case 9:
        if (point_in_cuboid_us(hero_position_us, d->cuboid, 0)) moby_set_state(a, 10, -1);
        break;
    case 10: {
        s32 on = 1;
        message_slot_show(0, 11, 0xA27, on, 0, 0, 0);
        if (message_slot0_owner_us[0] == 11 && (hero_pad_us->pressed & 0x10)) {
            D_001A74A4[0] = on;
            hero_change_state_us(0x74, 1);
            { s32 h = d->sound_slot; struct SoundSlot *p;
            if (h == -1 || ((p = (struct SoundSlot *)(sound_slots_base_us + (h << 7))), (p->owner != a || p->state == 0)))
                d->sound_slot = moby_play_sound_us(1, 4, a); }
            moby_set_state(a, 11, -1);
        } else if (!point_in_cuboid_us(hero_position_us, d->cuboid, 0)) {
            moby_set_state(a, 9, -1);
        }
        break;
    }
    case 11:
        transport_spread_parts_us(a, 1, 12);
        break;
    case 12:
        if (moby_state_entered(a)) camera_moby_collision_disable(0);
        if (item_owned_flags_us[4] && !D_001A8538[0]) help_show(0xCF1, 0x98);
        D_001A4DF2[0] = 4;
        approach_eased_us(&a->position.y, d->unk_4DC, d->start_y, 0.00222222228f, 0.00222222228f, 0.266666681f);
        if (a->position.y == d->start_y) {
            struct PlayerBolt *gs = player_bolts_us;
            for (i = 1; i < 5; i++) {
                if ((u32)i < 8 && ((story_flags_us[0x3E] >> i) & 1)
                    && ((u32)i >= 8 || (((story_flags_us[0x75] >> i) ^ 1) & 1))
                    && gs->unk_40 < i) {
                    if ((u32)i < 8) story_flags_us[0x75] |= 1 << i;
                    objectives_refresh_all_us();
                    help_show(0xC9A, 0x5D);
                    switch (i) {
                    case 2: help_queue_add(0x15FA, 0x131); break;
                    case 3: help_queue_add(0x15FB, 0x132); break;
                    }
                }
            }
            { s32 h = d->sound_slot; struct SoundSlot *p;
            if (h != -1 && ((p = (struct SoundSlot *)(sound_slots_base_us + (h << 7))), (p->owner == a && p->state))) sound_stop_us(h); }
            d->sound_slot = -1;
            d->sound_slot = moby_play_sound_us(1, 4, a);
            moby_set_state(a, 2, -1);
            camera_moby_collision_restore(0);
        }
        break;
    case 13:
        if (story_flag_14_us[0]) {
            transport_show_first_set(a);
            transport_hide_second_set(a);
            transport_set_at_far_end(a);
            moby_set_state(a, 9, -1);
        }
        break;
    }
}
/* localdecomp:end func_L03_00396818 */
