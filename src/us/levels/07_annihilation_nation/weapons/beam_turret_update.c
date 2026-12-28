#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/annihilation_nation_records.h"
#include "structs/sound.h"

/* localdecomp:start func_U_L07_003AE498 */
extern struct Hero D_001A4BE0_003AFD10;
extern u8 hero_position_us[];
extern u8 sound_slots_base_us[];
extern s32 func_U_003AED30(void *);
extern void func_U_00436AE0(void *);
extern s32 func_U_00453488(void *);
extern void func_U_004421E8(void *, s32, s32, s32);
extern s32 func_U_004537B0(void *, s32);
extern f32 func_U_0040C8F8(void *, void *);
extern void func_U_004A60E0(s32, s32, void *);
extern void func_U_004A5D68(s32);
extern f32 func_U_0040D8C0(f32, f32);
extern f32 func_U_0040D820(f32, f32);
extern f32 func_U_0040CDA0(f32, f32);
extern f32 func_U_0040D7D8(f32, f32);
extern void func_U_004460C8(char *a0, char *a1, int a2, float f12, float f13,
                              float f14, float f15);
extern void func_U_003AEEB8(struct Moby *);
extern void func_U_003AEDE0(u8 *);
extern void func_U_00403C00(void *, void *);
extern s32 func_U_0040C3A0(void *);
extern void func_U_0040CA00(void *, void *, f32);
extern void func_U_00437F58(void *, s32, void *);
extern void func_U_003A13D8(void *, void *, void *, s32, f32);
extern void func_U_00442528(void *, s32, s32);
extern void func_U_003AF0D0(struct Moby *);

static __inline__ void release_003AFD10(u8 *self, struct BeamTurretVars *p) {
    s32 index = p->unk_7C;
    if (index != -1) {
        struct SoundSlot *slot = (struct SoundSlot *)(sound_slots_base_us + index * 128);
        if (slot->owner == self && slot->state)
            func_U_004A5D68(index);
    }
    p->unk_7C = -1;
}

/* State machine of a turret that wakes when the hero comes near, turns towards him (at most 45
   degrees either side of its home yaw), charges for 60 frames and fires a beam, then recovers. It
   goes back to rest when the hero leaves its range or shape group. */
