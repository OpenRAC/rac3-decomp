#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"
#include "pvars/aquatos.h"
#include "structs/aquatos_records.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/sound.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L08_00330F68 */
/* KEPT: forms that the bytes need.
   - Block-scoped hero pointers keep %hi(`hero`) in $fp (GCSE copy of the HIGH).
   - func_00439418 and func_004EBE80 take fewer arguments: retail leaves the compare's -1 / 0x66 in place.
   - D_001DCE48 is a small-data array: D_001DCE48[1..3] are symbol+offset loads that gcc counts as two
     instructions (kept out of delay slots), [0] is a $gp load in the jal slot.
   - The "moving" chain in the first block is an else-if chain (more refs, so moving gets $s5).
   - The second block re-tests the seat condition inside its then-arm (retail's doubled bc1f). */
#include "vu0.h"

extern struct Hero hero;
extern u8 sound_slots_base[];
extern u8 progress_flags[];
extern s32 level_current;
extern s32 D_00142C34[];
extern u8 popup_seen_bits[];
extern u8 *D_001DF21C;
extern vu0_q *map_path_table_aquatos[];
__asm__(".extern D_001DCE58, 4");
__asm__(".extern D_001DF300, 4");
extern f32 aquatos_pod_depart_distance;
__asm__(".extern D_001DCE48, 16");
extern s32 D_001DCE48[] __attribute__((section(".sdata")));
extern u8 *cuboids_aquatos;

extern void func_003D0CE0(s32);
extern s32 func_003D0D88(s32);
extern void func_003D0DB8(s32);
extern s32 func_003F1710(void *);
extern f32 func_003F1C98(void *, void *);
extern void func_003F1DE0(f32, void *, void *);
extern f32 func_003F20D0(f32);
extern f32 func_003F2BB8(f32, f32);
extern s32 func_003F2D10(s32, s32, f32);
extern s32 func_003F2D58(s32, s32);
extern void func_00413218(s32, s32, s32, s32);
extern u8 *func_0041BBF0(s32, s32);
extern void func_0041F080(u8 *);
extern void func_00426064(u8 *);
extern void func_004279B0(u8 *, s32, s32);
extern void func_0042AFF8(f32, f32, f32, f32, void *, void *, s32);
extern void func_0042FD50(void *, void *, void *, void *);
extern void func_00439348(u8 *, u8 *);
extern void func_00439418(u8 *, s32);
extern u8 *func_0043E308(u8 *);
extern void func_0048CCE0(s32);
extern s32 func_0048D058(s32, s32, u8 *);
extern void func_004D59A0(void *, void *, s32, s32);
extern void func_004DD0C0(s32, s32);
extern void func_004EBDD8(void *, f32, s32);
extern s32 func_004EBE80(void);


/* Handles the hero sitting in the pod: offers the button prompt and, once it is pressed, holds
   the hero's controls. */
static inline void aquatos_pod_prompt(struct Moby *a0, struct AquatosPathLiftVars *pv) {
    if (pv->prompt_done == 0) {
        struct Hero *ratchet = &hero;
        if (ratchet->state != 0x66) {
            u8 *pos = &a0->position;
            func_004EBDD8(pos, func_003F2BB8(a0->rotation.z, 1.5707964f), 1);
        } else if (func_004EBE80()) {
            pv->prompt_done = 1;
        }
    } else {
        struct Hero *ratchet = &hero;
        ratchet->unk_212 = 2;
        ratchet->land_lockout = 0x19;
        if (ratchet->ground_frames == 0) {
            func_004DD0C0(0x74, 1);
        }
    }
}

/* Starts the pod along its path, backward when it is below height 425 and forward when it is above
   (pods 0xAD and 0xAE the other way round); lock_hero also freezes the hero. */
