#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_20.h"
#include "names/us/levels/shared.h"
#include "pvars/final_boss.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/final_boss_records.h"
#include "structs/veldin_records.h"
#include "structs/sound.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L20_0035BE20 */
extern u8 sound_slots_base_us[];
extern struct HeroPosition hero_position_us[];
extern s32 final_boss_emitters_stopped_us;
extern s32 final_boss_defeated_us;
extern f32 rand_range_us(f32, f32);
extern s32 rand_below_us(s32);
extern f32 rand_angle_us(void);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern f32 rand_range_signed_us(f32, f32);
extern void particle_spawn_sparkle(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void sound_stop_us(s32);
extern s32 coll_sphere_push(void *, s32, u8 *, f32);


typedef struct {
    u8 pad0[0x18];
    u8 *moby;
    u8 pad1[4];
    vu0_v4 pos;
} ContactSparkCollResult;

extern ContactSparkCollResult D_L20_001E9BC0_0035BE20;


/* Update for a moby that scrolls two texture offsets and, while the hero is touching a moby of
   class 0x10FB, sprays sparks from the contact point and keeps sound 1 playing. Two level flags
   switch it off for good and remove its collision. */
void contact_spark_emitter_update_us(struct Moby *self)
{
    struct ContactSparkEmitterVars *st;
    struct SoundSlot *e;
    struct Moby *q;
    s32 cur;
    s32 i;
    s32 n;
    s32 idx;
    f32 size;
    f32 a;
    f32 b;
    vu0_v4 tmp;
    vu0_v4 dir;
    vu0_v4 old;
    vu0_v4 pos;

    st = self->pvar;
    if (self->state == 0) {
        self->state = 2;
        self->mode_flags |= 0x41;
    }
    if (self->state != 2)
        return;

    st->scroll_u += st->scroll_u_speed;
    st->scroll_v += st->scroll_v_speed;
    if (st->scroll_u >= 8.0f)
        st->scroll_u -= 8.0f;
    if (st->scroll_v >= 8.0f)
        st->scroll_v -= 8.0f;
    st->scroll_u_speed = rand_range_us(0.003f, 0.005f);
    st->scroll_v_speed = rand_range_us(0.001f, 0.0025f);

    if (final_boss_emitters_stopped_us != 0 && st->flag == 0) {
        self->collision = 0;
        self->state = 3;
    }
    if (final_boss_defeated_us != 0) {
        self->collision = 0;
        self->state = 3;
    }

    tmp = *(vu0_v4 *)hero_position_us;
    tmp.z += 0.75f;
    if (coll_sphere_push(&tmp, 0, hero_position_us->moby, 0.5f) != 0
        && (q = (struct Moby *)D_L20_001E9BC0_0035BE20.moby) != 0 && q->oclass == 0x10FB) {
        pos = D_L20_001E9BC0_0035BE20.pos;
        for (i = 0; i < 3; i++) {
            idx = st->sound_slot;
            if (idx == -1 || (e = &sound_slots_base_us[idx * 128], e->owner != self) || e->state == 0)
                st->sound_slot = moby_play_sound_us(1, 4, self);
            size = rand_range_us(1.0f, 2.0f);
            n = rand_below_us(2);
            if (n == 0)
                n--;
            a = rand_angle_us();
            b = rand_range_us(DEG_TO_RAD(20.0f), DEG_TO_RAD(88.0f));
            dir_from_angles_us(&dir, rand_range_us(0.05f, 0.1f), a, b);
            old = pos;
            pos.x += rand_range_signed_us(0.0f, 0.15f);
            pos.y += rand_range_signed_us(0.0f, 0.15f);
            pos.z += rand_range_signed_us(0.0f, 0.15f);
            particle_spawn_sparkle(&pos, 15, size * 0.1f, size, 0xFF803040, 0, n, &dir, 0.006f, 0);
        }
    } else {
        cur = st->sound_slot;
        if (cur != -1) {
            struct SoundSlot *h;

            h = sound_slots_base_us + cur * 128;
            if (h->owner == self && h->state != 0)
                sound_stop_us(cur);
        }
        st->sound_slot = -1;
    }
}
/* localdecomp:end func_L20_0035BE20 */