void beam_turret_update_us(struct Moby *self) {
    vu0_v4 position, direction;
    struct BeamTurretVars *p = self->pvar;
    f32 angle;

    if (func_U_003AED30(self)) {
        func_U_00436AE0(self);
        return;
    }
    switch (self->state) {
    case 1:
        if (func_U_00453488(self) && self->cur_seq != 0)
            func_U_004421E8(self, 0, 0, 10);
        if (p->zone_80 != -1 ? func_U_004537B0(hero_position_us, p->zone_80)
                                     : func_U_0040C8F8(&self->position, hero_position_us) < p->unk_84)
            func_U_00442528(self, 2, -1);
        break;
    case 2:
        if (func_U_00453488(self)) {
            s32 index = p->unk_7C;
            struct SoundSlot *slot;
            if (index == -1 || (slot = (struct SoundSlot *)(sound_slots_base_us + index * 128), slot->owner != self) || !slot->state)
                p->unk_7C = ((s32 (*)(s32, s32, void *))func_U_004A60E0)(3, 4, self);
            if (self->cur_seq != 1)
                func_U_004421E8(self, 1, 0, 0);
        }
        if (self->anim_flags & 2) {
            release_003AFD10(self, p);
            func_U_00442528(self, 4, -1);
        }
        break;
    case 3:
        if (func_U_00453488(self) && self->cur_seq != 2)
            func_U_004421E8(self, 2, 0, 0);
        if (func_U_0040D8C0(self->rotation.z, p->unk_90) <= DEG_TO_RAD(1.0f))
            func_U_00442528(self, 7, -1);
        else
            ((void (*)(void *, void *, f32, f32, f32, f32, s32))func_U_004460C8)(&self->rotation.z, &p->unk_94, p->unk_90, 0.0027777778f, 0.0027777778f, 0.5f, 0);
        break;
    case 4:
        if (func_U_00453488(self)) {
            s32 index = p->unk_7C;
            struct SoundSlot *slot;
            if (index == -1 || (slot = (struct SoundSlot *)(sound_slots_base_us + index * 128), slot->owner != self) || !slot->state)
                p->unk_7C = ((s32 (*)(s32, s32, void *))func_U_004A60E0)(0, 4, self);
            if (self->cur_seq != 2)
                func_U_004421E8(self, 2, 0, 0);
            p->timer = 60;
        }
        angle = func_U_0040D820(func_U_0040CDA0(D_001A4BE0_003AFD10.pos.x - self->position.x,
                                            D_001A4BE0_003AFD10.pos.y - self->position.y),
                              p->unk_90);
        if (angle > DEG_TO_RAD(45.0f))
            angle = DEG_TO_RAD(45.0f);
        else if (angle < -DEG_TO_RAD(45.0f))
            angle = -DEG_TO_RAD(45.0f);
        angle = func_U_0040D7D8(p->unk_90, angle);
        ((void (*)(void *, void *, f32, f32, f32, f32, s32))func_U_004460C8)(&self->rotation.z, &p->unk_94, angle, 0.0027777778f, 0.0027777778f, 0.5f, 0);
        func_U_003AEEB8(self);
        func_U_00403C00(func_U_003AEDE0, self);
        if (func_U_0040C3A0(&p->timer)) {
            release_003AFD10(self, p);
            func_U_00442528(self, 5, -1);
        } else {
            angle = func_U_0040D8C0(func_U_0040CDA0(D_001A4BE0_003AFD10.pos.x - self->position.x,
                                                D_001A4BE0_003AFD10.pos.y - self->position.y),
                                  p->unk_90);
            if (angle > 1.5707964f || p->zone_88 != -1) {
                if (func_U_004537B0(&D_001A4BE0_003AFD10.pos.x, p->zone_88))
                    break;
            } else if (func_U_0040C8F8(&self->position, &D_001A4BE0_003AFD10.pos.x) > p->unk_8C) {
            } else {
                break;
            }
            release_003AFD10(self, p);
            func_U_00442528(self, 3, -1);
        }
        break;
    case 5:
        if (func_U_00453488(self)) {
            s32 index = p->unk_7C;
            struct SoundSlot *slot;
            if (index == -1 || (slot = (struct SoundSlot *)(sound_slots_base_us + index * 128), slot->owner != self) || !slot->state)
                p->unk_7C = ((s32 (*)(s32, s32, void *))func_U_004A60E0)(1, 4, self);
            if (self->cur_seq != 3)
                func_U_004421E8(self, 3, 0, 0);
            p->timer = 60;
            func_U_0040CA00(&direction, self->matrix, 0.8333334f);
            func_U_00437F58(self, 1, &position);
            func_U_003A13D8(self, &direction, &position, 1, (f32)p->damage);
        }
        if (func_U_0040C3A0(&p->timer)) {
            release_003AFD10(self, p);
            func_U_00442528(self, 4, -1);
        }
        break;
    case 6:
        if (func_U_00453488(self)) {
            p->unk_A8 = 1;
            if (self->cur_seq != 4)
                func_U_004421E8(self, 4, 0, 0);
        }
        if (self->anim_flags & 2)
            func_U_00442528(self, 7, -1);
        break;
    case 7:
        if (func_U_00453488(self)) {
            s32 index = p->unk_7C;
            struct SoundSlot *slot;
            if (index == -1 || (slot = (struct SoundSlot *)(sound_slots_base_us + index * 128), slot->owner != self) || !slot->state)
                p->unk_7C = ((s32 (*)(s32, s32, void *))func_U_004A60E0)(3, 4, self);
            if (self->cur_seq != 0)
                func_U_004421E8(self, 0, 0, 10);
            p->timer = 10;
        }
        if (p->unk_A8)
            func_U_003AF0D0(self);
        if (func_U_0040C3A0(&p->timer)) {
            release_003AFD10(self, p);
        }
        break;
    }
}
/* localdecomp:end func_U_L07_003AE498 */
