#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_003DB748 */
typedef struct {
    u8 pad0[8];
    u8 state;
    u8 pad9[0x17];
    u8 unk_20[0x30];
    u8 unk_50[0x10];
    struct Moby *child;
    f32 progress;
} SpinningTrapVars;


struct Obj_3DD5D8;
extern void spinning_trap_init_us(struct Obj_3DD5D8 *);
extern s32 moby_state_entered(void *);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void quat_multiply_us(void *, void *, void *);
extern void spinning_trap_hurt_hero(void *);
extern void class_sounds_stop(s32, void *);
extern void moby_set_state(void *, s32, s32);
extern f32 cosine_ease_us(f32, f32, f32);
extern void moby_update_bounds_us(void *);

/* Update for a spinning version of the flip-over floor trap. */
void spinning_trap_update_us(void *arg)
{
    struct Moby *m = arg;
    SpinningTrapVars *v;
    f32 r;

    spinning_trap_init_us(arg);
    v = m->pvar;
    switch (m->state) {
    case 0:
        break;
    case 1:
        if (v->state == 2) moby_set_state(m, 4, -1);
        break;
    case 2:
        if (moby_state_entered(m)) moby_play_sound_us(1, 4, m);
        quat_multiply_us(v->unk_20, v->unk_20, v->unk_50);
        spinning_trap_hurt_hero(m);
        if (v->state == 1) {
            class_sounds_stop(1, m);
            moby_set_state(m, 5, -1);
        }
        break;
    case 3:
        break;
    case 4:
        if (moby_state_entered(m)) moby_play_sound_us(0, 4, m);
        v->progress += 0.01f;
        if (v->progress >= 1.0f) {
            v->progress = 1.0f;
            class_sounds_stop(0, m);
            moby_set_state(m, 2, -1);
        }
        r = cosine_ease_us(3.1415927f, 0.0f, v->progress);
        m->rotation.x = r;
        v->child->rotation.x = r;
        moby_update_bounds_us(v->child);
        break;
    case 5:
        if (moby_state_entered(m)) moby_play_sound_us(0, 4, m);
        v->progress -= 0.01f;
        if (v->progress <= 0.0f) {
            v->progress = 0.0f;
            class_sounds_stop(0, m);
            moby_set_state(m, 1, -1);
        }
        r = cosine_ease_us(3.1415927f, 0.0f, v->progress);
        m->rotation.x = r;
        v->child->rotation.x = r;
        moby_update_bounds_us(v->child);
        break;
    }
}
/* localdecomp:end func_L07_003DB748 */
