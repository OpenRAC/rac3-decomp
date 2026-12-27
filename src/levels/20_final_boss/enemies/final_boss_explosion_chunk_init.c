#include "common.h"
#include "names/levels/data_20.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"
#include "pvars/final_boss.h"
#include "structs/final_boss_records.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L20_00402308 */
extern s32 game_mode_current;
__asm__(".extern D_L20_001D6694, 16");
extern void moby_sounds_stop(void *, s32);

/* While the word at `game_mode_current` is 2, shows the moby again and restores its collision and
   class mode bit; otherwise hides it, drops its collision and stops its sounds. */
void final_boss_cutscene_prop_update_1(struct Moby *moby) {
    if (game_mode_current == 2) {
        struct MobyClass *moby_class = moby->pclass;
        u16 mode_bits = moby->mode_flags;

        mode_bits &= 0xFFBE;
        moby->mode_flags = mode_bits;
        mode_bits |= moby_class->mode_flags & 0x1000;
        moby->mode_flags = mode_bits;
        moby->collision = moby_class->collision;
    } else {
        u16 mode_bits = moby->mode_flags;

        moby->collision = 0;
        mode_bits = (mode_bits | 0x41) & 0xEFFF;
        moby->mode_flags = mode_bits;
        moby_sounds_stop(moby, 1);
    }
}
/* localdecomp:end func_L20_00402308 */

/* localdecomp:start func_L20_00402380 */
__asm__(".extern D_L20_001D6694, 16");
void moby_sounds_stop(void *, s32);

/* Same as `final_boss_cutscene_prop_update_1`: restores the moby while `game_mode_current` is 2, else hides it and
   stops its sounds. */
void final_boss_cutscene_prop_update_2(struct Moby *moby) {
    if (game_mode_current == 2) {
        struct MobyClass *moby_class = moby->pclass;
        u16 mode_bits = moby->mode_flags;
        mode_bits = mode_bits & 0xFFBE;
        moby->mode_flags = mode_bits;
        mode_bits = mode_bits | (moby_class->mode_flags & 0x1000);
        moby->mode_flags = mode_bits;
        moby->collision = moby_class->collision;
    } else {
        u16 mode_bits = moby->mode_flags;
        moby->collision = 0;
        mode_bits = (mode_bits | 0x41) & 0xEFFF;
        moby->mode_flags = mode_bits;
        moby_sounds_stop(moby, 1);
    }
}
/* localdecomp:end func_L20_00402380 */

/* localdecomp:start func_L20_004023F8 */
__asm__(".extern D_L20_001D6694, 16");

/* Same as `final_boss_cutscene_prop_update_1`: restores the moby while `game_mode_current` is 2, else hides it and
   stops its sounds. */
void final_boss_cutscene_prop_update_3(struct Moby *moby) {
    if (game_mode_current == 2) {
        struct MobyClass *moby_class = moby->pclass;
        u16 mode_bits = moby->mode_flags;
        mode_bits &= 0xFFBE;
        moby->mode_flags = mode_bits;
        mode_bits |= moby_class->mode_flags & 0x1000;
        moby->mode_flags = mode_bits;
        moby->collision = moby_class->collision;
    } else {
        u16 mode_bits = moby->mode_flags;
        moby->collision = 0;
        mode_bits = (mode_bits | 0x41) & 0xEFFF;
        moby->mode_flags = mode_bits;
        moby_sounds_stop(moby, 1);
    }
}
/* localdecomp:end func_L20_004023F8 */

/* localdecomp:start func_L20_00402470 */
__asm__(".extern D_L20_001D6694, 16");
__asm__(".extern D_L20_001D6694, 16");
void moby_sounds_stop(void *, s32);
__asm__(".extern D_L20_001D6694, 16");

/* Same as `final_boss_cutscene_prop_update_1`: restores the moby while `game_mode_current` is 2, else hides it and
   stops its sounds. */
void final_boss_cutscene_prop_update_4(struct Moby *moby) {
    if (game_mode_current == 2) {
        struct MobyClass *moby_class = moby->pclass;
        u16 mode_bits = moby->mode_flags;
        mode_bits &= 0xFFBE;
        moby->mode_flags = mode_bits;
        mode_bits |= moby_class->mode_flags & 0x1000;
        moby->mode_flags = mode_bits;
        moby->collision = moby_class->collision;
    } else {
        u16 mode_bits = moby->mode_flags;
        moby->collision = 0;
        mode_bits = (mode_bits | 0x41) & 0xEFFF;
        moby->mode_flags = mode_bits;
        moby_sounds_stop(moby, 1);
    }
}
/* localdecomp:end func_L20_00402470 */

/* localdecomp:start func_L20_004024E8 */
typedef struct {
    /* 0x00 */ f32 vec[4];
    /* 0x10 */ void *owner;
    /* 0x14 */ s32 id;
    /* 0x18 */ u8 kind;
    /* 0x19 */ u8 mode;
    /* 0x1A */ u16 classid;
    /* 0x1C */ f32 value;
    /* 0x20 */ s32 enabled;
} __attribute__((aligned(16))) Packet;
extern vu0_q final_boss_zero_vector __attribute__((section(".sdata")));
/*
 * Damages whatever is within the radius at params +0x38 of the moby, using the damage and the
 * source id.
 */
void final_boss_explosion_damage(struct Moby *moby, struct FinalBossExplosionParams *params) {
    extern void vec_set_length(void *,void *,f32);
    extern void ball_damage(void *,s32,s32,void *,f32);
    Packet damage;
    vu0_q zero_vector=final_boss_zero_vector;
    damage.id=params->unk_3C;
    damage.value=params->unk_34;
    damage.enabled=1;
    *(vu0_q *)damage.vec=zero_vector;
    damage.owner=moby;
    vec_set_length(&damage,&damage,1.0f);
    {
    s32 mode=2;
    damage.vec[3]=5627.9248046875f;
    damage.kind=3;
    damage.mode=mode;
    }
    damage.classid=moby->oclass;
    ball_damage(&moby->position,0,0,&damage,params->unk_38);
}
/* localdecomp:end func_L20_004024E8 */

/* localdecomp:start func_L20_00402598 */
void moby_follow_parent(void *, s32);
void vec_set_length(void *, void *, f32);
f32 vec_length(void *);
f32 rand_range(f32, f32);
/*
 * Initializes a newly spawned moby from a parameter block: position, velocity (direction, speed),
 * sprite, scale and chance, plus a random travel range.
 */
void final_boss_explosion_chunk_init(struct Moby *moby_arg, struct FinalBossExplosionParams *params_arg) {
    struct Moby *moby = moby_arg;
    struct FinalBossExplosionParams *params = params_arg;
    struct FinalBossExplosionChunkVars *pvars;
    moby_follow_parent(moby, 0);
    moby->position = params->position;
    pvars = moby->pvar;
    pvars->unk_18 = params->unk_4C;
    pvars->unk_1A = params->unk_4E;
    pvars->unk_14 = params->unk_24;
    pvars->unk_10 = params->unk_48;
    vec_set_length(pvars, &params->unk_10, params->unk_20);
    pvars->unk_1C = 0;
    pvars->length = vec_length(pvars);
    pvars->unk_24 = pvars->unk_14 * rand_range(6.0f, 8.0f);
    if (-1.0f == params->unk_54) {
        pvars->unk_2C = params->unk_20 * 1.6f;
    } else {
        pvars->unk_2C = params->unk_54;
    }
    moby->collision = 0;
}
/* localdecomp:end func_L20_00402598 */
