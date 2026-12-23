#include "common.h"

/* localdecomp:start func_L03_0032EDE0 */
extern void func_L03_0032EE30(char *, int);

/* Removes the live enemies of all three enemy groups. */
void func_L03_0032EDE0(char *console)
{
    int i;
    for (i = 0; i < 3; i++)
        func_L03_0032EE30(console, i);
}
/* localdecomp:end func_L03_0032EDE0 */

/* localdecomp:start func_L03_0032EE30 */
extern u16 *D_L03_0021C620[];
extern u8 *D_L03_001DF99C;
__asm__(".extern D_L03_001DF99C, 16");
extern s32 D_L03_001DF9D8_0032EE30;
__asm__(".extern D_L03_001DF9D8_0032EE30, 16");
extern void *func_L03_0032F6A8(void *);
extern void func_L03_0032F6F8(s32, void *);

typedef struct {
    u8 pad[0xA8];
    s32 idx[1];
} S_0032EE30;

/* Calls the callback at offset 8 of the challenge record for every enemy of one group whose
   state is 2 or more. */
void func_L03_0032EE30(char *console, int group) {
    u8 *pvars = *(u8 **)(console + 0x68);
    u16 *entry = D_L03_0021C620[((S_0032EE30 *)pvars)->idx[group]];
    s32 k;
    u8 *enemy;
    while (1) {
        k = ((S_0032EE30 *)pvars)->idx[group];
        if ((k & 0xFF) == 0xFF) break;
        if (D_L03_001DF9D8_0032EE30 < k) break;
        if (entry == 0) break;
        if (!((s16)entry[-1] >= 0 || entry == D_L03_0021C620[((S_0032EE30 *)pvars)->idx[group]])) break;
        enemy = D_L03_001DF99C + ((*entry & 0x7FFF) << 8);
        if (enemy == 0) break;
        if (enemy[0x20] >= 2)
            func_L03_0032F6F8(((s32 *)func_L03_0032F6A8(enemy))[2], enemy);
        entry++;
    }
}
/* localdecomp:end func_L03_0032EE30 */

/* localdecomp:start func_L03_0032EF78 */
extern u16 *D_L03_0021C620[];
extern u8 *D_L03_001DF99C;
__asm__(".extern D_L03_001DF99C, 16");
extern s32 D_L03_001DF9D8;
extern void func_L02_003A0200(u8 *);
/* Calls func_L02_003A0200 on every moby of the group whose index is at pvars+0xC0. */
void func_L03_0032EF78(u8 *console) {
    u8 *pvars = *(u8 **)(console + 0x68);
    u16 *entry = D_L03_0021C620[*(s32 *)(pvars + 0xC0)];
    s32 k;
    u8 *moby;
    while (1) {
        k = *(s32 *)(pvars + 0xC0);
        if ((k & 0xFF) == 0xFF) break;
        if (D_L03_001DF9D8 < k) break;
        if (entry == 0) break;
        if (!((s16)entry[-1] >= 0 || entry == D_L03_0021C620[k])) break;
        moby = D_L03_001DF99C + ((*entry & 0x7FFF) << 8);
        if (moby == 0) break;
        entry++;
        func_L02_003A0200(moby);
    }
}
/* localdecomp:end func_L03_0032EF78 */