static inline void aquatos_pod_ride(struct Moby *a0, struct AquatosPathLiftVars *pv, s32 lock_hero) {
    struct SoundSlot *sound;
    pv->path_point = 0;
    pv->step = pv->speed * 0.020000001f;
    if (pv->path != -1 && (s16)a0->uid != 0xAD && (s16)a0->uid != 0xAE) {
        if (lock_hero) {
            struct Hero *ratchet = &hero;
            ratchet->unk_212 = 2;
        }
        if (pv->sound == -1 || (sound = (struct SoundSlot *)(sound_slots_base + (pv->sound << 7)), sound->owner != a0) || sound->state == 0) {
            pv->sound = func_0048D058(0, 4, a0);
        }
        func_004279B0(a0, 2, -1);
        if (pv->forward_cuboid != -1) {
            pv->target_cuboid = cuboids_aquatos + (pv->forward_cuboid << 7);
        } else {
            pv->target_cuboid = 0;
        }
        if (a0->position.z < 425.0f) {
            pv->path_point = *(s32 *)map_path_table_aquatos[pv->path] - 1;
            func_004279B0(a0, 3, -1);
            if (pv->backward_cuboid != -1) {
                pv->target_cuboid = cuboids_aquatos + (pv->backward_cuboid << 7);
            } else {
                pv->target_cuboid = 0;
            }
        }
    } else if (pv->path != 0 && (u16)a0->uid - 0xAD < 2U) {
        if (lock_hero) {
            struct Hero *ratchet = &hero;
            ratchet->unk_212 = 2;
        }
        if (pv->sound == -1 || (sound = (struct SoundSlot *)(sound_slots_base + (pv->sound << 7)), sound->owner != a0) || sound->state == 0) {
            pv->sound = func_0048D058(0, 4, a0);
        }
        func_004279B0(a0, 2, -1);
        if (pv->forward_cuboid != -1) {
            pv->target_cuboid = cuboids_aquatos + (pv->forward_cuboid << 7);
        } else {
            pv->target_cuboid = 0;
        }
        if (a0->position.z > 425.0f) {
            pv->path_point = *(s32 *)map_path_table_aquatos[pv->path] - 1;
            func_004279B0(a0, 3, -1);
            if (pv->backward_cuboid != -1) {
                pv->target_cuboid = cuboids_aquatos + (pv->backward_cuboid << 7);
            } else {
                pv->target_cuboid = 0;
            }
        }
    }
}

