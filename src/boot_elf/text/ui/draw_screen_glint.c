#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 388618.c's earlier functions */
extern void (*D_001D9A40[2])(s32);
extern f32 func_0038D248(void *, void *);
extern void func_0038D348(s32 a, s32 b, f32 x);
extern s32 func_0038CEB0(void *);

/* localdecomp:start func_00388638 */
/* from the NTSC decomp's func_00388610 (US boot_elf); PAL's tail differs */
typedef int Q_00388638 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00388638;
typedef struct { V_00388638 pos[4]; s32 rgba[4]; f32 uv[4][2]; long clamp, tex, tex1, alpha; } P_00388638;
typedef struct { u8 p0[0x24]; f32 uv_scale_x, uv_scale_y; u8 p2C[8]; f32 glint_speed, glint_position; s32 glint_delay; } O_00388638;
__asm__(".extern D_001D59B0_00388638, 4");
__asm__(".extern D_001D59B4_00388638, 4");
__asm__(".extern D_001D59B8_00388638, 4");
__asm__(".extern D_001D59BC_00388638, 4");
__asm__(".extern D_001D5948_00388638, 4");
__asm__(".extern D_001D5958_00388638, 4");
extern f32 D_001D59B0_00388638, D_001D59B4_00388638, D_001D59BC_00388638;
extern s32 D_001D59B8_00388638;
extern f32 D_001D5948_00388638;
extern f32 D_001D594C_00388638;
extern f32 D_001D5950_00388638;
extern f32 D_001D5954_00388638;
extern f32 D_001D5958_00388638;
extern f32 D_001D595C_00388638;
extern f32 D_001D5960_00388638;
extern f32 D_001D5964_00388638;
extern V_00388638 D_00222480_00388638;
extern s32 func_0038CEB0(void *);
extern void func_003C4450_00388638(V_00388638 *, V_00388638, V_00388638, f32);
extern void func_0038D270_00388638(V_00388638 *, V_00388638, V_00388638);
extern f32 func_0038D248(void *, void *);
extern void func_0038D348(s32 a, s32 b, f32 x);
extern f32 func_003C4440(f32, f32, f32);
extern void func_003D3158();
extern s32 func_00382878(s32, s32);
/* Adds the x, y and z of two vectors on VU0 and stores the result in d. */
static __inline__ void vaddA_00388638(V_00388638 *out, V_00388638 *a, V_00388638 *b) {
    Q_00388638 sum, addend;
    __asm__("lqc2 %0, %1" : "=j"(sum) : "m"(*a));
    __asm__("lqc2 %0, %1" : "=j"(addend) : "m"(*b));
    __asm__("vadd.xyz %0, %0, %1" : "+j"(sum) : "j"(addend));
    __asm__("sqc2 %1, %0" : "=m"(*out) : "j"(sum));
}
/* Draws a textured band across the surface spanned by the four corners, lifted slightly towards
   the camera, and slides it along by the object's speed; probably a glint sweeping over a
   screen. When the band reaches the end it wraps around and waits a random delay, and nothing is
   drawn while that timer runs. */
