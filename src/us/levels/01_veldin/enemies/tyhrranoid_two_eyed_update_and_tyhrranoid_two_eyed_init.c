#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/veldin.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/veldin_records.h"

/* localdecomp:start func_L01_003554D8 */
typedef struct {
    /* 0x00 */ void (*unk_00)(void *);
} TyhrranoidClassInterface;
extern u8 *moby_array_base_veldin_us;
extern s32 level_current_us;
__asm__(".extern D_001D545C, 16");
extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);
extern f32 rand_range_signed_us(f32, f32);
extern void path_node_collect(void *, void *, s32, void *);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern TyhrranoidClassInterface *class_vtable_get_kind0(s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_sounds_stop(void *, s32);
extern u8 *moby_spawn_us(s32, s32);
extern void moby_follow_parent(void *, void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x34];
    /* 0x34 */ u16 unk_34;
} TyhrranoidTwoEyedUpdateAndTyhrranoidTwoEyedInitData;


/* Initialises a walker-type moby: fills its state block with default movement and animation
 * parameters, calls walker_set_params, then either starts a pending action (moby_set_state) or sets
 * up its idle state. Returns a state value. */
s32 tyhrranoid_two_eyed_init_us(struct Moby *o) {
    struct TyhrranoidTwoEyedVars *st;
    struct Moby *v;
    TyhrranoidClassInterface *r;
    TyhrranoidTwoEyedUpdateAndTyhrranoidTwoEyedInitData *p;
    s32 t;
    s32 w;
    s16 h;

    st = o->pvar;
    if (rand_below_us(2) != 0) {
        o->mode_flags |= 0x8000;
    }
    o->scale = o->pclass->scale;
    st->position = o->position;
    st->ignore_hero_state = o->position;
    st->unk_318 = rand_range_signed_us(0.0f, 20.0f) * 0.017453292f;
    path_node_collect(o, st->unk_3F0, 0xC, st->unk_36C);
    st->unk_1D7 = 1;
    st->unk_170 = 0x1B;
    st->unk_1A8 = 7;
    st->unk_190 = 0.5f;
    st->unk_194 = 0.5f;
    st->unk_19C = 0.15f;
    if (rand_below_us(2) != 0) {
        st->unk_1D3 = 0x11;
        st->unk_1D2 = 0xB;
        st->unk_176 = 0;
    } else {
        st->unk_176 = 1;
        st->unk_1D3 = 0x13;
        st->unk_1D2 = 0xA;
    }
    st->unk_17C = 0.25f;
    st->unk_180 = 0.016666668f;
    st->unk_184 = 0.0069444445f;
    st->unk_188 = 0.009722222574055195f;
    st->unk_18C = 0.00055555557f;
    st->unk_1DB = 0xFF;
    st->unk_1D8 = 0;
    st->unk_1D9 = 0;
    st->unk_1DA = 0;
    st->unk_1A0 = o->position.z - 10.0f;
    st->unk_78 = 0.5f;
    st->full_7C = 1.0f;
    st->full_210 = 1.0f;
    st->unk_70 = 0.45f;
    st->unk_74 = 0.25f;
    st->unk_80 = 1.3089969158172607f;
    st->unk_A0 = 0.3490658402442932f;
    st->unk_9C = 0.0013888889f;
    walker_set_params(o, 0.0022222223f, 0.083333336f, 0.0034906587f, 0.10471976548433304f);
    st->damage.unk_28 = 0x14;
    st->damage.unk_2A = 0xE;
    if (st->damage.max_health == 0) {
        st->damage.health = 1.0f;
        st->damage.max_health = 1;
    }
    st->damage.aim_height = 0.5f;
    st->damage.unk_08 = 0;
    st->damage.unk_09 = 1;
    st->damage.life_state = 1;
    st->damage.unk_2E = 0;
    st->damage.infected = 0;
    st->timer_2F0 = 0;
    st->timer_2F4 = 0;
    st->unk_2F8 = 0;
    st->unk_340 = 0;
    st->unk_35C = 0;
    t = 0;
    w = st->unk_250;
    if (w > 0) {
        r = class_vtable_get_kind0(0x19E1, 0x6C);
        st->unk_250 = -1;
        t = 1;
        if (o->cur_seq != 5) {
            moby_anim_blend_us(o, 5, 0, 0);
        }
        st->unk_25E = 0x1A;
        st->unk_25F = 6;
        r->unk_00(o);
    } else if (st->unk_350 != 0) {
        moby_set_state(o, 0x18, 5);
        o->mode_flags = (o->mode_flags | 0x41) & 0xEFFF;
        o->collision = 0;
        moby_sounds_stop(o, 1);
        p = st->unk_360;
        if (p != 0) {
            p->unk_34 |= 0x41;
            ((struct TyhrranoidTwoEyedRecord *)st->unk_360)->unk_34 &= 0xEFFF;
            ((struct TyhrranoidTwoEyedRecord *)st->unk_360)->unk_98 = 0;
            moby_sounds_stop(st->unk_360, 1);
        }
    } else {
        w = st->linked_index;
        if (w != -1) {
            v = (struct Moby *)(moby_array_base_veldin_us + (w << 8));
            h = v->oclass;
            if (h == 0x19B1 || h == 0x1AB4) {
                t = 1;
            }
            moby_set_state(o, 3, 0);
            if (o->cur_seq != 5) {
                moby_anim_blend_us(o, 5, rand_int_us(0, 5), 0);
            }
        } else {
            moby_set_state(o, 7, 1);
            if (o->cur_seq != 0x12) {
                moby_anim_blend_us(o, 0x12, rand_int_us(0, 10), 0);
            }
        }
    }
    if ((level_current_us == 1 || level_current_us == 0x60) && t == 0) {
        st->unk_360 = moby_spawn_us(0x1AA2, 0x80);
        moby_follow_parent(st->unk_360, o);
        st->unk_240 = st->unk_360;
    }
    return 0;
}
/* localdecomp:end func_L01_003554D8 */
