#include "common.h"
#include "dnas.h"

/* the second library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void func_L39_004F7890(s32, s32, s32, u32);

/* localdecomp:start func_L39_004CCE58 */
extern s32 D_L39_00465848;
extern s32 func_L39_004D0B08(void);
extern void func_L39_004B76F8(void);

/* dnas_device_shutdown: Stop the device service and release its heap reference. Return zero or
 * -1. */
s32 func_L39_004CCE58(void) {
    s32 ret = -1;

    DNAS_BEGIN(func_L39_004CCE58, 0, func_L39_004F7890);
    if (D_L39_00465848 == 1) {
        if (func_L39_004D0B08() >= 0) {
            ret = 0;
            func_L39_004B76F8();
            D_L39_00465848 = 0;
        }
    } else {
        ret = 0;
    }
    DNAS_END(func_L39_004CCE58, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004CCE58 */

/* localdecomp:start func_L39_004CCF68 */
extern s32 D_L39_00465848;
extern u8 D_L39_00469F58[];
extern u8 D_L39_00469F60[];
extern u8 D_L39_00469F70[];
extern u8 D_L39_0046A048[];
extern u8 D_L39_0046A058[];
extern s32 func_L39_004D3FA0(u8 *a0, u8 *out);
extern s32 func_L39_004CE750(u8 *);
extern s32 func_L39_004CEA80(u8 *);
extern s32 func_L39_004CEFC0(u8 *);
extern s32 func_L39_004CF508(u8 *);
extern s32 func_L39_004D40A8(u8 *, u8 *, u8 *);
extern s32 func_L39_004D0C78(void);
extern s32 func_L39_004D1C18(s32 a0, s32 a1, s32 a2, s32 a3);
extern s32 func_L39_004D1D28(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4);

/* copy_004CCF68: Copy n bytes from the source to the destination. */
static __inline__ void copy_004CCF68(u8 *dst, u8 *src, u32 n) {
    s32 i;
    for (i = 0; i < n; i++) {
        dst[i] = src[i];
    }
}

/* randfill_004CCF68: Fill n bytes at dst from the DNAS random generator. */
static __inline__ void randfill_004CCF68(u8 *dst, u32 n) {
    s32 i;
    for (i = 0; i < n; i++) {
        dst[i] = (u32)((f32)func_L39_004D0C78() / 2147483520.0f * 256.0f);
    }
}

/* dnas_build_device_report: Collect device, version and title records for input into out. Return
 * the 256-byte report length or a negative status. */
s32 func_L39_004CCF68(u8 *input, u8 *out) {
    u8 device_record[40];
    u8 extra_record[56];
    u8 version_record[32];
    u8 title_record[40];
    u8 key[16];
    u8 type;
    s32 ret;
    u32 i;
    u8 *cursor;
    s32 k;

    type = 0;
    DNAS_BEGIN(func_L39_004CCF68, 0, func_L39_004F7890);
    if (D_L39_00465848 != 1) {
        ret = -8;
        goto cleanup;
    }
    if (func_L39_004D3FA0(input, &type) < 0) {
        ret = -0x193;
        goto cleanup;
    }
    if (type >= 2) {
        ret = -0x193;
        goto cleanup;
    }
    if (func_L39_004CE750(device_record) < 0) {
        ret = -0x191;
        goto cleanup;
    }
    if (func_L39_004CEA80(extra_record) < 0) {
        ret = -0x191;
        goto cleanup;
    }
    if (type == 0) {
        if (func_L39_004CEFC0(version_record) < 0) {
            ret = -0x192;
            goto cleanup;
        }
        if (func_L39_004CF508(title_record) < 0) {
            ret = -0x192;
            goto cleanup;
        }
    }
    if (type == 1) {
        if (func_L39_004D40A8(input, version_record, title_record) < 0) {
            ret = -0x193;
            goto cleanup;
        }
    }
    for (i = 0; i < 0x100; i++) {
        out[i] = 0;
    }
    copy_004CCF68(out, device_record, 40);
    cursor = out + 40;
    copy_004CCF68(cursor, extra_record, 56);
    cursor += 56;
    copy_004CCF68(cursor, title_record, 40);
    cursor += 40;
    copy_004CCF68(cursor, version_record, 32);
    /* The 8 bytes at 0xE8 and at 0xF0 are random; they serve as the DES key and IV for the first
       0xE8 bytes. */
    cursor = out + 0xE8;
    for (k = 0; k < 16; k++) {
        cursor[k] = (u32)((f32)func_L39_004D0C78() / 2147483520.0f * 256.0f);
    }
    cursor += 16;
    {
        u8 *dst = cursor;
        u8 *src = D_L39_00469F58;
        s32 j;
        for (j = 0; j < 8; j++) {
            dst[j] = src[j];
        }
    }
    if (func_L39_004D1D28((s32)out, (s32)(out + 0xE8), (s32)out, (s32)(out + 0xF0), 0x1D) < 0) {
        ret = -0x191;
        goto cleanup;
    }
    if (func_L39_004D1C18((s32)D_L39_0046A048, (s32)D_L39_0046A058, (s32)key, 2) < 0) {
        ret = -0x191;
        goto cleanup;
    }
    if (func_L39_004D1D28((s32)(out + 0xE8), (s32)key, (s32)(out + 0xE8), (s32)(key + 8), 2) < 0) {
        ret = -0x191;
        goto cleanup;
    }
    if (func_L39_004D1C18((s32)D_L39_00469F60, (s32)D_L39_00469F70, (s32)key, 2) < 0) {
        ret = -0x191;
        goto cleanup;
    }
    if (func_L39_004D1D28((s32)(out + 0xE8), (s32)key, (s32)(out + 0xE8), (s32)(key + 8), 3) < 0) {
        ret = -0x191;
        goto cleanup;
    }
    ret = 0x100;
cleanup:
    randfill_004CCF68(version_record, 32);
    randfill_004CCF68(device_record, 40);
    randfill_004CCF68(extra_record, 56);
    randfill_004CCF68(title_record, 40);
    randfill_004CCF68(key, 16);
    DNAS_END(func_L39_004CCF68, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004CCF68 */

/* localdecomp:start func_L39_004CD638 */
extern s32 D_L39_00465848;
extern u8 D_L39_0046A060[];
extern u8 D_L39_0046A080[];
extern s32 func_L39_004D1C18(s32, s32, s32, s32);
extern s32 func_L39_004D1FB8(s32, s32, s32, s32, s32, s32, s32);
extern s32 func_L39_004D2AF8(u8 *, u8 *, u8 *, u8 *, u8 *);
extern s32 func_L39_004D0C78(void);

/* dnas_process_challenge: Process challenge with input and report. Fill response and tag and
 * return zero or a negative status. */
s32 func_L39_004CD638(void *input, void *report, void *challenge, void *response, void *tag) {
    u8 decoded[0x120];
    u8 key[32];
    s32 ret;
    u32 i;

    DNAS_BEGIN(func_L39_004CD638, 0, func_L39_004F7890);
    if (D_L39_00465848 != 1) {
        ret = -8;
        goto wipe;
    }
    if (func_L39_004D1C18((s32)D_L39_0046A060, (s32)D_L39_0046A080, (s32)key, 4) < 0) {
        ret = -0x191;
        goto wipe;
    }
    if (func_L39_004D1FB8((s32)challenge, (s32)key, (s32)(key + 16), (s32)(key + 8), (s32)decoded, (s32)(key + 24), 0x24) < 0) {
        ret = -0x191;
        goto wipe;
    }
    if (func_L39_004D2AF8(input, report, decoded, response, tag) < 0) {
        ret = -0x1F5;
        goto wipe;
    }
    ret = 0;
wipe:
    {
        u8 *scrub = decoded;
        for (i = 0; i < 0x120; i++) {
            scrub[i] = (u32)((f32)func_L39_004D0C78() / 2147483520.0f * 256.0f);
        }
    }
    {
        u8 *scrub = key;
        for (i = 0; i < 32; i++) {
            scrub[i] = (u32)((f32)func_L39_004D0C78() / 2147483520.0f * 256.0f);
        }
    }
    DNAS_END(func_L39_004CD638, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004CD638 */

/* localdecomp:start func_L39_004CD8E8 */
extern s32 D_L39_00465848;

/* dnas_write_empty_word: Write four placeholder bytes to buf for the optional request field.
 * Return 4 or -8 before initialization. */
s32 func_L39_004CD8E8(u8 *buf) {
    s32 ret;
    u32 i;

    DNAS_BEGIN(func_L39_004CD8E8, 0, func_L39_004F7890);
    if (D_L39_00465848 != 1) {
        ret = -8;
    } else {
        for (i = 0; i < 4; i++) {
            buf[i] = 0xFF;
        }
        ret = 4;
    }
    DNAS_END(func_L39_004CD8E8, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004CD8E8 */

/* localdecomp:start func_L39_004CDA00 */
extern s32 D_L39_00465848;

/* dnas_write_empty_id: Fill the optional ID at buf with 16 placeholder bytes. Return 16 or -8
 * before initialization. */
s32 func_L39_004CDA00(u8 *buf) {
    s32 ret;
    u32 i;

    DNAS_BEGIN(func_L39_004CDA00, 0, func_L39_004F7890);
    if (D_L39_00465848 != 1) {
        ret = -8;
    } else {
        for (i = 0; i < 16; i++) {
            buf[i] = 0xFF;
        }
        ret = 16;
    }
    DNAS_END(func_L39_004CDA00, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004CDA00 */

/* localdecomp:start func_L39_004CDB18 */
extern s32 D_L39_00465848;

/* dnas_reply_tag_size: Return the 16-byte reply tag length or -8 if the device layer is
 * inactive. */
s32 func_L39_004CDB18(void) {
    s32 ret;

    DNAS_BEGIN(func_L39_004CDB18, 0, func_L39_004F7890);
    ret = -8;
    if (D_L39_00465848 == 1) {
        ret = 0x10;
    }
    DNAS_END(func_L39_004CDB18, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004CDB18 */

/* localdecomp:start func_L39_004CDC00 */
extern s32 D_L39_00465848;

/* dnas_optional_mode: Return zero for the default device mode or -8 before initialization. */
s32 func_L39_004CDC00(void) {
    s32 ret;

    DNAS_BEGIN(func_L39_004CDC00, 0, func_L39_004F7890);
    ret = -8;
    if (D_L39_00465848 == 1) {
        ret = 0;
    }
    DNAS_END(func_L39_004CDC00, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004CDC00 */

LINKER_REMNANT("asm/levels", func_L39_004CDCE8);

/* localdecomp:start func_L39_004CDCF0 */
extern s32 D_L39_00465848;

/* dnas_reply_size: Return the 144-byte reply length or -8 before initialization. */
s32 func_L39_004CDCF0(void) {
    s32 ret;

    DNAS_BEGIN(func_L39_004CDCF0, 0, func_L39_004F7890);
    ret = -8;
    if (D_L39_00465848 == 1) {
        ret = 0x90;
    }
    DNAS_END(func_L39_004CDCF0, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004CDCF0 */

/* localdecomp:start func_L39_004CDDD8 */
extern s32 D_L39_00465848;

/* dnas_device_ready: Return 1 when the device service is available or -8 otherwise. */
s32 func_L39_004CDDD8(void) {
    s32 ret;

    DNAS_BEGIN(func_L39_004CDDD8, 0, func_L39_004F7890);
    ret = -8;
    if (D_L39_00465848 == 1) {
        ret = 1;
    }
    DNAS_END(func_L39_004CDDD8, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004CDDD8 */

/* localdecomp:start func_L39_004CDEC0 */
typedef struct {
    u8 b[8];
} DnasDecodeResourceView_004CDEC0;

extern DnasDecodeResourceView_004CDEC0 D_L39_00475F50;
extern s32 func_L39_004D1CA0(s32, s32, s32, s32);

/* dnas_decode_resource: Decode blocks of resource data from source to destination using the
 * built-in resource key. Return the operation status. */
s32 func_L39_004CDEC0(s32 source, s32 destination, s32 blocks) {
    DnasDecodeResourceView_004CDEC0 key = D_L39_00475F50;
    s32 ret;

    DNAS_BEGIN(func_L39_004CDEC0, 0, func_L39_004F7890);
    ret = func_L39_004D1CA0(source, (s32)&key, destination, blocks);
    DNAS_END(func_L39_004CDEC0, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004CDEC0 */

/* localdecomp:start func_L39_004CDFE0 */
typedef struct {
    u8 b[24];
} DnasGetTitlePathView_004CDFE0;

extern DnasGetTitlePathView_004CDFE0 D_L39_00475F58;

/* dnas_get_title_path: Fill path with the fixed-length location of the title information file.
 * Return the decode status. */
s32 func_L39_004CDFE0(s32 path) {
    DnasGetTitlePathView_004CDFE0 encoded = D_L39_00475F58;
    s32 ret;

    DNAS_BEGIN(func_L39_004CDFE0, 0, func_L39_004F7890);
    ret = func_L39_004CDEC0((s32)&encoded, path, 3);
    DNAS_END(func_L39_004CDFE0, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004CDFE0 */

/* localdecomp:start func_L39_004CE100 */
typedef struct {
    s32 value;
    u8 key[8];
} DnasReadDeviceRecordView_004CE100;

extern s32 func_L39_004D05D8(u8 *, s32, s32);
extern s32 func_L39_004D0C78(void);

/* copy_004CE100: Copy n bytes from the source to the destination. */
static __inline__ void copy_004CE100(u8 *dst, u8 *src, s32 n) {
    s32 i;
    for (i = 0; i < n; i++) {
        dst[i] = src[i];
    }
}

/* randfill_004CE100: Fill n bytes at dst from the DNAS random generator. */
static __inline__ void randfill_004CE100(u8 *dst, u32 n) {
    u32 i;
    for (i = 0; i < n; i++) {
        dst[i] = (u32)((f32)func_L39_004D0C78() / 2147483520.0f * 256.0f);
    }
}

/* dnas_read_device_record: Copy eight bytes from the first driver query into out. Return the
 * record status or zero on RPC failure. */
s32 func_L39_004CE100(u8 *out) {
    DnasReadDeviceRecordView_004CE100 record;
    s32 ret;

    DNAS_BEGIN(func_L39_004CE100, 0, func_L39_004F7890);
    if (func_L39_004D05D8((u8 *)&record, sizeof(record), 0xDCD29) < 0) {
        ret = 0;
    } else {
        ret = record.value;
        copy_004CE100(out, record.key, 8);
    }
    randfill_004CE100((u8 *)&record, sizeof(record));
    DNAS_END(func_L39_004CE100, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004CE100 */

/* localdecomp:start func_L39_004CE2D0 */
extern s32 func_L39_004D05D8(u8 *, s32, s32);
extern s32 func_L39_004D0C78(void);

/* copy_004CE2D0: Copy n bytes from the source to the destination. */
static __inline__ void copy_004CE2D0(u8 *dst, u8 *src, s32 n) {
    s32 i;
    for (i = 0; i < n; i++) {
        dst[i] = src[i];
    }
}

/* randfill_004CE2D0: Fill n bytes at dst from the DNAS random generator. */
static __inline__ void randfill_004CE2D0(u8 *dst, u32 n) {
    u32 i;
    for (i = 0; i < n; i++) {
        dst[i] = (u32)((f32)func_L39_004D0C78() / 2147483520.0f * 256.0f);
    }
}

/* dnas_read_unit_record: Copy eight bytes from the second driver query into out. Return the
 * record status or zero on RPC failure. */
s32 func_L39_004CE2D0(u8 *out) {
    u8 record[12];
    s32 ret;

    DNAS_BEGIN(func_L39_004CE2D0, 0, func_L39_004F7890);
    if (func_L39_004D05D8(record, 12, 0x57709) < 0) {
        ret = 0;
    } else {
        ret = *(s32 *)record;
        copy_004CE2D0(out, record + 4, 8);
    }
    randfill_004CE2D0(record, 12);
    DNAS_END(func_L39_004CE2D0, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004CE2D0 */

/* localdecomp:start func_L39_004CE4A0 */
extern s32 func_L39_004CE100(u8 *);
extern s32 func_L39_004CE2D0(u8 *);
extern s32 func_L39_004D0C78(void);

/* randfill_004CE4A0: Fill n bytes at dst from the DNAS random generator. */
static __inline__ void randfill_004CE4A0(u8 *dst, s32 n) {
    s32 i;
    for (i = 0; i < n; i++) {
        dst[i] = (u32)((f32)func_L39_004D0C78() / 2147483520.0f * 256.0f);
    }
}

/* dnas_pack_device_data: Combine fields of the two device records in out. Return the packed size
 * or a negative error. */
s32 func_L39_004CE4A0(u8 *out) {
    u8 device[8];
    u8 unit[8];
    s32 ret;
    s32 i;

    DNAS_BEGIN(func_L39_004CE4A0, 0, func_L39_004F7890);
    if (D_L39_00465848 != 1) {
        ret = -8;
    } else if (func_L39_004CE100(device) == 0) {
        ret = -0x191;
    } else if (func_L39_004CE2D0(unit) == 0) {
        ret = -0x191;
    } else {
        out[0] = unit[2];
        out[1] = unit[1];
        out[2] = unit[0];
        out[3] = device[0];
        out[4] = device[7];
        out[5] = device[6];
        out[6] = device[5];
        out[7] = device[4];
        for (i = 7; i >= 0; i--) {
            out[8 + i] = 0;
        }
        ret = 0x10;
    }
    randfill_004CE4A0(device, 8);
    randfill_004CE4A0(unit, 8);
    DNAS_END(func_L39_004CE4A0, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004CE4A0 */

/* localdecomp:start func_L39_004CE750 */
extern u8 D_L39_00469F78[];
extern u8 D_L39_00469FB8[];
extern u8 D_L39_00469FD8[];
extern s32 func_L39_004CFF30(u8 *);
extern s32 func_L39_004CE4A0(u8 *);
extern s32 func_L39_004D4730(u8 *, s32, u8 *, u8 *, s32, u8 *, u8 *, u8 *, u8 *, s32);
extern s32 func_L39_004D0C78(void);

/* copy_004CE750: Copy n bytes from the source to the destination. */
static __inline__ void copy_004CE750(u8 *dst, u8 *src, u32 n) {
    u32 i;
    for (i = 0; i < n; i++) {
        dst[i] = src[i];
    }
}

/* randfill_004CE750: Fill n bytes at dst from the DNAS random generator. */
static __inline__ void randfill_004CE750(u8 *dst, u32 n) {
    u32 i;
    for (i = 0; i < n; i++) {
        dst[i] = (u32)((f32)func_L39_004D0C78() / 2147483520.0f * 256.0f);
    }
}

/* dnas_make_device_record: Format the device data and clock into a 40-byte record at out. Return
 * zero or -1. */
s32 func_L39_004CE750(u8 *out) {
    u8 key[16];
    u8 id[8];
    u8 clock[16];
    u8 scratch[16];
    s32 ret = -1;

    DNAS_BEGIN(func_L39_004CE750, 0, func_L39_004F7890);
    if (func_L39_004CFF30(clock) == 1) {
        copy_004CE750(id, clock, 8);
        if (func_L39_004CE4A0(key) < 0) {
            ret = -1;
        } else if (func_L39_004D4730(out, 0x28, scratch, key, 0x10, D_L39_00469F78, id,
                                     D_L39_00469FB8, D_L39_00469FD8, 2) < 0) {
            ret = -1;
        } else {
            ret = 0;
        }
    }
    randfill_004CE750(key, 16);
    DNAS_END(func_L39_004CE750, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004CE750 */

/* localdecomp:start func_L39_004CE968 */
extern s32 D_L39_00465848;
/* dnas_write_empty_device_data: Fill buf with the 32-byte placeholder used by the extended
 * report. Return 32 or -8. */
s32 func_L39_004CE968(u8 *buf) {
    s32 ret;
    u32 i;
    DNAS_BEGIN(func_L39_004CE968, 0, func_L39_004F7890);
    if (D_L39_00465848 != 1) {
        ret = -8;
    } else {
        for (i = 0; i < 32; i++) {
            buf[i] = 0xFF;
        }
        ret = 32;
    }
    DNAS_END(func_L39_004CE968, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004CE968 */

/* localdecomp:start func_L39_004CEA80 */
extern u8 D_L39_00469F98[];
extern u8 D_L39_00469FB8[];
extern u8 D_L39_00469FD8[];
extern s32 func_L39_004CFF30(u8 *);
extern s32 func_L39_004CE968(u8 *);
extern s32 func_L39_004D4730(u8 *, s32, u8 *, u8 *, s32, u8 *, u8 *, u8 *, u8 *, s32);
extern s32 func_L39_004D0C78(void);

/* copy_004CEA80: Copy n bytes from the source to the destination. */
static __inline__ void copy_004CEA80(u8 *dst, u8 *src, u32 n) {
    u32 i;
    for (i = 0; i < n; i++) {
        dst[i] = src[i];
    }
}

/* randfill_004CEA80: Fill n bytes at dst from the DNAS random generator. */
static __inline__ void randfill_004CEA80(u8 *dst, u32 n) {
    u32 i;
    for (i = 0; i < n; i++) {
        dst[i] = (u32)((f32)func_L39_004D0C78() / 2147483520.0f * 256.0f);
    }
}

/* dnas_make_extended_record: Format the placeholder and clock into a 56-byte record at out.
 * Return zero or -1. */
s32 func_L39_004CEA80(u8 *out) {
    u8 key[32];
    u8 id[8];
    u8 clock[16];
    u8 scratch[16];
    s32 ret = -1;

    DNAS_BEGIN(func_L39_004CEA80, 0, func_L39_004F7890);
    if (func_L39_004CFF30(clock) == 1) {
        copy_004CEA80(id, clock, 8);
        if (func_L39_004CE968(key) < 0) {
            ret = -1;
        } else if (func_L39_004D4730(out, 0x38, scratch, key, 0x20, D_L39_00469F98, id,
                                     D_L39_00469FB8, D_L39_00469FD8, 2) < 0) {
            ret = -1;
        } else {
            ret = 0;
        }
    }
    randfill_004CEA80(key, 32);
    DNAS_END(func_L39_004CEA80, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004CEA80 */

/* localdecomp:start func_L39_004CEC98 */
extern s32 func_L39_004D05D8(u8 *, s32, s32);
extern s32 func_L39_004D0C78(void);

/* copy_004CEC98: Copy n bytes from the source to the destination. */
static __inline__ void copy_004CEC98(u8 *dst, u8 *src, s32 n) {
    s32 i;
    for (i = 0; i < n; i++) {
        dst[i] = src[i];
    }
}

/* randfill_004CEC98: Fill n bytes at dst from the DNAS random generator. */
static __inline__ void randfill_004CEC98(u8 *dst, u32 n) {
    u32 i;
    for (i = 0; i < n; i++) {
        dst[i] = (u32)((f32)func_L39_004D0C78() / 2147483520.0f * 256.0f);
    }
}

/* dnas_read_version_record: Query the driver for a five-byte version record at out. Return its
 * status or zero. */
s32 func_L39_004CEC98(u8 *out) {
    u8 record[9];
    s32 ret;

    DNAS_BEGIN(func_L39_004CEC98, 0, func_L39_004F7890);
    if (func_L39_004D05D8(record, 9, 0xC9C69) < 0) {
        ret = 0;
    } else {
        ret = *(s32 *)record;
        copy_004CEC98(out, record + 4, 5);
    }
    randfill_004CEC98(record, 9);
    DNAS_END(func_L39_004CEC98, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004CEC98 */

/* localdecomp:start func_L39_004CEE68 */
extern s32 D_L39_00465848;
extern s32 func_L39_004CEC98(u8 *);

/* dnas_unpack_version: Expand the packed version fields into out in display order. Return five
 * bytes or a negative status. */
s32 func_L39_004CEE68(u8 *out) {
    u8 record[8];
    s32 ret;
    s32 i;
    u8 *scrub;

    DNAS_BEGIN(func_L39_004CEE68, 0, func_L39_004F7890);
    if (D_L39_00465848 != 1) {
        ret = -8;
    } else {
        ret = -0x192;
        if (func_L39_004CEC98(record) != 0) {
            ret = 5;
            out[0] = record[3] >> 4;
            out[1] = record[3] & 0xF;
            out[2] = record[2];
            out[3] = record[1];
            out[4] = record[0];
        }
    }
    i = 4;
    scrub = &record[4];
    for (; i >= 0; i--) {
        *scrub-- = 0;
    }
    DNAS_END(func_L39_004CEE68, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004CEE68 */

/* localdecomp:start func_L39_004CEFC0 */
extern s32 func_L39_004CFF30(u8 *);
extern s32 func_L39_004CEE68(u8 *);
extern s32 func_L39_004D4730(u8 *, s32, u8 *, u8 *, s32, u8 *, u8 *, u8 *, u8 *, s32);
extern s32 func_L39_004D0C78(void);
extern u8 D_L39_0046A008[];
extern u8 D_L39_00469FE0[];
extern u8 D_L39_0046A000[];

/* dnas_make_version_record: Build the 32-byte report record from the device version and clock.
 * Return zero or -1. */
s32 func_L39_004CEFC0(u8 *record) {
    u8 version[16];
    u8 iv[16];
    u8 clock[16];
    u8 scratch[16];
    s32 ret = -1;
    u32 i;
    s32 j;

    DNAS_BEGIN(func_L39_004CEFC0, 0, func_L39_004F7890);
    if (func_L39_004CFF30(clock) == 1) {
        u8 *src = clock;
        u8 *dst = iv;

        for (i = 0; i < 8; i++) {
            dst[i] = src[i];
        }
        ret = -1;
        if (func_L39_004CEE68(version) >= 0) {
            if (func_L39_004D4730(record, 0x20, scratch, version, 5, D_L39_0046A008, iv, D_L39_00469FE0,
                                  D_L39_0046A000, 2) >= 0) {
                ret = 0;
            }
        }
    }
    {
        u8 *scrub = version;

        for (j = 0; j < 5; j++) {
            scrub[j] = (u32)((f32)func_L39_004D0C78() / 2147483520.0f * 256.0f);
        }
    }
    DNAS_END(func_L39_004CEFC0, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004CEFC0 */

/* localdecomp:start func_L39_004CF1D8 */
extern s32 func_0012AA38(char *, s32);
extern s32 func_0012AE40(s32, s32, s32);
extern s32 func_0012B080(s32, void *, s32);
extern s32 func_0012ACC8(s32);
extern void *func_L39_004B7748(u32);
extern void func_L39_004B7A80(void *);
extern s32 func_L39_004CF720(s8 *);

/* copy_004CF1D8: Copy n bytes from the source to the destination. */
static __inline__ void copy_004CF1D8(u8 *dst, s8 *src, s32 n) {
    s32 i;
    for (i = 0; i < n; i++) {
        dst[i] = src[i];
    }
}

/* wipe_004CF1D8: Overwrite the temporary buffer with pseudorandom bytes. */
static __inline__ void wipe_004CF1D8(char *dst, u32 n) {
    u32 i;
    for (i = 0; i < n; i++) {
        dst[i] = 0;
    }
}

/* dnas_read_title_id: Read the first line of the title file and copy the identifier to out
 * without separators. Return 9 or a negative error. */
s32 func_L39_004CF1D8(u8 *out) {
    char path[24];
    s8 *buf = 0;
    s32 fd = -1;
    s32 ret;
    s32 size;
    s8 *cursor;
    s32 i;

    DNAS_BEGIN(func_L39_004CF1D8, 0, func_L39_004F7890);
    if (D_L39_00465848 != 1) {
        ret = -8;
        goto out;
    }
    if (func_L39_004CDFE0((s32)path) < 0) {
        ret = -0x192;
        goto out;
    }
    fd = func_0012AA38(path, 1);
    if (fd < 0) {
        ret = -0x192;
        goto out;
    }
    size = func_0012AE40(fd, 0, 2);
    if (size < 0) {
        ret = -0x192;
        goto out;
    }
    buf = func_L39_004B7748(size);
    if (buf == 0) {
        ret = -0x192;
        goto out;
    }
    if (func_0012AE40(fd, 0, 0) < 0) {
        ret = -0x192;
        goto out;
    }
    if (func_0012B080(fd, buf, size) < 0) {
        ret = -0x192;
        goto out;
    }
    if (func_0012ACC8(fd) < 0) {
        ret = -0x192;
        goto out;
    }
    fd = -1;
    cursor = buf;
    i = 0;
    while (*cursor != '\n' && i < size) {
        cursor++;
        i++;
    }
    if (i == size) {
        ret = -0x192;
        goto out;
    }
    *cursor = 0;
    cursor = buf;
    i = 0;
    while (*cursor != ':' && i < size) {
        cursor++;
        i++;
    }
    if (i == size) {
        ret = -0x192;
        goto out;
    }
    cursor += 2;
    if ((u32)func_L39_004CF720(cursor) < 11) {
        ret = -0x192;
        goto out;
    }
    copy_004CF1D8(out, cursor, 4);
    copy_004CF1D8(out + 4, cursor + 5, 3);
    copy_004CF1D8(out + 7, cursor + 9, 2);
    func_L39_004B7A80(buf);
    buf = 0;
    ret = 9;
out:
    if (buf != 0) {
        func_L39_004B7A80(buf);
    }
    if (fd >= 0) {
        func_0012ACC8(fd);
    }
    wipe_004CF1D8(path, 24);
    DNAS_END(func_L39_004CF1D8, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004CF1D8 */

/* localdecomp:start func_L39_004CF508 */
extern s32 func_L39_004CFF30(u8 *);
extern s32 func_L39_004CF1D8(u8 *);
extern s32 func_L39_004D4730(u8 *, s32, u8 *, u8 *, s32, u8 *, u8 *, u8 *, u8 *, s32);
extern s32 func_L39_004D0C78(void);
extern u8 D_L39_0046A028[];
extern u8 D_L39_00469FE0[];
extern u8 D_L39_0046A000[];

/* dnas_make_title_record: Format the title ID and clock into the 40-byte report record. Return
 * zero or -1. */
s32 func_L39_004CF508(u8 *record) {
    u8 title[16];
    u8 iv[16];
    u8 clock[16];
    u8 scratch[16];
    s32 ret = -1;
    u32 i;
    s32 j;

    DNAS_BEGIN(func_L39_004CF508, 0, func_L39_004F7890);
    if (func_L39_004CFF30(clock) == 1) {
        u8 *src = clock;
        u8 *dst = iv;

        for (i = 0; i < 8; i++) {
            dst[i] = src[i];
        }
        ret = -1;
        if (func_L39_004CF1D8(title) >= 0) {
            if (func_L39_004D4730(record, 0x28, scratch, title, 9, D_L39_0046A028, iv, D_L39_00469FE0,
                                  D_L39_0046A000, 2) >= 0) {
                ret = 0;
            }
        }
    }
    {
        u8 *scrub = title;

        for (j = 0; j < 5; j++) {
            scrub[j] = (u32)((f32)func_L39_004D0C78() / 2147483520.0f * 256.0f);
        }
    }
    DNAS_END(func_L39_004CF508, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004CF508 */

/* localdecomp:start func_L39_004CF720 */
/* dnas_string_length: Return the byte count before the terminator of text. */
s32 func_L39_004CF720(s8 *text) {
    s8 *start = text;

    while (*text != 0) {
        text++;
    }
    return text - start;
}
/* localdecomp:end func_L39_004CF720 */

/* localdecomp:start func_L39_004CF758 */
/* dnas_compare_bytes: Compare length bytes of left and right in order. Return -1, zero or 1. */
s32 func_L39_004CF758(u8 *left, u8 *right, u32 length) {
    s32 ret;
    u32 i;

    DNAS_BEGIN(func_L39_004CF758, 0, func_L39_004F7890);
    for (i = 0; i < length; i++) {
        if (left[i] < right[i]) {
            ret = -1;
            goto out;
        }
        if (left[i] > right[i]) {
            ret = 1;
            goto out;
        }
    }
    ret = 0;
out:
    DNAS_END(func_L39_004CF758, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004CF758 */

/* localdecomp:start func_L39_004CF890 */
typedef struct {
    u8 ident[4];
    u16 class_data;
    u8 pad6[10];
    u16 type;
    u16 machine;
    u32 version;
    u32 entry;
    u32 phoff;
    u32 shoff;
    u32 flags;
    u16 ehsize;
    u16 phentsize;
    u16 phnum;
} DnasCheckModuleView_004CF890;

typedef struct {
    u32 type;
    u32 offset;
} DnasCheckModuleView2_004CF890;

/* dnas_check_module: Check the ELF header, IOP module segment and version of elf. Return zero if
 * accepted or -1. */
s32 func_L39_004CF890(u8 *elf) {
    DnasCheckModuleView_004CF890 *header = (DnasCheckModuleView_004CF890 *)elf;
    DnasCheckModuleView2_004CF890 *program;
    s32 ret = -1;

    DNAS_BEGIN(func_L39_004CF890, 0, func_L39_004F7890);
    program = (DnasCheckModuleView2_004CF890 *)(elf + header->phoff);
    if (header->class_data == 0x101 && header->machine == 8 && header->phentsize == 0x20 && header->phnum == 2
        && program->type == 0x70000080 && (header->type == 0xFF80 || header->type == 2)) {
        ret = *(u16 *)(elf + program->offset + 0x18) == 0x203 ? 0 : -1;
    } else {
        ret = -1;
    }
    DNAS_END(func_L39_004CF890, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004CF890 */

/* localdecomp:start func_L39_004CFA00 */
extern s32 func_L39_004CF890(u8 *);
extern void func_00129490(s32);
extern s32 func_0012B8B8(void);
extern s32 func_0012B940(s32);
extern void func_001264E0(s32);
extern s32 func_00126620(s32 *, s32);
extern s32 func_00126600(s32);
extern s32 func_0012C2C0(s32, s32, s32);
extern s32 func_0012BAA8(s32);

/* dnas_load_module: Transfer size bytes of the validated image to IOP memory. Return the module
 * load result or -1. */
s32 func_L39_004CFA00(u8 *image, s32 size) {
    s32 transfer[4];
    s32 address = 0;
    s32 ret = -1;
    s32 dma_id;

    DNAS_BEGIN(func_L39_004CFA00, 0, func_L39_004F7890);
    func_00129490(0);
    if (func_0012B8B8() >= 0 && func_L39_004CF890(image) >= 0) {
        address = func_0012B940(size);
        if (address != 0) {
            transfer[0] = (s32)image;
            transfer[2] = size;
            transfer[1] = address;
            transfer[3] = 0;
            func_001264E0(0);
            dma_id = func_00126620(transfer, 1);
            if (dma_id != 0) {
                while ((dma_id = func_00126600(dma_id)) >= 0) {
                }
                ret = -1;
                if (func_0012C2C0(address, 0, 0) >= 0) {
                    ret = func_0012BAA8(address) < 0 ? -1 : 0;
                }
            }
        }
    }
    if (address != 0) {
        func_0012BAA8(address);
    }
    DNAS_END(func_L39_004CFA00, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004CFA00 */

/* localdecomp:start func_L39_004CFBA8 */
extern s32 D_L39_00465848;
extern s32 D_L39_0046584C;
extern u8 D_L39_00465850[];
extern u8 D_L39_00469F20[][8];
extern u8 D_L39_00443B00[];
extern s32 func_L39_004CFE20(void);
extern s32 func_L39_004B7FF0(u32, u32);
extern void func_L39_004B7A80(void *);
extern s32 func_L39_004D1E58(s32, s32, s32, s32, s32, s32, s32);
extern s32 func_L39_004CFA00(u8 *, s32);
extern s32 func_L39_004D51F0(u8 *, u32, s32);
extern s32 func_L39_004D0C78(void);

/* dnas_bind_driver: Load the device module if absent and bind the RPC client once. Return zero
 * or an error. */
s32 func_L39_004CFBA8(void) {
    u8 *image = 0;
    s32 ret = -1;
    u32 i;

    DNAS_BEGIN(func_L39_004CFBA8, 0, func_L39_004F7890);
    if (D_L39_00465848 != 0) {
        return 0;
    }
    if (func_L39_004CFE20() == 0) {
        image = (u8 *)func_L39_004B7FF0(0x40, 0x4710);
        if (image == 0) {
            ret = -1;
            goto cleanup;
        }
        if (func_L39_004D1E58((s32)D_L39_00465850, (s32)D_L39_00469F20[0], (s32)D_L39_00469F20[1],
                              (s32)D_L39_00469F20[2], (s32)(image + 0x30), (s32)D_L39_00469F20[3], 0x8DA) < 0) {
            ret = -1;
            goto cleanup;
        }
        if (func_L39_004CFA00(image + 0x40,
                              ((image[0x30] << 24 | image[0x31] << 16 | image[0x32] << 8 | image[0x33]) + 0x3F) & ~0x3F) < 0) {
            ret = -1;
            goto cleanup;
        }
    }
    if (D_L39_0046584C == 0) {
        if (func_L39_004D51F0(D_L39_00443B00, 0x80000F03, 0) < 0) {
            ret = -1;
            goto cleanup;
        }
        D_L39_0046584C = 1;
    }
    ret = 0;
    D_L39_00465848 = 1;
cleanup:
    if (image != 0) {
        for (i = 0; i < 0x4710; i++) {
            image[i] = (u32)((f32)func_L39_004D0C78() / 2147483520.0f * 256.0f);
        }
        func_L39_004B7A80(image);
    }
    DNAS_END(func_L39_004CFBA8, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004CFBA8 */

/* localdecomp:start func_L39_004CFE20 */
extern s32 func_0012C220(char *);

/* dnas_driver_present: Return 1 if the IOP module search finds the device driver or zero. */
s32 func_L39_004CFE20(void) {
    s32 ret;

    DNAS_BEGIN(func_L39_004CFE20, 0, func_L39_004F7890);
    ret = func_0012C220(DNAS_STRING("Sys1_driver04")) >= 0;
    DNAS_END(func_L39_004CFE20, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004CFE20 */

/* localdecomp:start func_L39_004CFF30 */
extern s32 D_L39_00465848;
extern s32 func_L39_004D05D8(u8 *, s32, s32);
extern s32 func_L39_004D0C78(void);

/* copy_004CFF30: Copy n bytes from the source to the destination. */
static __inline__ void copy_004CFF30(u8 *dst, u8 *src, u32 n) {
    u32 i;
    for (i = 0; i < n; i++) {
        dst[i] = src[i];
    }
}

/* randfill_004CFF30: Fill n bytes at dst from the DNAS random generator. */
static __inline__ void randfill_004CFF30(u8 *dst, u32 n) {
    u32 i;
    for (i = 0; i < n; i++) {
        dst[i] = (u32)((f32)func_L39_004D0C78() / 2147483520.0f * 256.0f);
    }
}

/* dnas_read_clock: Copy the driver clock to out and return its status. Supply fallback time
 * fields on failure and return zero. */
s32 func_L39_004CFF30(u8 *out) {
    u8 record[12];
    s32 ret;

    DNAS_BEGIN(func_L39_004CFF30, 0, func_L39_004F7890);
    if (D_L39_00465848 != 1) {
        ret = 0;
        out[5] = 1;
        out[3] = 1;
        out[2] = 1;
        out[1] = 1;
    } else if (func_L39_004D05D8(record, 12, 0x22799) < 0) {
        ret = 0;
        out[5] = 1;
        out[3] = 1;
        out[2] = 1;
        out[1] = 1;
    } else {
        ret = *(s32 *)record;
        copy_004CFF30(out, record + 4, 8);
    }
    randfill_004CFF30(record, 12);
    DNAS_END(func_L39_004CFF30, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004CFF30 */

/* localdecomp:start func_L39_004D0138 */
extern s32 func_L39_004D0C78(void);
extern u8 D_L39_00469F40[];

/* dnas_prepare_rpc_nonce: Fill the 16-byte request nonce with randomized data. */
void func_L39_004D0138(u8 *nonce) {
    s32 i;
    s32 j;

    for (i = 0; i < 16; i++) {
        nonce[i] = (u32)((f32)func_L39_004D0C78() / 2147483520.0f * 256.0f);
    }
    for (j = 0; j < 16; j++) {
        nonce[j] ^= D_L39_00469F40[j];
    }
}
/* localdecomp:end func_L39_004D0138 */

/* localdecomp:start func_L39_004D0228 */
extern u8 D_L39_00469F40[];
extern void func_L39_004D2468(u8 *, s32, u8 *);
extern s32 func_L39_004D0C78(void);

/* copy_004D0228: Copy n bytes from the source to the destination. */
static __inline__ void copy_004D0228(u8 *dst, u8 *src, s32 n) {
    s32 i;
    for (i = 0; i < n; i++) {
        dst[i] = src[i];
    }
}

/* randfill_004D0228: Fill n bytes at dst from the DNAS random generator. */
static __inline__ void randfill_004D0228(u8 *dst, s32 n) {
    s32 i;
    for (i = 0; i < n; i++) {
        dst[i] = (u32)((f32)func_L39_004D0C78() / 2147483520.0f * 256.0f);
    }
}

/* dnas_rpc_digest: Compute the driver message digest from request and reply into out and
 * overwrite scratch space. */
void func_L39_004D0228(u8 *request, u8 *reply, u8 *out) {
    u8 scratch[48];
    s32 i;

    copy_004D0228(scratch, request, 16);
    copy_004D0228(scratch + 16, reply, 16);
    copy_004D0228(scratch + 32, request, 16);
    for (i = 0; i < 16; i++) {
        scratch[i + 16] ^= D_L39_00469F40[i];
        scratch[i + 32] ^= D_L39_00469F40[i];
    }
    func_L39_004D2468(scratch, 48, out);
    randfill_004D0228(scratch, 48);
}
/* localdecomp:end func_L39_004D0228 */

/* localdecomp:start func_L39_004D03B8 */
extern s32 func_L39_004D0C78(void);

/* randfill_004D03B8: Fill n bytes at dst from the DNAS random generator. */
static __inline__ void randfill_004D03B8(u8 *dst, s32 n) {
    s32 i;
    for (i = 0; i < n; i++) {
        dst[i] = (u32)((f32)func_L39_004D0C78() / 2147483520.0f * 256.0f);
    }
}

/* dnas_decode_rpc_data: Transform len reply bytes in data in place using key and a rolling
 * history. */
void func_L39_004D03B8(u8 *data, u8 *key, u32 len) {
    u8 history[2][20];
    u32 i;

    for (i = 0; i < len; i++) {
        if (i < 20) {
            history[(i / 20) & 1][i % 20] = data[i];
            data[i] ^= key[i % 20];
        } else {
            history[(i / 20) & 1][i % 20] = data[i];
            data[i] ^= key[i % 20];
            data[i] ^= history[(i / 20 + 1) & 1][i % 20];
        }
    }
    randfill_004D03B8(history[0], 20);
    randfill_004D03B8(history[1], 20);
}
/* localdecomp:end func_L39_004D03B8 */

/* localdecomp:start func_L39_004D05D8 */
extern u8 D_L39_00443880[];
extern u8 D_L39_00443890[];
extern u8 D_L39_00443B00[];
extern u8 D_L39_00469F50[];
extern s32 func_L39_004D5288(void *, s32, s32, s32, s32, void *, s32, s32, s32);
extern s32 func_L39_004CF758(u8 *, u8 *, u32);
extern void func_L39_004D0228(u8 *, u8 *, u8 *);
extern void func_L39_004D03B8(u8 *, u8 *, u32);

/* dnas_driver_query: Issue command to the device driver and copy size bytes into destination
 * after validating the response. Return zero or -1. */
s32 func_L39_004D05D8(u8 *destination, s32 size, s32 command) {
    u8 len = size;
    u8 hash[20];
    u8 nonce[16];
    u8 digest[20];
    s32 ret;
    s32 i;
    s32 j;
    u32 k;
    u8 *payload;

    DNAS_BEGIN(func_L39_004D05D8, 0, func_L39_004F7890);
    func_L39_004D0138(nonce);
    {
        u8 *bytes = D_L39_00443880;

        for (i = 0; i < 640; i++) {
            bytes[i] = (u32)((f32)func_L39_004D0C78() / 2147483520.0f * 256.0f);
        }
    }
    {
        u8 *dst = D_L39_00443880;
        u8 *src = nonce;

        for (j = 0; j < 16; j++) {
            dst[j] = src[j];
        }
    }
    {
        u8 *dst = D_L39_00443890;
        u8 *src = D_L39_00469F50;

        for (k = 0; k < 8; k++) {
            dst[k] = src[k];
        }
    }
    for (k = 0; k < 8; k++) {
        *(D_L39_00443890 + k) ^= nonce[k];
    }
    if (func_L39_004D5288(D_L39_00443B00, command, 0, (s32)D_L39_00443880, 640, D_L39_00443880, 640, 0, 0) < 0) {
        ret = -1;
    } else {
        ret = -1;
        /* The first 16 reply bytes and the nonce give the key that decodes the rest: len data
           bytes, then a 20-byte SHA-1 of everything before it. */
        func_L39_004D0228(nonce, D_L39_00443880, digest);
        func_L39_004D03B8(D_L39_00443880 + 16, digest, 0x270);
        func_L39_004D2468(D_L39_00443880, len + 16, hash);
        payload = D_L39_00443880 + 16;
        /* Publish only a reply with a matching digest. */
        if (func_L39_004CF758(hash, payload + len, 20) == 0) {
            for (j = 0; j < len; j++) {
                destination[j] = payload[j];
            }
            ret = 0;
        }
    }
    func_L39_004D5288(D_L39_00443B00, 0x75C19, 0, (s32)D_L39_00443880, 640, D_L39_00443880, 640, 0, 0);
    {
        u8 *bytes = D_L39_00443880;

        for (i = 0; i < 640; i++) {
            bytes[i] = (u32)((f32)func_L39_004D0C78() / 2147483520.0f * 256.0f);
        }
    }
    {
        u8 *bytes = hash;

        for (i = 0; i < sizeof(hash); i++) {
            bytes[i] = (u32)((f32)func_L39_004D0C78() / 2147483520.0f * 256.0f);
        }
    }
    {
        u8 *bytes = nonce;

        for (i = 0; i < sizeof(nonce); i++) {
            bytes[i] = (u32)((f32)func_L39_004D0C78() / 2147483520.0f * 256.0f);
        }
    }
    {
        u8 *bytes = digest;

        for (i = 0; i < sizeof(digest); i++) {
            bytes[i] = (u32)((f32)func_L39_004D0C78() / 2147483520.0f * 256.0f);
        }
    }
    DNAS_END(func_L39_004D05D8, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004D05D8 */

/* localdecomp:start func_L39_004D0B08 */
extern s32 func_0012C220(char *);
extern s32 func_0012BF88(s32, s32, s32, void *);
extern s32 func_0012C190(s32);
extern s32 D_L39_0046584C;

/* dnas_unload_driver: Stop and unload the device driver and clear the binding flag. Return zero
 * or -1. */
s32 func_L39_004D0B08(void) {
    s32 ret = -1;
    s32 module_id;
    u8 buf[16];

    DNAS_BEGIN(func_L39_004D0B08, 0, func_L39_004F7890);
    module_id = func_0012C220(DNAS_STRING("Sys1_driver04"));
    if (module_id >= 0 && func_0012BF88(module_id, 0, 0, buf) >= 0 && func_0012C190(module_id) >= 0) {
        ret = 0;
        D_L39_0046584C = 0;
    }
    DNAS_END(func_L39_004D0B08, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004D0B08 */
