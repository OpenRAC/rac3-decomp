#include "common.h"
#include "vu0.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */

typedef int Q_3BA9A0 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3BA9A0;
typedef struct { f32 x, y; } V2_3BA9A0;
typedef struct { f32 v[3]; } V3_3BA9A0;
typedef struct { u8 pad[8]; u8 b8; } O_3BA9A0;
extern s32 D_001D8ED8;
extern s32 D_001D8EDC;
extern s32 D_001D8EF0;
extern s32 D_001D8EC0;
extern s32 D_001D8EC4;
extern s32 D_001D8F10;
extern f32 D_001D8EE0;
extern s32 D_001D8F50;
extern f32 D_001D8ED0;
extern f32 D_001D8ED4;
extern s32 D_001D8EC8;
extern s32 D_001D8ECC;
extern s32 D_001D8F70;
extern s32 D_001D8F00_003C0268;
extern V4_3BA9A0 D_003800C0[];
extern O_3BA9A0 *D_001DA318_003C0268;
extern V2_3BA9A0 D_001DA390_003C0268;
extern s32 D_001DA348_003C0268;
extern s32 D_001DA378_003C0268;
extern V4_3BA9A0 D_00222420[];
extern V4_3BA9A0 D_00222400[];
extern s32 D_001D9D00;
extern f32 D_001DA340;
extern void func_003C3278();
extern void func_003A97F8(s32, unsigned long);
extern void func_0038CB30(void);
extern s32 func_00382848();
extern void func_0038D408();
extern void func_0038D3E0(void *, void *, void *);
extern void func_0038D200(f32 *, void *, f32);
extern s32 func_0038DFB8(s32, s32, f32);
extern void func_0038D068();
extern long func_00389978(s32);
extern void func_003D3DDC();
extern f32 func_0038D2E0(void *, void *);
/* localdecomp:start func_003C0268 */
__asm__(".extern D_001D8ED8, 4");
__asm__(".extern D_001D8EDC, 4");
__asm__(".extern D_001D8EF0, 4");
__asm__(".extern D_001D8EC0, 4");
__asm__(".extern D_001D8EC4, 4");
__asm__(".extern D_001D8F10, 4");
__asm__(".extern D_001D8EE0, 4");
__asm__(".extern D_001D8F50, 4");
__asm__(".extern D_001D8ED0, 4");
__asm__(".extern D_001D8ED4, 4");
__asm__(".extern D_001D8EC8, 4");
__asm__(".extern D_001D8ECC, 4");
__asm__(".extern D_001D8F70, 4");
extern s32 D_001D8ED8;
extern s32 D_001D8EDC;
extern s32 D_001D8EF0;
extern s32 D_001D8EC0;
extern s32 D_001D8EC4;
extern s32 D_001D8F10;
extern f32 D_001D8EE0;
extern s32 D_001D8F50;
extern f32 D_001D8ED0;
extern f32 D_001D8ED4;
extern s32 D_001D8EC8;
extern s32 D_001D8ECC;
extern s32 D_001D8F70;
extern s32 D_001D8F00_003C0268;
extern V4_3BA9A0 D_003800C0[];
extern O_3BA9A0 *D_001DA318_003C0268;
extern V2_3BA9A0 D_001DA390_003C0268;
extern s32 D_001DA348_003C0268;
extern s32 D_001DA378_003C0268;
extern V4_3BA9A0 D_00222420[];
extern V4_3BA9A0 D_00222400[];
extern s32 D_001D9D00;
extern f32 D_001DA340;
extern void func_003C3278();
extern void func_003A97F8(s32, unsigned long);
extern void func_0038CB30(void);
extern s32 func_00382848();
extern void func_0038D408();
extern void func_0038D3E0(void *, void *, void *);
extern void func_0038D200(f32 *, void *, f32);
extern s32 func_0038DFB8(s32, s32, f32);
extern void func_0038D068();
extern long func_00389978(s32);
extern void func_003D3DDC();
extern f32 func_0038D2E0(void *, void *);
extern void func_00389858();
/* Draws the exhaust of a moby's six engine nozzles: a series of puffs per nozzle drifting along
   the jet, each drawn as a colored quad and then as a second quad with screen-space texture
   coordinates, probably a heat haze. Also gives each glow particle a random rotation. */
