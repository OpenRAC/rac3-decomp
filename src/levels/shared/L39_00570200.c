#include "common.h"

typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u8 pad[80];
    u8 *p50;
    u8 pad2[1036];
} Entry_3E6C58;
typedef struct {
    u8 pad[28];
    u8 *p1C;
} M_3E6CA8;

/* localdecomp:start func_L39_00570200 */
extern Entry_3E6C58 D_L39_0024DE80[];
extern M_3E6CA8 *D_L39_0024B850;
#include "structs/camera.h"
/* Copies one quadword (a 4-float vector) from source to dest. */
static __inline__ void copy_003EB438(void *dest, void *source) { *(u128_t *)dest = *(u128_t *)source; }
/* Returns the address of the camera's copy of the hero's position. */
static __inline__ u128_t *hero_pos_003EB438(struct GameCamera *camera) { return (u128_t *)&camera->hero_pos; }
/* camera_scripted_set: switches player's camera to the scripted camera (mode 5) at a position
   and facing; kind 3 starts from the old pose aimed at the hero; no_look_timer = 2 */
void func_L39_00570200(s32 player, u128_t *position, u128_t *facing, s32 mode, s32 value, s32 owner) {
    extern u8 *func_L01_003F34E0(s32, s32);
    extern void func_00382E10(u8 *, s32);
    extern s32 func_L01_003F5FC0(u8 *, u128_t *, u128_t *);
    f32 new_position[4] __attribute__((aligned(16)));
    f32 new_angles[4] __attribute__((aligned(16)));
    f32 old_position[4] __attribute__((aligned(16)));
    f32 old_angles[4] __attribute__((aligned(16)));
    u8 *scripted_camera = func_L01_003F34E0(player, 5);
    u8 *record_pvars = D_L39_0024B850[*(s16 *)(scripted_camera+0x84)].p1C;
    u8 *camera_data;
    u8 *sub;
    copy_003EB438(new_position, position);
    copy_003EB438(new_angles, facing);
    copy_003EB438(old_position, &((struct GameCamera *)D_L39_0024DE80)[player].position);
    copy_003EB438(old_angles, &((struct GameCamera *)D_L39_0024DE80)[player].angles);
    func_00382E10(scripted_camera, mode == 4);
    scripted_camera[0x7D] = 1;
    camera_data = *(u8 **)(scripted_camera+0x70);
    sub = camera_data+0xE0;
    *(u128_t *)(scripted_camera+0x30) = *(u128_t *)new_position;
    copy_003EB438(&((struct GameCamera *)D_L39_0024DE80)[player].position, new_position);
    *(u128_t *)(scripted_camera+0x40) = *(u128_t *)new_angles;
    *(u128_t *)(camera_data+0x80) = *(u128_t *)new_position;
    *(u128_t *)(camera_data+0x90) = *(u128_t *)new_angles;
    *(s32 *)(sub+0x40) = owner;
    scripted_camera[0x88] = mode;
    record_pvars[0x20] = 0;
    if (mode == 2) goto set_value;
    if (mode == 3) {
        *(f32 *)(sub+0x44) = 1.0f;
        *(s32 *)(sub+0x48) = 0;
        *(u128_t *)(scripted_camera+0x30) = *(u128_t *)old_position;
        *(u128_t *)(scripted_camera+0x40) = *(u128_t *)old_angles;
        copy_003EB438(camera_data + 0x110, &((struct GameCamera *)D_L39_0024DE80)[player].hero_pos);
        func_L01_003F5FC0(camera_data+0xFC, (u128_t *)old_position, hero_pos_003EB438(&((struct GameCamera *)D_L39_0024DE80)[player]));
set_value:
        *(s32 *)(sub+4) = value;
        *(s32 *)(camera_data+0xE0) = value;
    }
}
/* localdecomp:end func_L39_00570200 */
