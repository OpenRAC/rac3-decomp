#include "common.h"

/* localdecomp:start func_L39_004E15D8 */
extern char D_L39_004F4540[];
extern char D_L39_00477290[];
extern s32 func_L39_004E1610(char *, char *, s32, s32, s32);

/* from rac4-decomp's func_L00_0051D3D8, renamed */
/* pem_read_bio_x509: Request an X.509 certificate from bio through the PEM decoder with the
 * supplied output slot and password callback. */
void func_L39_004E15D8(s32 bio, s32 out, s32 password_cb) {
    func_L39_004E1610(D_L39_004F4540, D_L39_00477290, bio, out, password_cb);
}
/* localdecomp:end func_L39_004E15D8 */
