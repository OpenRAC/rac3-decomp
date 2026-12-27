#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `mine_event_apply` in src/levels/shared/weapons/mine_aim_marker_draw.c.
 * Constants changed from PAL to NTSC-U: 500 -> 600; 6 -> 7.
 */
extern u8 *mp_player_objects_us[8] __attribute__((section(".sdata")));
#include "vu0.h"
#include "structs/weapons_types.h"
extern f32 vec_distance_squared(void *, void *);

/* localdecomp:start func_L39_0053B738 */
typedef struct MineGuber MineGuber;
__asm__(".extern D_L39_0024CF20, 32");
extern f32 vec_distance_us(void *, void *);
extern MineGuber *guber_find(s32);
extern s32 moby_play_sound_mp(s32, s32, struct Moby *);
extern void hero_lost_mine_id_add_mp(u8 *, s32);
extern struct Moby *player_shot_find(s32, s32);

/* sets x up for target o: state, timer and the flag at 0x52; clears 0x40 */
static __inline__ void start_0053BED0(struct MineEventApplyVars *x, u8 *o, s32 timer, s16 n, s32 state) {
    x->target = o;
    x->state = state;
    x->timer = timer;
    x->unk_52 = n;
    x->unk_40 = 0;
}

/* Applies a network event about a shot: type 0x10 destroys it, 0x20 gives it a homing target (the
   earliest claim wins) and 0x40 says where it landed, destroying the local copy if it is more
   than 15 away (squared distance). */
void mine_event_apply_us(MineNetEvent *ev) {
    s32 idx;
    s32 id;
    struct Moby *m;
    struct MineEventApplyVars *x;
    u8 *o;
    MineGuber *ob;
    idx = ev->key >> 16;
    id = ev->key & 0xFFFF;
    m = player_shot_find(idx, id);
    if (m == 0) {
        if (ev->type == 0x40 && mp_player_objects_us[idx] != 0) {
            hero_lost_mine_id_add_mp(mp_player_objects_us[idx], id);
        }
        return;
    }
    x = m->pvar;
    switch (ev->type) {
    case 0x10:
        if (ev->uid == 0) {
            m->class_byte = 1;
        } else {
            x->unk_5C = -1;
        }
        m->update_dist = 0xFF;
        break;
    case 0x20:
        if (x->unk_30 == 0 || x->unk_30 >= ev->unk_0C) {
            x->unk_30 = ev->unk_0C;
            ob = guber_find(ev->uid);
            o = ob->vt->fn(ob);
            if (o != 0 && o[0x20] != 0xFE && o[0x20] != 0xFD) {
                if (!(vec_distance_us(&m->position, o + 0x10) > 20.0f)) {
                    if (m->state & 0x10) {
                        x->target = o;
                        x->timer = 600;
                    } else {
                        m->state |= 0x10;
                        moby_play_sound_mp(0, 0, m);
                        start_0053BED0(x, o, 600, 1, 7);
                    }
                }
            }
        }
        break;
    case 0x40: {
        f32 v[4];
        v[0] = ev->x;
        v[1] = ev->y;
        v[2] = ev->z;
        v[3] = 0;
        if (vec_distance_squared(&m->position, v) > 15.0f) {
            m->class_byte = 1;
            m->update_dist = 0xFF;
            if (mp_player_objects_us[idx] != 0) {
                hero_lost_mine_id_add_mp(mp_player_objects_us[idx], id);
            }
        }
        break;
    }
    }
}
/* localdecomp:end func_L39_0053B738 */
