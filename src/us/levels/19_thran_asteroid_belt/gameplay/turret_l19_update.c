#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"
#include "pvars/thran_asteroid_belt.h"
#include "structs/moby.h"
#include "structs/thran_asteroid_belt_records.h"

#include "vu0.h"

/* localdecomp:start func_L19_003CC878 */
extern u8 *D_L19_001DF71C_003CC878;
extern s32 D_L19_001DF240_003CC878;
extern s32 level_chunk_is_current_at(void *);
extern void turret_l19_init_us(struct Moby *);
extern void turret_aim(struct Moby *);
extern void turret_update_mount(struct Moby *);
extern s32 moby_state_entered(struct Moby *);
extern void moby_anim_cut_us(void *, s32, s32);
extern s32 timer_tick_us(void *);
extern void moby_set_state(struct Moby *, s32, s32);
extern void moby_anim_blend_us(struct Moby *, s32, s32, s32);
extern s32 explosion_spawn_us(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_remove_us(struct Moby *);
extern struct TurretHit *damage_queue_get(struct Moby *, s32, s32);
extern void func_003BF4F8(void *, void *);
extern f32 rand_range_us(f32, f32);
extern f32 rand_angle_us(void);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern s32 rand_int_us(s32, s32);
extern void particle_spawn_three_phase_us(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern void moby_colour_pulse_update_us(void *, void *);
extern void enemy_roster_add(void *, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ s32 unk_18;
} TurretL19UpdateData;

typedef struct {
    /* 0x00 */ u8 pad_00[0x68];
    /* 0x68 */ u8 *unk_68;
    /* 0x6C */ u8 pad_6C[0x94];
} TurretL19UpdateDataEntry;



/* Per-frame update for an enemy moby: skips work when out of range, then switches on its state
 * (init, wait, attack, spawn effects) using timers, animations and moby_set_state. */
void turret_l19_update_us(struct Moby *obj) {
    struct TurretL19Vars *p;
    struct TurretHit *h;
    u8 *q;
    TurretL19UpdateData *t;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 c;
    f32 ang;
    f32 r;
    s32 n;
    s32 k1, k2, k3;
    s32 n24, col;
    vu0_v4 *pa;

    if (level_chunk_is_current_at(&obj->position) == 0)
        return;
    p = obj->pvar;
    switch (obj->state) {
    case 0:
        turret_l19_init_us(obj);
        moby_set_state(obj, 4, -1);
        break;
    case 2:
        if (moby_state_entered(obj))
            moby_anim_cut_us(obj, 0, 0);
        timer_tick_us(&p->timer);
        if (p->timer == 0) {
            p->damage.health = (f32)p->damage.max_health;
            moby_set_state(obj, 3, -1);
        }
        break;
    case 3:
        if (moby_state_entered(obj) && obj->cur_seq != 1)
            moby_anim_blend_us(obj, 1, 0, 6);
        turret_aim(obj);
        if (obj->anim_flags & 2) {
            moby_anim_cut_us(obj, 2, 0);
            moby_set_state(obj, 4, -1);
        }
        break;
    case 4:
        if (moby_state_entered(obj))
            moby_anim_cut_us(obj, 2, 0);
        turret_aim(obj);
        break;
    case 1:
        t = ((TurretL19UpdateDataEntry *)D_L19_001DF71C_003CC878)[p->moby_index].unk_68;
        if (obj->prev_seq == obj->cur_seq) {
            if (obj->prev_seq != 4 && t->unk_18 == 0)
                moby_anim_blend_us(obj, 4, 0, 6);
            if (obj->prev_seq == obj->cur_seq && obj->prev_seq == 4 && (obj->anim_flags & 2)) {
                moby_anim_cut_us(obj, 0, 0);
                moby_set_state(obj, 2, -1);
            }
        }
        break;
    case 5:
        explosion_spawn_us(&obj->position, 0, 0, 0x14, 0, 8, 0x28, 4, 1.0f, 2.0f, 0.0f, 0.0f,
            1, 1, 1, 1, 1, 0, 0, 0, 0xFF4020FF, 0xFF6020C0, 0, 0, 0xFF802040, 0, 0xFFF02060, 0xFF4020FF, 0xFF802040, 0);
        moby_remove_us(obj);
        return;
    }
    h = damage_queue_get(obj, -1, 0);
    q = p->pulse;
    if (h != 0) {
        if (h->unk_20 != D_L19_001DF71C_003CC878 + (p->moby_index << 8)) {
            if ((u32)(obj->state - 3) < 2 && D_L19_001DF240_003CC878 >= p->unk_118) {
                p->unk_77 = 0xFF;
                func_003BF4F8(obj, q);
                p->damage.health = p->damage.health - h->unk_2C;
                if (p->damage.health <= 0.0f) {
                    p->timer = p->timer2;
                    moby_set_state(obj, 1, -1);
                }
                if (h->unk_2A == 0x185E)
                    moby_set_state(obj, 5, -1);
            }
        }
        obj->hit = 0xFF;
    }
    if (p->damage.health <= 0.0f) {
        pa = &a;
        qzero(&a);
        a.z = rand_range_us(0.0166666675f, 0.025000002f);
        qzero(&b);
        b.w = 0.25f;
        a.w = 0.15f;
        ang = rand_angle_us();
        r = rand_range_us(-0.25f, 0.25f);
        c.x = fast_cos_us(ang) * r;
        c.y = fast_sin_us(ang) * r;
        c.z = 0.0f;
        vec_add_ba(&c, &c, &obj->position);
        n = p->timer;
        col = ((n >> 1) << 24) | 0x404040;
        n24 = n << 24;
        k1 = rand_int_us(5, 10);
        k2 = rand_int_us(0x3C, 0x78);
        k3 = rand_int_us(0x1E, 0x3C);
        particle_spawn_three_phase_us(&c, pa, &b, n24, col, k1, k2, k3, -1);
    }
    turret_update_mount(obj);
    moby_colour_pulse_update_us(obj, q);
    if (0.0f < p->damage.health)
        enemy_roster_add(obj, 3);
}
/* localdecomp:end func_L19_003CC878 */
