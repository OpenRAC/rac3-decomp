#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L30_003C2C90 */

extern u128_t vidcomic_camera_row0_dir;
extern u128_t vidcomic_camera_row2_dir;
extern void vec_set_length(u8 *, u8 *, f32);
extern void vec3_cross(u8 *, u8 *, u8 *);

/* Sets a camera's rotation matrix from the two stored direction vectors: row 0 from
   `vidcomic_camera_row0_dir`, row 2 from `vidcomic_camera_row2_dir`, both normalized, and row 1 as their cross product. */
void vidcomic_camera_set_basis(u8 *matrix) {
    u8 *row2;

    *(u128_t *)matrix = vidcomic_camera_row0_dir;
    vec_set_length(matrix, matrix, 1.0f);
    row2 = matrix + 32;
    *(u128_t *)row2 = vidcomic_camera_row2_dir;
    vec_set_length(row2, row2, 1.0f);
    vec3_cross(matrix + 16, matrix, row2);
}
/* localdecomp:end func_L30_003C2C90 */

/* localdecomp:start func_L30_003C2D18 */

extern u8 *level_cameras_vidcomic[];
extern void vidcomic_camera_position(s32, u128_t *, u128_t *, s32);

/* Vid-comic camera update: runs the camera controller's position function on the camera's
   position (+0x30) and stores the result. */
void vidcomic_camera_update(u8 *camera) {
    u128_t position;
    u128_t input;
    u8 *data = *(u8 **)(level_cameras_vidcomic[0] + *(s16 *)(camera + 132) * 32 + 28);

    input = *(u128_t *)(camera + 48);
    vidcomic_camera_position(*(s32 *)(data + 252), &position, &input, *(s32 *)(data + 36));
    *(u128_t *)(camera + 48) = position;
}
/* localdecomp:end func_L30_003C2D18 */

/* localdecomp:start func_L30_003C2D78 */
/* Always returns -1. */
s32 stub_return_minus_one(void) {
    return -1;
}
/* localdecomp:end func_L30_003C2D78 */

/* localdecomp:start func_L30_003C2D80 */
extern u8 *camera_find_by_class(s32, s32);
extern void moby_draw_joint_glows(void *);
extern void camera_switch(void *, s32);
extern u8 *moby_list_first;
__asm__(".extern D_L30_001DF728, 16");
extern u8 hero_position[];

typedef struct {
    char pad0[0x1D];
    u8 f1D;
    char pad1E[2];
    s32 f20;
    u8 *override_moby;
    f32 f28;
    u8 *list[52];
    u8 *controller_moby;
} VidcomicCameraVars;

/* Switches to the level's class 0x1E camera: stores the two direction vectors, finds the
   override moby (class 0x184C), the camera controller (0x1B55) and up to 52 mobys of class
   0x1667, and starts the camera at the hero's position. The float argument is stored and then
   overwritten with 15. */
void vidcomic_camera_start(u128_t *dir_row2, u128_t *dir_row0, s32 c, f32 f) {
    u8 *camera;
    VidcomicCameraVars *data;
    u8 *moby;
    s32 i;
    s32 found = 0;

    camera = camera_find_by_class(0, 0x1E);
    data = *(VidcomicCameraVars **)(level_cameras_vidcomic[0] + *(s16 *)(camera + 0x84) * 32 + 0x1C);
    data->f1D = 0;
    data->f20 = c;
    moby = moby_list_first;
    if (moby != 0) {
        do {
            if (*(s16 *)(moby + 0xAA) == 0x184C) {
                data->override_moby = moby;
            }
            moby = *(u8 **)(moby + 0x28);
        } while (moby != 0);
    }
    moby = moby_list_first;
    if (moby != 0) {
        do {
            if (*(s16 *)(moby + 0xAA) == 0x1B55) {
                data->controller_moby = moby;
            }
            moby = *(u8 **)(moby + 0x28);
        } while (moby != 0);
    }
    vidcomic_camera_row2_dir = *dir_row2;
    vidcomic_camera_row0_dir = *dir_row0;
    data->f28 = f;
    for (i = 0x33; i >= 0; i--) {
        data->list[i] = 0;
    }
    moby = moby_list_first;
    if (moby != 0) {
        do {
            if (*(s16 *)(moby + 0xAA) == 0x1667 && found < 0x34) {
                data->list[found] = moby;
                found++;
            }
            moby = *(u8 **)(moby + 0x28);
        } while (moby != 0);
    }
    data->f28 = 15.0f;
    *(u128_t *)(camera + 0x30) = *(u128_t *)hero_position;
    moby_draw_joint_glows(camera);
    camera_switch(camera, 0);
}
/* localdecomp:end func_L30_003C2D80 */
