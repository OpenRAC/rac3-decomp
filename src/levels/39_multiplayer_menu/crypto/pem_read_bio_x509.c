#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004E15D8 */
extern char d2i_x509_decoder[];
extern char pem_x509_label[];
extern s32 pem_asn1_read_bio(char *, char *, s32, s32, s32);

/* from rac4-decomp's func_L00_0051D3D8, renamed */
/* pem_read_bio_x509: Request an X.509 certificate from bio through the PEM decoder with the
 * supplied output slot and password callback. */
void pem_read_bio_x509(s32 bio, s32 out, s32 password_cb) {
    pem_asn1_read_bio(d2i_x509_decoder, pem_x509_label, bio, out, password_cb);
}
/* localdecomp:end func_L39_004E15D8 */
