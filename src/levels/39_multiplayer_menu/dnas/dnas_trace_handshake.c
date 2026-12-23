#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* declared by functions of L39_004B9160.c, which this file was cut from */
extern s32 dnas_random(void);

/* localdecomp:start func_L39_004B9C88 */
/* pointer p for the clear loops and D == state -> 2 diff; `dnas_end_capture` called as void (its definition never returns a value) -> MATCH (@ee296 file line). */
extern char *ssl_version_string(void *);
extern s32 mp_strcmp(char *, char *);
extern s32 SSL_state(void *);
extern void func_L01_0032ADE8(s32);
extern s32 dnas_end_capture(void);
extern char dnas_ssl2_version_label[];
extern char dnas_ssl3_version_label[];
extern char dnas_tls1_version_label[];
extern s32 dnas_ssl_version;
extern s32 dnas_ssl_trace_count;
extern s32 dnas_trace_scratch_state;
extern s32 dnas_ssl_trace_mode;
extern s32 dnas_handshake_state;
extern s32 dnas_read_trace_length[];
extern s32 dnas_write_trace_length[];
extern u8 dnas_ssl_trace_prefix[];
extern u8 dnas_read_trace[];
extern u8 dnas_write_trace[];
extern u8 dnas_ssl_trace_scratch[];

/* dnas_trace_handshake: Track the version and handshake state of ssl. Reset captured traffic
 * when the operation changes. */
void dnas_trace_handshake(void *ssl) {
    s32 state;
    u32 i;
    u8 *bytes;

    if (mp_strcmp(ssl_version_string(ssl), dnas_ssl2_version_label) == 0) {
        dnas_ssl_version = 2;
    } else if (mp_strcmp(ssl_version_string(ssl), dnas_ssl3_version_label) == 0) {
        dnas_ssl_version = 3;
    } else if (mp_strcmp(ssl_version_string(ssl), dnas_tls1_version_label) == 0) {
        dnas_ssl_version = 1;
    } else {
        dnas_ssl_version = -1;
    }
    if (dnas_ssl_trace_count > 0 && dnas_ssl_trace_mode == 3) {
        ((void (*)(void))dnas_end_capture)();
        bytes = dnas_ssl_trace_prefix;
        for (i = 0; i < 50; i++) {
            bytes[i] = 0;
        }
        dnas_ssl_trace_count = 0;
    }
    state = SSL_state(ssl);
    if (dnas_handshake_state == state) {
        if (dnas_read_trace_length[0] != 0) {
            bytes = dnas_read_trace;
            for (i = 0; i < 0x100; i++) {
                bytes[i] = 0;
            }
            dnas_read_trace_length[0] = 0;
        }
        return;
    }
    dnas_handshake_state = state;
    switch (state) {
    case 0x1110:
    case 0x1111:
    case 0x1210:
    case 0x1211:
        func_L01_0032ADE8(0x20);
        break;
    case 0x1120:
    case 0x1121:
        func_L01_0032ADE8(0x21);
        break;
    case 0x1130:
    case 0x1131:
        func_L01_0032ADE8(0x22);
        break;
    case 0x1140:
    case 0x1141:
        func_L01_0032ADE8(0x25);
        break;
    case 0x1150:
    case 0x1151:
        func_L01_0032ADE8(0x23);
        break;
    case 0x1160:
    case 0x1161:
        func_L01_0032ADE8(0x24);
        break;
    case 0x1170:
    case 0x1171:
    case 0x1172:
        break;
    case 0x1180:
    case 0x1181:
        func_L01_0032ADE8(0x26);
        break;
    case 0x1190:
    case 0x1191:
        func_L01_0032ADE8(0x27);
        break;
    case 0x11A0:
    case 0x11A1:
        func_L01_0032ADE8(0x10);
        break;
    case 0x11B0:
    case 0x11B1:
        func_L01_0032ADE8(0x28);
        break;
    case 0x11C0:
    case 0x11C1:
        func_L01_0032ADE8(0x11);
        break;
    case 0x11D0:
    case 0x11D1:
        func_L01_0032ADE8(0x29);
        break;
    case 0x1010:
    case 0x1011:
        func_L01_0032ADE8(0x30);
        break;
    case 0x1020:
    case 0x1021:
        func_L01_0032ADE8(0x31);
        break;
    case 0x1030:
    case 0x1031:
        func_L01_0032ADE8(0x32);
        break;
    case 0x1040:
    case 0x1041:
        func_L01_0032ADE8(0x33);
        break;
    case 0x1050:
    case 0x1051:
    case 0x1052:
    case 0x1053:
        break;
    case 0x1060:
    case 0x1061:
        func_L01_0032ADE8(0x34);
        break;
    case 0x1091:
        func_L01_0032ADE8(0x36);
        break;
    case 0x1070:
    case 0x1071:
        func_L01_0032ADE8(0x35);
        break;
    case 0x1090:
        break;
    }
    if (dnas_read_trace_length[0] > 0) {
        if (dnas_ssl_trace_mode == 3) {
            ((void (*)(void))dnas_end_capture)();
        }
        if (dnas_read_trace_length[0] != 0) {
            bytes = dnas_ssl_trace_scratch;
            for (i = 0; i < 0x100; i++) {
                bytes[i] = 0;
            }
            dnas_trace_scratch_state = 0;
            bytes = dnas_read_trace;
            for (i = 0; i < 0x100; i++) {
                bytes[i] = 0;
            }
            dnas_read_trace_length[0] = 0;
        }
    }
    if (dnas_write_trace_length[0] > 0) {
        if (dnas_ssl_trace_mode == 3) {
            ((void (*)(void))dnas_end_capture)();
        }
        if (dnas_write_trace_length[0] != 0) {
            bytes = dnas_write_trace;
            for (i = 0; i < 0x100; i++) {
                bytes[i] = 0;
            }
            dnas_write_trace_length[0] = 0;
        }
    }
}
/* localdecomp:end func_L39_004B9C88 */

