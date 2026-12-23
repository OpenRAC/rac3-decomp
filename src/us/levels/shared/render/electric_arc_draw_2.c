#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_0033E760 (src/levels/shared/L01_0033E0C8.c). */
#include "common.h"
#include "vu0.h"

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
typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 pad21[0x34 - 0x21];
    u16 flags;
    u8 pad36[0x68 - 0x36];
    ChargeOrbVars *p;
    u8 pad6C[0xAA - 0x6C];
    s16 kind;
    u8 padAC[0xF0 - 0xAC];
    f32 anglex;
    f32 angley;
} ChargeOrbMoby;
typedef struct {
    u8 pad0[0x1200];
    ChargeOrbMoby *obj;
    u8 pad1204[0x25C0 - 0x1204];
    void *target;
    u8 pad25C4[0x25E4 - 0x25C4];
    u8 b25E4;
    u8 b25E5;
    u8 pad25E6[0x25F0 - 0x25E6];
    u8 b25F0;
} ChargeOrbHero;
extern ChargeOrbHero hero_us;
extern vu0_v4 hero_gravity_down_us;
extern u8 D_L01_001D66B0_0033E068[8];
extern vu0_v4 D_L01_001EAAB0_0033E068[];
extern f32 D_L01_001DD064_0033E068;
extern s32 D_L01_001DD06C_0033E068;
extern s32 D_L01_001DD07C_0033E068;
extern s32 D_L01_001DD080_0033E068;
extern f32 D_L01_001DD084_0033E068;
extern f32 D_L01_001DD088_0033E068;
extern ChargeOrbMoby *D_L01_001DD08C_0033E068;
__asm__(".extern D_L01_001DD064_0033E068, 4");
__asm__(".extern D_L01_001DD06C_0033E068, 4");
__asm__(".extern D_L01_001DD07C_0033E068, 4");
__asm__(".extern D_L01_001DD080_0033E068, 4");
__asm__(".extern D_L01_001DD084_0033E068, 4");
__asm__(".extern D_L01_001DD088_0033E068, 4");
__asm__(".extern D_L01_001DD08C_0033E068, 4");
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern f32 func_00388730(void *, void *);

/* The small-data timers already hold native 60 Hz frame counts. */
void charge_orb_update_us(ChargeOrbMoby *m) {
    extern void func_003BFD10(void *, void *, void *, f32);
    extern f32 func_00389380(f32, f32);
    extern void charge_orb_collide(void *);
    extern s32 func_003883C8(void *);
    extern void charge_orb_arcs_reset_us(void *);
    extern void func_003886C0(void *, void *, void *, f32);
    extern void charge_orb_arcs_update(void *);
    extern void draw_callback_add(void *, void *);
    extern void charge_orb_draw_us(void *);
    extern void func_003BD360(void *);
    extern void charge_orb_spawn_smoke_ring_us(void *);
    extern void charge_orb_pulses_update_us(void *);
    extern void charge_orb_spawn_gather_smoke_us(u8 *);
    extern void func_00388398(void *);
    extern void charge_orb_damage_touching(u8 *);
    extern void blast_pieces_spawn_us(void *, void *, void *, f32, f32, f32, f32, f32, f32, f32,
                                  s32, s32, s32, s32, s32, s32, s32, s32, s32);
    vu0_v4 oldpos;
    ChargeOrbVars *p = m->p;

    if ((hero_us.obj == 0 || hero_us.obj->kind != 0xC0) && m->state == 0) goto destroy;
    if (hero_us.b25E4 && m->state == 0) { func_003BD360(m); return; }
    if ((hero_us.b25E5 || hero_us.b25F0) && m->state == 0) m->flags |= 0x41;
    else m->flags &= 0xFFBE;
    switch (m->state) {
    case 1:
        oldpos = m->pos;
        vec_add_ab(&m->pos, &m->pos, &p->velocity);
        func_003BFD10(&m->pos, &p->velocity, &p->velocity, D_L01_001DD064_0033E068 * 0.0002777777845f);
        m->anglex = func_00389380(m->anglex, p->anglex);
        m->angley = func_00389380(m->angley, p->angley);
        charge_orb_collide(m);
        if (func_003883C8(&p->timer4)) goto destroy;
        if (m->pos.x < 2.0f || m->pos.x > 1021.0f || m->pos.y < 2.0f || m->pos.y > 1021.0f
            || m->pos.z < 2.0f || m->pos.z > 1021.0f) goto destroy;
        if (func_00388730(&hero_gravity_down_us, &p->velocity) > 0.0f && func_003883C8(&p->timer6)) {
            m->state = 2;
            p->timer8 = D_L01_001DD06C_0033E068;
            p->timera = D_L01_001DD07C_0033E068;
            p->initial = p->velocity;
            charge_orb_arcs_reset_us(m);
        }
        break;
    case 2:
        func_003886C0(&p->velocity, D_L01_001D66B0_0033E068, &p->initial,
                      (f32)p->timera / (f32)(D_L01_001DD07C_0033E068));
        vec_add_ba(&m->pos, &m->pos, &p->velocity);
        m->anglex = func_00389380(m->anglex, p->anglex);
        m->angley = func_00389380(m->angley, p->angley);
        charge_orb_arcs_update(m);
        draw_callback_add(charge_orb_draw_us, m);
        if (coll_sphere_push(&m->pos, 0, hero_us.target, 0.25f)) m->pos = D_L01_001EAAB0_0033E068[0];
        if (m->pos.x < 2.0f || m->pos.x > 1021.0f || m->pos.y < 2.0f || m->pos.y > 1021.0f
            || m->pos.z < 2.0f || m->pos.z > 1021.0f) {
destroy:
            func_003BD360(m);
            return;
        }
        if (func_003883C8(&p->timera) && D_L01_001DD08C_0033E068 == 0) {
            m->state = 3;
            p->timer14 = D_L01_001DD080_0033E068;
            D_L01_001DD08C_0033E068 = m;
            charge_orb_spawn_smoke_ring_us(m);
        }
        break;
    case 3:
        m->anglex = func_00389380(m->anglex, p->anglex);
        m->angley = func_00389380(m->angley, p->angley);
        charge_orb_arcs_update(m);
        charge_orb_pulses_update_us(m);
        if (p->timer8 >= 60) charge_orb_spawn_gather_smoke_us((u8 *)m);
        draw_callback_add(charge_orb_draw_us, m);
        func_00388398(&p->timer14);
        if (p->timer14) {
            f32 radius = D_L01_001DD088_0033E068 + (D_L01_001DD084_0033E068 - D_L01_001DD088_0033E068)
                * ((f32)p->timer14 / (f32)(D_L01_001DD080_0033E068));
            if (coll_sphere_push(&m->pos, 2, hero_us.target, radius)) m->pos = D_L01_001EAAB0_0033E068[0];
        }
        charge_orb_damage_touching((u8 *)m);
        if (func_003883C8(&p->timer8)) {
            qzero(&oldpos);
            blast_pieces_spawn_us(m, &oldpos, &m->pos, 0.0f, 0.0f, 4.0f, 2.0f, 9.0f, 1.0f, 15.0f,
                              5, 2, 4, -1, 1, 5, -1, 0, 0x1010001);
            D_L01_001DD08C_0033E068 = 0;
            m->state = 90;
        }
        break;
    case 90:
        func_003BD360(m);
        break;
    }
}
/* localdecomp:end func_L01_0033E068 */
