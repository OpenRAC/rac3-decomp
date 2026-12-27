#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/shared_gameplay_records.h"

#include "vu0.h"
#include "structs/moby.h"
#include "structs/hero_types.h"
#include "structs/stream.h"
#include "structs/globals_system.h"

/* localdecomp:start func_L19_003D73A8 */
extern struct Hero hero_us;
extern StreamState sound_stream_state_us;
extern u8 gadget_pickup_item_owned_us[];
extern u8 gadget_pickup_item_new_us[];
extern GadgetPickupUpdateView D_L19_001DF434_003D73A8;
__asm__(".extern D_L19_001DF434_003D73A8, 16");
extern s32 D_L19_001DF05C_003D73A8;

extern void moby_remove_us(void *);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_is_triggered(void *);
extern void gadget_pickup_start_us(u8 *);
extern s32 moby_state_entered(void *);
extern s32 stream_voice_play_preloaded_us(void);
extern void hero_orbit_camera_update(void *);
extern void hero_anim_set(s32, s32, f32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void message_show(s32, s32, s32);
extern s32 timer_tick_short_us(void *);
extern void objectives_refresh_all_us(void);
extern void quick_select_add(s32);
extern void hero_teleport(void *, void *, s32, s32);
extern void camera_end_current(s32, s32);
extern s32 autosave_request_us(s32, s32);

/* Steps a pickup moby: removes itself if a global flag is already set, waits for the hero in state
 * 2, then in state 3 sets the flags, adds a quick-select entry (0x23), shows a message and removes
 * itself. */
void gadget_pickup_update_us(void *m) {
    struct Moby *s = m;
    GadgetPickupVarsUs *p;
    struct StreamState *c;
    struct Hero *g;

    p = s->pvar;
    if (s->state == 0) {
        if (gadget_pickup_item_owned_us[0] != 0) {
            moby_remove_us(s);
            return;
        }
        *(vu0_q *)p = *(vu0_q *)&s->position;
        p->rotation_z = s->rotation.z;
        s->in_view = 0;
        s->mode_flags = s->mode_flags | 1;
        moby_set_state(s, 1, -1);
    }

    switch (s->state) {
    case 1:
        if (moby_is_triggered(s)) {
            gadget_pickup_start_us((u8 *)s);
        }
        break;
    case 2:
        c = (struct StreamState *)&sound_stream_state_us;
        if (c->unk_76 == 0) {
            if (c->unk_9E == 3 && c->sound_id < 0x1B58) {
                if (moby_state_entered(s)) {
                    stream_voice_play_preloaded_us();
                }
            }
        }
        g = &hero_us;
        g->invulnerable_frames = 3;
        D_L19_001DF434_003D73A8.unk_04 = 1;
        hero_orbit_camera_update(s);
        s->position = g->pos;
        s->rotation = g->rot;
        if (g->anim_flags & 2) {
            hero_anim_set(0, 0, 30.0f);
        }
        if (s->prev_seq == 1 && (s->anim_flags & 2)) {
            if (s->cur_seq != 0) {
                moby_anim_blend_us(s, 0, 0, 0);
            }
            s->in_view = 0;
            s->mode_flags = s->mode_flags | 1;
            moby_set_state(s, 3, -1);
        }
        break;
    case 4:
        if (moby_state_entered(s)) {
            message_show(0xAF5, 0x78, 0);
        }
        moby_remove_us(s);
        break;
    case 3:
        if (timer_tick_short_us(&p->unk_14) != 0) {
            struct Hero *h;
            gadget_pickup_item_owned_us[0] = 1;
            gadget_pickup_item_new_us[0] = 1;
            objectives_refresh_all_us();
            quick_select_add(0x23);
            h = &hero_us;
            h->pending_item_0 = 0x23;
            D_L19_001DF05C_003D73A8 = 0;
            hero_teleport(&h->pos, &h->rot, 0, 0);
            camera_end_current(0, 0);
            autosave_request_us(0, -1);
            moby_set_state(s, 4, -1);
        }
        break;
    }
}
/* localdecomp:end func_L19_003D73A8 */
