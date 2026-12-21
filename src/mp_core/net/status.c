#include "structs/mp_net_netcnf.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void net_status_decode(void *, NetStatusRecord *, void *);
extern void net_status_format(void *, void *, NetStatusRecord *, void *);
/* --- end of declarations from other files --- */

extern u8 mp_default_net_errors[];
extern u8 mp_default_net_details[];
extern u8 mp_default_net_states[];
extern void *mp_net_error_ranges;
extern void *mp_net_detail_ranges;
extern void *mp_net_state_ranges;

/* localdecomp:start net_status_set_tables */
/* net_status_set_tables: Install the lobby's localized tables for errors, details and
 * interface states. A null pointer selects the corresponding built in table. */
void net_status_set_tables(void *errors, void *details, void *states) {
    mp_net_error_ranges = errors ? errors : mp_default_net_errors;
    mp_net_detail_ranges = details ? details : mp_default_net_details;
    mp_net_state_ranges = states ? states : mp_default_net_states;
}
/* localdecomp:end net_status_set_tables */

typedef struct RangeEntry {
    s32 lower;
    s32 upper;
    const char *name;
    u8 pad[4];
} RangeEntry;
extern char mp_net_range_log_format[];
extern char mp_net_range_label[];
extern char mp_net_range_miss_format[];
extern void func_00128BF0(const char *, ...);

/* localdecomp:start net_status_find_range */
/* net_status_find_range: Search from entry for the first inclusive range containing value.
 * Return the entry or log and return null at the sentinel. */
RangeEntry *net_status_find_range(s32 value, RangeEntry *entry) {
    while (entry->name != 0) {
        if (value >= entry->lower && value <= entry->upper) {
            return entry;
        }
        entry++;
    }
    func_00128BF0(mp_net_range_log_format, mp_net_range_label);
    func_00128BF0(mp_net_range_miss_format, value);
    return 0;
}
/* localdecomp:end net_status_find_range */

typedef struct {
    u8 pad00[0x28];
    s32 kind;
    s32 code;
    s32 interfaceState;
    u8 pad34[0x04];
} NetworkStatus_1378A8;

typedef struct {
    s32 lower;
    s32 upper;
    const char *text;
    void (*format)(char *, s32, const char *, NetworkStatus_1378A8 *, s32 *);
} RangeEntry_1378A8;

extern RangeEntry_1378A8 *mp_net_error_ranges_001378A8;
extern RangeEntry_1378A8 *mp_net_detail_ranges_001378A8;
extern RangeEntry_1378A8 *mp_net_state_ranges_001378A8;
extern RangeEntry *net_status_find_range(s32, RangeEntry *);
extern void *func_0011D534(void *, s32, u32);
extern char *func_00120D28(char *, const char *, u32);

/* localdecomp:start net_status_format */
/* net_status_format: Select an error, detail or state message for status and details. Fill
 * output within capacity using the entry's formatter or its fixed text. */
void net_status_format(void *output, void *capacity, NetStatusRecord *status, void *details) {
    char *destination = output;
    s32 size = (s32)capacity;
    NetworkStatus_1378A8 *record = (NetworkStatus_1378A8 *)status;
    s32 *decoded = details;
    RangeEntry_1378A8 *entry = 0;
    s32 code = 0;

    if (destination == 0 || size == 0)
        return;
    /* Status 0x12E directs the formatter to the second word for kinds 3 and 4. */
    switch (record->kind) {
    case 2:
        code = decoded[0];
        break;
    case 3:
        code = decoded[0] == 0x12E ? decoded[1] : decoded[0];
        break;
    case 4:
        code = decoded[0] == 0x12E ? decoded[1] : decoded[0];
        break;
    }
    if (code != 0 && record->interfaceState > 0 && record->interfaceState < 4)
        entry = net_status_find_range(code, mp_net_detail_ranges_001378A8);
    /* An explicit error takes precedence over the decoded detail. */
    if (record->code != 0)
        entry = net_status_find_range(record->code, mp_net_error_ranges_001378A8);
    if (entry == 0)
        entry = net_status_find_range(record->interfaceState, mp_net_state_ranges_001378A8);
    func_0011D534(destination, 0, size);
    if (entry != 0) {
        if (entry->format != 0)
            entry->format(destination, size, entry->text, record, decoded);
        else
            func_00120D28(destination, entry->text, size);
    }
}
/* localdecomp:end net_status_format */

typedef struct {
    u8 pad00[0x28];
    s32 kind;
} FormatSource;
extern s32 func_0011FFA8(char *, s32, const char *, void *);

/* localdecomp:start net_status_format_description */
/* net_status_format_description: Use source kind to select the extended description or short
 * message from details. Apply format into destination of size bytes for kinds 3 and 4. */
void net_status_format_description(char *destination, s32 size, const char *format, FormatSource *source, u8 *details) {
    if (source->kind == 3) {
        func_0011FFA8(destination, size, format, details + 0x17C);
    } else if (source->kind == 4) {
        func_0011FFA8(destination, size, format, details + 8);
    }
}
/* localdecomp:end net_status_format_description */

typedef struct {
    u8 pad[0x10C];
    char text[256];
} TextEntry;
extern const char mp_net_status_text_prefix[];
extern s32 func_00120B70(const char *, const char *, u32);
extern s32 func_0011FFA8(char *, s32, const char *, void *);

/* localdecomp:start net_status_format_text */
/* net_status_format_text: Format entry text into destination of size bytes, skipping six
 * bytes for the recognized prefix. Ignore the fourth argument and return the formatted
 * length. */
