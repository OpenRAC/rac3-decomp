#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

extern s32 mp_alternate_reaction_basis;
__asm__(".extern mp_alternate_reaction_basis, 16");
extern void mp_scale_vector_xyz(f32 *, void *, f32);

/* localdecomp:start mp_orient_reaction_axis */
/* mp_orient_reaction_axis: Set the output axis to the default vertical direction when the
   alternate basis is disabled. Negate the axis when the sign flag is zero. The position
   argument is unused. */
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
    u8 p0[7]; u8 pendingSequence; u8 p8[9]; u8 lightSequence; u8 heavySequence; u8 p13; u8 progress; u8 p15; u8 mode4Sequence; u8 mode5Sequence; u8 p18[4];
    f32 horizontalSpeed; f32 verticalSpeed; f32 horizontalAccel; f32 verticalAccel; f32 extraAccel; f32 initialFactor; f32 currentFactor; u16 reactionFlags; u8 p3A[0x12];
    f32 activeHorizontalAccel; f32 activeVerticalAccel; f32 firstLimit; u8 p58[8]; f32 secondLimit; f32 directionCode; u8 p68[4]; s8 lightLimitA; s8 lightLimitB; s8 heavyLimitA; s8 heavyLimitB;
    u8 p70[2]; s8 alternateLimitA; s8 alternateLimitB; u8 p74[2]; u8 suppressLimits; u8 p77; u8 lightFrame; u8 heavyFrame; u8 mode4Frame; u8 p7B[5];
    f32 velocityX; f32 velocityY; f32 velocityZ; u8 p8C[4]; f32 mode5AngleStep; f32 mode5AngleLimit;
} MobyReaction;
typedef struct { u8 p0[0x1C]; f32 *factor; } ReactionSource;
typedef struct {
    u8 p0[0x34]; u16 flags; u8 p36[0xE]; f32 blend; u8 p48[4]; f32 blendStep; u8 p50[0x18]; ReactionSource *reactionSource; u8 p6C[0x2C]; s32 modeData;
} ReactingMoby;
extern s32 mp_alternate_reaction_basis_0029B3A0;
extern void mp_pack_scaled_vector(void *, void *);
extern f32 func_002802B0(void *, void *);
extern s32 mp_steer_reaction_direction(void *, f32 *, f32 *, f32, f32, f32);
extern f32 func_00280320(f32 *);
extern s32 mp_pick_reaction_sequence();
extern void mp_read_reaction_sequence();
extern f32 func_002804C8(f32, f32);
extern void func_00280400(void);
typedef struct { f32 x, y, z, w; } ReactionVector;
typedef int Q_3C0188 __attribute__((mode(TI)));
extern void mp_blend_moby_animation(void *, s32, s32, s32);
extern f32 func_00280980(f32, f32);
extern void mp_start_moby_colour_timer(void *, void *);
extern void func_002803B0(void *, void *, f32);
extern f32 func_002802F0(void *);
extern void mp_scale_vector_xyz(f32 *, void *, f32);
extern void mp_orient_reaction_axis(void *, f32 *, s32);



/* mp_start_moby_reaction: Select a reaction by mode and optional sequence index, then update
   the moby's animation, colour timer and motion state. The direction is adjusted in place.
   Return 1 on selection or 0 if unavailable. */
