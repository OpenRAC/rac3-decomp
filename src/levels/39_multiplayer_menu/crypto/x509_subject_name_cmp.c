#include "common.h"
#include "names/levels/level_39.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ void *unk_04;
    /* 0x08 */ u8 pad_08[0xC];
    /* 0x14 */ s32 unk_14;
} X509SubjectNameCmpLeft;

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ void *unk_04;
    /* 0x08 */ u8 pad_08[0xC];
    /* 0x14 */ s32 unk_14;
} X509SubjectNameCmpRight;

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ void *unk_04;
    /* 0x08 */ u8 pad_08[0x4];
    /* 0x0C */ u8 *unk_0C;
} X509SubjectNameCmpCertificate;

typedef struct {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ s32 unk_14;
} X509SubjectNameCmpLeftUnk04;

typedef struct {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ s32 unk_14;
} X509SubjectNameCmpRightUnk04;

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 pad_08[0x4];
    /* 0x0C */ u8 *unk_0C;
} X509SubjectNameCmpCertificateUnk04;







/* localdecomp:start func_L39_004F1678 */
void x509_name_cmp(s32, s32);

/* Compare the subject names of the two certificates for the store comparator. */
void x509_subject_name_cmp(X509SubjectNameCmpLeft *left, X509SubjectNameCmpRight *right) {
    x509_name_cmp((((X509SubjectNameCmpLeftUnk04 *)left->unk_04)->unk_14), (((X509SubjectNameCmpRightUnk04 *)right->unk_04)->unk_14));
}
/* localdecomp:end func_L39_004F1678 */

/* localdecomp:start func_L39_004F16A0 */
/* Return the issuer name from the signed certificate information. */
u8 *x509_get_issuer_name(X509SubjectNameCmpCertificate *certificate) {
    return ((X509SubjectNameCmpCertificateUnk04 *)certificate->unk_04)->unk_0C;
}
/* localdecomp:end func_L39_004F16A0 */

/* localdecomp:start func_L39_004F16B0 */
/* Return the serial number field of the certificate. */
s32 x509_get_serial_number(X509SubjectNameCmpCertificate *certificate) {
    return ((X509SubjectNameCmpCertificateUnk04 *)certificate->unk_04)->unk_04;
}
/* localdecomp:end func_L39_004F16B0 */
