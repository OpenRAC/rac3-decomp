#include "common.h"

/* localdecomp:start func_L43_0041F848 */
#include "vu0.h"
typedef struct {
    u8 pad00[0x68];
    u8 *p68;
    u8 pad6C[0x94];
} M_0041F848;
extern M_0041F848 *D_001DCCCC_sda;
extern u8 D_001FE020[];
typedef struct {
    u8 pad00[0xD0];
    u8 bD0;
    u8 padD1[0xB];
    u8 *wDC;
} Slot_0041F848;
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_L01_00445438(void *, void *, void *, f32);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_L39_005F33E0(s32, s32, void *);
extern void func_L39_005F3088(s32);
extern s32 func_L01_004461B8(f32 *, f32 *, f32, f32, f32);

typedef struct {
    u8 pad00[0x80];
    s32 turn_left;
    u8 pad84[4];
    f32 travel;
    s32 crank_index;
    vu0_q end_pos;
    vu0_q start_pos;
    f32 acceleration;
    f32 velocity;
    f32 max_speed;
    f32 length;
    s32 sound;
} O_0041F848;

/* crank_platform_update: update of a moving platform driven by a crank: state 0 sets its two end points (its start, and a point pVar +0xBC away along its heading, turned 90 or 270 degrees) and the starting fraction from the crank moby's progress (the crank's pVar +0x4);
 * state 1 moves it with limited acceleration (+0xB0), speed (+0xB8) and a stopping distance test (quadratic_solve) towards the target fraction of the crank, plays its moving sound while it travels and stops it at rest.
 * @param moby the platform */
void func_L43_0041F848(u8 *moby) {
    O_0041F848 *vars = *(O_0041F848 **)(moby + 0x68);
    vu0_v4 offset;
    f32 root_low;
    f32 root_high;
    f32 heading;
    f32 target;
    f32 accel;
    f32 distance_left;
    f32 speed;
    f32 frames_left;
    s32 i;
    s32 old_slot;
    u8 *position;
    u8 *start_point;
    u8 *end_point;

    switch (*(u8 *)(moby + 0x20)) {
    case 0:
        vars->velocity = 0.0f;
        vars->sound = -1;
        start_point = (u8 *)&vars->start_pos;
        position = moby + 0x10;
        *(vu0_q *)start_point = *(vu0_q *)position;
        heading = func_0038DAB8(*(f32 *)(moby + 0xF8), vars->turn_left != 0 ? 4.712389f : 1.5707964f);
        offset.x = func_0038D098(heading) * vars->length;
        offset.y = func_0038D0B0(heading) * vars->length;
        offset.z = 0.0f;
        end_point = (u8 *)&vars->end_pos;
        vec_add_ab(moby + 0x10, moby + 0x10, &offset);
        *(vu0_q *)end_point = *(vu0_q *)(moby + 0x10);
        vars->max_speed = vars->max_speed * 0.020000001f;
        vars->acceleration = vars->acceleration * 0.020000001f;
        *(u8 *)(moby + 0x30) = 0xFF;
        vars->travel = 0.0f;
        if (vars->crank_index >= 0) {
            vars->travel = *(f32 *)(D_001DCCCC_sda[vars->crank_index].p68 + 4) * vars->length;
        }
        func_L01_00445438(position, end_point, start_point, vars->travel / vars->length);
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1:
        if (vars->crank_index == -1) {
            break;
        }
        target = *(f32 *)(D_001DCCCC_sda[vars->crank_index].p68 + 4) * vars->length;
        if (vars->travel != target) {
        {
        s32 sound_slot = vars->sound;
        if (sound_slot == -1 || ((Slot_0041F848 *)(D_001FE020 + (sound_slot << 7)))->wDC != moby || ((Slot_0041F848 *)(D_001FE020 + (sound_slot << 7)))->bD0 == 0) {
            vars->sound = func_L39_005F33E0(0, 4, moby);
        }
        }
        accel = vars->acceleration;
        if (target < vars->travel) {
            accel = -accel;
        }
        if (vars->velocity != 0.0f) {
            distance_left = fabs_asm(target - vars->travel);
            speed = fabs_asm(vars->velocity);
            frames_left = distance_left / speed;
            root_low = 0.0f;
            root_high = 0.0f;
            if (func_L01_004461B8(&root_low, &root_high, vars->acceleration * -0.5f, speed, -distance_left) > 0) {
                if (root_low > 0.0f && frames_left < root_low) {
                    accel = -accel;
                }
            }
        }
        vars->velocity = vars->velocity + accel;
        if (vars->velocity > vars->max_speed) {
            vars->velocity = vars->max_speed;
        }
        if (vars->velocity < -vars->max_speed) {
            vars->velocity = -vars->max_speed;
        }
        vars->travel = vars->travel + vars->velocity;
        if (vars->travel > vars->length) {
            vars->travel = vars->length;
        }
        if (vars->travel < 0.0f) {
            vars->travel = 0.0f;
        }
        if ((vars->velocity < 0.0f && vars->travel < target) ||
            (vars->velocity > 0.0f && vars->travel > target)) {
            vars->travel = target;
        }
        func_L01_00445438(moby + 0x10, &vars->end_pos, &vars->start_pos, vars->travel / vars->length);
        } else {
            vars->velocity = 0.0f;
            old_slot = vars->sound;
            if (old_slot != -1 && ((Slot_0041F848 *)(D_001FE020 + (old_slot << 7)))->wDC == moby && ((Slot_0041F848 *)(D_001FE020 + (old_slot << 7)))->bD0 != 0) {
                func_L39_005F3088(old_slot);
            }
            vars->sound = -1;
        }
        break;
    }
}
/* localdecomp:end func_L43_0041F848 */