s32 net_status_format_text(char *destination, s32 size, const char *format, s32 unused, TextEntry *entry) {
    char *text = entry->text;

    return func_0011FFA8(destination, size, format,
        func_00120B70(text, mp_net_status_text_prefix, 5) ? text : entry->text + 6);
}
/* localdecomp:end net_status_format_text */

extern const char mp_character_classes[];
extern u32 func_00120884(const char *);
extern s32 func_0011FFA8(char *, s32, const char *, void *);

/* localdecomp:start net_status_format_extra */
/* net_status_format_extra: Trim trailing whitespace from the extra field in details. Apply
 * format into destination of size bytes and return the character count. The record is unused. */
s32 net_status_format_extra(char *destination, s32 size, const char *format, void *unusedRecord, u8 *details) {
    char *text = (char *)details + 0x15C;
    s32 length = func_00120884(text);

    while (length != 0 && ((mp_character_classes + 1)[(s32)text[length - 1]] & 8))
        text[--length] = 0;
    return func_0011FFA8(destination, size, format, text);
}
/* localdecomp:end net_status_format_extra */

extern s32 func_0011FFA8(char *, s32, const char *, void *);

/* localdecomp:start net_status_format_name */
/* net_status_format_name: Format the name at offset 12 in details into destination of size
 * bytes. Ignore flags and return the character count. */
s32 net_status_format_name(char *destination, s32 size, const char *format, s32 unusedFlags, u8 *details) {
    return func_0011FFA8(destination, size, format, details + 12);
}
/* localdecomp:end net_status_format_name */

/* localdecomp:start net_status_decode */
typedef struct {
    u8 pad00[0x28];
    s32 kind;
    s32 code;
    s32 interfaceState;
    u8 pad34[0x04];
} NetworkStatus_137BA0;

typedef struct {
    const char *name;
    enum { REPLY_ERROR = 0x12D, REPLY_USE_DETAIL = 0x12E } value;
    s32 code;
} ErrorName_137BA0;

/* Both replies start with the status pair read by func_001378A8. Kind 3
   carries several strings, while kind 4 has one message at offset 8. */
typedef struct {
    s32 status;
    s32 detail;
    char message[0x80];
} Reply_137BA0;

typedef struct {
    s32 status;
    s32 detail;
    u8 pad08[4];
    char name[0x20];
    u8 pad2c[0xE0];
    char message[0x50];
    char extra[0x20];
    char description[0x80];
} Detail_137BA0;

extern ErrorName_137BA0 mp_net_reply_names[];
extern const char mp_net_error_prefix[], mp_net_error_404_name[], mp_net_error_401_name[], mp_net_error_401_second[], mp_net_error_401_third[];
extern const char mp_net_error_402_name[], mp_net_error_302_text[], mp_net_detail_prefix[], mp_net_long_error_prefix[], mp_net_short_error_prefix[];
extern void *func_0011D534(void *, s32, u32);
extern u32 func_00120884(const char *);
extern char *func_00120420(const char *, s32);
extern char *func_00120D28(char *, const char *, u32);
extern s32 func_00120B70(const char *, const char *, u32);
extern s32 func_001205B0(const char *, const char *);

/* net_status_decode: Decode the network control payload into details, selecting strings by
 * status kind. Translate the reply word into a status or an error code in the caller's
 * record. */
void net_status_decode(void *payload, NetStatusRecord *status, void *details) {
    char *text = payload;
    NetworkStatus_137BA0 *record = (NetworkStatus_137BA0 *)status;
    Reply_137BA0 *reply = details;
    Detail_137BA0 *extended = details;
    char *word;
    ErrorName_137BA0 *entry;

    func_0011D534(details, 0, sizeof(Detail_137BA0));
    if (func_00120884(text) == 0)
        return;
    /* The first space separates the reply category from its lookup key. */
    word = func_00120420(text, ' ');
    word = word ? word + 1 : 0;
    if (record->kind == 3) {
        func_00120D28(extended->message, text, 0x50);
        func_00120D28(extended->name, text + 0x50, 0x20);
        func_00120D28(extended->extra, text + 0x50, 0x20);
        func_00120D28(extended->description, text + 0x80, 0x80);
    } else if (record->kind == 4) {
        func_00120D28(reply->message, text + 0x80, 0x80);
    }
    if (func_00120B70(text, mp_net_error_prefix, 5) == 0) {
        if (func_001205B0(word, mp_net_error_404_name) == 0)
            record->code = -0x194;
        else if (func_001205B0(word, mp_net_error_401_name) == 0)
            record->code = -0x191;
        else if (func_001205B0(word, mp_net_error_401_second) == 0)
            record->code = -0x191;
        else if (func_001205B0(word, mp_net_error_401_third) == 0)
            record->code = -0x191;
        else if (func_001205B0(word, mp_net_error_402_name) == 0)
            record->code = -0x192;
        else
            record->code = -0x1F3;
        reply->status = REPLY_ERROR;
        return;
    }
    if (func_001205B0(text, mp_net_error_302_text) == 0) {
        record->code = -0x12E;
        return;
    }
    for (entry = mp_net_reply_names; entry->name != 0; entry++) {
        if (func_001205B0(word, entry->name) == 0) {
            if (func_00120B70(text, mp_net_detail_prefix, 5) == 0) {
                if (record->kind == 3)
                    extended->status = entry->value;
                else
                    reply->status = entry->value;
                reply->detail = entry->value;
                return;
            }
            if (func_00120B70(text, mp_net_long_error_prefix, 10) == 0 || func_00120B70(text, mp_net_short_error_prefix, 7) == 0)
                record->code = entry->code;
            return;
        }
    }
}
/* localdecomp:end net_status_decode */
TEXT_FILL(1);
