#include "common.h"
#include "structs/moby.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 mp_alternate_reaction_basis;
__asm__(".extern mp_alternate_reaction_basis, 16");
extern void mp_scale_vector_xyz(f32 *, void *, f32);

/* localdecomp:start mp_orient_reaction_axis */
/*
 * Set the output axis to the default vertical direction when the alternate basis is disabled.
 * Negate the axis when the sign flag is zero. The position argument is unused.
 */
void mp_orient_reaction_axis(void *unusedPosition, f32 *axis, s32 keepSign) {
    if (mp_alternate_reaction_basis == 0) {
        __asm__ __volatile__(
            "vmr32.xyzw $vf1, $vf0\n\t"
            "sqc2 $vf1, 0(%0)"
            : : "r"(axis) : "memory");
    }
    if (keepSign == 0) {
        mp_scale_vector_xyz(axis, axis, -1.0f);
    }
}
/* localdecomp:end mp_orient_reaction_axis */
LINKER_REMNANT("asm/mp_core/remnants", func_0029B2C0);
/* localdecomp:start mp_start_moby_reaction */
#include "vu0.h"
extern f32 mp_moby_direction_z(void *, void *, s32);
typedef struct {
    /* 0x00 */ u8 unk_00[7];
    /* 0x07 */ u8 pendingSequence;
    /* 0x08 */ u8 unk_08[9];
    /* 0x11 */ u8 lightSequence;
    /* 0x12 */ u8 heavySequence;
    /* 0x13 */ u8 unk_13;
    /* 0x14 */ u8 progress;
    /* 0x15 */ u8 unk_15;
    /* 0x16 */ u8 mode4Sequence;
    /* 0x17 */ u8 mode5Sequence;
    /* 0x18 */ u8 unk_18[4];
    /* 0x1C */ f32 horizontalSpeed;
    /* 0x20 */ f32 verticalSpeed;
    /* 0x24 */ f32 horizontalAccel;
    /* 0x28 */ f32 verticalAccel;
    /* 0x2C */ f32 extraAccel;
    /* 0x30 */ f32 initialFactor;
    /* 0x34 */ f32 currentFactor;
    /* 0x38 */ u16 reactionFlags;
    /* 0x3A */ u8 unk_3A[0x12];
    /* 0x4C */ f32 activeHorizontalAccel;
    /* 0x50 */ f32 activeVerticalAccel;
    /* 0x54 */ f32 firstLimit;
    /* 0x58 */ u8 unk_58[8];
    /* 0x60 */ f32 secondLimit;
    /* 0x64 */ f32 directionCode;
    /* 0x68 */ u8 unk_68[4];
    /* 0x6C */ s8 lightLimitA;
    /* 0x6D */ s8 lightLimitB;
    /* 0x6E */ s8 heavyLimitA;
    /* 0x6F */ s8 heavyLimitB;
    /* 0x70 */ u8 unk_70[2];
    /* 0x72 */ s8 alternateLimitA;
    /* 0x73 */ s8 alternateLimitB;
    /* 0x74 */ u8 unk_74[2];
    /* 0x76 */ u8 suppressLimits;
    /* 0x77 */ u8 unk_77;
    /* 0x78 */ u8 lightFrame;
    /* 0x79 */ u8 heavyFrame;
    /* 0x7A */ u8 mode4Frame;
    /* 0x7B */ u8 unk_7B[5];
    /* 0x80 */ f32 velocityX;
    /* 0x84 */ f32 velocityY;
    /* 0x88 */ f32 velocityZ;
    /* 0x8C */ u8 unk_8C[4];
    /* 0x90 */ f32 mode5AngleStep;
    /* 0x94 */ f32 mode5AngleLimit;
} MobyReaction;
typedef struct {
    /* 0x00 */ u8 unk_00[0x1C];
    /* 0x1C */ f32 *factor;
} ReactionSource;
extern s32 mp_alternate_reaction_basis_0029B3A0;
extern void mp_pack_scaled_vector(void *, void *);
extern f32 func_002802B0(void *, void *);
extern s32 mp_steer_reaction_direction(void *, f32 *, f32 *, f32, f32, f32);
extern f32 func_00280320(f32 *);
extern s32 mp_pick_reaction_sequence();
extern void mp_read_reaction_sequence();
extern f32 func_002804C8(f32, f32);
extern void func_00280400(void);
extern void mp_blend_moby_animation(void *, s32, s32, s32);
extern f32 func_00280980(f32, f32);
extern void mp_start_moby_colour_timer(void *, void *);
extern void func_002803B0(void *, void *, f32);
extern f32 func_002802F0(void *);
extern void mp_orient_reaction_axis(void *, f32 *, s32);


