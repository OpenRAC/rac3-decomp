#include "common.h"

/* localdecomp:start func_L03_003C7EF0 */
void func_L01_004AA7E8(s32, s32);
extern u8 D_00142799[];

/* Keeps the moby shown only while the flag byte D_00142799 is set: it restores the draw flags
   and +0x98 from the moby's class, otherwise hides the moby and stops its sounds. Probably a
   display that appears once something has been earned. */
void func_L03_003C7EF0(void *moby) {
    if (*(u8 *)((u8 *)moby + 0x20) == 0) {
        *(u8 *)((u8 *)moby + 0x20) = 1U;
    }
    if (D_00142799[0] != 0) {
        void *moby_class = *(void **)((u8 *)moby + 0x24);
        *(u16 *)((u8 *)moby + 0x34) = (u16) ((*(u16 *)((u8 *)moby + 0x34)) & 0xFFBE);
        *(u16 *)((u8 *)moby + 0x34) = (u16) ((*(u16 *)((u8 *)moby + 0x34)) | (*(u16 *)((u8 *)moby_class + 0x44) & 0x1000));
        *(s32 *)((u8 *)moby + 0x98) = *(s32 *)((u8 *)moby_class + 0x10);
    } else {
        *(s32 *)((u8 *)moby + 0x98) = 0;
        *(u16 *)((u8 *)moby + 0x34) = (u16) (((*(u16 *)((u8 *)moby + 0x34)) | 0x41) & 0xEFFF);
        func_L01_004AA7E8((s32) moby, 1);
    }
}
/* localdecomp:end func_L03_003C7EF0 */

/* localdecomp:start func_L03_003C7F78 */
extern unsigned char D_0014279A[];

/* Keeps the moby shown only while the flag byte D_0014279A is set: it restores the draw flags
   and +0x98 from the moby's class, otherwise hides the moby and stops its sounds. Probably a
   display that appears once something has been earned. */
void func_L03_003C7F78(unsigned char *moby) {
    if (moby[0x20] == 0) {
        moby[0x20] = 1;
    }
    if (D_0014279A[0] != 0) {
        unsigned char *moby_class = *(unsigned char **)(moby + 0x24);
        unsigned short flags = *(unsigned short *)(moby + 0x34) & 0xFFBE;
        *(unsigned short *)(moby + 0x34) = flags;
        *(unsigned short *)(moby + 0x34) = flags | (*(unsigned short *)(moby_class + 0x44) & 0x1000);
        *(int *)(moby + 0x98) = *(int *)(moby_class + 0x10);
    } else {
        *(int *)(moby + 0x98) = 0;
        *(unsigned short *)(moby + 0x34) = ((*(unsigned short *)(moby + 0x34) | 0x41) & 0xEFFF);
        func_L01_004AA7E8((s32) moby, 1);
    }
}
/* localdecomp:end func_L03_003C7F78 */

/* localdecomp:start func_L03_003C8000 */
void func_L01_004AA7E8(s32, s32);
extern u8 D_0014279B[];

/* Keeps the moby shown only while the flag byte D_0014279B is set: it restores the draw flags
   and +0x98 from the moby's class, otherwise hides the moby and stops its sounds. Probably a
   display that appears once something has been earned. */
void func_L03_003C8000(void *moby) {
    if ((*(u8 *)((u8 *)moby + 0x20)) == 0) {
        *(u8 *)((u8 *)moby + 0x20) = 1U;
    }
    if (D_0014279B[0] != 0) {
        void *moby_class = *(void **)((u8 *)moby + 0x24);
        *(u16 *)((u8 *)moby + 0x34) = (u16) ((*(u16 *)((u8 *)moby + 0x34)) & 0xFFBE);
        *(u16 *)((u8 *)moby + 0x34) = (u16) ((*(u16 *)((u8 *)moby + 0x34)) | (*(u16 *)((u8 *)moby_class + 0x44) & 0x1000));
        *(s32 *)((u8 *)moby + 0x98) = *(s32 *)((u8 *)moby_class + 0x10);
    } else {
        *(s32 *)((u8 *)moby + 0x98) = 0;
        *(u16 *)((u8 *)moby + 0x34) = (u16) (((*(u16 *)((u8 *)moby + 0x34)) | 0x41) & 0xEFFF);
        func_L01_004AA7E8((s32) moby, 1);
    }
}
/* localdecomp:end func_L03_003C8000 */

/* localdecomp:start func_L03_003C8088 */
void func_L01_004AA7E8(s32, s32);
extern u8 D_0014279C[];

/* On its first update, hides the moby and stops its sounds if the flag byte D_0014279C is clear;
   afterwards it does nothing. */
void func_L03_003C8088(void *moby) {
    if ((*(u8 *)((u8 *)moby + 0x20)) == 0) {
        if (D_0014279C[0] == 0) {
            *(s32 *)((u8 *)moby + 0x98) = 0;
            *(u16 *)((u8 *)moby + 0x34) = (u16) (((*(u16 *)((u8 *)moby + 0x34)) | 0x41) & 0xEFFF);
            func_L01_004AA7E8((s32) moby, 1);
        }
        *(u8 *)((u8 *)moby + 0x20) = 1U;
    }
}
/* localdecomp:end func_L03_003C8088 */

/* localdecomp:start func_L03_003C80E8 */
void func_L01_004AA7E8(s32, s32);
extern u8 D_0014279D[];

/* On its first update, hides the moby and stops its sounds if the flag byte D_0014279D is clear;
   afterwards it does nothing. */
void func_L03_003C80E8(void *moby) {
    if ((*(u8 *)((u8 *)moby + 0x20)) == 0) {
        if (D_0014279D[0] == 0) {
            *(s32 *)((u8 *)moby + 0x98) = 0;
            *(u16 *)((u8 *)moby + 0x34) = (u16) (((*(u16 *)((u8 *)moby + 0x34)) | 0x41) & 0xEFFF);
            func_L01_004AA7E8((s32) moby, 1);
        }
        *(u8 *)((u8 *)moby + 0x20) = 1U;
    }
}
/* localdecomp:end func_L03_003C80E8 */

/* localdecomp:start func_L03_003C8148 */
void func_L01_004AA7E8(s32, s32);
extern u8 D_0014279E[];

/* Keeps the moby shown only while the flag byte D_0014279E is set: it restores the draw flags
   and +0x98 from the moby's class, otherwise hides the moby and stops its sounds. Probably a
   display that appears once something has been earned. */
void func_L03_003C8148(void *moby) {
    u8 *moby_class;

    if ((*(u8 *)((u8 *)moby + 0x20)) == 0) {
        *(u8 *)((u8 *)moby + 0x20) = 1U;
    }
    if (D_0014279E[0] != 0) {
        u16 flags = *(u16 *)((u8 *)moby + 0x34);
        moby_class = *(u8 **)((u8 *)moby + 0x24);
        flags &= 0xFFBE;
        *(u16 *)((u8 *)moby + 0x34) = flags;
        flags |= (*(u16 *)(moby_class + 0x44)) & 0x1000;
        *(u16 *)((u8 *)moby + 0x34) = flags;
        *(s32 *)((u8 *)moby + 0x98) = *(s32 *)(moby_class + 0x10);
    } else {
        *(s32 *)((u8 *)moby + 0x98) = 0;
        *(u16 *)((u8 *)moby + 0x34) = (u16) (((*(u16 *)((u8 *)moby + 0x34)) | 0x41) & 0xEFFF);
        func_L01_004AA7E8((s32) moby, 1);
    }
}
/* localdecomp:end func_L03_003C8148 */
