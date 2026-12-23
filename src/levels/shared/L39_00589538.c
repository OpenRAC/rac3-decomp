#include "common.h"

/* localdecomp:start func_L39_00589538 */
extern int *D_L39_0024CAD0;
extern int *D_L39_0024B9F4;
extern int D_002402F0;
extern int D_002402F4;
extern int D_001FC450[];
extern int D_L39_0024B9FC;
extern int D_L39_0024BA00;
__asm__(".extern D_L39_0024CAD0, 16");
__asm__(".extern D_L39_0024B9F4, 16");
__asm__(".extern D_002402F0, 16");
__asm__(".extern D_002402F4, 16");
__asm__(".extern D_L39_0024BA00, 16");
extern long D_001D6E20_sda;
extern long D_001D6E28_sda;
extern int D_001D6E30_sda;
extern long D_L39_0025DDC0[];
extern char D_L39_0024BCE0[] __attribute__((section(".sdata")));

extern void func_L39_00591B88(void);

/* Starts a new round of texture paging: reserves a DMA tag in the chain, resets the VRAM texture
   cursor and upload count and forgets the cached TEX0 words. With keep_tables zero it also
   clears the level tables' record of pages that are no longer in VRAM. */
void func_L39_00589538(int keep_tables) {
    int *chain = D_L39_0024CAD0;
    int i;
    D_L39_0024B9F4 = chain;
    chain += 4;
    D_L39_0024CAD0 = chain;
    D_002402F0 = D_002402F4;
    D_L39_0024B9FC = 0;
    {
        int k;
        for (k = 0; k < D_L39_0024BA00; k++) {
            D_L39_0025DDC0[k * 2] = 0;
        }
    }
    D_001D6E20_sda = 0;
    D_001D6E28_sda = 0;
    D_001D6E30_sda = 0;
    if (keep_tables == 0) {
        for (i = 0; i < *(int *)(*(char **)(D_L39_0024BCE0 + 0x18) + 0x44); i++) {
            unsigned short *page = (unsigned short *)(i * 8 + *(int *)(D_L39_0024BCE0 + 0x24) + 4);
            if (*page >= (D_001FC450[1] >> 8)) {
                *page = 0;
            }
        }
        {
            int j;
            for (j = 0; j < *(int *)(*(char **)(D_L39_0024BCE0 + 0x18) + 0x24); j++) {
                *(short *)(*(char **)(D_L39_0024BCE0 + 0x28) + j * 8 + 4) = 0;
            }
        }
    }
    func_L39_00591B88();
}
/* localdecomp:end func_L39_00589538 */
