#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_17.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/shared_vehicles_records.h"

#include "vu0.h"
#include "structs/gameplay_types.h"
extern void moby_set_state(u8 *, s32, s32);

/* localdecomp:start func_L17_003BD2C0 */

typedef struct NanopakPickupVars {
    u8 pad0[0x8];
    f32 unk_08;
    u8 pad1[0x4];
    f32 unk_10;
    s16 unk_14;
} NanopakPickupVars;

typedef struct NanopakPickupMoby {
    u8 pad0[0x18];
    f32 unk_18;
    u8 pad1[0x4];
    u8 state;
    u8 pad2[0x3];
    struct { u8 pad[0x24]; f32 f24; } *f24;
    u8 pad3[0x4];
    f32 scale;
    u8 pad4[0x1];
    u8 in_view;
    u8 pad5[0x2];
    u16 mode_flags;
    u8 pad6[0xC];
    u8 prev_seq;
    u8 cur_seq;
    u8 pad7[0x1C];
    u8 anim_flags;
    u8 pad8[0x7];
    NanopakPickupVars *pvar;
    u8 pad9[0x84];
    f32 angle;
    f32 unk_F4;
    f32 unk_F8;
} NanopakPickupMoby;

extern struct Hero hero_us;
extern u8 hero_position_us[];
extern u8 sound_stream_state_us[];
extern u8 hero_has_nanopak_us[];
extern u8 nanopak_is_new_us[];
extern NanopakPickupUpdateView D_L17_001DEDB4_003BD2C0;
extern f32 nanopak_pickup_scale_us;
extern f32 nanopak_pickup_hover_height_us;
extern f32 nanopak_pickup_spin_degrees_us;
extern s32 D_L17_001DE9DC_003BD2C0;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} NanopakPickupUpdate2Data;

__asm__(".extern D_L17_001DE6AC, 4");
__asm__(".extern D_L17_001DE6B0, 4");
__asm__(".extern D_L17_001DE6B4, 4");
__asm__(".extern D_L17_001DE9DC_003BD2C0, 4");
__asm__(".extern D_L17_001DEDB4_003BD2C0, 16");

void moby_emit_smoke_puff_us(void *);
void moby_hero_scene_start_us(void *);
void hero_orbit_camera_update(void *);
void stream_voice_play_preloaded_us(void);
void hero_teleport(void *, void *, s32, s32);
void camera_end_current(s32, s32);
s32 autosave_request_us(s32, s32);
s32 objectives_refresh_all_us(void);
void moby_set_state(u8 *, s32, s32);
void moby_anim_blend_us(void *, s32, s32, s32);
void message_show(s32, s32, s32);
void moby_remove_us(void *);
void hero_anim_set(s32, s32, f32);
s32 moby_state_entered(void *);
s32 timer_tick_short_us(void *);
s32 help_show(s32, s32);
f32 angle_add_us(f32, f32);
f32 vec_distance_squared(void *, void *);

/* Steps a pickup moby's state machine: removes itself if a global flag is set, spins in state 1 and
 * reacts to the hero's closeness, and in state 2 follows the hero's position and runs help or
 * message display. */
void nanopak_pickup_update_us(void *m) {
    NanopakPickupMoby *s = m;
    NanopakPickupVars *p;
    struct SoundStreamState2 *c;
    struct Hero *g;

    p = s->pvar;
    if (s->state == 0) {
        if (hero_has_nanopak_us[0] != 0) {
            moby_remove_us(s);
            return;
        } else {
            f32 t;
            *(vu0_q *)p = ((NanopakPickupUpdate2Data *)s)->unk_10;
            p->unk_10 = s->unk_F8;
            s->scale = s->f24->f24 * nanopak_pickup_scale_us;
            t = p->unk_08 + nanopak_pickup_hover_height_us;
            s->unk_F4 = 1.5707964f;
            s->unk_18 = t;
            moby_set_state((u8 *)s, 1, -1);
        }
    }

    switch (s->state) {
    case 1:
        moby_emit_smoke_puff_us(s);
        s->angle = angle_add_us(s->angle, nanopak_pickup_spin_degrees_us * 0.017453292f * 0.016666668f);
        if (vec_distance_squared((u8 *)s + 0x10, hero_position_us) < 9.0f) {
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
        D_L17_001DEDB4_003BD2C0.unk_04 = 1;
        hero_orbit_camera_update(s);
        ((NanopakPickupUpdate2Data *)s)->unk_10 = *(vu0_q *)&g->pos;
        *(vu0_q *)&s->angle = *(vu0_q *)&g->rot;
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
                moby_set_state((u8 *)s, 3, -1);
            }
        }
        break;
    case 3:
        if (timer_tick_short_us((u8 *)p + 0x14) != 0) {
            message_show(0xAF7, -1, 0);
            hero_has_nanopak_us[0] = 1;
            nanopak_is_new_us[0] = 1;
            objectives_refresh_all_us();
            s->in_view = 0;
            s->mode_flags = s->mode_flags | 1;
            D_L17_001DE9DC_003BD2C0 = 0;
            hero_teleport(hero_position_us, hero_position_us + 0x10, 0, 0);
            camera_end_current(0, 0);
            autosave_request_us(0, -1);
            p->unk_14 = 0x3c;
            moby_set_state((u8 *)s, 4, -1);
        }
        break;
    case 4:
        if (moby_state_entered(s)) {
            message_show(0xAF7, 0x78, 0);
        }
        if (timer_tick_short_us((u8 *)p + 0x14)) {
            if (help_show(0x1627, 0x138)) {
                moby_remove_us(s);
            }
        }
        break;
    }
}
/* localdecomp:end func_L17_003BD2C0 */
