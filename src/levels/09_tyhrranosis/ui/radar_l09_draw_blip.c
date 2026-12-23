#include "common.h"

/* localdecomp:start func_L09_00317890 */
#include "vu0.h"

extern u8 D_001A4C60[];
extern f32 D_001DC098;
extern f32 D_001DC09C;
__asm__(".extern D_001DC718, 8");
extern s32 D_001DC718[] __attribute__((section(".sdata")));

extern u8 *func_00382348(void *);
extern f32 func_0038CE68(void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038CEA8(void *);
extern void func_0038D000(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038B4D0(s32, s32, s32, s32, s32, s32, s32, s32, long, long);

/* Draws one radar blip for a moby. Its offset from the hero is flattened against the up vector
   and turned by the radar matrix; the distance, clamped to 8 to 64 units, sets how far from the
   radar's center it lands. The kind picks the color, and for kinds other than 1 the size also
   follows the damage record. */
void func_L09_00317890(u8 *moby, s32 kind, void *up_vector, void *radar_matrix, long texture) {
    vu0_v4 offset;
    vu0_v4 vertical;
    vu0_v4 screen_pos;
    f32 half_size;
    f32 distance;
    f32 s;
    u8 *damage_record;

    half_size = 0.009f;
    if (kind != 1) {
        half_size = 0.0065f;
        damage_record = func_00382348(moby);
        if (damage_record != 0) {
            switch (damage_record[8]) {
            case 0:
                half_size = 0.004f;
                break;
            case 2:
                half_size = 0.009f;
                break;
            case 3:
                half_size = 0.0115f;
                break;
            }
        }
        if (kind == 3) {
            half_size += 0.001f;
        }
    }
    vec_sub_ab(&offset, moby + 0x10, D_001A4C60);
    s = func_0038CE68(&offset, up_vector);
    func_0038CE20(&vertical, up_vector, s);
    vec_sub_ab(&offset, &offset, &vertical);
    distance = func_0038CEA8(&offset);
    if (distance > 64.0f) {
        distance = 64.0f;
    } else if (distance < 8.0f) {
        distance = 8.0f;
    }
    s = distance * 0.015625f;
    func_0038D000(&offset, &offset, radar_matrix);
    func_0038CF68(&screen_pos, &offset, s * 0.085f);
    screen_pos.x = screen_pos.x + 0.865f - half_size;
    screen_pos.y = screen_pos.y * 1.25f + 0.84f - half_size;
    func_0038B4D0((s32)(screen_pos.x * D_001DC098), (s32)(screen_pos.y * D_001DC09C), (s32)((half_size + half_size) * D_001DC098), (s32)((half_size + half_size) * D_001DC09C), 0, 0, 16, 16, D_001DC718[kind], texture);
}
/* localdecomp:end func_L09_00317890 */

/* localdecomp:start func_L09_00317B20 */
#include "vu0.h"
extern u8 D_001A4C60[];
extern vu0_v4 D_001DC730 __attribute__((section(".sdata")));
__asm__(".extern D_001DC730, 4");
extern u8 D_001D5477;
extern f32 D_001DC098;
extern f32 D_001DC09C;
extern s32 D_001DC720;
__asm__(".extern D_001DC098, 16");
__asm__(".extern D_001DC09C, 16");
__asm__(".extern D_001DC720, 16");
extern f32 func_0038CE68(void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038CEA8(void *);
extern void func_0038D000(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038B4D0(s32, s32, s32, s32, s32, s32, s32, s32, long, long);

/* Draws the radar blip of a fixed world point (D_001DC730), placed like a moby's blip. The
   blip's x is mirrored when D_001D5477 is set, probably mirror mode. */
void func_L09_00317B20(void *up_vector, void *radar_matrix, long texture) {
    vu0_v4 offset;
    vu0_v4 vertical;
    vu0_v4 screen_pos;
    f32 height;
    f32 distance;
    f32 s;
    f32 half_size = 0.0115f;

    vec_sub_ba(&offset, &D_001DC730, D_001A4C60);
    height = func_0038CE68(&offset, up_vector);
    func_0038CE20(&vertical, up_vector, height);
    vec_sub_ab(&offset, &offset, &vertical);
    distance = func_0038CEA8(&offset);
    if (distance > 64.0f) {
        distance = 64.0f;
    } else if (distance < 8.0f) {
        distance = 8.0f;
    }
    s = distance * 0.015625f;
    func_0038D000(&offset, &offset, radar_matrix);
    func_0038CF68(&screen_pos, &offset, s * 0.085f);
    if (D_001D5477) {
        screen_pos.x = -screen_pos.x;
    }
    screen_pos.x = screen_pos.x + 0.865f - half_size;
    screen_pos.y = screen_pos.y * 1.25f + 0.84f - half_size;
    func_0038B4D0((s32)(screen_pos.x * D_001DC098), (s32)(screen_pos.y * D_001DC09C), (s32)(half_size * 2.0f * D_001DC098),
                  (s32)(half_size * 2.0f * D_001DC09C), 0, 0, 0x10, 0x10, D_001DC720, texture);
}
/* localdecomp:end func_L09_00317B20 */
