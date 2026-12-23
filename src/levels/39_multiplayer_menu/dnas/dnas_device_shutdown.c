#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "dnas.h"

/* the second library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_block_driver_2(s32, s32, s32, u32);

/* localdecomp:start func_L39_004CCE58 */
extern s32 dnas_device_initialized;
extern s32 dnas_unload_driver(void);
extern void dnas_heap_shutdown(void);

/* dnas_device_shutdown: Stop the device service and release its heap reference. Return zero or
 * -1. */
s32 dnas_device_shutdown(void) {
    s32 ret = -1;

    DNAS_BEGIN(func_L39_004CCE58, 0, func_L39_004F7890);
    if (dnas_device_initialized == 1) {
        if (dnas_unload_driver() >= 0) {
            ret = 0;
            dnas_heap_shutdown();
            dnas_device_initialized = 0;
        }
    } else {
        ret = 0;
    }
    DNAS_END(func_L39_004CCE58, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004CCE58 */

/* localdecomp:start func_L39_004CCF68 */
extern s32 dnas_device_initialized;
extern u8 dnas_device_report_trailer[];
extern u8 dnas_report_outer_input[];
extern u8 dnas_report_outer_key[];
extern u8 dnas_report_inner_input[];
extern u8 dnas_report_inner_key[];
extern s32 dnas_input_type(u8 *a0, u8 *out);
extern s32 dnas_make_device_record(u8 *);
extern s32 dnas_make_extended_record(u8 *);
extern s32 dnas_make_version_record(u8 *);
extern s32 dnas_make_title_record(u8 *);
extern s32 dnas_extract_report_fields(u8 *, u8 *, u8 *);
extern s32 dnas_random(void);
extern s32 dnas_des_encrypt(s32 a0, s32 a1, s32 a2, s32 a3);
extern s32 dnas_des_cbc_encrypt(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4);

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
        dst[i] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
    }
}

/* dnas_build_device_report: Collect device, version and title records for input into out. Return
 * the 256-byte report length or a negative status. */
