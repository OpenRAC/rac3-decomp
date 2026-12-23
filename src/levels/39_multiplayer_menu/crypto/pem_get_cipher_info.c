#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_004E1A78 */
extern char pem_proc_type_header[];
extern char pem_encrypted_marker[];
extern char pem_dek_info_header[];
extern void evp_cipher_ctx_cleanup(void *);
extern s32 mp_strncmp(char *, char *, s32);
extern void ERR_put_error(s32, s32, s32, s32, s32);
extern void *evp_get_cipher_by_name(char *);
extern s32 level_widget_get_color(void *);
extern s32 pem_decode_iv(char **, char *, s32);
extern s32 EVP_DecryptInit(void *, void *, s32, char *);

/* pem_get_cipher_info: Parse the PEM encryption header into cipher, including the hex IV. Return
 * 1 for a valid or absent header or zero on error. */
s32 pem_get_cipher_info(char *header, void *cipher) {
    char iv[32];
    void *method;
    char *name;
    char delimiter;

    evp_cipher_ctx_cleanup(cipher);
    if (header == 0 || *header == 0 || *header == '\n') {
        return 1;
    }
    if (mp_strncmp(header, pem_proc_type_header, 11) != 0) {
        ERR_put_error(9, 0x76, 0x6B, 0, 0);
        return 0;
    }
    header += 11;
    if (*header != '4') return 0;
    header++;
    if (*header != ',') return 0;
    header++;
    if (mp_strncmp(header, pem_encrypted_marker, 9) != 0) {
        ERR_put_error(9, 0x76, 0x6A, 0, 0);
        return 0;
    }
    for (; *header != '\n' && *header != 0; header++) {}
    if (*header == 0) {
        ERR_put_error(9, 0x76, 0x70, 0, 0);
        return 0;
    }
    header++;
    if (mp_strncmp(header, pem_dek_info_header, 10) != 0) {
        ERR_put_error(9, 0x76, 0x69, 0, 0);
        return 0;
    }
    header += 10;
    name = header;
    for (;;) {
        delimiter = *header;
        if (!((delimiter >= 'A' && delimiter <= 'Z') || delimiter == '-' || (delimiter >= '0' && delimiter <= '9'))) break;
        header++;
    }
    *header = 0;
    method = evp_get_cipher_by_name(name);
    *header = delimiter;
    header++;
    if (method == 0) {
        ERR_put_error(9, 0x76, 0x72, 0, 0);
        return 0;
    }
    if (!pem_decode_iv(&header, iv, level_widget_get_color(method))) return 0;
    return EVP_DecryptInit(cipher, method, 0, iv);
}
/* localdecomp:end func_L39_004E1A78 */
