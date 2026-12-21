#include "common.h"

/* localdecomp:start func_L39_004C33C8 */
void func_L39_004DEB90(void);
void *func_L39_004E5090(void);
void func_L39_004E5008(s32);
void func_L39_004E0698(s32);
void func_L39_004E09E0(void);
s32 func_L39_004BC300(void);
s32 func_L39_004C4EF8(void);
void func_L39_004DE280(s32);
void func_L39_004DE050(void);

/* ssl_library_cleanup: Release SSL algorithm names, random services, certificate hooks and error
 * state. Return 1. */
s32 func_L39_004C33C8(void) {
    func_L39_004DEB90();
    func_L39_004E5008(func_L39_004E5090());
    func_L39_004E0698(-1);
    func_L39_004E09E0();
    func_L39_004BC300();
    func_L39_004C4EF8();
    func_L39_004DE280(0);
    func_L39_004DE050();
    return 1;
}
/* localdecomp:end func_L39_004C33C8 */
