#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L40_00422850 */


extern void moby_set_state(void *, s32, s32);
extern void moby_sounds_stop_mp(void *, s32);
extern s32 guber_find_player(s32);
extern void guber_event_read(s32 *, void *, s32);
extern s32 moby_has_attachment(void *);
extern s32 moby_is_class_1f1e(void *);
extern s32 moby_is_class_1af2(void *);
extern s32 moby_is_class_1b0b(void *);
extern void moby_remove_attached(void *);
extern void moby_revive_to_idle(void *, s32, s32);
extern void moby_spawn_attached_child(void *);
extern void pickup_give_to_player_us(void *, s32);
extern void pickup_collect_effects_us(void *, s32, s32);
extern void ambient_sound_start(s32, s32, void *, s32);
extern s32 net_time_us[];

/* from rac4-decomp's func_L41_00411D70 */
/* Handles a received network message for an object by its low 4 bits: type 0 and 1 set state 4 or 6
 * and read the payload, type 2 calls `moby_revive_to_idle` and `ambient_sound_start`. */
void pickup_event_handler_us(struct Moby *obj, s32 *msg) {
    u8 b;
    s32 w;
    PickupEventVars *s2;
    u32 type;
    s32 r;
    type = *msg & 0xF;
    s2 = obj->pvar;
    switch (type) {
    case 0:
        if ((u32)(obj->state - 1) < 2) {
            u16 v;
            s2->unk_30 = 0;
            v = obj->mode_flags & 0xEFFF;
            obj->mode_flags = v;
            if (obj->state == 1) {
                pickup_collect_effects_us(obj, 0, 0);
            } else {
                obj->collision = 0;
                obj->mode_flags = v | 0x41;
                moby_sounds_stop_mp(obj, 1);
                moby_set_state(obj, 4, -1);
            }
            if (moby_is_class_1f1e(obj) != 0) {
                guber_event_read(msg, &b, 1);
                s2->item_byte = b;
            }
            if (moby_has_attachment(obj) != 0 || moby_is_class_1b0b(obj) != 0 || moby_is_class_1f1e(obj) != 0) {
                moby_spawn_attached_child(obj);
            }
        }
        break;
    case 1:
        guber_event_read(msg, &w, 4);
        r = guber_find_player(w);
        if ((u32)(obj->state - 4) < 2) {
            pickup_give_to_player_us(obj, r);
        }
        obj->collision = 0;
        obj->mode_flags = (obj->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop_mp(obj, 1);
        moby_remove_attached(obj);
        s2->unk_74 = net_time_us[0];
        moby_set_state(obj, 6, -1);
        break;
    case 2:
        moby_revive_to_idle(obj, -1, 0);
        ambient_sound_start(0x15, 0, obj, 0);
        if (moby_is_class_1af2(obj) != 0) {
            moby_spawn_attached_child(obj);
        }
        break;
    }
}
/* localdecomp:end func_L40_00422850 */
