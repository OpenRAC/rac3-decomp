#include "common.h"

/* localdecomp:start func_L39_00609468 */
void func_00194A38(s32);
void func_00194AF8();

/* Closes the movie file: stops the disc read and waits for it. Returns 1. */
s32 func_L39_00609468(void) {
    func_00194AF8();
    func_00194A38(0);
    return 1;
}
/* localdecomp:end func_L39_00609468 */

/* localdecomp:start func_L39_00609490 */
extern s32 D_001DA058_sda __attribute__((section(".sdata")));
extern u8 D_L39_00245770[];
extern u8 D_L39_00245788[];
extern void func_001264E0(s32);
extern s32 func_00139048(void);
extern void func_0011E718(void *);
extern s32 func_00194970(s32, s32, s32, u8 *);

/* Reads the next part of the movie file without blocking. The first call starts a disc read; a
   later call returns the number of bytes read (whole 2048-byte sectors) once it has finished
   without error, and 0 until then. */
s32 func_L39_00609490(void *file, s32 dest, s32 size) {
    s32 bytes_read = 0;
    u8 read_mode[3];
    if (D_001DA058_sda != 0) {
        func_001264E0(2);
        if (((s32 (*)(s32))func_00194A38)(1) == 0) {
            D_001DA058_sda = 0;
            if (func_00139048() == 0) {
                *(s32 *)((u8 *)file + 8) += size >> 11;
                bytes_read = (size >> 11) << 11;
            } else {
                func_0011E718(D_L39_00245770);
            }
        }
    } else {
        read_mode[0] = 100;
        read_mode[1] = 0;
        read_mode[2] = 0;
        func_00194A38(0);
        if (func_00194970(*(s32 *)((u8 *)file + 8), size >> 11, dest, read_mode) != 0) {
            D_001DA058_sda = 1;
        } else {
            func_0011E718(D_L39_00245788);
        }
        bytes_read = 0;
    }
    return bytes_read;
}
/* localdecomp:end func_L39_00609490 */
