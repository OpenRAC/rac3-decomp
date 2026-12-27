#include "common.h"
#include "names/levels/level_39.h"
#include "structs/multiplayer_menu_records.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 *unk_10;
} X509GetNotAfterCertificateUnk04;


/* localdecomp:start func_L39_004F1918 */
/* Return the start of the certificate validity interval. */
s32 x509_get_not_before(struct X509GetNotAfterCertificate *certificate) {
    return *(((X509GetNotAfterCertificateUnk04 *)certificate->unk_04)->unk_10);
}
/* localdecomp:end func_L39_004F1918 */

/* localdecomp:start func_L39_004F1928 */
/* Return the end of the certificate validity interval. */
s32 x509_get_not_after(struct X509GetNotAfterCertificate *certificate) {
    return (((X509GetNotAfterCertificateUnk04 *)certificate->unk_04)->unk_10)[1];
}
/* localdecomp:end func_L39_004F1928 */

/* localdecomp:start func_L39_004F1938 */
extern s32 OBJ_obj2nid(u32);
extern s32 evp_pkey_type(s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ u32 *unk_08;
} X509GetNotBeforeCertificate;


/* Resolve the certificate signature algorithm to its base key type. Return zero if unknown. */
s32 x509_get_signature_type(X509GetNotBeforeCertificate *certificate) {
    return evp_pkey_type(OBJ_obj2nid(*certificate->unk_08));
}
/* localdecomp:end func_L39_004F1938 */
