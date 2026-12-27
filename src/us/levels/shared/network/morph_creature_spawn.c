#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_network.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `morph_creature_spawn` in src/levels/shared/network/mp_is_valid_target.c:
 * `morph_creature_class_slot_mp_us` is an unsized array read [0] (the scalar .extern 16 form
 * coalesced the lui/lbu registers), and o[0x20] = 0 is ONE statement after the if/else, not
 * repeated in both arms (cross-jump kept the sched block different).
 */
/* localdecomp:start func_L39_00528090 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ s32 collision;
} Q_00528090;
typedef struct {
    u8 pad0[0x70];
    s32 unk_70;
    s16 unk_74;
    s16 unk_76;
    u8 pad78[4];
    s32 unk_7C;
    s32 unk_80;
    u8 pad84[4];
    f32 unk_88;
    u8 pad8C[4];
    s32 unk_90;
    s32 unk_94;
    s32 unk_98;
    s32 unk_9C;
} P_00528090;
typedef struct O_00528090 {
    u8 pad0[0x10];
    vu0_q unk_10;
    u8 unk_20;
    u8 pad21;
    u8 unk_22;
    u8 pad23;
    Q_00528090 *unk_24;
    u8 pad28[8];
    u8 unk_30;
    u8 unk_31;
    s16 s32;
    u16 unk_34;
    u8 pad36[0x12];
    f32 unk_48;
    u8 pad4C[0x18];
    s32 unk_64;
    P_00528090 *unk_68;
    u8 pad6C[0x2C];
    s32 unk_98;
    u8 pad9C[0x54];
    vu0_q unk_F0;
} O_00528090;
typedef struct {
    /* 0x00 */ u8 pad0[0xE];
    /* 0x0E */ u8 unk_0E;
    /* 0x0F */ u8 pad0F[8];
    /* 0x17 */ u8 unk_17;
} R_00528090;
extern u8 morph_creature_class_slot_mp_us[];
extern s32 mp_moby_class_headers_us[];
extern s32 mp_moby_class_update_functions_us[];
extern s32 D_L39_00242B40;
extern s32 non_flat_gravity_mp_us;
__asm__(".extern D_L39_00242B40, 16");
__asm__(".extern D_L39_00242B3C, 16");
extern O_00528090 *moby_spawn_us(s32, s32);
extern void moby_init_us(void *, s32);
extern f32 rand_range_mp_us(f32, f32);
extern void mat4_from_mat3_us(void *, void *);
extern void matrix_to_angles_us(void *, void *);
extern f32 func_L39_005B25C8_00528090(void);
extern s16 rand_int_mp_us(s32, s32);
extern void morph_creature_list_add(void *);
extern R_00528090 *moby_damage_record_us(void *);
extern void func_L39_005B2A90(void *, s32, s32);
extern void moby_remove_us(void *);
extern void moby_update_bounds_us(void *);

/* Spawns a replacement moby (class 0x10AA) at the source moby's position, copies its rotation,
 * gives it a random scale and timers, links it to the source, marks the source's damage record, and
 * removes the source unless that record allows keeping it. */
u8 *morph_creature_spawn_us(struct Moby *a0, s32 a1) {
    struct Moby *o = (struct Moby *)moby_spawn_us(0x10AA, 0xA0);
    struct MorphCreatureVars *p;
    R_00528090 *r;
    s32 old;
    f32 m[16] __attribute__((aligned(16)));

    if (o != 0) {
        p = o->pvar;
        old = o->class_slot;
        moby_init_us(o, 0x1080);
        o->class_slot = morph_creature_class_slot_mp_us[0];
        o->pclass = mp_moby_class_headers_us[o->class_slot];
        *(s32 *)&o->update = mp_moby_class_update_functions_us[old];
        o->pvar = p;
        o->update_dist = 0x7F;
        o->draw_dist = 0x7F;
        o->in_view = 1;
        o->anim_speed = rand_range_mp_us(0.85f, 1.15f);
        *(vu0_q *)&o->position = *(vu0_q *)&a0->position;
        if (D_L39_00242B40 != 0 || non_flat_gravity_mp_us != 0) {
            mat4_from_mat3_us(m, a0->matrix);
            matrix_to_angles_us(m, &o->rotation);
        } else {
            qzero(&o->rotation);
            o->rotation.z = func_L39_005B25C8_00528090();
        }
        o->state = 0;
        p->unk_76 = 0;
        p->unk_74 = rand_int_mp_us(0x78, 0x12C);
        p->unk_90 = 0x258;
        p->unk_94 = 0x1E;
        p->player = a1;
        p->unk_7C = 0;
        p->unk_98 = 0;
        o->state = 4;
        morph_creature_list_add(o);
        o->collision = (*(Q_00528090 **)&o->pclass)->collision;
        p->unk_88 = 1.0f;
        p->unk_80 = -1;
        r = moby_damage_record_us(a0);
        r->unk_17 = 9;
        if (o->mode_flags & 0x1000) {
            func_L39_005B2A90(a0, 0, 3);
        }
        if (r != 0 && r->unk_0E == 1) {
            r->unk_0E = 2;
        } else {
            moby_remove_us(a0);
        }
        *(s32 *)&p->victim = (s32)a0;
        moby_update_bounds_us(o);
    }
    return (u8 *)o;
}
/* localdecomp:end func_L39_00528090 */