/* localdecomp:start func_L39_004BA208 */
extern void func_L39_004BB3E8(s32);
extern s32 dnas_ssl_version;
extern s32 dnas_read_trace_length[];
extern s32 dnas_write_trace_length[];
extern s32 dnas_ssl_no_certificate[];
extern s32 dnas_ssl_trace_count;
extern s32 dnas_ssl_trace_mode;
extern u8 dnas_read_trace[];
extern u8 dnas_write_trace[];
extern u8 dnas_ssl_trace_prefix[];

/* dnas_trace_alert: Use the SSL callback flags in where and alert code in ret to record the
 * direction and kind of alert for ssl. */
void dnas_trace_alert(void *ssl, s32 where, s32 ret) {
    u32 i;
    u8 *bytes;

    if (where & 0x4000) {
        if (where & 8) {
            switch (ret & 0xFF) {
            case 0x0:
                func_L39_004BB3E8(0x40);
                break;
            case 0xA:
                func_L39_004BB3E8(0x41);
                break;
            case 0x14:
                func_L39_004BB3E8(0x42);
                break;
            case 0x1E:
                func_L39_004BB3E8(0x43);
                break;
            case 0x28:
                func_L39_004BB3E8(0x44);
                break;
            case 0x29:
                func_L39_004BB3E8(0x45);
                dnas_ssl_no_certificate[0] = 1;
                break;
            case 0x2A:
                func_L39_004BB3E8(0x46);
                break;
            case 0x2B:
                func_L39_004BB3E8(0x47);
                break;
            case 0x2C:
                func_L39_004BB3E8(0x48);
                break;
            case 0x2D:
                func_L39_004BB3E8(0x49);
                break;
            case 0x2E:
                func_L39_004BB3E8(0x4A);
                break;
            case 0x2F:
                func_L39_004BB3E8(0x4B);
                break;
            case 0x15:
                func_L39_004BB3E8(0x80);
                break;
            case 0x16:
                func_L39_004BB3E8(0x81);
                break;
            case 0x30:
                func_L39_004BB3E8(0x82);
                break;
            case 0x31:
                func_L39_004BB3E8(0x83);
                break;
            case 0x32:
                func_L39_004BB3E8(0x84);
                break;
            case 0x33:
                func_L39_004BB3E8(0x85);
                break;
            case 0x3C:
                func_L39_004BB3E8(0x86);
                break;
            case 0x46:
                func_L39_004BB3E8(0x87);
                break;
            case 0x47:
                func_L39_004BB3E8(0x88);
                break;
            case 0x50:
                func_L39_004BB3E8(0x89);
                break;
            case 0x5A:
                func_L39_004BB3E8(0x8A);
                break;
            case 0x64:
                func_L39_004BB3E8(0x8B);
                break;
            case 0x1:
                func_L39_004BB3E8(0x60);
                break;
            case 0x2:
                func_L39_004BB3E8(0x61);
                dnas_ssl_no_certificate[0] = 1;
                break;
            case 0x4:
                func_L39_004BB3E8(0x62);
                break;
            case 0x6:
                func_L39_004BB3E8(0x63);
                break;
            }
        }
        if (where & 4) {
            switch (ret & 0xFF) {
            case 0x0:
                func_L39_004BB3E8(0x50);
                break;
            case 0xA:
                func_L39_004BB3E8(0x51);
                break;
            case 0x14:
                func_L39_004BB3E8(0x52);
                break;
            case 0x1E:
                func_L39_004BB3E8(0x53);
                break;
            case 0x28:
                func_L39_004BB3E8(0x54);
                break;
            case 0x29:
                func_L39_004BB3E8(0x55);
                break;
            case 0x2A:
                func_L39_004BB3E8(0x56);
                break;
            case 0x2B:
                func_L39_004BB3E8(0x57);
                break;
            case 0x2C:
                func_L39_004BB3E8(0x58);
                break;
            case 0x2D:
                func_L39_004BB3E8(0x59);
                break;
            case 0x2E:
                func_L39_004BB3E8(0x5A);
                break;
            case 0x2F:
                func_L39_004BB3E8(0x5B);
                break;
            case 0x15:
                func_L39_004BB3E8(0x90);
                break;
            case 0x16:
                func_L39_004BB3E8(0x91);
                break;
            case 0x30:
                func_L39_004BB3E8(0x92);
                break;
            case 0x31:
                func_L39_004BB3E8(0x93);
                break;
            case 0x32:
                func_L39_004BB3E8(0x94);
                break;
            case 0x33:
                func_L39_004BB3E8(0x95);
                break;
            case 0x3C:
                func_L39_004BB3E8(0x96);
                break;
            case 0x46:
                func_L39_004BB3E8(0x97);
                break;
            case 0x47:
                func_L39_004BB3E8(0x98);
                break;
            case 0x50:
                func_L39_004BB3E8(0x99);
                break;
            case 0x5A:
                func_L39_004BB3E8(0x9A);
                break;
            case 0x64:
                func_L39_004BB3E8(0x9B);
                break;
            case 0x1:
                func_L39_004BB3E8(0x70);
                break;
            case 0x2:
                func_L39_004BB3E8(0x71);
                break;
            case 0x4:
                func_L39_004BB3E8(0x72);
                break;
            case 0x6:
                func_L39_004BB3E8(0x73);
                break;
            }
        }
        if (dnas_ssl_version == 2) {
            if (dnas_ssl_trace_count > 0) {
                if (dnas_ssl_trace_mode == 3) {
                    ((void (*)(void))dnas_end_capture)();
                }
                bytes = dnas_ssl_trace_prefix;
                for (i = 0; i < 0x32; i++) {
                    bytes[i] = 0;
                }
                dnas_ssl_trace_count = 0;
            }
        } else if (dnas_read_trace_length[0] > 0 && (where & 4)) {
            if (dnas_ssl_trace_mode == 3) {
                ((void (*)(void))dnas_end_capture)();
            }
            bytes = dnas_read_trace;
            for (i = 0; i < 0x100; i++) {
                bytes[i] = 0;
            }
            dnas_read_trace_length[0] = 0;
        } else if (dnas_write_trace_length[0] > 0 && (where & 8)) {
            if (dnas_ssl_trace_mode == 3) {
                ((void (*)(void))dnas_end_capture)();
            }
            bytes = dnas_write_trace;
            for (i = 0; i < 0x100; i++) {
                bytes[i] = 0;
            }
            dnas_write_trace_length[0] = 0;
        }
    }
}
/* localdecomp:end func_L39_004BA208 */

