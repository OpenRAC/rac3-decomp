#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_34.h"
#include "names/us/levels/shared.h"
#include "pvars/vidcomic_3.h"
#include "structs/moby.h"
#include "structs/vidcomic_3_records.h"
#include "structs/globals_gameplay.h"

extern s32 timer_tick_us(void *);

/* localdecomp:start func_L34_0034F640 */
#include "vu0.h"

extern f32 D_L34_001DD758_0034F640;
extern f32 D_L34_001DD75C_0034F640;
__asm__(".extern D_L34_001DD758_0034F640, 4");
__asm__(".extern D_L34_001DD75C_0034F640, 4");
extern u8 *hero_moby[];
extern f32 hero_position_us[];
extern void enemy_select_aim_target(struct Moby *, s32, s32, s32, f32, f32);
extern s32 damage_queue_get(void *, s32, s32);
extern void moby_colour_pulse_update_us(void *, void *);
extern void class_sounds_stop(s32, void *);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void vec_set_length_us(void *, void *, f32);
extern void func_L01_0032FE90_0034F640(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 moby_debris_throw(s32, s32, u8 *, s32, s32, f32, f32, f32, f32, s32, f32, f32, s32, s32, f32);
extern void func_003BF4F8(void *, void *);
extern void moby_start_hit_reaction_us(void *, void *, void *, s32, s32);
extern void set_vector_length_xy_us(void *, void *, f32);
extern void moby_set_state(struct Moby *, s32, s32);

/* Hit handling of the armed enemy: picks its aim target, then applies any damage taken. When
   health (pvars+0x50) runs out it explodes and throws debris (state 0x42), otherwise it flashes
   and is knocked back (state 8). */
void vidcomic_gunner_take_hit_us(struct Moby *a0) {
    struct VidcomicGunnerVars *p;
    struct VidcomicGunnerTakeHitRecord *r;
    struct Moby *e;
    f32 f;
    vu0_v4 v;
    vu0_v4 w;
    vu0_v4 u;
    vu0_v4 *pv;
    vu0_v4 *pu;
    vu0_v4 *pe;
    u8 *q;

    enemy_select_aim_target(a0, -1, 0, 0, D_L34_001DD758_0034F640, D_L34_001DD75C_0034F640);
    p = a0->pvar;
    r = damage_queue_get(a0, 0x10000, 0);
    timer_tick_us(&p->timer);
    q = &p->unk_C4[188];
    moby_colour_pulse_update_us(a0, q);
    if (r == 0) {
        return;
    }
    if (0.0f < r->damage) {
        e = r->attacker;
        if (p->timer != 0) {
            if (e == 0 || (u8 *)e == hero_moby[0]) {
                goto end;
            }
        }
        if (e != 0) {
            if (e->oclass == 0x15AD || e->oclass == 0x13A1) {
                goto end;
            }
        }
        if (a0->state == 0x42) {
            goto end;
        }
        p->timer = 15;
        class_sounds_stop(0, a0);
        class_sounds_stop(4, a0);
        class_sounds_stop(5, a0);
        f = p->damage.health - r->damage;
        p->damage.health = f;
        if (f <= 0.0f) {
            moby_play_sound_us(3, 0, a0);
            pv = &v;
            *pv = a0->position;
            v.z += 1.0f;
            vec_set_length_us(&w, a0->matrix, -0.75f);
            vec_add_ab(pv, pv, &w);
            func_L01_0032FE90_0034F640(pv, 1, 25, 20, 20, 20, 45, 2, 0.57f, 0.0f, 0.0f, 2.0f,
                1, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            pu = &u;
            vec_set_length_us(pu, &r->unk_00[16], 0.06666667014360428f);
            moby_debris_throw((s32)a0, 0xFF, (u8 *)pu, 3, 3, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 1.0f);
            moby_play_sound_us(1, 0, a0);
            moby_set_state(a0, 0x42, -1);
        } else {
            moby_play_sound_us(2, 0, a0);
            p->unk_187 = 0xFF;
            func_003BF4F8(a0, q);
            moby_set_state(a0, 8, -1);
            pe = &v;
            qzero(pe);
            pe->x = a0->position.x - hero_position_us[0];
            vec_set_length_us(pe, pe, 0.11666667461395264f);
            moby_start_hit_reaction_us(a0, &p->reaction, pe, 2, -1);
            v.y = 0.0f;
            set_vector_length_xy_us(pe, pe, 0.31666669249534607f);
            p->reaction.velocity.x = pe->x;
            p->reaction.velocity.y = 0.0f;
            p->reaction.velocity.z = 0.03333333507180214f;
        }
    }
end:
    a0->hit = 0xFF;
}
/* localdecomp:end func_L34_0034F640 */
