#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    /* 0x00 */ f32 x, y, z, w;
} __attribute__((aligned(16))) V4;
typedef struct {
    /* 0x00 */ s32 id;
    /* 0x04 */ u8 pad4[0xC];
    /* 0x10 */ V4 home;
    /* 0x20 */ u8 path[0x10];
} ArcPropVars;

extern f32 breakable_scenery_health[] __attribute__((section(".sdata")));
extern f32 D_L23_001DE2F8[] __attribute__((section(".sdata")));
extern f32 breakable_scenery_glow_size[] __attribute__((section(".sdata")));
extern f32 holostar_boss_debug_draw[] __attribute__((section(".sdata")));
extern f32 raycast_down_height_us(void *, s32, s32, f32);
extern void vec_scale_us(void *, void *, f32);
#include "common.h"
#include "vu0.h"
#include "structs/hero.h"
extern void moby_set_state(void *, s32, s32);
#include "vu0.h"
#include "structs/moby.h"
#include "structs/math_types.h"
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);

/* localdecomp:start func_L23_003B31C8 */
#include "vu0.h"
extern struct Moby *arc_prop_arc_controller_us;
__asm__(".extern D_L23_001DE450, 4");
extern s32 shake_duration_holostar_us;
extern s32 enemy_1be3_slow_motion;
__asm__(".extern D_L23_001DE440, 4");
extern s32 D_L23_001DE430_003B31C8;
__asm__(".extern D_L23_001DE430_003B31C8, 4");
extern u16 **scenery_groups_holostar;
extern u8 *scenery_instances_holostar;
void arc_prop_arc_update_us(void);
void arc_prop_init(struct Moby *o);
void arc_prop_diamond_draw(u8 *obj);
extern struct MobyHit *damage_queue_get(void *, s32, s32);
extern f32 rand_range_us(f32, f32);
extern void moby_attachments_place(void *, void *);
extern void particle_spawn_three_phase_us(void *, void *, void *, u32, u32, s32, s32, s32, s32);
extern s32 moby_state_entered(u8 *);
extern s32 moby_play_sound_us(s32, s32, void *);
extern s32 explosion_spawn_us(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void draw_callback2_add(void *, void *);

/* Updates a destructible object (class 0x1D21) tied to a scenery instance. State 1 takes damage;
   state 2 shakes and sheds particles; state 3 explodes and sets flag 4 on the group's instances.
   The first such object also drives the electric arcs between them. */
void arc_prop_update_us(struct Moby *self)
{
    ArcPropVars *v = self->pvar;
    V4 d;
    V4 a;
    V4 b;
    V4 c;
    struct MobyHit *h;
    f32 f;
    f32 ang;
    f32 t;
    s32 i;
    u16 *p;
    u8 *e;

    if (v->id < 0)
        return;
    if (arc_prop_arc_controller_us == self)
        arc_prop_arc_update_us();
    switch (self->state) {
    case 0:
        arc_prop_init(self);
        break;
    case 1:
        h = damage_queue_get(self, -1, 0);
        if (h != 0) {
            f = h->damage;
            if (3.0f < f) {
                if (40.0f < f)
                    moby_set_state(self, 3, -1);
                else
                    moby_set_state(self, 2, -1);
            }
            self->hit = 0xFF;
        }
        break;
    case 2:
        ang = rand_range_us(-DEG_TO_RAD(180.0f), DEG_TO_RAD(180.0f));
        t = (f32)self->state_time / (f32)shake_duration_holostar_us;
        d.x = (v->home.x - self->position.x) + t * 0.100000009f * fast_cos_us(ang);
        d.y = (v->home.y - self->position.y) + t * 0.100000009f * fast_sin_us(ang);
        d.z = 0.0f;
        d.w = 1.0f;
        vec_add_ab(&self->position, &self->position, &d);
        moby_attachments_place(self, v->path);
        for (i = 4; i >= 0; i--) {
            f32 th;
            vec_scale_us(&a, &D_L23_001DE430_003B31C8, self->scale / ((ArcPropClass *)self->pclass)->unk_24);
            vec_add_ab(&a, &a, &self->position);
            th = rand_range_us(-DEG_TO_RAD(180.0f), DEG_TO_RAD(180.0f));
            b.x = fast_cos_us(th) * 0.26666668f;
            b.y = fast_sin_us(th) * 0.26666668f;
            b.z = 0.033333335f;
            vec_add_ab(&b, &b, &d);
            b.w = 1.0f;
            vec_scale_us(&c, &b, 0.25f);
            c.w = 2.0f;
            particle_spawn_three_phase_us(&a, &b, &c, 0x60807070, 0x40706060, 0xF, 0xA, 0xA, -1);
        }
        if (self->state_time >= 0x3D)
            moby_set_state(self, 3, -1);
        break;
    case 3:
        if (moby_state_entered((u8 *)self) != 0) {
            self->mode_flags |= 0x41;
            self->collision = 0;
            self->rotation.z = rand_range_us(-DEG_TO_RAD(180.0f), DEG_TO_RAD(180.0f));
            self->position.z = raycast_down_height_us(&self->position, 0, 0, 0.5f);
            moby_play_sound_us(0, 0, self);
            p = scenery_groups_holostar[v->id];
            while (p != 0 && ((s16)p[-1] >= 0 || p == scenery_groups_holostar[v->id])) {
                e = scenery_instances_holostar + ((*p & 0x7FFF) << 5);
                if (e == 0)
                    break;
                e[0x1E] |= 4;
                p++;
            }
            vec_scale_us(&d, &enemy_1be3_slow_motion, self->scale * 0.5f / ((ArcPropClass *)self->pclass)->unk_24);
            vec_add_ab(&d, &d, &self->position);
            explosion_spawn_us((u8 *)&d, 1, 0xE, 0x14, 0xC, 0xA, 0x14, 8, 7.0f, 10.0f, 1.5f, 5.0f,
                              1, 1, 1, 1, 1, 1, 0x1130007, 0, 0x688EF7, 0x6363F7, 0x7000FFFF, 0x7000FFFF, 0x8FAF, 0x70303280, 0x7F004020, 0x2800FFFF, 0x3064FF, 0);
        }
        draw_callback2_add(arc_prop_diamond_draw, self);
        break;
    }
    self->state_time++;
}
/* localdecomp:end func_L23_003B31C8 */