/* localdecomp:start func_L39_004BA760 */
#include "dnas.h"

extern void *x509_subject_name(void);
extern void X509_NAME_oneline(void *, void *, s32);
extern s32 ssl_dispatch_name_count(void *);
extern void *ssl_dispatch_name_entry(void *, s32);
extern s32 ssl_unpack_name_entry(void *, s32, s32 *, s64 *, s32 *, char **, s32 *);
extern char *x509_attribute_label(s32, s64, s32);
extern void dnas_block_driver(s32, s32, s32, u32);
extern s32 mp_strcmp(char *, char *);
extern void mp_strncpy(void *, void *, s32);
extern char dnas_subject_attribute_fallback[];
extern char dnas_subject_name_attribute[];

/* fill_random_004BA760: Overwrite size bytes of scratch space at p. */
static __inline__ void fill_random_004BA760(u8 *p, u32 size) {
    u32 i;

    for (i = 0; i < size; i++) {
        p[i] = dnas_random() / 2147483647.0f * 256.0f;
    }
}

/* dnas_check_server_name: Check the subject name in cert against the expected DNAS gateway.
 * Return zero for a match or -1. */
s32 dnas_check_server_name(void *cert) {
    u8 subject_text[0x2000];
    u8 expected[0x100];
    s32 oid_length;
    s64 oid;
    s32 value_type;
    char *value;
    s32 value_length;
    void *subject;
    s32 count;
    s32 i;
    s32 ret;
    char *attribute;

    subject = x509_subject_name();
    X509_NAME_oneline(subject, subject_text, 0x2000);
    count = ssl_dispatch_name_count(subject);
    for (i = 0; i < count; i++) {
        if (ssl_unpack_name_entry(ssl_dispatch_name_entry(subject, i), 0, &oid_length, &oid, &value_type, &value, &value_length)) {
            attribute = x509_attribute_label(oid_length, oid, 0);
            if (mp_strcmp(attribute ? attribute : dnas_subject_attribute_fallback, dnas_subject_name_attribute) == 0) {
                break;
            }
        }
    }
    if (i == count) {
        ret = -1;
    } else {
        DNAS_BEGIN(func_L39_004BA760, 0, func_L39_004BD350);
        mp_strncpy(expected, DNAS_STRING("gate1.eu.dnas.playstation.org"), 0x100);
        DNAS_END(func_L39_004BA760, 0, func_L39_004BD350);
        ret = 0;
        if (mp_strcmp(value, (char *)expected) != 0) {
            ret = -1;
        }
    }
    fill_random_004BA760(subject_text, 0x2000);
    fill_random_004BA760(expected, 0x100);
    return ret;
}
/* localdecomp:end func_L39_004BA760 */

