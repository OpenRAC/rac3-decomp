#include "common.h"

/* localdecomp:start func_L39_00506198 */
extern u8 D_L39_004796C0[];

/* x509_default_cert_dir: Returns the default certificate directory string (D_L39_004796C0). */
void *func_L39_00506198(void) {
    return D_L39_004796C0;
}
/* localdecomp:end func_L39_00506198 */

/* localdecomp:start func_L39_005061A8 */
extern u8 D_L39_004796D8[];

/* x509_default_cert_file: Returns the default certificate file name string (D_L39_004796D8). */
void *func_L39_005061A8(void) {
    return D_L39_004796D8;
}
/* localdecomp:end func_L39_005061A8 */

/* localdecomp:start func_L39_005061B8 */
extern u8 D_L39_004796F0[];

/* x509_default_cert_dir_env: Returns the name of the environment variable that overrides the default certificate directory (D_L39_004796F0). */
void *func_L39_005061B8(void) {
    return D_L39_004796F0;
}
/* localdecomp:end func_L39_005061B8 */

/* localdecomp:start func_L39_005061C8 */
extern void *D_L39_00479700 __attribute__((section(".data")));

/* from rac2-decomp's func_00115210, renamed */
/* x509_default_cert_file_env: Returns the address of the name of the environment variable that overrides the default certificate file (D_L39_00479700). */
void **func_L39_005061C8(void)
{
    return &D_L39_00479700;
}
/* localdecomp:end func_L39_005061C8 */
