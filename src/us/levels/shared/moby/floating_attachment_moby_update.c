#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/moby_types.h"


/* localdecomp:start func_L02_0031A438 */
extern s32 current_chunk_florana_us[];
extern void moby_build_attachment_transforms(void *, void *, s32, s32, s32, s32, s32, s32);
extern void moby_remove_us(void *);
extern void mat3_from_euler_vu0_us(void *, void *);
extern f32 fast_sin_us(f32);
extern void moby_bob(void *, f32 *, f32 *, f32, f32, f32);
extern void moby_wobble(void *, f32 *, f32 *, f32, f32, f32);
extern void matrix_multiply_us(void *, void *, void *);
extern void matrix_to_angles_us(void *, void *);
extern void moby_attachments_place(void *, void *);


/* Steps a moby that draws an object with up to two rotating angles: state 0 sets up attachments
 * (probably BuildObjectAttachmentTransforms) or removes it, state 1 advances the angles and
 * rebuilds the rotation matrices for the moby and its entries. */
void floating_attachment_moby_update_us(struct Moby *self)
{
    float angles[4];
    char mat[48];
    FloatingAttachmentVars *st = self->pvar;
    int i;
    int last;

    switch (self->state) {
    case 0:
        if (*(long *)st == -1)
            break;
        {
            int alpha = 255;
            self->update_dist = alpha;
        }
        moby_build_attachment_transforms(self, st->entries, 0x50, st->id1, st->id0, st->flags, 7, 0);
        if (!st->present) {
            moby_remove_us(self);
            break;
        }
        if (!st->mode) {
            st->update = 1;
            self->mode_flags |= 0x104;
            mat3_from_euler_vu0_us(self->matrix, &self->rotation);
        }
        if (st->firstAngle != 0.0f)
            st->firstAngle *= DEG_TO_RAD(1.0f);
        st->firstVelocity = fast_sin_us(st->firstAngle) * st->firstSpeed;
        st->active = 1;
        self->state = 1;
        break;
    case 1:
        if (!st->active)
            break;
        if (current_chunk_florana_us[0] != st->level)
            break;
        if (st->firstStep > 0.0f)
            moby_bob(self, &st->firstAngle, &st->firstVelocity, st->firstSpeed,
                              st->firstStep * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME, -1.0f);
        if (st->secondStep > 0.0f) {
            moby_wobble(self, &st->secondAngle, &st->secondVelocity,
                              st->secondSpeed * DEG_TO_RAD(1.0f),
                              st->secondStep * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(20.0f) * NTSC_FRAME_TIME);
            if (st->update)
                mat3_from_euler_vu0_us(self->matrix, &self->rotation);
        }
        if (!st->mode) {
            angles[0] = st->angles[0] * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME;
            angles[1] = st->angles[1] * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME;
            angles[2] = st->angles[2] * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME;
            mat3_from_euler_vu0_us(mat, angles);
            matrix_multiply_us(self->matrix, self->matrix, mat);
            if (st->secondStep > 0.0f)
                matrix_to_angles_us(self->matrix, &self->rotation);
        } else {
            angles[0] = st->angles[0] * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME;
            angles[1] = st->angles[1] * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME;
            angles[2] = st->angles[2] * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME;
            mat3_from_euler_vu0_us(mat, angles);
            i = 0;
            do {
                matrix_multiply_us(st->entries + i * 0x50, st->entries + i * 0x50, mat);
                last = ((FloatingAttachmentMobyUpdateEntryEntry *)st->entries)[i].unk_4A;
                i++;
            } while (last != 1);
        }
        moby_attachments_place(self, st->entries);
        break;
    }
}
/* localdecomp:end func_L02_0031A438 */
