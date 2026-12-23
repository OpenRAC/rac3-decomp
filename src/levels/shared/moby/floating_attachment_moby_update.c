#include "common.h"
#include "names/levels/data_02.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"

typedef struct FloatingAttachmentVars {
    /* 0x00 */ s32 id0;
    /* 0x04 */ s32 id1;
    /* 0x08 */ s32 flags;
    /* 0x0C */ s16 level;
    /* 0x0E */ s16 active;
    /* 0x10 */ f32 angles[3];
    /* 0x1C */ s32 mode;
    /* 0x20 */ f32 firstAngle;
    /* 0x24 */ f32 firstVelocity;
    /* 0x28 */ f32 secondAngle;
    /* 0x2C */ f32 secondVelocity;
    /* 0x30 */ f32 firstSpeed;
    /* 0x34 */ f32 firstStep;
    /* 0x38 */ f32 secondSpeed;
    /* 0x3C */ f32 secondStep;
    /* 0x40 */ u8 entries[0x4A];
    /* 0x8A */ u8 present;
    /* 0x8B */ u8 pad8B[2];
    /* 0x8D */ u8 update;
} FloatingAttachmentVars;

/* localdecomp:start func_L02_0031ABF8 */
extern s32 current_chunk[];
extern void moby_build_attachment_transforms(void *, void *, s32, s32, s32, s32, s32, s32);
extern void moby_remove(void *);
extern void mat3_from_euler_vu0(void *, void *);
extern f32 fast_sin(f32);
extern void moby_bob(void *, f32 *, f32 *, f32, f32, f32);
extern void moby_wobble(void *, f32 *, f32 *, f32, f32, f32);
extern void matrix_multiply(void *, void *, void *);
extern void matrix_to_angles(void *, void *);
extern void moby_attachments_place(void *, void *);

/* Update function of a moving moby with attached parts. On the first frame it builds the
   attachments; after that, while its level chunk is current, it bobs, wobbles and spins (either
   itself or every attachment transform) and places the parts. */
void floating_attachment_moby_update(char *moby)
{
    float spin_step[4];
    char spin_matrix[48];
    FloatingAttachmentVars *pvars = *(FloatingAttachmentVars **)(moby + 0x68);
    int i;
    int is_last;

    switch (*(unsigned char *)(moby + 0x20)) {
    case 0:
        /* Both ids are -1: nothing to attach, so it stays in state 0. */
        if (*(long *)pvars == -1)
            break;
        {
            int alpha = 255;
            *(unsigned char *)(moby + 0x30) = alpha;
        }
        moby_build_attachment_transforms(moby, pvars->entries, 0x50, pvars->id1, pvars->id0, pvars->flags, 7, 0);
        if (!pvars->present) {
            moby_remove(moby);
            break;
        }
        if (!pvars->mode) {
            pvars->update = 1;
            *(unsigned short *)(moby + 0x34) |= 0x104;
            mat3_from_euler_vu0(moby + 0xC0, moby + 0xF0);
        }
        if (pvars->firstAngle != 0.0f)
            pvars->firstAngle *= 0.017453292f;
        pvars->firstVelocity = fast_sin(pvars->firstAngle) * pvars->firstSpeed;
        pvars->active = 1;
        moby[0x20] = 1;
        break;
    case 1:
        if (!pvars->active)
            break;
        if (current_chunk[0] != pvars->level)
            break;
        if (pvars->firstStep > 0.0f)
            moby_bob(moby, &pvars->firstAngle, &pvars->firstVelocity, pvars->firstSpeed,
                              pvars->firstStep * 0.017453292f * 0.020000001f, -1.0f);
        if (pvars->secondStep > 0.0f) {
            moby_wobble(moby, &pvars->secondAngle, &pvars->secondVelocity,
                              pvars->secondSpeed * 0.017453292f,
                              pvars->secondStep * 0.017453292f * 0.020000001f, 0.0069813174f);
            if (pvars->update)
                mat3_from_euler_vu0(moby + 0xC0, moby + 0xF0);
        }
        if (!pvars->mode) {
            spin_step[0] = pvars->angles[0] * 0.017453292f * 0.020000001f;
            spin_step[1] = pvars->angles[1] * 0.017453292f * 0.020000001f;
            spin_step[2] = pvars->angles[2] * 0.017453292f * 0.020000001f;
            mat3_from_euler_vu0(spin_matrix, spin_step);
            matrix_multiply(moby + 0xC0, moby + 0xC0, spin_matrix);
            if (pvars->secondStep > 0.0f)
                matrix_to_angles(moby + 0xC0, moby + 0xF0);
        } else {
            spin_step[0] = pvars->angles[0] * 0.017453292f * 0.020000001f;
            spin_step[1] = pvars->angles[1] * 0.017453292f * 0.020000001f;
            spin_step[2] = pvars->angles[2] * 0.017453292f * 0.020000001f;
            mat3_from_euler_vu0(spin_matrix, spin_step);
            i = 0;
            do {
                matrix_multiply(pvars->entries + i * 0x50, pvars->entries + i * 0x50, spin_matrix);
                is_last = *(unsigned char *)(pvars->entries + i * 0x50 + 0x4A);
                i++;
            } while (is_last != 1);
        }
        moby_attachments_place(moby, pvars->entries);
        break;
    }
}
/* localdecomp:end func_L02_0031ABF8 */
