#include "common.h"

/* localdecomp:start func_L39_0056F660 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x40];
    vu0_v4 pos;
    u8 pad50[0xF0 - 0x50];
    u8 *obj;
} St_0056F660;

typedef struct {
    u8 pad0[0x54];
    u8 *p54;
    u8 pad58[0x150 - 0x58];
    St_0056F660 st;
    u8 pad250[0x460 - 0x250];
} Ent_0056F660;

extern Ent_0056F660 D_L39_0024DE80[];
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);

/* Places a camera object 1.6 units from the hero along the up axis of the moby held by the
   camera, and builds its basis from that axis and the previous camera object's first row. */
void func_L39_0056F660(u8 *camera_object) {
    vu0_v4 up;
    vu0_v4 up_offset;
    u8 *prev_forward;
    St_0056F660 *hero_copy = &D_L39_0024DE80[*(s32 *)(camera_object + 0x94)].st;

    func_0038CF68(&up, hero_copy->obj + 0xE0, 1.0f);
    func_0038CE20(&up_offset, &up, 1.6f);
    vec_add_ba(camera_object + 0x30, &hero_copy->pos, &up_offset);
    prev_forward = D_L39_0024DE80[*(s32 *)(camera_object + 0x94)].p54;
    *(vu0_v4 *)(camera_object + 0x20) = up;
    func_0038CE90(camera_object + 0x10, prev_forward, &up);
    func_0038CF68(camera_object + 0x10, camera_object + 0x10, 1.0f);
    func_0038CE90(camera_object, &up, camera_object + 0x10);
    *(vu0_v4 *)(camera_object + 0x40) = *(vu0_v4 *)camera_object;
}
/* localdecomp:end func_L39_0056F660 */
