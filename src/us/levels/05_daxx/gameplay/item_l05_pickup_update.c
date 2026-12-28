#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/shared_vehicles_records.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L05_003DAF20 */


extern struct Hero hero_us;
extern u8 hero_position_us[];
extern u8 sound_stream_state_us[];
extern u8 progress_flags_us[];
extern u8 item_owned_1d_us[];
extern s32 hero_camera_mode_us[];
extern ItemL05PickupUpdateView D_L05_001DF934;
extern s32 D_001D545C_sda_003DAF20;
extern f32 D_001DF220_sda;
extern f32 D_001DF224_sda;
extern s32 D_001DF55C_sda;
__asm__(".extern D_001D545C_sda_003DAF20, 4");
__asm__(".extern D_001DF220_sda, 4");
__asm__(".extern D_001DF224_sda, 4");
__asm__(".extern D_001DF55C_sda, 4");
__asm__(".extern D_L05_001DF934, 16");

void moby_emit_smoke_puff_us(void *);
void moby_hero_scene_start_us(void *);
void hero_orbit_camera_update(void *);
void stream_voice_play_preloaded_us(void);
void item_give(s32);
void hero_teleport(void *, void *, s32, s32);
void camera_end_current(s32, s32);
void progress_flag_set(s32);
void autosave_request_us(s32, s32);
void moby_set_state(void *, s32, s32);
void moby_anim_blend_us(void *, s32, s32, s32);
void message_show(s32, s32, s32);
void checkpoint_save(void *, void *);
void moby_remove_us(void *);
void hero_anim_set(s32, s32, f32);
s32 moby_state_entered(void *);
s32 timer_tick_short_us(void *);
s32 help_show(s32, s32);
f32 angle_add_us(f32, f32);
f32 vec_distance_squared(void *, void *);
f32 dist2_xy(void *, void *);

/* Per-frame update for a moby that triggers a pickup or message: switches on its state, tests the
 * hero's distance, gives an item, shows help or a message, and removes the moby when done. */
void item_l05_pickup_update_us(void *m) {
    struct Moby *s = m;
    ItemScenePickupVars *p;
    struct SoundStreamState2 *c;
    struct Hero *g;
    s32 r;

    p = s->pvar;
    if (s->state == 0) {
        if (item_owned_1d_us[0] != 0) {
            if (progress_flags_us[s->mission + (D_001D545C_sda_003DAF20 << 4)] & 0x80) {
                moby_remove_us(s);
                return;
            }
            s->in_view = 0;
            s->mode_flags = s->mode_flags | 1;
            moby_set_state(s, 5, -1);
        } else {
            f32 t;
            *(vu0_q *)p = *(vu0_q *)&s->position;
            p->rotation_z = s->rotation.z;
            t = p->unk_08 + D_001DF220_sda;
            s->rotation.y = 1.5707964f;
            s->position.z = t;
            moby_set_state(s, 1, -1);
        }
    }

    switch (s->state) {
    case 1:
        moby_emit_smoke_puff_us(s);
        s->rotation.x = angle_add_us(s->rotation.x, D_001DF224_sda * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
        if (vec_distance_squared(&s->position, hero_position_us) < 9.0f) {
            moby_hero_scene_start_us(s);
        }
        break;
    case 2:
        c = sound_stream_state_us;
        if ((s16)c->unk_76 == 0) {
            if ((s16)c->unk_9E == 3 && c->unk_98 < 0x1B58) {
                if (moby_state_entered(s)) {
                    stream_voice_play_preloaded_us();
                }
            }
        }
        g = &hero_us;
        g->invulnerable_frames = 3;
        D_L05_001DF934.unk_04 = 1;
        hero_orbit_camera_update(s);
        s->position = g->pos;
        s->rotation = g->rot;
        if (g->anim_flags & 2) {
            hero_anim_set(0, 0, 30.0f);
        }
        if (s->prev_seq == 1) {
            moby_emit_smoke_puff_us(s);
            if (s->anim_flags & 2) {
                if (s->cur_seq != 0) {
                    moby_anim_blend_us(s, 0, 0, 0);
                }
                s->in_view = 0;
                s->mode_flags = s->mode_flags | 1;
                moby_set_state(s, 3, -1);
            }
        }
        break;
    case 3:
        if (timer_tick_short_us(&p->timer) != 0) {
            item_give(0x1D);
            {
                struct Hero *h = &hero_us;
                h->pending_item_1 = 0x1D;
                D_001DF55C_sda = 0;
                hero_teleport(&h->pos, &h->rot, 0, 0);
            }
            camera_end_current(0, 0);
            progress_flag_set(s->mission);
            p->timer = 0x3C;
            autosave_request_us(0, -1);
            moby_set_state(s, 4, -1);
        }
        break;
    case 4:
        if (moby_state_entered(s)) {
            message_show(0xD2B, 0x78, 0);
        }
        if (timer_tick_short_us(&p->timer)) {
            if (hero_camera_mode_us[0] == 0) {
                r = help_show(0x1053, 0xC2);
            } else {
                r = help_show(0x1054, 0xC3);
            }
            if (r) {
                moby_remove_us(s);
            }
        }
        break;
    case 5:
        if (dist2_xy(&s->position, hero_position_us) < 72.25f) {
            progress_flag_set(s->mission);
            checkpoint_save(hero_position_us, hero_position_us + 0x10);
            message_show(0x25A, 0x5A, 0);
            moby_remove_us(s);
        }
        break;
    }
}
/* localdecomp:end func_L05_003DAF20 */
