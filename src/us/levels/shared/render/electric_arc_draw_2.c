#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "common.h"
#include "vu0.h"
#include "structs/moby.h"

/* localdecomp:start func_L01_0033E068 */
typedef struct {
    u8 pad0[4];
    s16 timer4;
    s16 timer6;
    s16 timer8;
    s16 timera;
    f32 anglex;
    f32 angley;
    s32 timer14;
    u8 pad18[8];
    vu0_v4 initial;
    vu0_v4 velocity;
} ChargeOrbVars;
extern struct Hero hero_us;
extern vu0_v4 hero_gravity_down_us;
extern u8 D_L01_001D66B0_0033E068[8];
extern vu0_v4 D_L01_001EAAB0_0033E068[];
extern f32 D_L01_001DD064_0033E068;
extern s32 D_L01_001DD06C_0033E068;
extern s32 D_L01_001DD07C_0033E068;
extern s32 D_L01_001DD080_0033E068;
extern f32 D_L01_001DD084_0033E068;
extern f32 D_L01_001DD088_0033E068;
extern struct Moby *D_L01_001DD08C_0033E068;
__asm__(".extern D_L01_001DD064_0033E068, 4");
__asm__(".extern D_L01_001DD06C_0033E068, 4");
__asm__(".extern D_L01_001DD07C_0033E068, 4");
__asm__(".extern D_L01_001DD080_0033E068, 4");
__asm__(".extern D_L01_001DD084_0033E068, 4");
__asm__(".extern D_L01_001DD088_0033E068, 4");
__asm__(".extern D_L01_001DD08C_0033E068, 4");
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern f32 vec3_dot_us(void *, void *);

/* The small-data timers already hold native 60 Hz frame counts. */
void charge_orb_update_us(struct Moby *m) {
    extern void offset_down_gravity_us(void *, void *, void *, f32);
    extern f32 angle_add_us(f32, f32);
    extern void charge_orb_collide(void *);
    extern s32 timer_tick_short_us(void *);
    extern void charge_orb_arcs_reset_us(void *);
    extern void vec3_lerp_us(void *, void *, void *, f32);
    extern void charge_orb_arcs_update(void *);
    extern void draw_callback_add(void *, void *);
    extern void charge_orb_draw_us(void *);
    extern void moby_remove_us(void *);
    extern void charge_orb_spawn_smoke_ring_us(void *);
    extern void charge_orb_pulses_update_us(void *);
    extern void charge_orb_spawn_gather_smoke_us(u8 *);
    extern void timer_tick_us(void *);
    extern void charge_orb_damage_touching(u8 *);
    extern void blast_pieces_spawn_us(void *, void *, void *, f32, f32, f32, f32, f32, f32, f32,
                                  s32, s32, s32, s32, s32, s32, s32, s32, s32);
    vu0_v4 oldpos;
    ChargeOrbVars *p = m->pvar;

    if ((hero_us.item_slots[0].moby == 0 || hero_us.item_slots[0].moby->oclass != 0xC0) && m->state == 0) goto destroy;
    if (hero_us.body_kind && m->state == 0) { moby_remove_us(m); return; }
    if ((hero_us.look_cam_ready || hero_us.no_hold) && m->state == 0) m->mode_flags |= 0x41;
    else m->mode_flags &= 0xFFBE;
    switch (m->state) {
    case 1:
        oldpos = m->position;
        vec_add_ab(&m->position, &m->position, &p->velocity);
        offset_down_gravity_us(&m->position, &p->velocity, &p->velocity, D_L01_001DD064_0033E068 * 0.0002777777845f);
        m->rotation.x = angle_add_us(m->rotation.x, p->anglex);
        m->rotation.y = angle_add_us(m->rotation.y, p->angley);
        charge_orb_collide(m);
        if (timer_tick_short_us(&p->timer4)) goto destroy;
        if (m->position.x < 2.0f || m->position.x > 1021.0f || m->position.y < 2.0f || m->position.y > 1021.0f
            || m->position.z < 2.0f || m->position.z > 1021.0f) goto destroy;
        if (vec3_dot_us(&hero_gravity_down_us, &p->velocity) > 0.0f && timer_tick_short_us(&p->timer6)) {
            m->state = 2;
            p->timer8 = D_L01_001DD06C_0033E068;
            p->timera = D_L01_001DD07C_0033E068;
            p->initial = p->velocity;
            charge_orb_arcs_reset_us(m);
        }
        break;
    case 2:
        vec3_lerp_us(&p->velocity, D_L01_001D66B0_0033E068, &p->initial,
                      (f32)p->timera / (f32)(D_L01_001DD07C_0033E068));
        vec_add_ba(&m->position, &m->position, &p->velocity);
        m->rotation.x = angle_add_us(m->rotation.x, p->anglex);
        m->rotation.y = angle_add_us(m->rotation.y, p->angley);
        charge_orb_arcs_update(m);
        draw_callback_add(charge_orb_draw_us, m);
        if (coll_sphere_push(&m->position, 0, hero_us.body_moby, 0.25f)) m->position = D_L01_001EAAB0_0033E068[0];
        if (m->position.x < 2.0f || m->position.x > 1021.0f || m->position.y < 2.0f || m->position.y > 1021.0f
            || m->position.z < 2.0f || m->position.z > 1021.0f) {
destroy:
            moby_remove_us(m);
            return;
        }
        if (timer_tick_short_us(&p->timera) && D_L01_001DD08C_0033E068 == 0) {
            m->state = 3;
            p->timer14 = D_L01_001DD080_0033E068;
            D_L01_001DD08C_0033E068 = m;
            charge_orb_spawn_smoke_ring_us(m);
        }
        break;
    case 3:
        m->rotation.x = angle_add_us(m->rotation.x, p->anglex);
        m->rotation.y = angle_add_us(m->rotation.y, p->angley);
        charge_orb_arcs_update(m);
        charge_orb_pulses_update_us(m);
        if (p->timer8 >= 60) charge_orb_spawn_gather_smoke_us((u8 *)m);
        draw_callback_add(charge_orb_draw_us, m);
        timer_tick_us(&p->timer14);
        if (p->timer14) {
            f32 radius = D_L01_001DD088_0033E068 + (D_L01_001DD084_0033E068 - D_L01_001DD088_0033E068)
                * ((f32)p->timer14 / (f32)(D_L01_001DD080_0033E068));
            if (coll_sphere_push(&m->position, 2, hero_us.body_moby, radius)) m->position = D_L01_001EAAB0_0033E068[0];
        }
        charge_orb_damage_touching((u8 *)m);
        if (timer_tick_short_us(&p->timer8)) {
            qzero(&oldpos);
            blast_pieces_spawn_us(m, &oldpos, &m->position, 0.0f, 0.0f, 4.0f, 2.0f, 9.0f, 1.0f, 15.0f,
                              5, 2, 4, -1, 1, 5, -1, 0, 0x1010001);
            D_L01_001DD08C_0033E068 = 0;
            m->state = 90;
        }
        break;
    case 90:
        moby_remove_us(m);
        break;
    }
}
/* localdecomp:end func_L01_0033E068 */
