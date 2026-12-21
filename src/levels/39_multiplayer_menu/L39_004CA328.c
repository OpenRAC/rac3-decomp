#include "common.h"

/* localdecomp:start func_L39_004CA328 */
extern void func_L39_004DEB50(s32);
extern void func_L01_00353880(s32);
extern s32 D_L39_004656F8 __attribute__((section(".data")));
extern s32 D_L39_00465108[];
extern s32 D_L39_00465128[];
extern char D_L39_00475D90[];
extern char D_L39_00475D98[];
extern char D_L39_00475D08[];
extern char D_L39_00475DA8[];
extern char D_L39_00475DB0[];
extern char D_L39_00475CE0[];
extern char D_L39_00475CD8[];

/* ssl_load_cipher_methods: Resolve the bulk ciphers and digest methods used to build SSL cipher
 * preferences. */
void func_L39_004CA328(void) {
    D_L39_004656F8 = 0;
    D_L39_00465108[0] = ((s32 (*)(char *))func_L39_004DEB50)(D_L39_00475D90);
    D_L39_00465108[1] = ((s32 (*)(char *))func_L39_004DEB50)(D_L39_00475D98);
    D_L39_00465108[2] = ((s32 (*)(char *))func_L39_004DEB50)(D_L39_00475D08);
    D_L39_00465108[3] = ((s32 (*)(char *))func_L39_004DEB50)(D_L39_00475DA8);
    D_L39_00465108[4] = ((s32 (*)(char *))func_L39_004DEB50)(D_L39_00475DB0);
    D_L39_00465128[0] = ((s32 (*)(char *))func_L01_00353880)(D_L39_00475CE0);
    D_L39_00465128[1] = ((s32 (*)(char *))func_L01_00353880)(D_L39_00475CD8);
}
/* localdecomp:end func_L39_004CA328 */

/* localdecomp:start func_L39_004CA3D0 */
typedef struct {
    char _p0[0x10];
    unsigned long algorithms;
} SslCipherGetEvpView_004CA3D0;

extern s32 func_L39_004DDEE0(void);

/* ssl_cipher_get_evp: Resolve the cipher and digest outputs for suite. Return 1 when the
 * requested algorithms are available or zero. */
s32 func_L39_004CA3D0(SslCipherGetEvpView_004CA3D0 *suite, s32 *cipher, s32 *digest) {
    s32 index;

    if (suite == 0) return 0;

    switch (suite->algorithms & 0x1FC00) {
    case 0x400: index = 0; break;
    case 0x800: index = 1; break;
    case 0x1000: index = 2; break;
    case 0x2000: index = 3; break;
    case 0x4000: index = 4; break;
    case 0x10000: index = 6; break;
    default: index = -1; break;
    }
    if (index < 0 || index >= 8) {
        *cipher = 0;
    } else if (index == 6) {
        *cipher = func_L39_004DDEE0();
    } else {
        *cipher = D_L39_00465108[index];
    }

    switch (suite->algorithms & 0x60000) {
    case 0x20000: index = 0; break;
    case 0x40000: index = 1; break;
    default: index = -1; break;
    }
    if (index < 0 || index >= 3) {
        *digest = 0;
    } else {
        *digest = D_L39_00465128[index];
    }

    if (*cipher != 0 && *digest != 0) {
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_004CA3D0 */
