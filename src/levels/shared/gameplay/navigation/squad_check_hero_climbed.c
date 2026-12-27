#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/shared_gameplay_records.h"


/* localdecomp:start func_L39_00558E68 */
extern u8 hero_value_decode_table[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} ClimbWatchHeroUnk2524;

typedef struct {
    /* 0x0000 */ u8 unk_00[0x14B8];
    /* 0x14B8 */ f32 unk_14B8;
    /* 0x14BC */ u8 p1[0x19E4 - 0x14BC];
    /* 0x19E4 */ u8 unk_19E4;
    /* 0x19E5 */ u8 p2[0x2524 - 0x19E5];
    /* 0x2524 */ u8 *unk_2524;
} ClimbWatchHero;
typedef struct {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ ClimbWatchHero *g;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ u8 p1[0x40];
    /* 0x50 */ u8 unk_50[8];
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ u8 unk_60[8];
    /* 0x68 */ f32 unk_68;
} ClimbWatchSquadVars;
typedef union {
    u8 b[8];
    u32 w[2];
} ClimbStateDecodeBuf;
/* Watches the hero for the squad: once he is in state 7 (protected value +0x19E4) with +0x14B8
   above 6, remembers where he was; when that state ends, returns 1 if he is now more than 6
   higher than the remembered point. */
s32 squad_check_hero_climbed(struct Moby *controller) {
    ClimbWatchSquadVars *vars = controller->pvar;
    ClimbStateDecodeBuf buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 mm;
    s32 i;
    u8 *d;
    u8 *state_handle;
    u32 state;
    u32 a2;
    u32 b2;
    s32 n2;
    s32 k2;
    s32 mm2;
    s32 i2;
    u8 *d2;
    u8 *state_handle_2;
    u32 state_2;

    state_handle = &vars->g->unk_19E4;
    if (*state_handle == 0) {
        state = 0;
    } else {
        n = *state_handle;
        k = ((u32)state_handle - n) & 7;
        mm = n + 1;
        d = buf.b;
        for (i = 0; i < 40; i += 5) {
            *d++ = hero_value_decode_table[mm + ((k + i) & 7) * 255];
        }
        a = buf.w[0] ^ (u32)state_handle;
        b = buf.w[1] ^ a;
        buf.w[0] = a;
        buf.w[1] = b;
        state = b;
    }
    if ((state ^ 7) == 0 && vars->g->unk_14B8 > 6.0f) {
        if (vars->unk_0C == 0) {
            *(vu0_q *)vars->unk_50 = ((ClimbWatchHeroUnk2524 *)vars->g->unk_2524)->unk_10;
            vars->unk_0C = 1;
        }
    }
    if (vars->unk_0C != 0) {
        state_handle_2 = &vars->g->unk_19E4;
        if (*state_handle_2 == 0) {
            state_2 = 0;
        } else {
            n2 = *state_handle_2;
            k2 = ((u32)state_handle_2 - n2) & 7;
            mm2 = n2 + 1;
            d2 = buf.b;
            for (i2 = 0; i2 < 40; i2 += 5) {
                *d2++ = hero_value_decode_table[mm2 + ((k2 + i2) & 7) * 255];
            }
            a2 = buf.w[0] ^ (u32)state_handle_2;
            b2 = buf.w[1] ^ a2;
            buf.w[0] = a2;
            buf.w[1] = b2;
            state_2 = b2;
        }
        if ((state_2 ^ 7) != 0) {
            vars->unk_0C = 0;
            *(vu0_q *)vars->unk_60 = ((ClimbWatchHeroUnk2524 *)vars->g->unk_2524)->unk_10;
            if (vars->unk_68 - vars->unk_58 > 6.0f) {
                return 1;
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L39_00558E68 */

/* localdecomp:start func_L39_00559018 */

typedef struct {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ f32 height;
} SquadUpdateGroundHeightRecordUnk2524;

typedef struct {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ u8 *g;
    /* 0x0C */ u8 p1[0x70];
    /* 0x7C */ f32 height;
} GroundHeightSquadVars;
/* Updates the squad's reference ground height (pvars +0x7C) from the hero: usually the hero
   moby's z. While the hero's state type is 4 (and the state is not 0x83) and +0x14B8 is at most
   6.5, it follows hero +0x2A8 instead, ignoring changes under 0.5 and snapping back to the
   moby's z after a drop of more than 10. */
void squad_update_ground_height(struct Moby *controller) {
    GroundHeightSquadVars *vars = controller->pvar;
    ClimbStateDecodeBuf buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 mm;
    s32 i;
    u8 *d;
    u8 *state_type_handle;
    u8 *state_handle;
    s32 n2;
    s32 k2;
    s32 mm2;
    s32 i2;
    u8 *d2;
    u32 a2;
    u32 b2;
    u32 state;
    u32 state_type;
    f32 new_height;
    f32 old_height;
    u8 use_hero_z;

    state_type_handle = vars->g + 0x19E6;
    if (*state_type_handle == 0) {
        state_type = 0;
    } else {
        n = *state_type_handle;
        k = ((u32)state_type_handle - n) & 7;
        mm = n + 1;
        d = buf.b;
        for (i = 0; i < 40; i += 5) {
            *d++ = hero_value_decode_table[mm + ((k + i) & 7) * 255];
        }
        a = buf.w[0] ^ (u32)state_type_handle;
        b = buf.w[1] ^ a;
        buf.w[0] = a;
        buf.w[1] = b;
        state_type = b;
    }
    use_hero_z = (state_type ^ 4) != 0;
    if (!use_hero_z) {
        state_handle = vars->g + 0x19E4;
        if (*state_handle == 0) {
            state = 0;
        } else {
            n2 = *state_handle;
            k2 = ((u32)state_handle - n2) & 7;
            mm2 = n2 + 1;
            d2 = buf.b;
            for (i2 = 0; i2 < 40; i2 += 5) {
                *d2++ = hero_value_decode_table[mm2 + ((k2 + i2) & 7) * 255];
            }
            a2 = buf.w[0] ^ (u32)state_handle;
            b2 = buf.w[1] ^ a2;
            buf.w[0] = a2;
            buf.w[1] = b2;
            state = b2;
        }
        use_hero_z = (state ^ 0x83) == 0;
    }
    if (use_hero_z) {
        vars->height = ((SquadUpdateGroundHeightRecordUnk2524 *)((struct SquadUpdateGroundHeightRecord *)vars->g)->unk_2524)->height;
    } else {
        if (((struct SquadUpdateGroundHeightRecord *)vars->g)->unk_14B8 > 6.5f) {
            vars->height = ((SquadUpdateGroundHeightRecordUnk2524 *)((struct SquadUpdateGroundHeightRecord *)vars->g)->unk_2524)->height;
        } else {
            new_height = ((struct SquadUpdateGroundHeightRecord *)vars->g)->height;
            old_height = vars->height;
            if (__builtin_fabsf(new_height - old_height) < 0.5f) {
            } else if (old_height - new_height > 10.0f) {
                vars->height = ((SquadUpdateGroundHeightRecordUnk2524 *)((struct SquadUpdateGroundHeightRecord *)vars->g)->unk_2524)->height;
            } else {
                vars->height = new_height;
            }
        }
    }
}
/* localdecomp:end func_L39_00559018 */
