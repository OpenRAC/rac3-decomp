#include "common.h"
#include "vu0.h"

/* declared by functions of L05_003AFC08.c, which this file was cut from */
typedef struct { u8 pad[0x144]; s32 v; } S_003B1100;
extern S_003B1100 D_L05_001E2700;

/* localdecomp:start func_L05_003B15D0 */
__asm__(".extern D_L05_001E2700, 16");
extern f32 D_001DE7B0_sda;
__asm__(".extern D_001DE7B0_sda, 4");
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038D0C8(f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);

/* Returns 1 if either the orbiting boss or the point on its orbit that it is heading for is
   within half the camera's field of view, seen from above. */
s32 func_L05_003B15D0(u8 *moby) {
    u8 *camera_forward = (u8 *)&D_L05_001E2700 + 0x380;
    u8 *camera;
    u8 *pvars;
    vu0_v4 forward;
    vu0_v4 to_point;
    vu0_v4 destination;
    vu0_v4 heading;

    forward = *(vu0_v4 *)camera_forward;
    camera = camera_forward - 0x380;
    pvars = *(u8 **)(moby + 0x68);
    forward.z = 0.0f;
    func_0038CF68(&forward, &forward, 1.0f);
    vec_sub_ab(&to_point, moby + 0x10, camera_forward - 0x380);
    to_point.z = 0.0f;
    func_0038CF68(&to_point, &to_point, 1.0f);
    if (fabs_asm(1.5707964f - func_0038D0C8(func_0038CE68(&forward, &to_point))) < *(f32 *)(camera + 0x428) * 0.5f) {
        return 1;
    }
    *(vu0_q *)&heading = 0;
    heading.x = func_0038D098(*(f32 *)(pvars + 0x27C));
    heading.y = func_0038D0B0(*(f32 *)(pvars + 0x27C));
    destination = heading;
    func_0038CF68(&destination, &destination, *(f32 *)(pvars + 0x28C));
    vec_add_ba(&destination, &D_001DE7B0_sda, &destination);
    vec_sub_ab(&to_point, &destination, camera_forward - 0x380);
    to_point.z = 0.0f;
    func_0038CF68(&to_point, &to_point, 1.0f);
    return fabs_asm(1.5707964f - func_0038D0C8(func_0038CE68(&forward, &to_point))) < *(f32 *)(camera + 0x428) * 0.5f;
}
/* localdecomp:end func_L05_003B15D0 */

/* localdecomp:start func_L05_003B1778 */
extern f32 func_0038DB00(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_L01_00448890(void *, f32, void *, f32, f32, f32, s32);
extern void func_003C41A0(f32 *, void *, f32, f32, f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_L05_003B15D0(u8 *);
extern void func_L05_003B1A40(u8 *);
extern vu0_v4 D_L05_001DE7B0 __attribute__((section(".sdata")));
__asm__(".extern D_L05_001DE7B0, 4");

/* Moves the orbiting boss one frame: turns it around the arena center toward its goal angle,
   eases radius and height, banks it into the turn and faces it at the center. Picks a new goal
   on arrival, or when neither it nor the goal is in view. */
void func_L05_003B1778(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 turn;
    f32 max_turn_speed;
    vu0_v4 offset;
    vu0_v4 heading;

    if (pvars[0x2BE] == 0) {
        if (fabs_asm(func_0038DB00(*(f32 *)(pvars + 0x278), *(f32 *)(pvars + 0x27C))) < 0.034906585f
            || func_L05_003B15D0(moby) == 0) {
            func_L05_003B1A40(moby);
        }
    }
    max_turn_speed = 0.013962635f;
    turn = *(f32 *)(pvars + 0x274);
    func_L01_00448890(pvars + 0x278, *(f32 *)(pvars + 0x27C), pvars + 0x274, 0.000104719766f, 0.00013962634f, max_turn_speed, 0);
    turn = func_0038DB00(*(f32 *)(pvars + 0x274), turn);
    if (turn * *(f32 *)(pvars + 0x274) < 0.0f) {
        f32 t = 1.0f - fabs_asm(*(f32 *)(pvars + 0x274)) / max_turn_speed;
        turn = func_0038DB00(((turn < 0.0f) ? -t : t) * 0.17453292f, *(f32 *)(moby + 0xF0));
        *(f32 *)(moby + 0xF0) = func_0038DAB8(*(f32 *)(moby + 0xF0), turn * 0.011999965f);
    } else {
        *(f32 *)(moby + 0xF0) *= 0.98800004f;
    }
    turn = 0.00040000002f;
    func_003C41A0((f32 *)(pvars + 0x28C), pvars + 0x294, *(f32 *)(pvars + 0x290), turn, turn, 0.080000006f);
    func_003C41A0((f32 *)(pvars + 0x280), pvars + 0x288, *(f32 *)(pvars + 0x284), turn, turn, 0.10000001f);
    *(vu0_q *)&heading = 0;
    heading.x = func_0038D098(*(f32 *)(pvars + 0x278));
    heading.y = func_0038D0B0(*(f32 *)(pvars + 0x278));
    offset = heading;
    func_0038CF68(&offset, &offset, *(f32 *)(pvars + 0x28C));
    offset.z = *(f32 *)(pvars + 0x280);
    vec_add_ab(moby + 0x10, &D_L05_001DE7B0, &offset);
    if (pvars[0x2BF] == 0) {
        turn = func_0038DAB8(*(f32 *)(pvars + 0x278), 3.14159274f);
        func_L01_00448890(moby + 0xF8, turn, pvars + 0x270, 0.00041887906f, 0.00055850536f, 0.05585054f, 0);
    }
}
/* localdecomp:end func_L05_003B1778 */