/* localdecomp:start func_L39_004BAA78 */
typedef struct DnasTrustAnchor {
    /* 0x00 */ u8 *name;
    /* 0x04 */ s32 name_len;
    /* 0x08 */ u8 *key;
    /* 0x0C */ s32 key_len;
    /* 0x10 */ void *x509;
} DnasTrustAnchor;

extern void *ssl_dispatch_issuer(void *);
extern void *ssl_dispatch_subject(void *);
extern s32 ssl_dispatch_name_compare(void *, void *);
extern void *ssl_dispatch_key_decode(s32, void **, u8 **, s32);
extern s32 ssl_dispatch_cert_verify(void *, void *);
extern void ssl_dispatch_key_free(void *);
extern void *ssl_dispatch_public_key(void *);
extern s32 dnas_check_server_name(void *);
extern void dnas_block_driver(s32, s32, s32, u32);
extern DnasTrustAnchor dnas_trust_anchors[];

/* dnas_verify_chain: Verify n certificates in chain against a built-in issuer and check the leaf
 * host. Return 1 for a verified chain or zero. */
s32 dnas_verify_chain(void *unused, void **chain, s32 n) {
    void *pkey;
    u8 *cursor;
    s32 ret;
    s32 i;
    u32 anchor;
    s32 k;
    void *issuer;
    void *key;
    u8 *der;

    ret = 0;
    pkey = 0;
    DNAS_BEGIN(func_L39_004BAA78, 0, func_L39_004BD350);
    DNAS_BYTES(der,
        0x30, 0x82, 0x01, 0x22, 0x30, 0x0D, 0x06, 0x09, 0x2A, 0x86, 0x48, 0x86, 0xF7, 0x0D, 0x01, 0x01,
        0x01, 0x05, 0x00, 0x03, 0x82, 0x01, 0x0F, 0x00, 0x30, 0x82, 0x01, 0x0A, 0x02, 0x82, 0x01, 0x01,
        0x00, 0xA8, 0x9D, 0xF0, 0xF2, 0xBA, 0xBB, 0xD4, 0xFA, 0x09, 0x5C, 0xAB, 0x16, 0x35, 0xCE, 0xC9,
        0x32, 0x4B, 0x62, 0xE0, 0x64, 0x38, 0x77, 0x6B, 0x00, 0xE6, 0xBA, 0x50, 0xC4, 0x0F, 0xEA, 0xD7,
        0x59, 0xB3, 0x03, 0x0D, 0xCC, 0x9A, 0x84, 0xEA, 0x9E, 0x04, 0x34, 0xE4, 0x96, 0x46, 0xCB, 0x0B,
        0xFB, 0x0F, 0x9E, 0x93, 0xA6, 0x54, 0x7F, 0x50, 0xBE, 0x06, 0xF4, 0x47, 0x7B, 0x81, 0x0A, 0x1A,
        0xED, 0x4D, 0x98, 0xB3, 0x1B, 0xB3, 0xBF, 0x7D, 0x93, 0xD8, 0x0D, 0x64, 0x24, 0xBA, 0x8B, 0x86,
        0x6E, 0x55, 0x62, 0x28, 0x40, 0xE5, 0xC3, 0x5D, 0xEE, 0xCA, 0x8F, 0x1D, 0x59, 0xDB, 0x20, 0x42,
        0xBE, 0x8B, 0xA8, 0x7C, 0x0F, 0x15, 0x4A, 0xA9, 0x9B, 0x91, 0x1D, 0xC3, 0x0C, 0x68, 0x3F, 0x03,
        0xF0, 0x3B, 0x31, 0x86, 0xAA, 0xCF, 0x35, 0x5D, 0xCE, 0xCD, 0x3C, 0xDE, 0xC3, 0xBD, 0x1C, 0x77,
        0xAA, 0x55, 0x9C, 0x1C, 0x01, 0x94, 0xC1, 0xDA, 0x89, 0x56, 0xED, 0xD4, 0x68, 0x1E, 0xB7, 0xCC,
        0x9C, 0x0F, 0xA6, 0xA0, 0x01, 0x0D, 0x09, 0xB1, 0x8E, 0x70, 0xF9, 0x27, 0xC4, 0xFF, 0x99, 0xC6,
        0xF1, 0x3B, 0x36, 0xD2, 0x16, 0xE8, 0x32, 0x53, 0x12, 0xBE, 0x71, 0x4B, 0x41, 0xF5, 0x39, 0xDB,
        0xE3, 0x5F, 0x3F, 0xF0, 0x8D, 0x12, 0x7A, 0x04, 0x8E, 0x3A, 0xBF, 0x49, 0x13, 0x2C, 0xC9, 0x3E,
        0x56, 0x20, 0x67, 0x62, 0x42, 0x50, 0xCA, 0x8F, 0xFD, 0x94, 0xBC, 0x7A, 0xF6, 0x21, 0xB2, 0x0B,
        0x52, 0x1F, 0xB6, 0xF2, 0xFD, 0x72, 0x74, 0xBA, 0xCC, 0x38, 0x85, 0xBB, 0x6D, 0x28, 0xCF, 0x96,
        0x0B, 0xD0, 0x79, 0x57, 0x80, 0xC5, 0xD8, 0x06, 0x1F, 0x33, 0x5D, 0x22, 0x27, 0x1E, 0x2B, 0x0A,
        0x4F, 0x03, 0x28, 0x30, 0xE5, 0x94, 0xEE, 0x86, 0x4D, 0x62, 0x78, 0xC5, 0x7F, 0xEA, 0x61, 0xB2,
        0x41, 0x02, 0x03, 0x01, 0x00, 0x01
    );
    dnas_trust_anchors[0].key = der;
    DNAS_BYTES(der,
        0x30, 0x5C, 0x30, 0x0D, 0x06, 0x09, 0x2A, 0x86, 0x48, 0x86, 0xF7, 0x0D, 0x01, 0x01, 0x01, 0x05,
        0x00, 0x03, 0x4B, 0x00, 0x30, 0x48, 0x02, 0x41, 0x00, 0xCE, 0x73, 0x52, 0xAA, 0xE7, 0xFF, 0xA9,
        0xF7, 0xBE, 0x62, 0xE3, 0x5A, 0x6B, 0xC2, 0x06, 0x63, 0x64, 0xFC, 0xE9, 0xDC, 0x4F, 0xAA, 0x3F,
        0x4D, 0xA7, 0x7C, 0x11, 0xD9, 0x27, 0x07, 0xA1, 0x6A, 0xF7, 0xA7, 0x89, 0x06, 0xD6, 0x28, 0x02,
        0x08, 0x16, 0x2E, 0x2E, 0x14, 0xBC, 0x2B, 0x11, 0x3E, 0x2F, 0x65, 0x03, 0x7F, 0xD7, 0x4E, 0x1E,
        0xDD, 0x11, 0x1F, 0x41, 0x6F, 0xC8, 0x1A, 0x6F, 0x0B, 0x02, 0x03, 0x01, 0x00, 0x01
    );
    dnas_trust_anchors[1].key = der;
    DNAS_BYTES(der,
        0x30, 0x81, 0x9F, 0x30, 0x0D, 0x06, 0x09, 0x2A, 0x86, 0x48, 0x86, 0xF7, 0x0D, 0x01, 0x01, 0x01,
        0x05, 0x00, 0x03, 0x81, 0x8D, 0x00, 0x30, 0x81, 0x89, 0x02, 0x81, 0x81, 0x00, 0xE5, 0x19, 0xBF,
        0x6D, 0xA3, 0x56, 0x61, 0x2D, 0x99, 0x48, 0x71, 0xF6, 0x67, 0xDE, 0xB9, 0x8D, 0xEB, 0xB7, 0x9E,
        0x86, 0x80, 0x0A, 0x91, 0x0E, 0xFA, 0x38, 0x25, 0xAF, 0x46, 0x88, 0x82, 0xE5, 0x73, 0xA8, 0xA0,
        0x9B, 0x24, 0x5D, 0x0D, 0x1F, 0xCC, 0x65, 0x6E, 0x0C, 0xB0, 0xD0, 0x56, 0x84, 0x18, 0x87, 0x9A,
        0x06, 0x9B, 0x10, 0xA1, 0x73, 0xDF, 0xB4, 0x58, 0x39, 0x6B, 0x6E, 0xC1, 0xF6, 0x15, 0xD5, 0xA8,
        0xA8, 0x3F, 0xAA, 0x12, 0x06, 0x8D, 0x31, 0xAC, 0x7F, 0xB0, 0x34, 0xD7, 0x8F, 0x34, 0x67, 0x88,
        0x09, 0xCD, 0x14, 0x11, 0xE2, 0x4E, 0x45, 0x56, 0x69, 0x1F, 0x78, 0x02, 0x80, 0xDA, 0xDC, 0x47,
        0x91, 0x29, 0xBB, 0x36, 0xC9, 0x63, 0x5C, 0xC5, 0xE0, 0xD7, 0x2D, 0x87, 0x7B, 0xA1, 0xB7, 0x32,
        0xB0, 0x7B, 0x30, 0xBA, 0x2A, 0x2F, 0x31, 0xAA, 0xEE, 0xA3, 0x67, 0xDA, 0xDB, 0x02, 0x03, 0x01,
        0x00, 0x01
    );
    dnas_trust_anchors[2].key = der;
    DNAS_BYTES(der,
        0x30, 0x81, 0x9F, 0x30, 0x0D, 0x06, 0x09, 0x2A, 0x86, 0x48, 0x86, 0xF7, 0x0D, 0x01, 0x01, 0x01,
        0x05, 0x00, 0x03, 0x81, 0x8D, 0x00, 0x30, 0x81, 0x89, 0x02, 0x81, 0x81, 0x00, 0xB6, 0x5A, 0x8B,
        0xA3, 0x0D, 0x6A, 0x23, 0x83, 0x80, 0x6B, 0xCF, 0x39, 0x87, 0xF4, 0x21, 0x13, 0x33, 0x06, 0x4C,
        0x25, 0xA2, 0xED, 0x55, 0x12, 0x97, 0xC5, 0xA7, 0x80, 0xB9, 0xFA, 0x83, 0xC1, 0x20, 0xA0, 0xFA,
        0x2F, 0x15, 0x0D, 0x7C, 0xA1, 0x60, 0x6B, 0x7E, 0x79, 0x2C, 0xFA, 0x06, 0x0F, 0x3A, 0xAE, 0xF6,
        0x1B, 0x6F, 0xB1, 0xD2, 0xFF, 0x2F, 0x28, 0x52, 0x5F, 0x83, 0x7D, 0x4B, 0xC4, 0x7A, 0xB7, 0xF8,
        0x66, 0x1F, 0x80, 0x54, 0xFC, 0xB7, 0xC2, 0x8E, 0x59, 0x4A, 0x14, 0x57, 0x46, 0xD1, 0x9A, 0x93,
        0xBE, 0x41, 0x91, 0x03, 0xBB, 0x15, 0x80, 0x93, 0x5C, 0xEB, 0xE7, 0xCC, 0x08, 0x6C, 0x3F, 0x3E,
        0xB3, 0x4A, 0xFC, 0xFF, 0x4B, 0x6C, 0x23, 0xD5, 0x50, 0x82, 0x26, 0x44, 0x19, 0x8E, 0x23, 0xC3,
        0x71, 0xEA, 0x19, 0x24, 0x47, 0x04, 0x9E, 0x75, 0xBF, 0xC8, 0xA6, 0x00, 0x1F, 0x02, 0x03, 0x01,
        0x00, 0x01
    );
    dnas_trust_anchors[3].key = der;
    DNAS_BYTES(der,
        0x30, 0x81, 0x9F, 0x30, 0x0D, 0x06, 0x09, 0x2A, 0x86, 0x48, 0x86, 0xF7, 0x0D, 0x01, 0x01, 0x01,
        0x05, 0x00, 0x03, 0x81, 0x8D, 0x00, 0x30, 0x81, 0x89, 0x02, 0x81, 0x81, 0x00, 0xC9, 0x5C, 0x59,
        0x9E, 0xF2, 0x1B, 0x8A, 0x01, 0x14, 0xB4, 0x10, 0xDF, 0x04, 0x40, 0xDB, 0xE3, 0x57, 0xAF, 0x6A,
        0x45, 0x40, 0x8F, 0x84, 0x0C, 0x0B, 0xD1, 0x33, 0xD9, 0xD9, 0x11, 0xCF, 0xEE, 0x02, 0x58, 0x1F,
        0x25, 0xF7, 0x2A, 0xA8, 0x44, 0x05, 0xAA, 0xEC, 0x03, 0x1F, 0x78, 0x7F, 0x9E, 0x93, 0xB9, 0x9A,
        0x00, 0xAA, 0x23, 0x7D, 0xD6, 0xAC, 0x85, 0xA2, 0x63, 0x45, 0xC7, 0x72, 0x27, 0xCC, 0xF4, 0x4C,
        0xC6, 0x75, 0x71, 0xD2, 0x39, 0xEF, 0x4F, 0x42, 0xF0, 0x75, 0xDF, 0x0A, 0x90, 0xC6, 0x8E, 0x20,
        0x6F, 0x98, 0x0F, 0xF8, 0xAC, 0x23, 0x5F, 0x70, 0x29, 0x36, 0xA4, 0xC9, 0x86, 0xE7, 0xB1, 0x9A,
        0x20, 0xCB, 0x53, 0xA5, 0x85, 0xE7, 0x3D, 0xBE, 0x7D, 0x9A, 0xFE, 0x24, 0x45, 0x33, 0xDC, 0x76,
        0x15, 0xED, 0x0F, 0xA2, 0x71, 0x64, 0x4C, 0x65, 0x2E, 0x81, 0x68, 0x45, 0xA7, 0x02, 0x03, 0x01,
        0x00, 0x01
    );
    dnas_trust_anchors[4].key = der;
    DNAS_BYTES(der,
        0x30, 0x81, 0x9B, 0x30, 0x0D, 0x06, 0x09, 0x2A, 0x86, 0x48, 0x86, 0xF7, 0x0D, 0x01, 0x01, 0x01,
        0x05, 0x00, 0x03, 0x81, 0x89, 0x00, 0x30, 0x81, 0x85, 0x02, 0x7E, 0x00, 0x92, 0xCE, 0x7A, 0xC1,
        0xAE, 0x83, 0x3E, 0x5A, 0xAA, 0x89, 0x83, 0x57, 0xAC, 0x25, 0x01, 0x76, 0x0C, 0xAD, 0xAE, 0x8E,
        0x2C, 0x37, 0xCE, 0xEB, 0x35, 0x78, 0x64, 0x54, 0x03, 0xE5, 0x84, 0x40, 0x51, 0xC9, 0xBF, 0x8F,
        0x08, 0xE2, 0x8A, 0x82, 0x08, 0xD2, 0x16, 0x86, 0x37, 0x55, 0xE9, 0xB1, 0x21, 0x02, 0xAD, 0x76,
        0x68, 0x81, 0x9A, 0x05, 0xA2, 0x4B, 0xC9, 0x4B, 0x25, 0x66, 0x22, 0x56, 0x6C, 0x88, 0x07, 0x8F,
        0xF7, 0x81, 0x59, 0x6D, 0x84, 0x07, 0x65, 0x70, 0x13, 0x71, 0x76, 0x3E, 0x9B, 0x77, 0x4C, 0xE3,
        0x50, 0x89, 0x56, 0x98, 0x48, 0xB9, 0x1D, 0xA7, 0x29, 0x1A, 0x13, 0x2E, 0x4A, 0x11, 0x59, 0x9C,
        0x1E, 0x15, 0xD5, 0x49, 0x54, 0x2C, 0x73, 0x3A, 0x69, 0x82, 0xB1, 0x97, 0x39, 0x9C, 0x6D, 0x70,
        0x67, 0x48, 0xE5, 0xDD, 0x2D, 0xD6, 0xC8, 0x1E, 0x7B, 0x02, 0x03, 0x01, 0x00, 0x01
    );
    dnas_trust_anchors[5].key = der;
    if (n == 0) {
        goto out;
    }
    for (i = 0;; i++) {
        issuer = ssl_dispatch_issuer(chain[i]);
        for (anchor = 0; anchor < 6; anchor++) {
            if (ssl_dispatch_name_compare(dnas_trust_anchors[anchor].x509, issuer) == 0) {
                goto found;
            }
        }
        if (i + 1 >= n) {
            goto err;
        }
        if (ssl_dispatch_name_compare(issuer, ssl_dispatch_subject(chain[i + 1])) != 0) {
            goto err;
        }
    }
found:
    ret = 0;
    if (dnas_check_server_name(chain[0]) < 0) {
        goto out;
    }
    cursor = dnas_trust_anchors[anchor].key;
    if (ssl_dispatch_key_decode(6, &pkey, &cursor, dnas_trust_anchors[anchor].key_len) == 0) {
        goto out;
    }
    if (ssl_dispatch_cert_verify(chain[i], pkey) == 0) {
    err:
        ret = 0;
        goto out;
    }
    ssl_dispatch_key_free(pkey);
    pkey = 0;
    for (k = i; k > 0; k--) {
        key = ssl_dispatch_public_key(chain[k]);
        if (key == 0) {
            goto err;
        }
        if (ssl_dispatch_cert_verify(chain[k - 1], key) == 0) {
            goto err;
        }
    }
    ret = 1;
out:
    if (pkey != 0) {
        ssl_dispatch_key_free(pkey);
        pkey = 0;
    }
    DNAS_END(func_L39_004BAA78, 0, func_L39_004BD350);
    return ret;
}
/* localdecomp:end func_L39_004BAA78 */

