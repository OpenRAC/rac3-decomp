#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/sound.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L32_0034CAB8 */
#include "vu0.h"


extern u8 sound_slots_base_us[];
extern u8 *hero_moby[];
extern u8 *D_L32_001EDA00_0034CAB8[];
extern f32 angle_add_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern s32 timer_tick_us(void *);
extern s32 moby_play_sound_us(s32, s32, void *);
extern struct MobyHit *damage_queue_get(void *, s32, s32);
extern s32 coll_sphere_push(void *, s32, u8 *, f32);
extern s32 ball_damage_us(void *, s32, void *, s32, f32);
extern f32 raycast_down_height_us(void *, s32, s32, f32);
extern void vidcomic_thrown_bomb_explode(struct Moby *);
extern void moby_remove_us(void *);


/* Steps a thrown projectile moby (states 0 and 2): moves it, spins it, plays a sound, drops it with
 * gravity onto the ground, and on hitting a wall, the hero or an enemy (class 0x13A1, 0x18F5) calls
 * `vidcomic_thrown_bomb_explode` and removes itself. */
void vidcomic_thrown_bomb_update_us(struct Moby *o) {
    struct VidcomicThrownBombVars *p = o->pvar;
    vu0_v4 v;
    struct MobyHit *r;
    struct MobyHit *q;
    struct Moby *t;
    struct Moby *u;
    struct SoundSlot *e;
    s32 h;
    s32 n;
    s32 i;
    f32 g;
    f32 d;

    switch (o->state) {
    case 0:
        o->rotation.y = angle_add_us(o->rotation.y, -(DEG_TO_RAD(400.0f) * NTSC_FRAME_TIME));
        h = p->sound_slot;
        if (h == -1 || (e = sound_slots_base_us + (h << 7), e->owner != o) || e->state == 0) {
            p->sound_slot = moby_play_sound_us(0, 4, o);
        }
        v.x = fast_cos_us(o->rotation.z) * -0.11666667461395264f;
        v.y = fast_sin_us(o->rotation.z) * -0.11666667461395264f;
        v.z = 0.0f;
        vec_add_ab(&o->position, &o->position, &v);
        p->counter++;
        if (timer_tick_us(p) != 0) {
            goto die;
        }
        if (o->position.z < p->unk_0C) {
            goto die;
        }
        r = damage_queue_get(o, 0x10000, 0);
        if (r != 0 && (t = (struct Moby *)r->attacker) != 0 &&
            ((u8 *)t == hero_moby[0] || t->oclass == 0x13A1 || t->oclass == 0x18F5)) {
            if (t == 0) {
                goto die;
            }
            if (t->oclass == 0x18F5 && p->unk_14 == 0) {
                p->unk_14 = 1;
                moby_play_sound_us(3, 0, o);
            }
            u = (struct Moby *)r->attacker;
            if (u == 0 || u->oclass != 0x13A1) {
                goto die;
            }
            p->timer = 7;
        }
        o->hit = 0xFF;
        if (p->counter >= 11 && coll_sphere_push(&o->position, 2, 0, 0.7f) != 0) {
            p->timer = 0;
            goto die;
        }
        n = ball_damage_us(&o->position, 0, o, 0, 0.7f);
        if (n != 0) {
            for (i = 0; i < n; i++) {
                if (D_L32_001EDA00_0034CAB8[i] == hero_moby[0]) {
                    goto die;
                }
            }
        }
        g = raycast_down_height_us(&o->position, 0, 0, 0.5f);
        p->unk_04 -= 0.008333333767950535f;
        g += 0.75f;
        o->position.z += p->unk_04;
        if (o->position.z <= g) {
            o->position.z = g;
            p->unk_04 = 0.0f;
        }
        break;
    case 1:
        break;
    case 2:
        d = 0.3f;
        if (p->counter == 0) {
            moby_play_sound_us(2, 0, o);
        }
        p->counter++;
        o->rotation.y = angle_add_us(o->rotation.y, -(DEG_TO_RAD(570.0f) * NTSC_FRAME_TIME));
        p->unk_04 -= 0.004166666883975267f;
        o->position.z += p->unk_04;
        q = damage_queue_get(o, 0x10000, 0);
        if (q != 0) {
            u = (struct Moby *)q->attacker;
            if (u != 0 && u->oclass == 0x18F5 && p->unk_14 == 0) {
                p->unk_14 = 1;
                moby_play_sound_us(3, 0, o);
            }
            goto die;
        }
        if (p->counter >= 11 && coll_sphere_push(&o->position, 2, 0, 0.25f) != 0) {
        die:
            vidcomic_thrown_bomb_explode(o);
            moby_remove_us(o);
            return;
        }
        n = ball_damage_us(&o->position, 0, o, 0, d - 0.05f);
        if (n != 0) {
            for (i = 0; i < n; i++) {
                if (D_L32_001EDA00_0034CAB8[i] == hero_moby[0]) {
                    goto die;
                }
            }
        }
        break;
    }
}
/* localdecomp:end func_L32_0034CAB8 */
