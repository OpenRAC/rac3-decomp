#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "common.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"
#include "structs/stream.h"
/* localdecomp:start func_L04_003F3410 */


extern struct Hero hero_us;
extern u8 hero_position_us[];
extern u8 item_owned_flags_us[];
extern u8 progress_flags_us[][16];
extern s32 level_current_us;
extern StreamState sound_stream_state_us;
__asm__(".extern D_L04_001DFBB4, 16");
extern ItemPickupSceneFlags D_L04_001DFBB4;
extern s32 D_L04_001DF7DC;
extern void moby_set_class(void *, s32);
extern s32 moby_class_change(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_is_triggered(void *);
extern void progress_flag_set(s32);
extern void moby_remove_us(void *);
extern f32 angle_add_us(f32, f32);
extern u8 item_pickup_hero_in_range(u8 *);
extern void item_pickup_start_us(u8 *);
extern void stream_voice_play_preloaded_us(void);
extern void item_pickup_camera_update(u8 *);
extern void hero_anim_set(s32, s32, f32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern s32 timer_tick_short_us(void *);
extern void hero_item_grant(s32);
extern void objectives_refresh_all_us(void);
extern void message_show_from_table_us(s32, s32);
extern void hero_teleport(void *, void *, s32, s32);
extern void camera_end_current(s32, s32);
extern void autosave_request_us(s32, s32);

/* Update for a collectible that gives an item, chosen by class (0x1F4B to 0x1F4F). It hovers
   until the hero reaches it, plays a short pickup scene, then grants the item and shows its
   message. Removes itself if the item is already owned. */
void item_pickup_update_us(struct Moby *m) {
    ItemPickupUpdateItemPickupVars *v = m->pvar;
    s32 cls;
    struct Hero *h;

    if (m->state == 0) {
        switch (m->oclass) {
        case 0x1F4B:
            v->item = 0x21;
            break;
        case 0x1F4C:
            v->item = 0x1F;
            break;
        case 0x1F4D:
            v->item = 0x22;
            break;
        case 0x1F4E:
            v->item = 0x20;
            break;
        case 0x1F4F:
            v->item = 0x23;
            break;
        default:
            v->item = 0xFF;
            break;
        }
        if (v->item == 0xFF || *(item_owned_flags_us + v->item) != 0) {
            moby_remove_us(m);
            return;
        }
        cls = m->oclass;
        if (cls != 0x1F4B) {
            moby_set_class(m, 0x1F4B);
            moby_class_change(m, cls, 0x1F4B);
            m->mode_flags &= ~0x40;
            m->anim_speed = 1.0f;
        }
        v->pos = *(vu0_q *)&m->position;
        v->unk_10 = ((f32 *)&*(vu0_q *)&m->rotation)[2];
        ((f32 *)&*(vu0_q *)&m->rotation)[1] = -1.5707964f;
        ((f32 *)&*(vu0_q *)&m->position)[2] += 1.0f;
        m->scale = ((struct MobyClass *)*(u8 **)&m->pclass)->scale * 3.0f;
        if (v->unk_1F != 0) {
            m->in_view = 0;
            m->mode_flags |= 1;
            moby_set_state(m, 1, -1);
        } else {
            moby_set_state(m, 2, -1);
        }
    }
    switch (m->state) {
    case 1:
        if (moby_is_triggered(m) == 0) {
            if (m->mission == 0xFF) {
                return;
            }
            if (!(progress_flags_us[level_current_us][m->mission] & 0x80)) {
                return;
            }
        }
        if (m->mission != 0xFF) {
            progress_flag_set(m->mission);
        }
        m->in_view = 1;
        m->mode_flags &= ~1;
        moby_set_state(m, 2, -1);
        break;
    case 2:
        if (item_owned_flags_us[v->item] != 0) {
            moby_remove_us(m);
            return;
        }
        ((f32 *)&*(vu0_q *)&m->rotation)[0] = angle_add_us(((f32 *)&*(vu0_q *)&m->rotation)[0], DEG_TO_RAD(240.0f) * NTSC_FRAME_TIME);
        if (item_pickup_hero_in_range((u8 *)m)) {
            item_pickup_start_us((u8 *)m);
        }
        break;
    case 3:
        if (sound_stream_state_us.channels[1].state == 0 && sound_stream_state_us.channels[2].state == 3 && sound_stream_state_us.channels[2].track < 7000) {
            stream_voice_play_preloaded_us();
        }
        h = &hero_us;
        h->invulnerable_frames = 3;
        D_L04_001DFBB4.unk_04 = 1;
        item_pickup_camera_update((u8 *)m);
        *(vu0_q *)&m->position = *(vu0_q *)&h->pos;
        *(vu0_q *)&m->rotation = *(vu0_q *)&h->rot;
        if (h->anim_flags & 2) {
            hero_anim_set(0, 0, 30.0f);
        }
        if (m->prev_seq != 1) {
            return;
        }
        if (!(m->anim_flags & 2)) {
            return;
        }
        if (m->cur_seq != 0) {
            moby_anim_blend_us(m, 0, 0, 0);
        }
        m->in_view = 0;
        m->mode_flags |= 1;
        moby_set_state(m, 4, -1);
        break;
    case 4:
        if (timer_tick_short_us(&v->timer) == 0) {
            return;
        }
        if (v->item != 0xFF) {
            hero_item_grant(v->item);
            objectives_refresh_all_us();
            message_show_from_table_us(v->item, 0);
        }
        D_L04_001DF7DC = 0;
        hero_teleport(hero_position_us, hero_position_us + 0x10, 0, 0);
        camera_end_current(0, 0);
        autosave_request_us(0, -1);
        moby_remove_us(m);
        break;
    }
}
/* localdecomp:end func_L04_003F3410 */
