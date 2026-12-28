#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"
#include "pvars/marcadia.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L04_003E12F8 */

extern struct Hero hero_us;
__asm__(".extern D_001A4BE0, 16");
extern u8 hero_position_us[];
__asm__(".extern D_001A4C60, 16");
extern u8 sound_stream_state_us[];
__asm__(".extern D_001CCFD0, 16");
extern u8 item_owned_12_us[];
__asm__(".extern D_00142CB2, 16");
extern u8 *moby_array_base_marcadia_us;
__asm__(".extern D_L04_001DFE1C, 16");
extern u8 *moby_array_end_marcadia_us;
__asm__(".extern D_L04_001DFE20, 16");
extern u8 *const D_L04_001DFE20_003E12F8;
__asm__(".extern D_L04_001DFE20_003E12F8, 16");
extern s32 D_L04_001DF7DC;
__asm__(".extern D_L04_001DF7DC, 16");
extern s32 D_L04_001DFBB8;
__asm__(".extern D_L04_001DFBB8, 16");
extern f32 D_001DF158_sda;
__asm__(".extern D_001DF158_sda, 4");

extern void sparkle_burst_at_moby_us(void *);
extern void item_presentation_start_us(void *);
extern void hero_orbit_camera_update(void *);
extern f32 angle_add_us(f32, f32);
extern f32 dist2_xy(void *, void *);
extern s32 moby_state_entered(void *);
extern void moby_sounds_stop(void *, s32);
extern void stream_voice_play_preloaded_us(void);
extern void moby_remove_us(void *);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 timer_tick_short_us(void *);
extern void item_give(s32);
extern void message_show(s32, s32, s32);
extern void hero_teleport(void *, void *, s32, s32);
extern void camera_end_current(s32, s32);
extern void autosave_request_us(s32, s32);
extern void hero_anim_set(s32, s32, f32);


/* Per-frame update of a three-state moby: spins and sparkles in state 1, in state 2 takes over the
 * hero's position and unlocks matching mobies, in state 3 gives an item, shows a message, restores
 * those mobies and removes itself. */
void item_presentation_pickup_update_us(struct Moby *a0) {
    struct ItemPresentationVars *p = a0->pvar;
    struct Moby *q;
    struct MobyClass *t;
    u16 h;

    if (a0->state == 0) {
        if (item_owned_12_us[0] != 0) {
            moby_remove_us(a0);
            return;
        }
        a0->scale = a0->pclass->scale * D_001DF158_sda;
        p->position = a0->position;
        p->angle = a0->rotation.z;
        moby_set_state(a0, 1, -1);
    }

    switch (a0->state) {
    case 1:
        a0->rotation.z = angle_add_us(a0->rotation.z, DEG_TO_RAD(260.0f) * NTSC_FRAME_TIME);
        sparkle_burst_at_moby_us(a0);
        if (dist2_xy(hero_position_us, &a0->position) < 25.0f) {
            item_presentation_start_us(a0);
        }
        return;
    case 2: {
        struct Hero *w;
        struct MobyClass *t;
        if (moby_state_entered(a0) != 0) {
            q = moby_array_base_marcadia_us;
            while (q < moby_array_end_marcadia_us) {
                if (q != 0 && q->oclass == 0x16BD) {
                    q->collision = 0;
                    q->mode_flags = (q->mode_flags | 0x41) & 0xEFFF;
                    moby_sounds_stop(q, 1);
                }
                q++;
            }
        }
        t = sound_stream_state_us;
        if (((ItemPresentationPickupUpdateBusy *)t)->unk_76 == 0) {
            if (((ItemPresentationPickupUpdateBusy *)t)->unk_9E == 3 && *(s16 *)&t->sequences[20] < 0x1B58) {
                stream_voice_play_preloaded_us();
            }
        }
        w = &hero_us;
        D_L04_001DFBB8 = 1;
        w->invulnerable_frames = 3;
        hero_orbit_camera_update(a0);
        a0->position = w->pos;
        a0->rotation = w->rot;
        if (w->anim_flags & 2) {
            hero_anim_set(0, 0, 30.0f);
        }
        if (a0->prev_seq != 1) {
            return;
        }
        if ((a0->anim_flags & 2) == 0) {
            return;
        }
        if (a0->cur_seq != 0) {
            moby_anim_blend_us(a0, 0, 0, 0);
        }
        a0->in_view = 0;
        a0->mode_flags = a0->mode_flags | 1;
        moby_set_state(a0, 3, -1);
        return;
    }
    case 3: {
        vu0_v4 v;
        u8 *b;
        struct Moby *c;
        struct MobyClass *t;
        if (timer_tick_short_us(&p->timer) == 0) {
            return;
        }
        item_give(0x12);
        message_show(0xAEF, -1, 1);
        do { D_L04_001DF7DC = 0; } while (0);
        b = hero_position_us + 0x10;
        v = *(vu0_v4 *)b;
        v.z = angle_add_us(v.z, DEG_TO_RAD(180.0f));
        hero_teleport(b - 0x10, &v, 0, 0);
        camera_end_current(0, 0);
        autosave_request_us(0, -1);
        c = moby_array_base_marcadia_us;
        while (c < D_L04_001DFE20_003E12F8) {
            if (c != 0 && c->oclass == 0x16BD) {
                h = c->mode_flags & 0xFFBE;
                c->mode_flags = h;
                t = c->pclass;
                h = h | (t->mode_flags & 0x1000);
                c->mode_flags = h;
                c->collision = t->collision;
            }
            c++;
        }
        moby_remove_us(a0);
        return;
    }
    }
}
/* localdecomp:end func_L04_003E12F8 */
