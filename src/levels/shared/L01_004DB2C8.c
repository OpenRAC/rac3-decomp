#include "common.h"

/* localdecomp:start func_L01_004DB2C8 */
void func_003A8220(void *);
extern u8 D_L01_002D16D0[];

/* Initializes the particle pool at D_L01_002D16D0, freeing all 512 entries. */
void func_L01_004DB2C8(void) {
    func_003A8220(D_L01_002D16D0);
}
/* localdecomp:end func_L01_004DB2C8 */

/* localdecomp:start func_L01_004DB2E8 */
extern s8 D_L01_001DB910;

/* Clears the flag byte D_L01_001DB910. */
void func_L01_004DB2E8(void) {
    D_L01_001DB910 = 0;
}
/* localdecomp:end func_L01_004DB2E8 */
