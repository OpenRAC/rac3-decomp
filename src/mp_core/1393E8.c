#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_001393E8 */
typedef struct {
    s16 inter;
    s16 omode;
    s16 ffmode;
    u16 version;
    int vsc;
    int vscid;
} GParam_12BEE8;
GParam_12BEE8 *func_00139578_001393E8(void);
u64 func_001265A0(u64 imr);
void func_00126D00(int n);
void func_00125F60(int n, int id);
void func_00125E60(int inter, int omode, int ffmode);

void func_001393E8(short mode, short inter, short omode, short ffmode)
{
    GParam_12BEE8 *gp;

    switch (mode) {
    case 0:
        gp = func_00139578_001393E8();
        *(volatile u64 *)0x12001000 = 0x200;
        gp->inter = inter;
        gp->omode = omode;
        gp->version = (*(volatile u64 *)0x12001000 >> 16) & 0xFF;
        func_001265A0(0xFF00);
        gp->ffmode = ffmode != 0;
        if (gp->vsc) {
            func_00126D00(2);
            func_00125F60(2, gp->vscid);
            gp->vsc = 0;
            gp->vscid = 0;
        }
        func_00125E60(inter & 1, omode & 0xFF, ffmode & 1);
        break;
    case 1:
        *(volatile u64 *)0x12001000 = 0x100;
        break;
    case 5:
        gp = func_00139578_001393E8();
        gp->inter = inter;
        gp->omode = omode;
        gp->ffmode = ffmode != 0;
        gp->version = (*(volatile u64 *)0x12001000 >> 16) & 0xFF;
        func_00125E60(inter & 1, omode & 0xFF, ffmode & 1);
        break;
    }
}
/* localdecomp:end func_001393E8 */