s32 mp_start_moby_reaction(ReactingMoby *moby, MobyReaction *reaction, f32 *direction, s32 mode, s32 sequence) {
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

    factor = moby->reactionSource->factor;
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
            moby->blend = moby->blendStep;
        } else if (mp_pick_reaction_sequence((void *)moby, 0, &chosenSequence, &horizontalSpeed, &verticalSpeed, &horizontalAccel, &verticalAccel, &firstLimit, &secondLimit, &extraAccel, &reaction->lightFrame)) {
            mp_blend_moby_animation(moby, chosenSequence, reaction->lightFrame, 2);
            moby->blend = moby->blendStep;
        } else if (!mp_pick_reaction_sequence((void *)moby, 1, &chosenSequence, &horizontalSpeed, &verticalSpeed, &horizontalAccel, &verticalAccel, &firstLimit, &secondLimit, &extraAccel, &reaction->lightFrame)) {
            if (reaction->lightSequence != 0xFF) {
                horizontalSpeed *= 0.5f;
                verticalSpeed *= 0.5f;
                firstLimit = reaction->lightLimitA;
                secondLimit = reaction->lightLimitB;
                mp_blend_moby_animation(moby, reaction->lightSequence, reaction->lightFrame, 2);
                moby->blend = moby->blendStep;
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
            moby->blend = moby->blendStep;
        } else if (mp_pick_reaction_sequence((void *)moby, 1, &chosenSequence, &horizontalSpeed, &verticalSpeed, &horizontalAccel, &verticalAccel, &firstLimit, &secondLimit, &extraAccel, &reaction->heavyFrame)) {
            mp_blend_moby_animation(moby, chosenSequence, reaction->heavyFrame, 2);
            moby->blend = moby->blendStep;
        } else if (mp_pick_reaction_sequence((void *)moby, 0, &chosenSequence, &horizontalSpeed, &verticalSpeed, &horizontalAccel, &verticalAccel, &firstLimit, &secondLimit, &extraAccel, &reaction->heavyFrame)) {
            mp_blend_moby_animation(moby, chosenSequence, reaction->heavyFrame, 2);
            moby->blend = moby->blendStep;
        } else if (reaction->heavySequence != 0xFF) {
            horizontalSpeed *= 0.75f;
            verticalSpeed *= 0.75f;
            firstLimit = reaction->heavyLimitA;
            secondLimit = reaction->heavyLimitB;
            mp_blend_moby_animation(moby, reaction->heavySequence, reaction->heavyFrame, 2);
            moby->blend = moby->blendStep;
        } else {
            selected = 0;
        }
        break;
    case 6:
        reaction->pendingSequence = 0xFF;
        if (sequence != -1) {
            mp_read_reaction_sequence(moby, sequence, &horizontalSpeed, &verticalSpeed, &horizontalAccel, &verticalAccel, &firstLimit, &secondLimit, &extraAccel, &startFrames[0]);
            mp_blend_moby_animation(moby, chosenSequence, 0, 2);
            moby->blend = moby->blendStep;
        } else if (mp_pick_reaction_sequence((void *)moby, 5, &chosenSequence, &horizontalSpeed, &verticalSpeed, &horizontalAccel, &verticalAccel, &firstLimit, &secondLimit, &extraAccel, &startFrames[0])) {
            mp_blend_moby_animation(moby, chosenSequence, 0, 2);
            moby->blend = moby->blendStep;
        } else {
            selected = 0;
        }
        break;
    case 4:
        reaction->pendingSequence = 0xFF;
        reaction->reactionFlags |= 1;
        moby->modeData = 0;
        moby->flags &= 0xEFFF;
        if (sequence != -1) {
            mp_read_reaction_sequence(moby, sequence, &horizontalSpeed, &verticalSpeed, &horizontalAccel, &verticalAccel, &firstLimit, &secondLimit, &extraAccel, &reaction->mode4Frame);
            mp_blend_moby_animation(moby, chosenSequence, reaction->mode4Frame, 2);
            moby->blend = moby->blendStep;
        } else if (mp_pick_reaction_sequence((void *)moby, 3, &chosenSequence, &horizontalSpeed, &verticalSpeed, &horizontalAccel, &verticalAccel, &firstLimit, &secondLimit, &extraAccel, &reaction->mode4Frame)) {
            mp_blend_moby_animation(moby, chosenSequence, reaction->mode4Frame, 2);
            moby->blend = moby->blendStep;
        } else if (reaction->mode4Sequence != 0xFF) {
            firstLimit = reaction->alternateLimitA;
            secondLimit = reaction->alternateLimitB;
            mp_blend_moby_animation(moby, reaction->mode4Sequence, reaction->mode4Frame, 2);
            moby->blend = moby->blendStep;
        } else {
            selected = 0;
        }
        break;
    case 5:
        reaction->pendingSequence = 0xFF;
        reaction->reactionFlags |= 2;
        moby->modeData = 0;
        moby->flags &= 0xEFFF;
        if (sequence != -1) {
            mp_read_reaction_sequence(moby, sequence, &horizontalSpeed, &verticalSpeed, &horizontalAccel, &verticalAccel, &firstLimit, &secondLimit, &extraAccel, &startFrames[1]);
            mp_blend_moby_animation(moby, chosenSequence, 0, 2);
            moby->blend = moby->blendStep;
        } else if (mp_pick_reaction_sequence((void *)moby, 4, &chosenSequence, &horizontalSpeed, &verticalSpeed, &horizontalAccel, &verticalAccel, &firstLimit, &secondLimit, &extraAccel, &startFrames[1])) {
            mp_blend_moby_animation(moby, chosenSequence, 0, 2);
            moby->blend = moby->blendStep;
        } else if (reaction->mode5Sequence != 0xFF) {
            horizontalSpeed *= 1.5f;
            verticalSpeed *= 1.5f;
            firstLimit = reaction->alternateLimitA;
            secondLimit = reaction->alternateLimitB;
            mp_blend_moby_animation(moby, reaction->mode5Sequence, 0, 2);
            moby->blend = moby->blendStep;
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