void func_003C0268(void *moby) {
    V4_3BA9A0 nozzle_pos, m10, m20, puff_pos;
    V4_3BA9A0 corners[4];
    V4_3BA9A0 moby_matrix[4];
    s32 phase_frame;
    V4_3BA9A0 *nozzle;
    V2_3BA9A0 *dst;
    f32 max_shift;
    s32 frames_per_puff;
    f32 shift;
    s32 i;
    s32 j;
    s32 k;
    O_3BA9A0 **glow_table;
    f32 s;
    s32 r;
    s32 color;
    f32 age;
    glow_table = &D_001DA318_003C0268;
    func_003A97F8(8, 5);
    func_003A97F8(0x14, 0xFF9000000260UL);
    func_003A97F8(0x47, 0x513F1);
    func_0038CB30();
    frames_per_puff = D_001D8ED8 / D_001D8EDC;
    phase_frame = (D_001D9D00 + frames_per_puff) % D_001D8ED8;
    phase_frame = D_001D9D00 + phase_frame / frames_per_puff * frames_per_puff;
    func_003C3278((u8 *)moby, 0, (u8 *)moby_matrix);
    for (i = 0; i < 6; i++) {
        r = (u8)func_00382848(0xFF);
        (*(O_3BA9A0 **)((u32)glow_table + (i << 2) + 4))->b8 = r;
        func_0038D408(&nozzle_pos, &D_003800C0[i], moby_matrix);
        for (j = 0; j < D_001D8EDC; j++) {
            nozzle = &D_003800C0[i];
            age = (f32)((phase_frame + D_001D8ED8 / D_001D8EDC * j) % D_001D8ED8) / (f32)D_001D8ED8;
            if (0.0f < nozzle->y) func_0038D3E0(&m10, &D_001D8EF0, moby_matrix);
            else func_0038D3E0(&m10, &D_001D8F00_003C0268, moby_matrix);
            func_0038D200((f32 *)&m10, &m10, age);
            vec_add_ab(&puff_pos, &nozzle_pos, &m10);
            shift = 1.0f;
            color = func_0038DFB8(D_001D8EC0, D_001D8EC4, age);
            for (k = 0; k < 4; k++) {
                V4_3BA9A0 *pm = &((V4_3BA9A0 *)&D_001D8F10)[k];
                s32 *pf = &(&D_001DA378_003C0268)[k];
                V3_3BA9A0 *pc = &((V3_3BA9A0 *)&D_001DA348_003C0268)[k];
                *pf = color;
                m20 = *pm;
                s = D_001D8EE0 * age + shift;
                m20.y *= s;
                m20.z *= s;
                func_0038D3E0(&corners[k], &m20, D_00222420);
                func_0038D200((f32 *)&corners[k], &corners[k], D_001DA340);
                vec_add_ab(&corners[k], &corners[k], &puff_pos);
                func_0038D068(pc, &corners[k], 0xC);
                dst = &(&D_001DA390_003C0268)[k];
                {
                    f32 *a = (f32 *)&((V2_3BA9A0 *)&D_001D8F50)[k], *b = (f32 *)dst;
                    s32 c;
                    for (c = 1; c != -1; c--) *b++ = *a++;
                }
            }
            func_003A97F8(6, func_00389978(0x16));
            func_003A97F8(0x42, 0x800000006AUL);
            func_003D3DDC(4, &D_001DA348_003C0268, &D_001DA378_003C0268, &D_001DA390_003C0268, 1);
            shift = D_001D8ED0 * (1.0f / (func_0038D2E0(&puff_pos, D_00222400) + 1.0f));
            max_shift = D_001D8ED4;
            if (max_shift < shift) shift = max_shift;
            else if (shift < -max_shift) shift = -max_shift;
            color = func_0038DFB8(D_001D8EC8, D_001D8ECC, age);
            for (k = 0; k < 4; k++) {
                (&D_001DA378_003C0268)[k] = color;
                func_00389858(&corners[k], &(&D_001DA390_003C0268)[k], &((f32 *)&D_001DA390_003C0268 + 1)[k * 2]);
                (&D_001DA390_003C0268)[k].x += ((V2_3BA9A0 *)&D_001D8F70)[k].x * shift;
                ((f32 *)&D_001DA390_003C0268 + 1)[k * 2] += ((V2_3BA9A0 *)((f32 *)&D_001D8F70 + 1))[k].x * shift;
            }
            func_003A97F8(6, func_00389978(-1));
            func_003A97F8(0x42, 0x8000000054UL);
            func_003D3DDC(4, &D_001DA348_003C0268, &D_001DA378_003C0268, &D_001DA390_003C0268, 1);
        }
    }
    func_003A97F8(8, 0);
    func_003A97F8(0x47, 0x5360B);
}
/* localdecomp:end func_003C0268 */
