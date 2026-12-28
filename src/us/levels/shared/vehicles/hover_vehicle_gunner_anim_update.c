#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_vehicles.h"
#include "structs/moby.h"
#include "structs/shared_vehicles_records.h"

/* localdecomp:start func_L09_003C4550 */
#include "vu0.h"


extern u8 *moby_array_base_tyhrranosis_us;
extern vu0_v4 hover_vehicle_rider_seat_offset_us __attribute__((section(".sdata")));
extern void moby_sounds_stop(void *, s32);
extern void moby_joint_matrix_us(void *, s32, void *);
extern void front_mat3_from_quat_us(void *, void *);
extern void matrix_multiply_us(void *, void *, void *);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_set_state(void *, int, int);
extern int rand_int_us(int, int);
extern f32 moby_anim_frame_number(void *);

/* Drives the gunner who rides the hover vehicle: keeps him seated on the vehicle's joint 14 frame
   and picks his animation from what the vehicle is doing (turning, braking, airborne, a kill,
   idle fidgets). */
void hover_vehicle_gunner_anim_update_us(struct Moby *m) {
    vu0_v4 joints[4];
    f32 matrix[12] __attribute__((aligned(16)));
    vu0_v4 point;
    struct HoverVehicle2Vars *v = m->pvar;
    struct HoverVehicleGunnerRecord *a;
    s32 active;

    if (v->moby_index == -1) return;
    a = moby_array_base_tyhrranosis_us + (v->moby_index << 8);
    if (v->health <= 0.0f && m->class_byte != 9) {
        a->collision = 0;
        a->mode_flags = (a->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(a, 1);
    }
    moby_joint_matrix_us(m, 14, joints);
    front_mat3_from_quat_us(v->unk_570, matrix);
    matrix_multiply_us(&a->unk_C0, m->matrix, matrix);
    vec_rotate_by_matrix_us(&point, &hover_vehicle_rider_seat_offset_us, &a->unk_C0);
    vec_add_ab(&a->unk_10, &joints[3], &point);
    active = (a->state == 7 || a->state == 8);
    if (a->state != 6 && a->counter > 20 && v->unk_78E >= 2) {
        if (v->unk_78E >= 4) {
            moby_anim_blend_us(a, 8, 0, 2);
            moby_set_state(a, 8, -1);
        } else {
            moby_anim_blend_us(a, 7, 0, 2);
            moby_set_state(a, 7, -1);
        }
        v->unk_78E = 0;
        active = 1;
    }
    if (!active && v->unk_7AE && a->state != 6) {
        moby_anim_blend_us(a, 6, 0, 2);
        moby_set_state(a, 6, -1);
    }
    if (!active && v->unk_7AF && ((struct HoverVehicleGunnerAnimRecord *)*(u8 **)&v->unk_570[352])->unk_138 > 0.0333333351f &&
        (*(unsigned long *)&v->unk_790[24] & 0xF00000000000000UL)) {
        moby_anim_blend_us(a, 3, 0, 2);
        active = 1;
        moby_set_state(a, 3, -1);
    }
    if (!active && ((struct HoverVehicleGunnerAnimRecord *)*(u8 **)&v->unk_570[352])->unk_D8 > (DEG_TO_RAD(70.0f) * NTSC_FRAME_TIME)) {
        moby_anim_blend_us(a, 4, 0, 6);
        active = 1;
        moby_set_state(a, 4, -1);
    }
    if (!active && ((struct HoverVehicleGunnerAnimRecord *)*(u8 **)&v->unk_570[352])->unk_D8 < -(DEG_TO_RAD(70.0f) * NTSC_FRAME_TIME)) {
        moby_anim_blend_us(a, 5, 0, 6);
        active = 1;
        moby_set_state(a, 5, -1);
    }
    if (!active && a->state != 9 && ((struct HoverVehicleGunnerAnimRecord *)*(u8 **)&v->unk_570[352])->unk_12A >= 16) {
        moby_anim_blend_us(a, 9, 0, 2);
        moby_set_state(a, 9, -1);
    }
    v->unk_7AE = 0;
    switch (a->state) {
    case 1:
        if (a->counter > v->unk_7AC) {
            moby_anim_blend_us(a, 2, 0, 10);
            v->unk_7AC = rand_int_us(170, 300);
            moby_set_state(a, 2, -1);
        }
        break;
    case 2:
        if (a->counter > v->unk_7AC) {
            moby_anim_blend_us(a, 1, 0, 10);
            v->unk_7AC = rand_int_us(150, 300);
            moby_set_state(a, 1, -1);
        }
        break;
    case 6:
        a->anim_speed = 1.5f;
        if (a->anim_flags & 2) {
            a->anim_speed = 1.0f;
            moby_anim_blend_us(a, 1, 0, 10);
            moby_set_state(a, 1, -1);
        }
        break;
    case 9:
        if (((struct HoverVehicleGunnerAnimRecord *)*(u8 **)&v->unk_570[352])->unk_128) {
            if (moby_anim_frame_number(a) >= 4.0f) a->anim_speed = 0.0f;
            else a->anim_speed = 0.15f;
        } else {
            a->anim_speed = 1.0f;
        }
    case 7:
    case 8:
        if (a->anim_flags & 2) {
            moby_anim_blend_us(a, 1, 0, 10);
            moby_set_state(a, 1, -1);
        }
        break;
    case 3:
    case 4:
    case 5:
        if (a->counter > 30) {
            moby_anim_blend_us(a, 1, 0, 10);
            moby_set_state(a, 1, -1);
        }
        break;
    }
    ++a->counter;
}
/* localdecomp:end func_L09_003C4550 */
