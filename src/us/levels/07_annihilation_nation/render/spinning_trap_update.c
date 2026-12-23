#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L07_003DB748 */
typedef struct SpinningTrapUpdateMoby SpinningTrapUpdateMoby;
typedef struct {
    u8 pad0[8];
    u8 state;
    u8 pad9[0x17];
    u8 f20[0x30];
    u8 f50[0x10];
    SpinningTrapUpdateMoby *child;
    f32 progress;
} SpinningTrapVars;

struct SpinningTrapUpdateMoby {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0x47];
    SpinningTrapVars *vars;
    u8 pad6C[0x84];
    f32 rot;
};

struct Obj_3DD5D8;
extern void spinning_trap_init_us(struct Obj_3DD5D8 *);
extern s32 moby_state_entered(void *);
extern s32 func_0039FE80(s32, s32, void *);
extern void func_00388F50(void *, void *, void *);
extern void spinning_trap_hurt_hero(void *);
extern void class_sounds_stop(s32, void *);
extern void moby_set_state(void *, s32, s32);
extern f32 func_003BE6A8(f32, f32, f32);
extern void func_003C26C8(void *);

void spinning_trap_update_us(void *arg)
{
    SpinningTrapUpdateMoby *m = arg;
    SpinningTrapVars *v;
    f32 r;

    spinning_trap_init_us(arg);
    v = m->vars;
    switch (m->state) {
    case 0:
        break;
    case 1:
        if (v->state == 2) moby_set_state(m, 4, -1);
        break;
    case 2:
        if (moby_state_entered(m)) func_0039FE80(1, 4, m);
        func_00388F50(v->f20, v->f20, v->f50);
        spinning_trap_hurt_hero(m);
        if (v->state == 1) {
            class_sounds_stop(1, m);
            moby_set_state(m, 5, -1);
        }
        break;
    case 3:
        break;
    case 4:
        if (moby_state_entered(m)) func_0039FE80(0, 4, m);
        v->progress += 0.01f;
        if (v->progress >= 1.0f) {
            v->progress = 1.0f;
            class_sounds_stop(0, m);
            moby_set_state(m, 2, -1);
        }
        r = func_003BE6A8(3.1415927f, 0.0f, v->progress);
        m->rot = r;
        v->child->rot = r;
        func_003C26C8(v->child);
        break;
    case 5:
        if (moby_state_entered(m)) func_0039FE80(0, 4, m);
        v->progress -= 0.01f;
        if (v->progress <= 0.0f) {
            v->progress = 0.0f;
            class_sounds_stop(0, m);
            moby_set_state(m, 1, -1);
        }
        r = func_003BE6A8(3.1415927f, 0.0f, v->progress);
        m->rot = r;
        v->child->rot = r;
        func_003C26C8(v->child);
        break;
    }
}
/* localdecomp:end func_L07_003DB748 */