void func_00388638(O_00388638 *display, V_00388638 *corners, long tex) {
    P_00388638 packet;
    V_00388638 point_a, point_b;
    Q_00388638 x0, x1, x2, x3, edge_a, edge_b;
    f32 lift, facing;
    if (func_0038CEB0(&display->glint_delay) == 0) return;
    packet.tex1 = 0xFF9000000260UL;
    packet.tex = tex;
    packet.clamp = 5;
    packet.alpha = 0x8000000044UL;
    packet.rgba[0] = packet.rgba[1] = packet.rgba[2] = packet.rgba[3] = D_001D59B8_00388638;
    point_a = corners[0];
    point_b = corners[1];
    func_003C4450_00388638(&packet.pos[0], point_a, point_b, display->glint_position - D_001D59B0_00388638);
    point_a = corners[0];
    point_b = corners[1];
    func_003C4450_00388638(&packet.pos[1], point_a, point_b, display->glint_position + D_001D59B0_00388638);
    point_a = corners[2];
    point_b = corners[3];
    func_003C4450_00388638(&packet.pos[2], point_a, point_b, display->glint_position - D_001D59B0_00388638);
    point_a = corners[2];
    point_b = corners[3];
    func_003C4450_00388638(&packet.pos[3], point_a, point_b, display->glint_position + D_001D59B0_00388638);
    {
    V_00388638 normal;
    V_00388638 to_camera;
    __asm__("lqc2 %0, %1" : "=j"(x0) : "m"(corners[1]));
    __asm__("lqc2 %0, %1" : "=j"(x1) : "m"(corners[0]));
    __asm__("lqc2 %0, %1" : "=j"(x2) : "m"(corners[2]));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(edge_a) : "j"(x0), "j"(x1));
    __asm__("lqc2 %0, %1" : "=j"(x3) : "m"(corners[0]));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(edge_b) : "j"(x2), "j"(x3));
    __asm__("sqc2 %1, %0" : "=m"(point_a) : "j"(edge_a));
    __asm__("sqc2 %1, %0" : "=m"(point_b) : "j"(edge_b));
    func_0038D270_00388638(&normal, point_a, point_b);
    __asm__("lqc2 %0, %1" : "=j"(x0) : "m"(corners[0]));
    __asm__("lqc2 %0, %1" : "=j"(x1) : "m"(D_00222480_00388638));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(x1) : "j"(x1), "j"(x0));
    __asm__("sqc2 %1, %0" : "=m"(to_camera) : "j"(x1));
    facing = func_0038D248(&normal, &to_camera);
    lift = D_001D59BC_00388638;
    if (!(0.0f < facing)) lift = -lift;
    func_0038D348((s32)&normal, (s32)&normal, lift);
    vaddA_00388638(&packet.pos[0], &packet.pos[0], &normal);
    vaddA_00388638(&packet.pos[1], &packet.pos[1], &normal);
    vaddA_00388638(&packet.pos[2], &packet.pos[2], &normal);
    vaddA_00388638(&packet.pos[3], &packet.pos[3], &normal);
    }
    packet.uv[0][0] = display->uv_scale_x * D_001D5948_00388638 + 0.5f + D_001D59B4_00388638;
    packet.uv[1][0] = display->uv_scale_x * D_001D594C_00388638 + 0.5f + D_001D59B4_00388638;
    packet.uv[2][0] = display->uv_scale_x * D_001D5950_00388638 + 0.5f - D_001D59B4_00388638;
    packet.uv[3][0] = display->uv_scale_x * D_001D5954_00388638 + 0.5f - D_001D59B4_00388638;
    packet.uv[0][1] = display->uv_scale_y * func_003C4440(D_001D5958_00388638, D_001D595C_00388638, display->glint_position - D_001D59B0_00388638) + 0.5f;
    packet.uv[1][1] = display->uv_scale_y * func_003C4440(D_001D595C_00388638, D_001D5958_00388638, display->glint_position - D_001D59B0_00388638) + 0.5f;
    packet.uv[2][1] = display->uv_scale_y * func_003C4440(D_001D5960_00388638, D_001D5964_00388638, display->glint_position - D_001D59B0_00388638) + 0.5f;
    packet.uv[3][1] = display->uv_scale_y * func_003C4440(D_001D5964_00388638, D_001D5960_00388638, display->glint_position - D_001D59B0_00388638) + 0.5f;
    func_003D3158(&packet, 0, 0);
    display->glint_position += display->glint_speed;
    if (0.0f < display->glint_speed) {
        if (1.0f - D_001D59B0_00388638 <= display->glint_position) {
            display->glint_position -= 1.0f;
            display->glint_delay = (func_00382878(0x1E, 0x78) * 5 + 2) / 6;
        }
        if (display->glint_position < D_001D59B0_00388638) display->glint_position = D_001D59B0_00388638;
    } else {
        if (display->glint_position <= D_001D59B0_00388638) {
            display->glint_position += 1.0f;
            display->glint_delay = (func_00382878(0x1E, 0x78) * 5 + 2) / 6;
        }
        if (1.0f - D_001D59B0_00388638 <= display->glint_position) display->glint_position = 1.0f - D_001D59B0_00388638;
    }
}
/* localdecomp:end func_00388638 */
