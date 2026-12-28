#include "common.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `swinging_structure_init` in
 * src/levels/02_florana/gameplay/swamp_monster_spit_update.c. Constants changed from PAL to
 * NTSC-U: 0.01 -> 0.00833333.
 */
/* localdecomp:start func_L02_0039BA00 */
typedef struct {
    u8 pad0[4];
    s16 unk_04;
    s16 unk_06;
    float unk_08;
    float unk_0C;
    float layer[4];
    u8 pad20[0x54];
    float damping;
    u8 pad78[0x18];
    s32 unk_90;
    u8 pad94[0x10];
    s32 unk_A4;
} B_39D680;
extern s32 D_001D545C_sda_0039BA00;
__asm__(".extern D_001D545C_sda_0039BA00, 4");
extern u8 progress_flags_us[][16];
__asm__(".extern D_001BBC40, 16");
extern void joint_layer_drive(void *a, void *b, int c, float x, float y);

/* Does the one-time setup of a moby (while its state byte is 0): reads its variables, runs
 * joint_layer_drive twice, may turn it to face +-90 degrees, and sets its state to 2 or 1. */
void swinging_structure_init_us(struct Moby *self) {
    B_39D680 *p;
    float t;
    u8 st;
    float one;
    if (self->state == 0) {
        p = self->pvar;
        p->unk_0C = self->position.z;
        p->damping = 0;
        p->unk_08 = 0.00833333377f;
        one = 1.0f;
        t = p->damping;
        joint_layer_drive(self, p->layer, 0, one, t);
        p->damping = t;
        joint_layer_drive(self, p->layer, 0, one, t);
        if (p->unk_06 != 0) {
            if (p->unk_A4 == 0 || (progress_flags_us[D_001D545C_sda_0039BA00][self->mission] & 0x80) == 0) {
                if (p->unk_90 != 0) {
                    self->rotation.y = -DEG_TO_RAD(90.0f);
                    self->position.z = p->unk_0C + 10.0f;
                } else {
                    self->rotation.y = DEG_TO_RAD(90.0f);
                }
            }
            st = 2;
        } else st = 1;
        self->state = st;
    }
}
/* localdecomp:end func_L02_0039BA00 */
