#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_08.h"
#include "names/us/levels/shared.h"
#include "pvars/aquatos.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/aquatos_records.h"
#include "structs/sound.h"

/*
 * NTSC-U version of `amoeboid_spit`. Constants changed from PAL to NTSC-U: 0.251327 -> 0.20944;
 * 0.753982 -> 0.628319.
 */

/* localdecomp:start func_L08_00311088 */
extern struct Moby *moby_spawn_us(s32, s32);
extern f32 rand_angle_us(void);
extern f32 rand_range_us(f32, f32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern u8 sound_slots_base_us[];

/* Spawns a moby of class 0xB7F with a parent a0, positions it from a1 and a2, sets a random scale
 * and timer and starts a sound unless one is already playing for it. Returns the moby or 0. */
struct Moby *amoeboid_spit_us(struct Moby *a0, vu0_q *a1, vu0_q *a2, s32 a3, s32 a4, f32 a5) {
    struct Moby *p;
    struct AmoeboidSpitVars *q;
    struct SoundSlot *e;
    s32 idx;
    p = moby_spawn_us(0xB7F, 0x80);
    if (p != 0) {
        p->update_dist = 0xFF;
        p->draw_dist = 0xFF;
        p->in_view = 1;
        p->state = 0;
        q = p->pvar;
        p->light = a0->light;
        *(vu0_q *)&p->position = *a2;
        *(vu0_q *)&q->unk_00 = *a1;
        q->owner = a0;
        q->damage = a5;
        q->angle = rand_angle_us();
        q->unk_1C = rand_range_us(DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(36.0f));
        q->unk_20 = 1.0f;
        q->target = a4;
        p->opacity = 0x5D;
        p->mode_flags |= 0x100;
        p->scale = rand_range_us(0.01f, 0.0125f) * q->unk_20;
        idx = q->sound_slot;
        if (idx != -1) {
            e = sound_slots_base_us + (idx << 7);
            if (e->owner != p || e->state == 0) {
                q->sound_slot = moby_play_sound_us(0, 4, p);
            }
        } else {
            q->sound_slot = moby_play_sound_us(0, 4, p);
        }
    }
    return p;
}
/* localdecomp:end func_L08_00311088 */