s32 dnas_build_device_report(u8 *input, u8 *out) {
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
    if (dnas_device_initialized != 1) {
        ret = -8;
        goto cleanup;
    }
    if (dnas_input_type(input, &type) < 0) {
        ret = -0x193;
        goto cleanup;
    }
    if (type >= 2) {
        ret = -0x193;
        goto cleanup;
    }
    if (dnas_make_device_record(device_record) < 0) {
        ret = -0x191;
        goto cleanup;
    }
    if (dnas_make_extended_record(extra_record) < 0) {
        ret = -0x191;
        goto cleanup;
    }
    if (type == 0) {
        if (dnas_make_version_record(version_record) < 0) {
            ret = -0x192;
            goto cleanup;
        }
        if (dnas_make_title_record(title_record) < 0) {
            ret = -0x192;
            goto cleanup;
        }
    }
    if (type == 1) {
        if (dnas_extract_report_fields(input, version_record, title_record) < 0) {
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
        cursor[k] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
    }
    cursor += 16;
    {
        u8 *dst = cursor;
        u8 *src = dnas_device_report_trailer;
        s32 j;
        for (j = 0; j < 8; j++) {
            dst[j] = src[j];
        }
    }
    if (dnas_des_cbc_encrypt((s32)out, (s32)(out + 0xE8), (s32)out, (s32)(out + 0xF0), 0x1D) < 0) {
        ret = -0x191;
        goto cleanup;
    }
    if (dnas_des_encrypt((s32)dnas_report_inner_input, (s32)dnas_report_inner_key, (s32)key, 2) < 0) {
        ret = -0x191;
        goto cleanup;
    }
    if (dnas_des_cbc_encrypt((s32)(out + 0xE8), (s32)key, (s32)(out + 0xE8), (s32)(key + 8), 2) < 0) {
        ret = -0x191;
        goto cleanup;
    }
    if (dnas_des_encrypt((s32)dnas_report_outer_input, (s32)dnas_report_outer_key, (s32)key, 2) < 0) {
        ret = -0x191;
        goto cleanup;
    }
    if (dnas_des_cbc_encrypt((s32)(out + 0xE8), (s32)key, (s32)(out + 0xE8), (s32)(key + 8), 3) < 0) {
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
extern s32 dnas_device_initialized;
extern u8 dnas_challenge_material[];
extern u8 dnas_challenge_material_key[];
extern s32 dnas_des_encrypt(s32, s32, s32, s32);
extern s32 dnas_triple_cbc_decrypt(s32, s32, s32, s32, s32, s32, s32);
extern s32 dnas_build_challenge_reply(u8 *, u8 *, u8 *, u8 *, u8 *);
extern s32 dnas_random(void);

/* dnas_process_challenge: Process challenge with input and report. Fill response and tag and
 * return zero or a negative status. */
s32 dnas_process_challenge(void *input, void *report, void *challenge, void *response, void *tag) {
    u8 decoded[0x120];
    u8 key[32];
    s32 ret;
    u32 i;

    DNAS_BEGIN(func_L39_004CD638, 0, func_L39_004F7890);
    if (dnas_device_initialized != 1) {
        ret = -8;
        goto wipe;
    }
    if (dnas_des_encrypt((s32)dnas_challenge_material, (s32)dnas_challenge_material_key, (s32)key, 4) < 0) {
        ret = -0x191;
        goto wipe;
    }
    if (dnas_triple_cbc_decrypt((s32)challenge, (s32)key, (s32)(key + 16), (s32)(key + 8), (s32)decoded, (s32)(key + 24), 0x24) < 0) {
        ret = -0x191;
        goto wipe;
    }
    if (dnas_build_challenge_reply(input, report, decoded, response, tag) < 0) {
        ret = -0x1F5;
        goto wipe;
    }
    ret = 0;
wipe:
    {
        u8 *scrub = decoded;
        for (i = 0; i < 0x120; i++) {
            scrub[i] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
        }
    }
    {
        u8 *scrub = key;
        for (i = 0; i < 32; i++) {
            scrub[i] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
        }
    }
    DNAS_END(func_L39_004CD638, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004CD638 */

/* localdecomp:start func_L39_004CD8E8 */
extern s32 dnas_device_initialized;

/* dnas_write_empty_word: Write four placeholder bytes to buf for the optional request field.
 * Return 4 or -8 before initialization. */
s32 dnas_write_empty_word(u8 *buf) {
    s32 ret;
    u32 i;

    DNAS_BEGIN(func_L39_004CD8E8, 0, func_L39_004F7890);
    if (dnas_device_initialized != 1) {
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
extern s32 dnas_device_initialized;

/* dnas_write_empty_id: Fill the optional ID at buf with 16 placeholder bytes. Return 16 or -8
 * before initialization. */
s32 dnas_write_empty_id(u8 *buf) {
    s32 ret;
    u32 i;

    DNAS_BEGIN(func_L39_004CDA00, 0, func_L39_004F7890);
    if (dnas_device_initialized != 1) {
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
extern s32 dnas_device_initialized;

/* dnas_reply_tag_size: Return the 16-byte reply tag length or -8 if the device layer is
 * inactive. */
s32 dnas_reply_tag_size(void) {
    s32 ret;

    DNAS_BEGIN(func_L39_004CDB18, 0, func_L39_004F7890);
    ret = -8;
    if (dnas_device_initialized == 1) {
        ret = 0x10;
    }
    DNAS_END(func_L39_004CDB18, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004CDB18 */

/* localdecomp:start func_L39_004CDC00 */
extern s32 dnas_device_initialized;

/* dnas_optional_mode: Return zero for the default device mode or -8 before initialization. */
s32 dnas_optional_mode(void) {
    s32 ret;

    DNAS_BEGIN(func_L39_004CDC00, 0, func_L39_004F7890);
    ret = -8;
    if (dnas_device_initialized == 1) {
        ret = 0;
    }
    DNAS_END(func_L39_004CDC00, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004CDC00 */

LINKER_REMNANT("asm/levels", func_L39_004CDCE8);

/* localdecomp:start func_L39_004CDCF0 */
extern s32 dnas_device_initialized;

/* dnas_reply_size: Return the 144-byte reply length or -8 before initialization. */
s32 dnas_reply_size(void) {
    s32 ret;

    DNAS_BEGIN(func_L39_004CDCF0, 0, func_L39_004F7890);
    ret = -8;
    if (dnas_device_initialized == 1) {
        ret = 0x90;
    }
    DNAS_END(func_L39_004CDCF0, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004CDCF0 */

/* localdecomp:start func_L39_004CDDD8 */
extern s32 dnas_device_initialized;

/* dnas_device_ready: Return 1 when the device service is available or -8 otherwise. */
s32 dnas_device_ready(void) {
    s32 ret;

    DNAS_BEGIN(func_L39_004CDDD8, 0, func_L39_004F7890);
    ret = -8;
    if (dnas_device_initialized == 1) {
        ret = 1;
    }
    DNAS_END(func_L39_004CDDD8, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004CDDD8 */

/* localdecomp:start func_L39_004CDEC0 */
typedef struct {
    u8 b[8];
} DnasResourceKey;

extern DnasResourceKey dnas_resource_decode_key;
extern s32 dnas_des_decrypt(s32, s32, s32, s32);

/* dnas_decode_resource: Decode blocks of resource data from source to destination using the
 * built-in resource key. Return the operation status. */
s32 dnas_decode_resource(s32 source, s32 destination, s32 blocks) {
    DnasResourceKey key = dnas_resource_decode_key;
    s32 ret;

    DNAS_BEGIN(func_L39_004CDEC0, 0, func_L39_004F7890);
    ret = dnas_des_decrypt(source, (s32)&key, destination, blocks);
    DNAS_END(func_L39_004CDEC0, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004CDEC0 */

/* localdecomp:start func_L39_004CDFE0 */
typedef struct {
    u8 b[24];
} DnasEncodedTitlePath;

extern DnasEncodedTitlePath dnas_encoded_title_path;

/* dnas_get_title_path: Fill path with the fixed-length location of the title information file.
 * Return the decode status. */
s32 dnas_get_title_path(s32 path) {
    DnasEncodedTitlePath encoded = dnas_encoded_title_path;
    s32 ret;

    DNAS_BEGIN(func_L39_004CDFE0, 0, func_L39_004F7890);
    ret = dnas_decode_resource((s32)&encoded, path, 3);
    DNAS_END(func_L39_004CDFE0, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004CDFE0 */

/* localdecomp:start func_L39_004CE100 */
typedef struct {
    s32 value;
    u8 key[8];
} DnasDeviceRecordReply;

extern s32 dnas_driver_query(u8 *, s32, s32);
extern s32 dnas_random(void);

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
        dst[i] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
    }
}

/* dnas_read_device_record: Copy eight bytes from the first driver query into out. Return the
 * record status or zero on RPC failure. */
s32 dnas_read_device_record(u8 *out) {
    DnasDeviceRecordReply record;
    s32 ret;

    DNAS_BEGIN(func_L39_004CE100, 0, func_L39_004F7890);
    if (dnas_driver_query((u8 *)&record, sizeof(record), 0xDCD29) < 0) {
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
extern s32 dnas_driver_query(u8 *, s32, s32);
extern s32 dnas_random(void);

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
        dst[i] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
    }
}

/* dnas_read_unit_record: Copy eight bytes from the second driver query into out. Return the
 * record status or zero on RPC failure. */
s32 dnas_read_unit_record(u8 *out) {
    u8 record[12];
    s32 ret;

    DNAS_BEGIN(func_L39_004CE2D0, 0, func_L39_004F7890);
    if (dnas_driver_query(record, 12, 0x57709) < 0) {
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
extern s32 dnas_read_device_record(u8 *);
extern s32 dnas_read_unit_record(u8 *);
extern s32 dnas_random(void);

/* randfill_004CE4A0: Fill n bytes at dst from the DNAS random generator. */
static __inline__ void randfill_004CE4A0(u8 *dst, s32 n) {
    s32 i;
    for (i = 0; i < n; i++) {
        dst[i] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
    }
}

/* dnas_pack_device_data: Combine fields of the two device records in out. Return the packed size
 * or a negative error. */
s32 dnas_pack_device_data(u8 *out) {
    u8 device[8];
    u8 unit[8];
    s32 ret;
    s32 i;

    DNAS_BEGIN(func_L39_004CE4A0, 0, func_L39_004F7890);
    if (dnas_device_initialized != 1) {
        ret = -8;
    } else if (dnas_read_device_record(device) == 0) {
        ret = -0x191;
    } else if (dnas_read_unit_record(unit) == 0) {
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
extern u8 dnas_device_record_key[];
extern u8 dnas_device_record_material[];
extern u8 dnas_device_record_wrapping_key[];
extern s32 dnas_read_clock(u8 *);
extern s32 dnas_pack_device_data(u8 *);
extern s32 dnas_pack_record(u8 *, s32, u8 *, u8 *, s32, u8 *, u8 *, u8 *, u8 *, s32);
extern s32 dnas_random(void);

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
        dst[i] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
    }
}

/* dnas_make_device_record: Format the device data and clock into a 40-byte record at out. Return
 * zero or -1. */
s32 dnas_make_device_record(u8 *out) {
    u8 key[16];
    u8 id[8];
    u8 clock[16];
    u8 scratch[16];
    s32 ret = -1;

    DNAS_BEGIN(func_L39_004CE750, 0, func_L39_004F7890);
    if (dnas_read_clock(clock) == 1) {
        copy_004CE750(id, clock, 8);
        if (dnas_pack_device_data(key) < 0) {
            ret = -1;
        } else if (dnas_pack_record(out, 0x28, scratch, key, 0x10, dnas_device_record_key, id,
                                     dnas_device_record_material, dnas_device_record_wrapping_key, 2) < 0) {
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
extern s32 dnas_device_initialized;
/* dnas_write_empty_device_data: Fill buf with the 32-byte placeholder used by the extended
 * report. Return 32 or -8. */
s32 dnas_write_empty_device_data(u8 *buf) {
    s32 ret;
    u32 i;
    DNAS_BEGIN(func_L39_004CE968, 0, func_L39_004F7890);
    if (dnas_device_initialized != 1) {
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
extern u8 dnas_extended_record_key[];
extern u8 dnas_device_record_material[];
extern u8 dnas_device_record_wrapping_key[];
extern s32 dnas_read_clock(u8 *);
extern s32 dnas_write_empty_device_data(u8 *);
extern s32 dnas_pack_record(u8 *, s32, u8 *, u8 *, s32, u8 *, u8 *, u8 *, u8 *, s32);
extern s32 dnas_random(void);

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
        dst[i] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
    }
}

/* dnas_make_extended_record: Format the placeholder and clock into a 56-byte record at out.
 * Return zero or -1. */
s32 dnas_make_extended_record(u8 *out) {
    u8 key[32];
    u8 id[8];
    u8 clock[16];
    u8 scratch[16];
    s32 ret = -1;

    DNAS_BEGIN(func_L39_004CEA80, 0, func_L39_004F7890);
    if (dnas_read_clock(clock) == 1) {
        copy_004CEA80(id, clock, 8);
        if (dnas_write_empty_device_data(key) < 0) {
            ret = -1;
        } else if (dnas_pack_record(out, 0x38, scratch, key, 0x20, dnas_extended_record_key, id,
                                     dnas_device_record_material, dnas_device_record_wrapping_key, 2) < 0) {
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
extern s32 dnas_driver_query(u8 *, s32, s32);
extern s32 dnas_random(void);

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
        dst[i] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
    }
}

/* dnas_read_version_record: Query the driver for a five-byte version record at out. Return its
 * status or zero. */
s32 dnas_read_version_record(u8 *out) {
    u8 record[9];
    s32 ret;

    DNAS_BEGIN(func_L39_004CEC98, 0, func_L39_004F7890);
    if (dnas_driver_query(record, 9, 0xC9C69) < 0) {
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
extern s32 dnas_device_initialized;
extern s32 dnas_read_version_record(u8 *);

/* dnas_unpack_version: Expand the packed version fields into out in display order. Return five
 * bytes or a negative status. */
s32 dnas_unpack_version(u8 *out) {
    u8 record[8];
    s32 ret;
    s32 i;
    u8 *scrub;

    DNAS_BEGIN(func_L39_004CEE68, 0, func_L39_004F7890);
    if (dnas_device_initialized != 1) {
        ret = -8;
    } else {
        ret = -0x192;
        if (dnas_read_version_record(record) != 0) {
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
extern s32 dnas_read_clock(u8 *);
extern s32 dnas_unpack_version(u8 *);
extern s32 dnas_pack_record(u8 *, s32, u8 *, u8 *, s32, u8 *, u8 *, u8 *, u8 *, s32);
extern s32 dnas_random(void);
extern u8 dnas_version_record_key[];
extern u8 dnas_metadata_record_material[];
extern u8 dnas_metadata_record_wrapping_key[];

/* dnas_make_version_record: Build the 32-byte report record from the device version and clock.
 * Return zero or -1. */
s32 dnas_make_version_record(u8 *record) {
    u8 version[16];
    u8 iv[16];
    u8 clock[16];
    u8 scratch[16];
    s32 ret = -1;
    u32 i;
    s32 j;

    DNAS_BEGIN(func_L39_004CEFC0, 0, func_L39_004F7890);
    if (dnas_read_clock(clock) == 1) {
        u8 *src = clock;
        u8 *dst = iv;

        for (i = 0; i < 8; i++) {
            dst[i] = src[i];
        }
        ret = -1;
        if (dnas_unpack_version(version) >= 0) {
            if (dnas_pack_record(record, 0x20, scratch, version, 5, dnas_version_record_key, iv, dnas_metadata_record_material,
                                  dnas_metadata_record_wrapping_key, 2) >= 0) {
                ret = 0;
            }
        }
    }
    {
        u8 *scrub = version;

        for (j = 0; j < 5; j++) {
            scrub[j] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
        }
    }
    DNAS_END(func_L39_004CEFC0, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004CEFC0 */

/* localdecomp:start func_L39_004CF1D8 */
extern s32 sce_open(char *, s32);
extern s32 sce_lseek(s32, s32, s32);
extern s32 sce_read(s32, void *, s32);
extern s32 sce_close(s32);
extern void *_sce_dnas_malloc(u32);
extern void _sce_dnas_free(void *);
extern s32 dnas_string_length(s8 *);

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
s32 dnas_read_title_id(u8 *out) {
    char path[24];
    s8 *buf = 0;
    s32 fd = -1;
    s32 ret;
    s32 size;
    s8 *cursor;
    s32 i;

    DNAS_BEGIN(func_L39_004CF1D8, 0, func_L39_004F7890);
    if (dnas_device_initialized != 1) {
        ret = -8;
        goto out;
    }
    if (dnas_get_title_path((s32)path) < 0) {
        ret = -0x192;
        goto out;
    }
    fd = sce_open(path, 1);
    if (fd < 0) {
        ret = -0x192;
        goto out;
    }
    size = sce_lseek(fd, 0, 2);
    if (size < 0) {
        ret = -0x192;
        goto out;
    }
    buf = _sce_dnas_malloc(size);
    if (buf == 0) {
        ret = -0x192;
        goto out;
    }
    if (sce_lseek(fd, 0, 0) < 0) {
        ret = -0x192;
        goto out;
    }
    if (sce_read(fd, buf, size) < 0) {
        ret = -0x192;
        goto out;
    }
    if (sce_close(fd) < 0) {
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
    if ((u32)dnas_string_length(cursor) < 11) {
        ret = -0x192;
        goto out;
    }
    copy_004CF1D8(out, cursor, 4);
    copy_004CF1D8(out + 4, cursor + 5, 3);
    copy_004CF1D8(out + 7, cursor + 9, 2);
    _sce_dnas_free(buf);
    buf = 0;
    ret = 9;
out:
    if (buf != 0) {
        _sce_dnas_free(buf);
    }
    if (fd >= 0) {
        sce_close(fd);
    }
    wipe_004CF1D8(path, 24);
    DNAS_END(func_L39_004CF1D8, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004CF1D8 */

/* localdecomp:start func_L39_004CF508 */
extern s32 dnas_read_clock(u8 *);
extern s32 dnas_read_title_id(u8 *);
extern s32 dnas_pack_record(u8 *, s32, u8 *, u8 *, s32, u8 *, u8 *, u8 *, u8 *, s32);
extern s32 dnas_random(void);
extern u8 dnas_title_record_key[];
extern u8 dnas_metadata_record_material[];
extern u8 dnas_metadata_record_wrapping_key[];

/* dnas_make_title_record: Format the title ID and clock into the 40-byte report record. Return
 * zero or -1. */
s32 dnas_make_title_record(u8 *record) {
    u8 title[16];
    u8 iv[16];
    u8 clock[16];
    u8 scratch[16];
    s32 ret = -1;
    u32 i;
    s32 j;

    DNAS_BEGIN(func_L39_004CF508, 0, func_L39_004F7890);
    if (dnas_read_clock(clock) == 1) {
        u8 *src = clock;
        u8 *dst = iv;

        for (i = 0; i < 8; i++) {
            dst[i] = src[i];
        }
        ret = -1;
        if (dnas_read_title_id(title) >= 0) {
            if (dnas_pack_record(record, 0x28, scratch, title, 9, dnas_title_record_key, iv, dnas_metadata_record_material,
                                  dnas_metadata_record_wrapping_key, 2) >= 0) {
                ret = 0;
            }
        }
    }
    {
        u8 *scrub = title;

        for (j = 0; j < 5; j++) {
            scrub[j] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
        }
    }
    DNAS_END(func_L39_004CF508, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004CF508 */

/* localdecomp:start func_L39_004CF720 */
/* dnas_string_length: Return the byte count before the terminator of text. */
s32 dnas_string_length(s8 *text) {
    s8 *start = text;

    while (*text != 0) {
        text++;
    }
    return text - start;
}
/* localdecomp:end func_L39_004CF720 */

/* localdecomp:start func_L39_004CF758 */
/* dnas_compare_bytes: Compare length bytes of left and right in order. Return -1, zero or 1. */
s32 dnas_compare_bytes(u8 *left, u8 *right, u32 length) {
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
} DnasElfHeader;

typedef struct {
    u32 type;
    u32 offset;
} DnasElfProgramHeader;

/* dnas_check_module: Check the ELF header, IOP module segment and version of elf. Return zero if
 * accepted or -1. */
s32 dnas_check_module(u8 *elf) {
    DnasElfHeader *header = (DnasElfHeader *)elf;
    DnasElfProgramHeader *program;
    s32 ret = -1;

    DNAS_BEGIN(func_L39_004CF890, 0, func_L39_004F7890);
    program = (DnasElfProgramHeader *)(elf + header->phoff);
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
extern s32 dnas_check_module(u8 *);
extern void sce_sif_init_rpc(s32);
extern s32 mp_sce_sif_init_iop_heap(void);
extern s32 iop_alloc_bytes(s32);
extern void mp_flush_cache(s32);
extern s32 mp_sif_set_dma(s32 *, s32);
extern s32 mp_sif_dma_status(s32);
extern s32 sce_sif_load_module_buffer(s32, s32, s32);
extern s32 iop_free_wrapper(s32);

/* dnas_load_module: Transfer size bytes of the validated image to IOP memory. Return the module
 * load result or -1. */
s32 dnas_load_module(u8 *image, s32 size) {
    s32 transfer[4];
    s32 address = 0;
    s32 ret = -1;
    s32 dma_id;

    DNAS_BEGIN(func_L39_004CFA00, 0, func_L39_004F7890);
    sce_sif_init_rpc(0);
    if (mp_sce_sif_init_iop_heap() >= 0 && dnas_check_module(image) >= 0) {
        address = iop_alloc_bytes(size);
        if (address != 0) {
            transfer[0] = (s32)image;
            transfer[2] = size;
            transfer[1] = address;
            transfer[3] = 0;
            mp_flush_cache(0);
            dma_id = mp_sif_set_dma(transfer, 1);
            if (dma_id != 0) {
                while ((dma_id = mp_sif_dma_status(dma_id)) >= 0) {
                }
                ret = -1;
                if (sce_sif_load_module_buffer(address, 0, 0) >= 0) {
                    ret = iop_free_wrapper(address) < 0 ? -1 : 0;
                }
            }
        }
    }
    if (address != 0) {
        iop_free_wrapper(address);
    }
    DNAS_END(func_L39_004CFA00, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004CFA00 */

/* localdecomp:start func_L39_004CFBA8 */
extern s32 dnas_device_initialized;
extern s32 dnas_rpc_bound;
extern u8 dnas_driver_image[];
extern u8 dnas_driver_image_parameters[][8];
extern u8 dnas_rpc_client[];
extern s32 dnas_driver_present(void);
extern s32 dnas_alloc_aligned(u32, u32);
extern void _sce_dnas_free(void *);
extern s32 dnas_decrypt_module_blocks(s32, s32, s32, s32, s32, s32, s32);
extern s32 dnas_load_module(u8 *, s32);
extern s32 dnas_rpc_bind(u8 *, u32, s32);
extern s32 dnas_random(void);

/* dnas_bind_driver: Load the device module if absent and bind the RPC client once. Return zero
 * or an error. */
s32 dnas_bind_driver(void) {
    u8 *image = 0;
    s32 ret = -1;
    u32 i;

    DNAS_BEGIN(func_L39_004CFBA8, 0, func_L39_004F7890);
    if (dnas_device_initialized != 0) {
        return 0;
    }
    if (dnas_driver_present() == 0) {
        image = (u8 *)dnas_alloc_aligned(0x40, 0x4710);
        if (image == 0) {
            ret = -1;
            goto cleanup;
        }
        if (dnas_decrypt_module_blocks((s32)dnas_driver_image, (s32)dnas_driver_image_parameters[0], (s32)dnas_driver_image_parameters[1],
                              (s32)dnas_driver_image_parameters[2], (s32)(image + 0x30), (s32)dnas_driver_image_parameters[3], 0x8DA) < 0) {
            ret = -1;
            goto cleanup;
        }
        if (dnas_load_module(image + 0x40,
                              ((image[0x30] << 24 | image[0x31] << 16 | image[0x32] << 8 | image[0x33]) + 0x3F) & ~0x3F) < 0) {
            ret = -1;
            goto cleanup;
        }
    }
    if (dnas_rpc_bound == 0) {
        if (dnas_rpc_bind(dnas_rpc_client, 0x80000F03, 0) < 0) {
            ret = -1;
            goto cleanup;
        }
        dnas_rpc_bound = 1;
    }
    ret = 0;
    dnas_device_initialized = 1;
cleanup:
    if (image != 0) {
        for (i = 0; i < 0x4710; i++) {
            image[i] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
        }
        _sce_dnas_free(image);
    }
    DNAS_END(func_L39_004CFBA8, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004CFBA8 */

/* localdecomp:start func_L39_004CFE20 */
extern s32 sce_sif_search_module(char *);

/* dnas_driver_present: Return 1 if the IOP module search finds the device driver or zero. */
s32 dnas_driver_present(void) {
    s32 ret;

    DNAS_BEGIN(func_L39_004CFE20, 0, func_L39_004F7890);
    ret = sce_sif_search_module(DNAS_STRING("Sys1_driver04")) >= 0;
    DNAS_END(func_L39_004CFE20, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004CFE20 */

/* localdecomp:start func_L39_004CFF30 */
extern s32 dnas_device_initialized;
extern s32 dnas_driver_query(u8 *, s32, s32);
extern s32 dnas_random(void);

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
        dst[i] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
    }
}

/* dnas_read_clock: Copy the driver clock to out and return its status. Supply fallback time
 * fields on failure and return zero. */
s32 dnas_read_clock(u8 *out) {
    u8 record[12];
    s32 ret;

    DNAS_BEGIN(func_L39_004CFF30, 0, func_L39_004F7890);
    if (dnas_device_initialized != 1) {
        ret = 0;
        out[5] = 1;
        out[3] = 1;
        out[2] = 1;
        out[1] = 1;
    } else if (dnas_driver_query(record, 12, 0x22799) < 0) {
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
extern s32 dnas_random(void);
extern u8 dnas_rpc_nonce_mask[];

/* dnas_prepare_rpc_nonce: Fill the 16-byte request nonce with randomized data. */
void dnas_prepare_rpc_nonce(u8 *nonce) {
    s32 i;
    s32 j;

    for (i = 0; i < 16; i++) {
        nonce[i] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
    }
    for (j = 0; j < 16; j++) {
        nonce[j] ^= dnas_rpc_nonce_mask[j];
    }
}
/* localdecomp:end func_L39_004D0138 */

/* localdecomp:start func_L39_004D0228 */
extern u8 dnas_rpc_nonce_mask[];
extern void dnas_sha1(u8 *, s32, u8 *);
extern s32 dnas_random(void);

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
        dst[i] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
    }
}

/* dnas_rpc_digest: Compute the driver message digest from request and reply into out and
 * overwrite scratch space. */
void dnas_rpc_digest(u8 *request, u8 *reply, u8 *out) {
    u8 scratch[48];
    s32 i;

    copy_004D0228(scratch, request, 16);
    copy_004D0228(scratch + 16, reply, 16);
    copy_004D0228(scratch + 32, request, 16);
    for (i = 0; i < 16; i++) {
        scratch[i + 16] ^= dnas_rpc_nonce_mask[i];
        scratch[i + 32] ^= dnas_rpc_nonce_mask[i];
    }
    dnas_sha1(scratch, 48, out);
    randfill_004D0228(scratch, 48);
}
/* localdecomp:end func_L39_004D0228 */

/* localdecomp:start func_L39_004D03B8 */
extern s32 dnas_random(void);

/* randfill_004D03B8: Fill n bytes at dst from the DNAS random generator. */
static __inline__ void randfill_004D03B8(u8 *dst, s32 n) {
    s32 i;
    for (i = 0; i < n; i++) {
        dst[i] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
    }
}

/* dnas_decode_rpc_data: Transform len reply bytes in data in place using key and a rolling
 * history. */
void dnas_decode_rpc_data(u8 *data, u8 *key, u32 len) {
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
extern u8 dnas_rpc_packet[];
extern u8 dnas_rpc_payload[];
extern u8 dnas_rpc_client[];
extern u8 dnas_driver_request_tag[];
extern s32 dnas_rpc_call(void *, s32, s32, s32, s32, void *, s32, s32, s32);
extern s32 dnas_compare_bytes(u8 *, u8 *, u32);
extern void dnas_rpc_digest(u8 *, u8 *, u8 *);
extern void dnas_decode_rpc_data(u8 *, u8 *, u32);

/* dnas_driver_query: Issue command to the device driver and copy size bytes into destination
 * after validating the response. Return zero or -1. */
s32 dnas_driver_query(u8 *destination, s32 size, s32 command) {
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
    dnas_prepare_rpc_nonce(nonce);
    {
        u8 *bytes = dnas_rpc_packet;

        for (i = 0; i < 640; i++) {
            bytes[i] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
        }
    }
    {
        u8 *dst = dnas_rpc_packet;
        u8 *src = nonce;

        for (j = 0; j < 16; j++) {
            dst[j] = src[j];
        }
    }
    {
        u8 *dst = dnas_rpc_payload;
        u8 *src = dnas_driver_request_tag;

        for (k = 0; k < 8; k++) {
            dst[k] = src[k];
        }
    }
    for (k = 0; k < 8; k++) {
        *(dnas_rpc_payload + k) ^= nonce[k];
    }
    if (dnas_rpc_call(dnas_rpc_client, command, 0, (s32)dnas_rpc_packet, 640, dnas_rpc_packet, 640, 0, 0) < 0) {
        ret = -1;
    } else {
        ret = -1;
        /* The first 16 reply bytes and the nonce give the key that decodes the rest: len data
           bytes, then a 20-byte SHA-1 of everything before it. */
        dnas_rpc_digest(nonce, dnas_rpc_packet, digest);
        dnas_decode_rpc_data(dnas_rpc_packet + 16, digest, 0x270);
        dnas_sha1(dnas_rpc_packet, len + 16, hash);
        payload = dnas_rpc_packet + 16;
        /* Publish only a reply with a matching digest. */
        if (dnas_compare_bytes(hash, payload + len, 20) == 0) {
            for (j = 0; j < len; j++) {
                destination[j] = payload[j];
            }
            ret = 0;
        }
    }
    dnas_rpc_call(dnas_rpc_client, 0x75C19, 0, (s32)dnas_rpc_packet, 640, dnas_rpc_packet, 640, 0, 0);
    {
        u8 *bytes = dnas_rpc_packet;

        for (i = 0; i < 640; i++) {
            bytes[i] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
        }
    }
    {
        u8 *bytes = hash;

        for (i = 0; i < sizeof(hash); i++) {
            bytes[i] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
        }
    }
    {
        u8 *bytes = nonce;

        for (i = 0; i < sizeof(nonce); i++) {
            bytes[i] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
        }
    }
    {
        u8 *bytes = digest;

        for (i = 0; i < sizeof(digest); i++) {
            bytes[i] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
        }
    }
    DNAS_END(func_L39_004D05D8, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004D05D8 */

/* localdecomp:start func_L39_004D0B08 */
extern s32 sce_sif_search_module(char *);
extern s32 module_stop(s32, s32, s32, void *);
extern s32 module_unload(s32);
extern s32 dnas_rpc_bound;

/* dnas_unload_driver: Stop and unload the device driver and clear the binding flag. Return zero
 * or -1. */
s32 dnas_unload_driver(void) {
    s32 ret = -1;
    s32 module_id;
    u8 buf[16];

    DNAS_BEGIN(func_L39_004D0B08, 0, func_L39_004F7890);
    module_id = sce_sif_search_module(DNAS_STRING("Sys1_driver04"));
    if (module_id >= 0 && module_stop(module_id, 0, 0, buf) >= 0 && module_unload(module_id) >= 0) {
        ret = 0;
        dnas_rpc_bound = 0;
    }
    DNAS_END(func_L39_004D0B08, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004D0B08 */
