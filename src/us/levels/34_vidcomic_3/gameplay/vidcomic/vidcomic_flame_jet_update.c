#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_34.h"
#include "names/us/levels/shared.h"
#include "pvars/vidcomic_3.h"
#include "structs/moby.h"
#include "structs/vidcomic_3_records.h"
#include "structs/sound.h"

/* localdecomp:start func_L34_003519F8 */
extern s32 D_L34_001DF3C0;
__asm__(".extern D_L34_001DF3C0, 16");
extern u8 sound_slots_base_us[];
extern s32 timer_tick_us(void *);
extern void vidcomic_flame_jet_emit_us(void *, f32, f32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void sound_stop_us(s32);
extern void moby_set_state(void *, s32, s32);

/* Updates a periodic moby on a global time phase: ramps its effect strength up and down via
 * `vidcomic_flame_jet_emit_us` as the phase enters and leaves a window, starting and stopping a looping sound. */
void vidcomic_flame_jet_update_us(struct Moby *a0) {
    struct VidcomicFlameJetVars *p;
    struct SoundSlot *e;
    f32 ph;
    f32 x;
    f32 y;
    s32 c;

    p = a0->pvar;
    ph = (f32)(D_L34_001DF3C0 % p->period) / (f32)p->period;
    switch (a0->state) {
    case 0:
        p->unk_2C = 0;
        p->unk_20 = 0;
        p->unk_24 = 0;
        p->unk_28 = 0;
        p->sound = -1;
        moby_set_state(a0, 1, -1);
        break;
    case 1:
        if (timer_tick_us(&p->strength_frames) == 0 || timer_tick_us(&p->reach_frames) == 0) {
            vidcomic_flame_jet_emit_us(a0, (f32)p->strength_frames / 10.0f, (f32)p->reach_frames / 22.0f);
            {
                s32 q = p->sound;
                if (q == -1 || (e = sound_slots_base_us + (q << 7), e->owner != a0) || e->state == 0) {
                    p->sound = moby_play_sound_us(0, 4, a0);
                }
            }
        } else {
            {
                s32 a1 = p->sound;
                if (a1 != -1) {
                    e = sound_slots_base_us + (a1 << 7);
                    if (e->owner == a0 && e->state != 0) {
                        sound_stop_us(a1);
                    }
                }
            }
            p->sound = -1;
        }
        if (ph < p->on_end && p->on_start < ph) {
            p->frames_on = 0;
            p->strength_frames = 0;
            moby_set_state(a0, 2, -1);
        }
        break;
    case 2:
        c = p->frames_on + 1;
        p->frames_on = c;
        x = 1.0f;
        y = 1.0f;
        if (c < 0x14) {
            x = (f32)c / 20.0f;
        }
        if (c < 0x37) {
            y = (f32)c / 55.0f;
        }
        vidcomic_flame_jet_emit_us(a0, x, y);
        {
            s32 q = p->sound;
            if (q == -1 || (e = sound_slots_base_us + (q << 7), e->owner != a0) || e->state == 0) {
                p->sound = moby_play_sound_us(0, 4, a0);
            }
        }
        if (p->on_end < ph || ph < p->on_start) {
            p->strength_frames = 10;
            p->reach_frames = 0x16;
            moby_set_state(a0, 1, -1);
        }
        break;
    }
}
/* localdecomp:end func_L34_003519F8 */