/*
 * Select a reaction by mode and optional sequence index, then update the moby's animation, colour
 * timer and motion state. The direction is adjusted in place. Return 1 on selection or 0 if
 * unavailable.
 */
s32 mp_start_moby_reaction(struct Moby *moby, MobyReaction *reaction, f32 *direction, s32 mode, s32 sequence) {
    u8 startFrames[2];
    f32 axis[4] __attribute__((aligned(16)));
    f32 projected[4] __attribute__((aligned(16)));
    f32 reverseDirection[4] __attribute__((aligned(16)));
    f32 horizontalSpeed;
    f32 verticalSpeed;
    f32 horizontalAccel;
    f32 verticalAccel;
    f32 firstLimit;
    f32 secondLimit;
    f32 extraAccel;
    s32 chosenSequence;
    s32 selected;
    f32 *factor;

    factor = ((ReactionSource *)moby->pvar)->factor;
    /* An explicit sequence bypasses the search by reaction type. */
    if (sequence != -1) {
        chosenSequence = sequence;
    }
    horizontalAccel = reaction->horizontalAccel;
    verticalAccel = reaction->verticalAccel;
    horizontalSpeed = reaction->horizontalSpeed;
    verticalSpeed = reaction->verticalSpeed;
    extraAccel = reaction->extraAccel;
    if (factor != 0) {
        reaction->initialFactor = *factor;
        reaction->currentFactor = *factor;
    }
    reaction->progress = 0;
    selected = 1;
    switch (mode) {
    case 1:
    default:
        selected = 0;
        reaction->pendingSequence = 0xFF;
        break;
    /* The light fallback uses half the base speeds. */
    case 2:
        reaction->pendingSequence = 0xFF;
        if (sequence != -1) {
            mp_read_reaction_sequence(moby, sequence, &horizontalSpeed, &verticalSpeed, &horizontalAccel, &verticalAccel, &firstLimit, &secondLimit, &extraAccel, &reaction->lightFrame);
            mp_blend_moby_animation(moby, sequence, reaction->lightFrame, 2);
            moby->anim_time = moby->anim_step;
        } else if (mp_pick_reaction_sequence(moby, 0, &chosenSequence, &horizontalSpeed, &verticalSpeed, &horizontalAccel, &verticalAccel, &firstLimit, &secondLimit, &extraAccel, &reaction->lightFrame)) {
            mp_blend_moby_animation(moby, chosenSequence, reaction->lightFrame, 2);
            moby->anim_time = moby->anim_step;
        } else if (!mp_pick_reaction_sequence(moby, 1, &chosenSequence, &horizontalSpeed, &verticalSpeed, &horizontalAccel, &verticalAccel, &firstLimit, &secondLimit, &extraAccel, &reaction->lightFrame)) {
            if (reaction->lightSequence != 0xFF) {
                horizontalSpeed *= 0.5f;
                verticalSpeed *= 0.5f;
                firstLimit = reaction->lightLimitA;
                secondLimit = reaction->lightLimitB;
                mp_blend_moby_animation(moby, reaction->lightSequence, reaction->lightFrame, 2);
                moby->anim_time = moby->anim_step;
            } else {
                selected = 0;
            }
        }
        break;
    /* Try type 1, then type 0, before using the heavier fallback. */
    case 3:
        reaction->pendingSequence = 0xFF;
        if (sequence != -1) {
            mp_read_reaction_sequence(moby, sequence, &horizontalSpeed, &verticalSpeed, &horizontalAccel, &verticalAccel, &firstLimit, &secondLimit, &extraAccel, &reaction->heavyFrame);
            mp_blend_moby_animation(moby, sequence, reaction->heavyFrame, 2);
            moby->anim_time = moby->anim_step;
        } else if (mp_pick_reaction_sequence(moby, 1, &chosenSequence, &horizontalSpeed, &verticalSpeed, &horizontalAccel, &verticalAccel, &firstLimit, &secondLimit, &extraAccel, &reaction->heavyFrame)) {
            mp_blend_moby_animation(moby, chosenSequence, reaction->heavyFrame, 2);
            moby->anim_time = moby->anim_step;
        } else if (mp_pick_reaction_sequence(moby, 0, &chosenSequence, &horizontalSpeed, &verticalSpeed, &horizontalAccel, &verticalAccel, &firstLimit, &secondLimit, &extraAccel, &reaction->heavyFrame)) {
            mp_blend_moby_animation(moby, chosenSequence, reaction->heavyFrame, 2);
            moby->anim_time = moby->anim_step;
        } else if (reaction->heavySequence != 0xFF) {
            horizontalSpeed *= 0.75f;
            verticalSpeed *= 0.75f;
            firstLimit = reaction->heavyLimitA;
            secondLimit = reaction->heavyLimitB;
            mp_blend_moby_animation(moby, reaction->heavySequence, reaction->heavyFrame, 2);
            moby->anim_time = moby->anim_step;
        } else {
            selected = 0;
        }
        break;
    case 6:
        reaction->pendingSequence = 0xFF;
        if (sequence != -1) {
            mp_read_reaction_sequence(moby, sequence, &horizontalSpeed, &verticalSpeed, &horizontalAccel, &verticalAccel, &firstLimit, &secondLimit, &extraAccel, &startFrames[0]);
            mp_blend_moby_animation(moby, chosenSequence, 0, 2);
            moby->anim_time = moby->anim_step;
        } else if (mp_pick_reaction_sequence(moby, 5, &chosenSequence, &horizontalSpeed, &verticalSpeed, &horizontalAccel, &verticalAccel, &firstLimit, &secondLimit, &extraAccel, &startFrames[0])) {
            mp_blend_moby_animation(moby, chosenSequence, 0, 2);
            moby->anim_time = moby->anim_step;
        } else {
            selected = 0;
        }
        break;
    case 4:
        reaction->pendingSequence = 0xFF;
        reaction->reactionFlags |= 1;
        moby->collision = 0;
        moby->mode_flags &= 0xEFFF;
        if (sequence != -1) {
            mp_read_reaction_sequence(moby, sequence, &horizontalSpeed, &verticalSpeed, &horizontalAccel, &verticalAccel, &firstLimit, &secondLimit, &extraAccel, &reaction->mode4Frame);
            mp_blend_moby_animation(moby, chosenSequence, reaction->mode4Frame, 2);
            moby->anim_time = moby->anim_step;
        } else if (mp_pick_reaction_sequence(moby, 3, &chosenSequence, &horizontalSpeed, &verticalSpeed, &horizontalAccel, &verticalAccel, &firstLimit, &secondLimit, &extraAccel, &reaction->mode4Frame)) {
            mp_blend_moby_animation(moby, chosenSequence, reaction->mode4Frame, 2);
            moby->anim_time = moby->anim_step;
        } else if (reaction->mode4Sequence != 0xFF) {
            firstLimit = reaction->alternateLimitA;
            secondLimit = reaction->alternateLimitB;
            mp_blend_moby_animation(moby, reaction->mode4Sequence, reaction->mode4Frame, 2);
            moby->anim_time = moby->anim_step;
        } else {
            selected = 0;
        }
        break;
    case 5:
        reaction->pendingSequence = 0xFF;
        reaction->reactionFlags |= 2;
        moby->collision = 0;
        moby->mode_flags &= 0xEFFF;
        if (sequence != -1) {
            mp_read_reaction_sequence(moby, sequence, &horizontalSpeed, &verticalSpeed, &horizontalAccel, &verticalAccel, &firstLimit, &secondLimit, &extraAccel, &startFrames[1]);
            mp_blend_moby_animation(moby, chosenSequence, 0, 2);
            moby->anim_time = moby->anim_step;
        } else if (mp_pick_reaction_sequence(moby, 4, &chosenSequence, &horizontalSpeed, &verticalSpeed, &horizontalAccel, &verticalAccel, &firstLimit, &secondLimit, &extraAccel, &startFrames[1])) {
            mp_blend_moby_animation(moby, chosenSequence, 0, 2);
            moby->anim_time = moby->anim_step;
        } else if (reaction->mode5Sequence != 0xFF) {
            horizontalSpeed *= 1.5f;
            verticalSpeed *= 1.5f;
            firstLimit = reaction->alternateLimitA;
            secondLimit = reaction->alternateLimitB;
            mp_blend_moby_animation(moby, reaction->mode5Sequence, 0, 2);
            moby->anim_time = moby->anim_step;
        } else {
            selected = 0;
        }
        reaction->mode5AngleStep = 0.125663713f;
        reaction->mode5AngleLimit = 0.50265485f;
        break;
    }
    /* The colour timer also runs when the animation search fails. */
    mp_start_moby_colour_timer(moby, reaction);
    if (selected) {
        if (mode != 1) {
            if (mp_alternate_reaction_basis_0029B3A0 != 0) {
                f32 verticalScale = mp_moby_direction_z(moby, direction, 0);
                if (verticalScale < 1.0f) verticalScale = 1.0f;
                mp_orient_reaction_axis((u8 *)moby + 0x10, axis, 0);
                func_002803B0(reverseDirection, direction, -1.0f);
                mp_pack_scaled_vector(reverseDirection, &reaction->directionCode);
                {
                    f32 factor = func_002802B0(axis, direction);
                    func_002803B0(projected, axis, factor);
                }
                vec_sub_ab(direction, direction, projected);
                if (func_002802F0(direction) < 1.0f) {
                    func_002803B0(direction, direction, 1.0f);
                }
                mp_scale_vector_xyz(&reaction->velocityX, direction, horizontalSpeed);
                func_002803B0(projected, axis, -verticalSpeed * verticalScale);
                vec_add_ab(&reaction->velocityX, &reaction->velocityX, projected);
            } else {
                /* Look five units ahead and consider headings within 45 degrees. */
                mp_steer_reaction_direction(moby, direction, direction, 5.0f, 0.7853982f, 4.0f);
                if (func_00280320(direction) < 1.0f) {
                    ((void (*)(f32 *, f32 *, f32))func_00280400)(direction, direction, 1.0f);
                }
                if (direction[2] < 1.0f) {
                    direction[2] = 1.0f;
                }
                reaction->velocityX = direction[0] * horizontalSpeed;
                reaction->velocityY = direction[1] * horizontalSpeed;
                reaction->velocityZ = direction[2] * verticalSpeed;
                reaction->directionCode = func_00280980(func_002804C8(direction[0], direction[1]), 3.1415901f);
            }
            if (reaction->suppressLimits != 0 && mode < 4) {
                reaction->activeHorizontalAccel = 0.0f;
                reaction->activeVerticalAccel = 0.0f;
                reaction->firstLimit = -1.0f;
                reaction->secondLimit = -1.0f;
            } else {
                reaction->firstLimit = firstLimit;
                reaction->secondLimit = secondLimit;
                reaction->activeHorizontalAccel = horizontalAccel;
                reaction->activeVerticalAccel = verticalAccel;
                reaction->extraAccel = extraAccel;
            }
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end mp_start_moby_reaction */
