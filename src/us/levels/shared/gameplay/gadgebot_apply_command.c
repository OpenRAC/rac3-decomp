#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "vu0.h"
#include "structs/moby.h"

/* localdecomp:start func_L19_00332360 */
typedef struct {
    u8 pad0[0x350];
    s32 unk_350;
    u8 pad354[4];
    u8 *moby;
    u8 pad35C[4];
    s32 command_cooldown;
} GadgebotCommandVars;

extern struct Hero hero_us;
extern s32 D_L19_001E8E58_00332360[];
extern f32 dist2_xy(void *, void *);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_set_triggered(void *, s32);
extern u8 *gadgebot_find_socket(void *);
extern u8 *gadgebot_find_mount(void *);
extern u8 *gadgebot_find_liftable(void *);
extern u8 *gadgebot_find_device(void *);
extern s32 gadgebot_target_occupied(void *);
extern void func_L19_00334958_00332360(void *);

/*
 * Reacts to the hero's mode (field of the hero state): per mode it checks the moby's class and
 * sets its state with moby_set_state, spawning attachments via func_L19_00333xxx helpers; in state
 * 1 it does a line-of-sight check with coll_line.
 */
void gadgebot_apply_command_us(struct Moby *a) {
    GadgebotCommandVars *s;
    s32 mode;
    f32 d;
    u8 *r;
    vu0_v4 va;
    vu0_v4 vb;

    mode = hero_us.clank_effect;
    s = a->pvar;
    if (mode == 0) {
        return;
    }
    if (a->state == 0xC) {
        return;
    }
    if (a->behavior == 7) {
        return;
    }
    if ((*(unsigned long *)&a->update_dist & 0x104100000000ul) == 0x4100000000ul) {
        if (a->collision == 0) {
            return;
        }
    }
    if (s->command_cooldown != 0) {
        return;
    }
    if (a->behavior == 4 && mode != 6) {
        return;
    }
    if (a->behavior == 5 && mode != 5) {
        return;
    }
    if (a->state == 1) {
        if (s->unk_350 == 0) {
            return;
        }
        if (mode != 1) {
            return;
        }
        d = dist2_xy(&hero_us.pos, &a->position);
        if (d < 144.0f) {
            va = a->position;
            vb = *(vu0_v4 *)&hero_us.pos;
            va.z = va.z + 1.0f;
            vb.z = vb.z + 1.0f;
            if (coll_line_us(&va, &vb, 0, a, 0) == 0 || D_L19_001E8E58_00332360[0] == (s32)hero_us.body_moby) {
                moby_set_state(a, 4, 1);
            }
        }
        return;
    }
    switch (mode) {
    case 1:
        if (a->behavior != 1) {
            moby_set_state(a, 3, 1);
        } else if (a->state != 3) {
            moby_set_state(a, 3, -1);
        }
        break;
    case 3:
        if (a->behavior != 2 && a->oclass == 0x964) {
            moby_set_state(a, 10, 2);
        }
        break;
    case 2:
        if (a->behavior != 0) {
            moby_set_state(a, 2, 0);
        }
        break;
    case 4:
        if (a->oclass == 0x964) {
            s->command_cooldown = 30;
            if (a->behavior != 3) {
                r = gadgebot_find_socket(a);
                s->moby = r;
                if (r != 0) {
                    moby_set_state(a, 11, 3);
                }
            }
        }
        break;
    case 6:
        if (a->oclass == 0x940) {
            s->command_cooldown = 30;
            if (a->behavior != 4) {
                r = gadgebot_find_mount(a);
                s->moby = r;
                if (r != 0) {
                    moby_set_state(a, 13, 4);
                }
            } else if (a->state == 0xD) {
                moby_set_state(a, 4, 1);
            } else if (a->state == 0xF) {
                if (gadgebot_target_occupied(a) == 0) {
                    func_L19_00334958_00332360(a);
                }
            }
        }
        break;
    case 5:
        if (a->oclass == 0x93C) {
            s->command_cooldown = 30;
            if (a->behavior != 5) {
                r = gadgebot_find_liftable(a);
                s->moby = r;
                if (r != 0) {
                    moby_set_state(a, 17, 5);
                }
            } else if (a->state != 0x12) {
                moby_set_triggered(s->moby, 0);
                s->moby = 0;
                moby_set_state(a, 4, 1);
            }
        }
        break;
    case 7:
        if (a->oclass == 0xA59) {
            s->command_cooldown = 30;
            if (a->behavior != 6) {
                r = gadgebot_find_device(a);
                s->moby = r;
                if (r != 0) {
                    moby_set_state(a, 19, 6);
                }
            } else if (a->state != 0x14) {
                moby_set_triggered(s->moby, 0);
                s->moby = 0;
                moby_set_state(a, 4, 1);
            }
        }
        break;
    case 8:
        if (a->oclass == 0x964) {
            if (a->behavior != 1) {
                moby_set_state(a, 4, 1);
            }
        } else {
            moby_set_state(a, 6, 1);
        }
        break;
    }
}
/* localdecomp:end func_L19_00332360 */