/* localdecomp:start func_L39_004BB1E8 */
extern s32 dnas_read_trace_length[];
extern s32 dnas_write_trace_length[];
extern u8 dnas_read_trace[];
extern u8 dnas_write_trace[];

/* dnas_capture_bio: On BIO read and write completion, save up to 255 bytes from buf using len.
 * Return the original callback result ret. */
long dnas_capture_bio(void *bio, s32 oper, u8 *buf, s32 len, long argl, long ret) {
    s32 used;
    s32 i;

    if (ret < 0) {
        return ret;
    }
    /* The high bit marks completion. Operations 2 and 3 are read and write. */
    if (oper == 0x82) {
        used = dnas_read_trace_length[0];
        if (used < 0xFF) {
            if (used + len < 0xFF) {
                u8 *append = dnas_read_trace + used;
                for (i = 0; i < len; i++) {
                    append[i] = buf[i];
                }
                dnas_read_trace_length[0] += len;
            } else {
                u8 *tail = dnas_read_trace + used;
                for (i = 0; i < 0xFF - used; i++) {
                    tail[i] = buf[i];
                }
                dnas_read_trace_length[0] = 0xFF;
            }
        }
    } else if (oper == 0x83) {
        used = dnas_write_trace_length[0];
        if (used < 0xFF) {
            if (used + len < 0xFF) {
                u8 *append = dnas_write_trace + used;
                for (i = 0; i < len; i++) {
                    append[i] = buf[i];
                }
                dnas_write_trace_length[0] += len;
            } else {
                u8 *tail = dnas_write_trace + used;
                for (i = 0; i < 0xFF - used; i++) {
                    tail[i] = buf[i];
                }
                dnas_write_trace_length[0] = 0xFF;
            }
        }
    }
    return ret;
}
/* localdecomp:end func_L39_004BB1E8 */

/* localdecomp:start func_L39_004BB368 */
extern s32 dnas_write_trace_length[];
extern s32 dnas_read_trace_length[];

/* dnas_end_capture: Walk the two recorded byte counts. The loop bodies are empty and callers use
 * no return value. */
s32 dnas_end_capture(void) {
    s32 i;
    s32 count;

    count = dnas_write_trace_length[0];
    if (count > 0) {
        for (i = 0; i < count; i++) {
        }
    }
    count = dnas_read_trace_length[0];
    if (count > 0) {
        for (i = 0; i < count; i++) {
        }
    }
}
/* localdecomp:end func_L39_004BB368 */
