#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_34.h"
#include "names/us/levels/shared.h"
#include "pvars/vidcomic_3.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/vidcomic_3_records.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L34_0034FD70 */
typedef struct {
    /* 0x00 */ VidcomicLauncherBurst e[14];
    /* 0x70 */ s32 unk_70;
    /* 0x74 */ s32 unk_74;
    /* 0x78 */ s32 unk_78;
    /* 0x7C */ s32 unk_7C;
    /* 0x80 */ f32 unk_80;
    /* 0x84 */ s32 unk_84;
} VidcomicLauncherVars;
extern struct Hero hero_us;
extern void vidcomic_launcher_upkeep(struct Moby *);
extern f32 vec_distance_xy_us(void *, void *);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 timer_tick_us(void *);
extern s32 vidcomic_bolt_spawn_us(s32, s32);

/* Update of a launcher that fires bursts of shots following a table of burst sizes and pauses. It
   holds its fire while the hero is inside a fixed box (x 108 to 120, z 83 to 100). */
void vidcomic_launcher_update_us(struct Moby *o) {
    struct VidcomicLauncherVars *v = o->pvar;
    f32 d;
    s32 in;
    struct VidcomicLauncherRecord *r;
    s32 t;
    struct Hero *h;

    vidcomic_launcher_upkeep(o);
    d = vec_distance_xy_us(&o->position, &hero_us.pos);
    h = &hero_us;
    in = 0;
    if (h->pos.z > 83.0f && h->pos.z < 100.0f &&
        h->pos.x > 108.0f && h->pos.x < 120.0f) {
        in = 1;
    }
    switch (o->state) {
    case 0:
        moby_set_state(o, 1, -1);
        break;
    case 1:
        if (in) {
            break;
        }
        moby_play_sound_us(0, 0, o);
        v->shots_left = v->shots_left2;
        if (o->cur_seq != 1) {
            moby_anim_blend_us(o, 1, 0, 7);
        }
        moby_set_state(o, 2, -1);
        break;
    case 2:
        if (timer_tick_us(&v->timer)) {
            r = (struct VidcomicLauncherRecord *)vidcomic_bolt_spawn_us((s32)o, 0);
            if (r != 0) {
                r = r->unk_68;
                r->shot_speed = v->shot_speed;
                if (v->unk_84 != 0) {
                    r->unk_00 = v->unk_84;
                }
            }
            t = v->shots_left - 1;
            v->shots_left = t;
            if (t < 0) {
                v->shots_left = 0;
            }
            v->timer = 0xF;
        }
        if (v->shots_left == 0) {
            v->timer = ((VidcomicLauncherVars *)v)->e[v->burst_index].b;
            v->burst_index += 1;
            if (((VidcomicLauncherVars *)v)->e[v->burst_index].a == 0) {
                v->burst_index = 0;
            }
            v->shots_left = ((VidcomicLauncherVars *)v)->e[v->burst_index].a;
            moby_set_state(o, 3, -1);
        }
        break;
    case 3:
        if (in) {
            moby_set_state(o, 1, -1);
        }
        if (o->state_time >= 0x1F && o->cur_seq != 0) {
            moby_play_sound_us(1, 0, o);
            if (o->cur_seq != 0) {
                moby_anim_blend_us(o, 0, 0, 7);
            }
        }
        if (timer_tick_us(&v->timer) && d > 5.0f) {
            moby_play_sound_us(0, 0, o);
            if (o->cur_seq != 1) {
                moby_anim_blend_us(o, 1, 0, 7);
            }
            moby_set_state(o, 2, -1);
        }
        break;
    }
}
/* localdecomp:end func_L34_0034FD70 */
