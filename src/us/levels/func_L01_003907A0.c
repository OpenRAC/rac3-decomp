/* NTSC-U counterpart of func_L01_00391BD0 (src/levels/shared/L01_003916E8.c). */
#include "common.h"
extern u8 D_L01_002C5640[];
extern u8 D_001A4BE0[];
extern u8 D_001425C0[];
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"


/* localdecomp:start func_L01_003907A0 */
#include "vu0.h"
typedef int Q_00391BD0 __attribute__((mode(TI)));
typedef struct {
    Q_00391BD0 pos, vel;
    f32 f20, f24, f28, f2C;
    s32 f30, f34, color, life, start;
    u8 *owner;
    s32 f48, f4C;
} Effect_00391BD0;
extern Effect_00391BD0 D_L01_0029F260[];
extern u8 D_001A4BE0[];
extern u8 D_001425C0[];
extern u8 D_L01_002C5640[];
void func_L01_003907A0(u8 *obj, Q_00391BD0 *pos, s32 kind)
{
    extern f32 func_0037E250(f32, f32);
    extern s32 func_0037E208(s32, s32);
    extern f32 func_0037E2A8(void);
    extern f32 func_L01_00440918(f32, f32);
    s32 *vars = *(s32 **)(obj + 0x68);
    u8 *base = (u8 *)D_L01_0029F260;
    u8 *hero = D_001A4BE0;
    u8 *map = D_001425C0;
    u8 *weapons = D_L01_002C5640;
    s32 i;
    Effect_00391BD0 *p;
    for (i = 0; i < 128; ++i) {
        p = (Effect_00391BD0 *)(i * 80 + base);
        if (p->owner == 0) {
            p->owner = obj;
            p->f30 = kind;
            p->pos = *pos;
            qzero(&p->vel);
            {
                u8 type = weapons[*(u8 *)(*(s32 *)(hero + 0x1228) + (s32)map) * 240 + 1];
                if (type == 1) p->color = 0x601010;
                else if (type == 2) p->color = 0x204060;
                else if (type == 3) p->color = 0x101060;
                else p->color = 0x601010;
            }
            p->f20 = func_0037E250(0.1f, 0.2f);
            p->f24 = func_0037E250(0.3f, 0.4f);
            p->life = (func_0037E208(25, 40));
            p->start = p->life;
            p->f2C = func_0037E2A8();
            p->f28 = func_L01_00440918(180.0f, 360.0f) * 0.017453292f * 0.0166666675f;
            ++*vars;
            break;
        }
    }
}
/* localdecomp:end func_L01_003907A0 */