/* Update of the pod: it offers the ride, takes the hero in and moves along its path. */
void aquatos_pod_update(struct Moby *a0) {
    vu0_v4 old_position;
    vu0_v4 old_rotation;
    vu0_v4 next_point;
    vu0_v4 step;
    struct AquatosPathLiftVars *pv;
    struct Hero *ratchet;
    struct SoundSlot *sound;
    vu0_q *path;
    u8 *t;
    struct AquatosPodRecord2 *o;
    u8 *t2;
    struct AquatosPodRecord *o2;
    s32 moving;
    s32 c;
    s32 a;
    f32 f;

    old_position = a0->position;
    pv = a0->pvar;
    old_rotation = a0->rotation;
    switch (a0->state) {
    case 0:
        if (pv->flythrough != -1) {
            func_003D0DB8(pv->flythrough);
        }
        a0->draw_dist = 0xFF;
        if (hero.pos.z < 425.0f && pv->path != -1 && (s16)a0->uid != 0xAD && (s16)a0->uid != 0xAE) {
            vu0_q *p0 = map_path_table_aquatos[pv->path];
            *(vu0_q *)&a0->position = p0[*(s32 *)p0];
        }
        a0->update_dist = 0xFF;
        func_004279B0(a0, 1, -1);
        pv->child = func_0041BBF0(0x1A89, 0x80);
        func_00439348(pv->child, a0);
        pv->child->scale = pv->child->pclass->scale * (a0->scale / a0->pclass->scale);
        *(vu0_q *)&pv->child->position = *(vu0_q *)&a0->position;
        pv->speed = 16.0f;
        pv->target_colour = pv->idle_colour;
        if (a0->mission != 0xFF && (progress_flags[a0->mission + level_current * 16] & 0x80)) {
            pv->partner_ready = 1;
        }
        break;
    case 1:
        moving = 0;
        {
        struct Hero *ratchet = &hero;
        if (ratchet->ground_moby == a0 && (func_003F1C98(&a0->position, &ratchet->pos) < 0.75f || a0->class_byte != 0) && ratchet->ground_frames != 0) {
            a0->class_byte = 1;
            pv->target_colour = pv->active_colour;
            if ((pv->partner != -1 && pv->partner_ready == 0) || ((D_00142C34[0] & 0x200000) && pv->partner != -1)) {
                func_00439418(a0, 1);
                t = D_001DF21C + (pv->partner << 8);
                o = func_0043E308(t);
                if (o == 0) {
                    moving = 1;
                } else {
                AquatosPodUpdateData *gs = popup_seen_bits;
                if (gs->unk_94 & 0x200000) {
                    moving = 1;
                } else if (aquatos_pod_depart_distance < func_003F1C98(&a0->position, t + 0x10)) {
                    moving = 1;
                } else if (((o->unk_88 == a0 && o->unk_C0 != 0) || (gs->unk_94 & 0x200000)) && o->unk_B0 < 0.1f) {
                    moving = 1;
                }
                }
                if (!moving) {
                    aquatos_pod_prompt(a0, pv);
                }
            } else {
                moving = 1;
            }
            if (moving) {
                struct Hero *ratchet = &hero;
                ratchet->unk_212 = 2;
                ratchet->land_lockout = 0x19;
                if (fabs_asm(pv->child->position.z - a0->position.z) > 1.0f) {
                    pv->child->position.z = a0->position.z + 1.0f;
                }
                pv->child->position.z += 0.120000005f;
                a0->state_time++;
                if (ratchet->ground_frames == 0) {
                    func_004DD0C0(0x74, 1);
                }
            }
        }
        }
        if (a0->state_time >= 9) {
        struct Hero *ratchet = &hero;
        if (ratchet->ground_moby == a0 && ratchet->ground_frames != 0) {
            if ((pv->partner != -1 && pv->partner_ready == 0) || ((D_00142C34[0] & 0x200000) && pv->partner != -1)) {
                func_00439418(a0, 1);
                t2 = D_001DF21C + (pv->partner << 8);
                o2 = func_0043E308(t2);
                if (o2 == 0 || (o2->unk_88 == a0 && o2->unk_C0 != 0 && o2->unk_B0 < 0.1f)) {
                    if (o2 == 0 || o2->unk_B0 < 0.1f) {
                        moving = 1;
                        pv->partner_ready = 1;
                    }
                } else if (aquatos_pod_depart_distance < func_003F1C98(&a0->position, t2 + 0x10)) {
                    moving = 1;
                }
                if (!moving) {
                    aquatos_pod_prompt(a0, pv);
                }
            } else {
                moving = 1;
            }
            if (moving) {
                if (pv->flythrough != -1 && pv->path != -1 && (s16)a0->uid != 0xAD && (s16)a0->uid != 0xAE && a0->position.z > 425.0f) {
                    func_00413218(D_001DCE48[0], D_001DCE48[1], D_001DCE48[2], D_001DCE48[3]);
                    func_003D0CE0(pv->flythrough);
                }
                if (func_003F1C98(&a0->position, &hero.pos) < 10.0f) {
                    func_004DD0C0(0, 1);
                }
                aquatos_pod_ride(a0, pv, 1);
            }
        }
        }
        {
        struct Hero *ratchet = &hero;
        if (fabs_asm(ratchet->pos.z - a0->position.z) > 50.0f) {
            aquatos_pod_ride(a0, pv, 0);
        }
        }
        break;
    case 2:
        ratchet = &hero;
        if (ratchet->ground_moby == a0) {
            ratchet->land_lockout = 2;
            ratchet->unk_212 = 2;
        }
        path = map_path_table_aquatos[pv->path];
        if (pv->flythrough != -1 && pv->flythrough_done == 0 && func_003D0D88(pv->flythrough)) {
            *(vu0_q *)&a0->position = path[*(s32 *)path - 7];
            pv->path_point = *(s32 *)path - 7;
            func_004D59A0(&a0->position, &ratchet->rot, 0, 1);
            pv->flythrough_done = 1;
        }
        if (pv->path_point >= *(s32 *)path) {
            pv->flythrough_done = 0;
            if (pv->sound != -1 && (sound = (struct SoundSlot *)(sound_slots_base + (pv->sound << 7)), sound->owner == a0) && sound->state != 0) {
                func_0048CCE0(pv->sound);
            }
            pv->sound = -1;
            func_004279B0(a0, 4, -1);
        } else {
            if (pv->target_cuboid != 0) {
                func_0042AFF8(pv->target_cuboid->angles.z, 6.2831859e-05f, 6.981317e-05f, 0.0069813174f, &a0->rotation.z, pv->turn_speed, 0);
            }
            *(vu0_q *)&pv->child->rotation = *(vu0_q *)&a0->rotation;
            next_point = *(vu0_v4 *)&path[pv->path_point + 1];
            vec_sub_ba(&step, &next_point, &a0->position);
            func_003F1DE0(pv->step, &step, &step);
            vec_add_ab(&a0->position, &a0->position, &step);
            *(vu0_q *)&pv->child->position = *(vu0_q *)&a0->position;
            pv->child->position.z += 1.0f;
            if (func_003F1C98(&a0->position, &next_point) < 0.5f) {
                pv->path_point++;
            }
            if (pv->path_point >= *(s32 *)path - 6 && pv->step >= 0.060000002f) {
                pv->step -= 0.0032000002f;
            }
            func_00426064(a0);
        }
        break;
    case 3:
        {
        struct Hero *ratchet = &hero;
        if (ratchet->ground_moby == a0) {
            ratchet->land_lockout = 2;
            ratchet->unk_212 = 2;
        }
        }
        path = map_path_table_aquatos[pv->path];
        if (pv->path_point < 0) {
            if (pv->sound != -1 && (sound = (struct SoundSlot *)(sound_slots_base + (pv->sound << 7)), sound->owner == a0) && sound->state != 0) {
                func_0048CCE0(pv->sound);
            }
            pv->sound = -1;
            func_004279B0(a0, 4, -1);
        } else {
            if (pv->target_cuboid != 0) {
                func_0042AFF8(pv->target_cuboid->angles.z, 6.2831859e-05f, 6.981317e-05f, 0.0069813174f, &a0->rotation.z, pv->turn_speed, 0);
            }
            *(vu0_q *)&pv->child->rotation = *(vu0_q *)&a0->rotation;
            next_point = *(vu0_v4 *)&path[pv->path_point + 1];
            vec_sub_ba(&step, &next_point, &a0->position);
            func_003F1DE0(pv->step, &step, &step);
            vec_add_ab(&a0->position, &a0->position, &step);
            *(vu0_q *)&pv->child->position = *(vu0_q *)&a0->position;
            pv->child->position.z += 1.0f;
            if (func_003F1C98(&a0->position, &next_point) < 0.5f) {
                pv->path_point--;
            }
            if (pv->path_point < 7 && pv->step >= 0.060000002f) {
                pv->step -= 0.0032000002f;
            }
            func_00426064(a0);
        }
        break;
    case 4:
        pv->target_colour = pv->idle_colour;
        pv->child->position.z -= 0.120000005f;
        if (++a0->state_time >= 9) {
            if (func_003F1C98(&a0->position, &hero.pos) < 10.0f) {
                func_004DD0C0(0, 1);
            }
            func_004279B0(a0, 5, -1);
        }
        break;
    case 5:
        if (hero.ground_moby != a0) {
            if (pv->flythrough != -1) {
                func_003D0DB8(pv->flythrough);
            }
            a0->class_byte = 0;
            pv->prompt_done = 0;
            func_004279B0(a0, 1, -1);
        }
        break;
    }
    func_0041F080(pv->child);
    vec_sub_ba(&next_point, &a0->position, &old_position);
    func_0042FD50(pv->motion, &next_point, &old_rotation, &a0->rotation);
    if (pv->target_colour == pv->active_colour) {
        pv->colour_blend += 0.03f;
        if (pv->colour_blend > 1.0f) {
            pv->colour_blend = 1.0f;
        }
    } else {
        pv->colour_blend -= 0.03f;
        if (pv->colour_blend < 0.0f) {
            pv->colour_blend = 0.0f;
        }
    }
    c = func_003F2D10(pv->idle_colour, pv->active_colour, pv->colour_blend);
    if (func_003F1710(&pv->pulse_timer)) {
        pv->pulse_timer = 50;
    }
    f = func_003F20D0((f32)pv->pulse_timer * 6.2831855f / 50.0f) * 0.5f + 0.5f;
    a = func_003F2D58(c, 0x80B0B0B0);
    a0->glow_color = func_003F2D10(a, func_003F2D58(c, 0x80505050), f);
}
/* localdecomp:end func_L08_00330F68 */
