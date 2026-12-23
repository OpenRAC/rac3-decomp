#include "common.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

typedef int s128 __attribute__((mode(TI)));
typedef struct FlameEmitterParticle FlameEmitterParticle;

/* NTSC-U counterpart of func_L01_0046EEA0. */
/* localdecomp:start func_L01_0046B7D0 */
typedef struct {
    s128 q;
    s32 hero;
    s32 b;
    u8 c, d;
    s16 e;
    f32 f;
    s32 g;
} FlameDamageInfo;

extern s32 func_003883C8(s16 *);
extern void func_003C7CE0(void *);
extern s32 func_003894A0(s32, s32, f32);
extern void func_003BF6A8(void *, f32);
extern s32 func_0013D3E0(void);
extern u8 *D_L01_00221200_0046B7D0[];
extern u8 *D_L01_001E02F8_0046B7D0;
extern FlameEmitterParticle *func_L01_0046B5E8_0046B7D0(s128 *pos, u8 a1, u8 a2, s16 a3, u8 a4, u8 a5, s32 a6, f32 sx, f32 sy);
extern s32 func_003CF790(void *, s32, void *, void *, f32);
extern u8 hero_us[];
extern s32 D_L01_001DFBC0_0046B7D0;

static __inline__ s32 read_ratchet_moby(u8 *h) { return *(s32 *)(h + 0x25C0); }

void func_L01_0046B7D0(u8 *o)
{
    u8 *c = o + 0x20;
    vu0_v4 t;
    FlameDamageInfo s;
    f32 f;
    f32 sc;
    s32 i;
    s32 r;

    switch (c[0x14]) {
    case 0:
        i = 0;
        if (c[0x13] != 0) {
            do {
                t = *(vu0_v4 *)(o + 0x10);
                func_003BF6A8(&t, 0.05f);
                sc = 1.0f;
                if (*(s16 *)(o + 0xA) < 10) {
                    sc = (f32)*(s16 *)(o + 0xA) / 10.0f;
                }
                i++;
                func_L01_0046B5E8_0046B7D0((s128 *)&t, 0, 1, *(s16 *)(c + 0x10), c[0x13], c[0x15], *(s32 *)(c + 0x18), *(f32 *)(c + 0x1C), sc);
            } while (i < c[0x13]);
        }
        if (func_003883C8((s16 *)(o + 0xA)) != 0) {
            func_003C7CE0(o);
        }
        qzero(&s.q);
        s.hero = read_ratchet_moby(hero_us);
        s.b = 0x10000;
        s.c = 2;
        s.e = 0x820;
        s.d = 1;
        s.f = 1.0f;
        s.g = 0;
        if ((D_L01_001DFBC0_0046B7D0 + c[0x17]) % 10 == 0) {
            func_003CF790(o + 0x10, 0x10, (void *)s.hero, &s, 0.2f);
        }
        return;
    case 1:
        vec_add_ab(o + 0x10, o + 0x10, o + 0x20);
        f = ((f32)c[0x15] - (f32)*(s16 *)(o + 0xA)) / (f32)c[0x15];
        *(s32 *)(o + 4) = func_003894A0((c[0x16] << 24) | 0x4060, 0x8FAFFF, f);
        if (f < 0.6f) {
            *(f32 *)(o + 0xC) = *(f32 *)(o + 0xC) + 9030.0f;
        } else {
            *(f32 *)(o + 0xC) = *(f32 *)(o + 0xC) - 16800.0f;
        }
        r = func_0013D3E0();
        o[2] = D_L01_00221200_0046B7D0[0][r & 7];
        if (((o - D_L01_001E02F8_0046B7D0) >> 6) & 1) {
            o[8] = o[8] + 1;
        } else {
            o[8] = o[8] - 1;
        }
        if (func_003883C8((s16 *)(o + 0xA)) != 0) {
            func_003C7CE0(o);
        }
        return;
    }
}
/* localdecomp:end func_L01_0046B7D0 */
