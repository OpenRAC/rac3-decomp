#include "common.h"

/* localdecomp:start func_L41_0041B9C8 */
#include "vu0.h"
extern s32 *D_00241120;
extern s32 D_002412DC;
__asm__(".extern D_L41_002476F8, 4");
__asm__(".extern D_L41_00247704, 4");
__asm__(".extern D_L41_00247708, 4");
__asm__(".extern D_L41_0024770C, 4");
__asm__(".extern D_L41_00247710, 4");
__asm__(".extern D_L41_00247714, 4");
__asm__(".extern D_L41_00247718, 4");
extern s32 D_L41_002476F8;
extern f32 D_L41_00247704;
extern f32 D_L41_00247708;
extern f32 D_L41_0024770C;
extern f32 D_L41_00247710;
extern f32 D_L41_00247714;
extern f32 D_L41_00247718;
extern s32 func_L39_005BE900(void *, s32, f32);
extern s32 func_L39_005B4398(s32);
extern void func_L41_0041B350(void *, s32, f32, f32, f32, f32, f32, f32, f32);
extern void func_L41_0041B578(void *, f32, f32, f32);

/* debris_and_smoke_burst: When a point is in view (sphere test, radius 128), emits count bursts: smoke puffs (smoke_puff_burst) or, on one in four on the normal maps, a debris chunk (debris_chunk_spawn).
 * @param pos the position.
 * @param count the number of bursts.
 * @param scale debris speed scale.
 * @param lo smallest debris size factor.
 * @param hi largest debris size factor.
 */
void func_L41_0041B9C8(u8 *pos, s32 count, f32 scale, f32 lo, f32 hi) {
    vu0_v4 probe;
    s32 always_smoke = 0;
    *(vu0_q *)&probe = *(vu0_q *)pos;
    probe.w = 5.0f;
    if (func_L39_005BE900(&probe, 0, 128.0f) != -1) {
        if (D_002412DC == 0x2D || D_002412DC == 0x37) {
            always_smoke = 1;
        }
        if (!(*D_00241120 < 3)) {
            always_smoke = 1;
        }
        if (count > 0) {
            do {
                if (always_smoke != 0 || func_L39_005B4398(4) != 0) {
                    func_L41_0041B350(pos, D_L41_002476F8, 15.6f, D_L41_00247704, D_L41_00247708, D_L41_0024770C, D_L41_00247710, D_L41_00247714, D_L41_00247718);
                } else {
                    func_L41_0041B578(pos, scale, lo, hi);
                }
                count--;
            } while (count != 0);
        }
    }
}
/* localdecomp:end func_L41_0041B9C8 */

/* localdecomp:start func_L41_0041BAF8 */
extern f32 D_L41_0024A100[];
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern void func_00382760(void *, f32, f32, f32);
extern u8 *func_L01_004669B0(void *, f32, f32, f32, f32, s32, void *, u32, s32);
extern s32 func_L39_005B43C8(s32, s32);
extern f32 func_L39_005B4410(f32, f32);
extern f32 func_L39_005B4468(f32, f32);

/* smoke_plume_emit: when pos is in view, emits count smoke particles (a third as many with 3 or
   more players) scattered around it, with random speed and direction within 90 degrees of the
   heading towards D_L41_0024A100 (probably the camera). color is passed to particle_spawn_smoke
   and scale sets spread, speed and size. */
void func_L41_0041BAF8(f32 *pos, s32 count, u32 color, f32 scale) {
    vu0_v4 probe;
    vu0_v4 spawn_pos;
    vu0_v4 velocity;
    s32 sign = 1;
    s32 i;
    f32 heading;
    f32 speed;
    f32 pitch;
    f32 yaw;
    u8 *puff;
    u8 *puff_data;
    *(vu0_q *)&probe = *(vu0_q *)pos;
    probe.w = 5.0f;
    if (func_L39_005BE900(&probe, 0, 128.0f) != -1) {
        heading = func_0038D160(D_L41_0024A100[0] - pos[0], D_L41_0024A100[1] - pos[1]);
        if (!(*D_00241120 < 3)) {
            count /= 3;
        }
        for (i = 0; i < count; i++) {
            sign = -sign;
            spawn_pos.x = pos[0] + func_L39_005B4468(0.0f, 1.0f) * scale;
            spawn_pos.y = pos[1] + func_L39_005B4468(0.0f, 1.0f) * scale;
            spawn_pos.z = pos[2] + func_L39_005B4468(0.0f, 1.0f) * scale;
            speed = func_L39_005B4410(0.020000001f, 0.040000003f) * scale;
            pitch = func_L39_005B4468(0.0f, 1.3962634f);
            yaw = func_0038DAB8(heading, func_L39_005B4468(0.0f, 1.5707964f));
            func_00382760(&velocity, speed, yaw, pitch);
            puff = func_L01_004669B0(&spawn_pos, 0.0f, 1.0f, 1.05f, scale * 1.5f * 210000.0f, sign, &velocity, color, 0);
            if (puff != 0) {
                puff_data = puff + 0x20;
                *(s16 *)(puff + 0xA) = (func_L39_005B43C8(40, 70) * 5 + 2) / 6;
                puff[9] = 0x44;
                *(s32 *)(puff_data + 4) = 3;
                *(f32 *)(puff_data + 0x1C) = (f32)((func_L39_005B43C8(1, 10) * 5 + 2) / 6);
                puff_data[0xA] = 0x40;
                puff[3] = 0x44;
                puff_data[0xB] = puff[0xA];
            }
        }
    }
}
/* localdecomp:end func_L41_0041BAF8 */
