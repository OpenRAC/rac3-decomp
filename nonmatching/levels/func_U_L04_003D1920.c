/* NTSC-U near miss for marcadia smoke particles, based on func_L04_003D37F8
 * in src/levels/shared/L04_003D3520.c.
 *
 * Check using the PAL function name for its source file context and flags.
 * python3 tools/check.py --version us nonmatching/levels/func_U_L04_003D1920.c func_L04_003D37F8
 *
 * 2 instructions differ at offsets 0x1EC and 0x1F0. The spawner loads
 * lifetime and size in the reverse order.
 * The PAL comparison can also print words past the shorter NTSC-U function.
 */
/* localdecomp:start func_L04_003D37F8 */
typedef int Q_003D37F8 __attribute__((mode(TI)));
typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) V_003D37F8;
extern s32 D_L04_001DF940;
extern f32 func_L01_00443A18(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_003824E0(f32, f32);
extern s32 func_00382498(s32, s32);
extern void func_0038CE20(void *, void *, f32);
extern void func_L01_004668A0(void *, void *, s32, s32, s32, f32);

void func_L04_003D37F8(u8 *self, u8 *p) {
    V_003D37F8 pos, vel, tmp;
    s32 c, color;
    f32 size;
    V_003D37F8 *vp;
    if (!(D_L04_001DF940 & 1)) {
        *(f32 *)(p + 0x9C) = func_0038DAB8(*(f32 *)(p + 0x9C), func_L01_00443A18(0.052359879f, 0.104719758f));
        *(Q_003D37F8 *)&pos = *(Q_003D37F8 *)(self + 0x10);
        pos.z += 1.0f;
        pos.x += func_0038D098(*(f32 *)(p + 0x9C)) * func_L01_00443A18(0.5f, 1.0f);
        pos.y += func_0038D0B0(*(f32 *)(p + 0x9C)) * func_L01_00443A18(0.5f, 1.0f);
        if (*(s32 *)(p + 0x90)) {
            func_0038CE20(&tmp, self + 0xC0, 3.0f);
            vec_add_ab(&pos, &tmp, &pos);
        }
        vel.x = func_0038D098(*(f32 *)(p + 0x9C)) * (func_003824E0(0.5f, 2.0f) * 0.016666668f);
        vel.y = func_0038D0B0(*(f32 *)(p + 0x9C)) * (func_003824E0(0.5f, 2.0f) * 0.016666668f);
        vel.z = 0.0f;
        vel.z = func_003824E0(0.033333335f, 0.083333336f);
        c = func_00382498(0x10, 0x20);
        color = (c << 16) | 0x80000000 | (c << 8) | c;
        vp = &vel;
        size = func_003824E0(3.0f, 5.0f) * 210000.0f;
        func_L01_004668A0(&pos, vp, color, 0x101010, func_00382498(0x50, 0x78), size);
    }
}
/* localdecomp:end func_L04_003D37F8 */
