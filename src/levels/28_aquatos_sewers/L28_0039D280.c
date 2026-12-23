#include "common.h"

/* localdecomp:start func_L28_0039D280 */
extern u8 D_L28_001E1540[];
extern void func_L01_00404808(void *, void *);
extern void func_L05_0035E050(void *);
extern f32 func_L01_0040E548(void *, void *);
extern void func_L01_004472C0(void *);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D0B0(f32);
extern s32 func_0038DBD8(f32, u32, u32);
/* Per-frame upkeep of the small amoeboid: counts frames in the state (+0x96), probes the ground
   when visible and within 32 units of the point at D_L28_001E1540 (probably the camera), queues
   its extra draw callback unless dormant, and pulses its color. */
void func_L28_0039D280(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 pulse_phase;
    if (*(u16 *)(moby + 0x96) <= 0xFFFE) *(u16 *)(moby + 0x96) = *(u16 *)(moby + 0x96) + 1;
    if (moby[0x31] != 0) {
        if (func_L01_0040E548(D_L28_001E1540, moby + 0x10) < 1024.0f) {
            func_L01_004472C0(moby);
            moby[0x6F] = 0x1E;
        }
    }
    if (moby[0x20] != 1 && moby[0x31] != 0) func_L01_00404808(func_L05_0035E050, moby);
    pulse_phase = func_0038DAB8(*(f32 *)(pvars + 0x1CC), 0.15358898f);
    *(f32 *)(pvars + 0x1CC) = pulse_phase;
    *(s32 *)(moby + 0x78) = func_0038DBD8((func_0038D0B0(pulse_phase) + 1.0f) * 0.5f, 0x8000A0A0, 0x80005050);
}
/* localdecomp:end func_L28_0039D280 */
