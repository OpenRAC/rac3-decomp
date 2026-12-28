#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_10.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/shared_vehicles_records.h"
#include "vu0.h"
#include "structs/moby_types.h"
#include "structs/moby.h"

extern void moby_anim_blend_us(u8 *, s32, s32, s32);

/* localdecomp:start func_L10_003B7CE0 */
extern struct Hero hero_us;
extern u8 hero_position_us[];
extern u8 sound_stream_state_us[];
extern u8 wrench_pickup_long_range_us[];
extern MobyKnockbackStartView D_L10_001DF0B4;
extern f32 pickup_l10_scale_us;
extern s32 D_L10_001DECDC;
__asm__(".extern D_L10_001DE7B0, 4");
__asm__(".extern D_L10_001DF0B4, 16");

void sparkle_burst_at_moby_us(void *);
void moby_hero_scene_start_us(void *);
void hero_orbit_camera_update(void *);
s32 stream_voice_play_preloaded_us(void);
void item_give(s32);
void hero_teleport(void *, void *, s32, s32);
void camera_end_current(s32, s32);
s32 autosave_request_us(s32, s32);
void moby_set_state(void *, s32, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0xF0];
    /* 0xF0 */ vu0_q unk_F0;
} ItemL10PickupUpdateData;


void message_show(s32, s32, s32);
void moby_remove_us(void *);
void hero_anim_set(s32, s32, f32);
s32 moby_state_entered(void *);
s32 timer_tick_short_us(void *);
s32 help_show(s32, s32);
f32 angle_add_us(f32, f32);
f32 dist2_xy(void *, void *);

/* Moby state machine: removes itself if a global is set, else tracks the hero, then waits for
 * contact, copies the hero's position, gives items, shows a message and help text and finally
 * removes itself. */
void item_l10_pickup_update_us(void *m) {
    struct Moby *s = m;
    PickupL10Vars *p;
    struct SoundStreamState2 *c;
    struct Hero *g;

    p = *(PickupL10Vars **)&s->pvar;
    if (s->state == 0) {
        if (wrench_pickup_long_range_us[0] != 0) {
            moby_remove_us(s);
            return;
        }
        s->scale = ((PickupL10MobyUnk24 *)*(u8 **)&s->pclass)->unk_24 * pickup_l10_scale_us;
        *(vu0_q *)p = *(vu0_q *)&s->position;
        p->rotation_z = s->rotation.z;
        moby_set_state(s, 1, -1);
    }

    switch (s->state) {
    case 1:
        s->rotation.z = angle_add_us(s->rotation.z, DEG_TO_RAD(260.0f) * NTSC_FRAME_TIME);
        sparkle_burst_at_moby_us(s);
        if (dist2_xy(hero_position_us, &s->position) < 25.0f) {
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
        D_L10_001DF0B4.unk_04 = 1;
        hero_orbit_camera_update(s);
        s->position = g->pos;
        ((ItemL10PickupUpdateData *)s)->unk_F0 = *(vu0_q *)&g->rot;
        if (g->anim_flags & 2) {
            hero_anim_set(0, 0, 30.0f);
        }
        if (s->prev_seq == 1 && (s->anim_flags & 2)) {
            if (s->cur_seq != 0) {
                moby_anim_blend_us((u8 *)s, 0, 0, 0);
            }
            s->in_view = 0;
            s->mode_flags = s->mode_flags | 1;
            moby_set_state(s, 5, -1);
        }
        break;
    case 5:
        if (timer_tick_short_us(&p->timer) != 0) {
            item_give(0x1A);
            item_give(7);
            D_L10_001DECDC = 0;
            hero_teleport(hero_position_us, hero_position_us + 0x10, 0, 0);
            camera_end_current(0, 0);
            autosave_request_us(0, -1);
            p->timer = 0x3c;
            moby_set_state(s, 4, -1);
        }
        break;
    case 4:
        if (moby_state_entered(s)) {
            message_show(0x1B82, 0x78, 0);
        }
        if (timer_tick_short_us(&p->timer) != 0 && help_show(0x1426, 0x114) != 0) {
            moby_remove_us(s);
        }
        break;
    }
}
/* localdecomp:end func_L10_003B7CE0 */
