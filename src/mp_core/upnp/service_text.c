#include "structs/mp_dme_item.h"
#include "common.h"
#include "structs/mp_upnp.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct { const char *names[4]; } ServiceNames;
typedef struct { const char *names[26]; } ActionNames;

extern const char *upnp_envelope_namespace;
extern const char *upnp_encoding_value;
extern const char *upnp_query_namespace;
extern const char upnp_namespace_attribute[];
extern const char upnp_version_tag[];
extern const char upnp_action_tag[];
extern const ServiceNames upnp_service_field_names;
extern const ActionNames upnp_action_names;
extern const char upnp_envelope_name[];
extern const char upnp_encoding_attribute[];
extern const char upnp_query_response_name[];
extern s32 func_00120B70(const char *, const char *, u32);
extern void upnp_record_action(XmlParser *, const char *, u32);

/* localdecomp:start upnp_service_text */
/* upnp_service_text: Validate version fields and record action names from length bytes of text
 * under the current parser element. */
void upnp_service_text(const char *text, u32 length, XmlParser *parser) {
    ServiceNames fields;
    u32 i = 0;
    char *name;

    fields = upnp_service_field_names;
    if (parser->failed || !length || *text == ' ') {
        return;
    }
    name = upnp_top_tag(parser->stack, parser->used);
    for (; fields.names[i]; i++) {
        if (!func_00120B70(fields.names[i], name, 256)) {
            break;
        }
    }
    switch (i) {
    case 0:
        if (func_00120B70(upnp_version_tag, parser->element, 256) || *text != '1') {
            parser->failed = 1;
        }
        break;
    case 1:
        if (func_00120B70(upnp_version_tag, parser->element, 256) || *text != '0') {
            parser->failed = 1;
        }
        break;
    case 2:
        if (!func_00120B70(upnp_action_tag, parser->element, 256)) {
            upnp_record_action(parser, text, length);
            parser->element[0] = 0;
        }
        break;
    }
}
/* localdecomp:end upnp_service_text */

/* localdecomp:start upnp_record_action */
/* upnp_record_action: Match length bytes of text against 25 action names. Set the matching
 * capability bit in the parser result. */
void upnp_record_action(XmlParser *parser, const char *text, u32 length) {
    ActionNames actions;
    u32 *flags = 0;
    u32 i = 0;

    actions = upnp_action_names;
    if (parser->mode == 8) {
        flags = parser->buffer;
    } else if (parser->mode == 7) {
        flags = parser->buffer;
    }
    for (; actions.names[i]; i++) {
        if (!func_00120B70(actions.names[i], text, length)) {
            break;
        }
    }
    switch (i) {
    case 0:
        *flags |= 1U << 0;
        break;
    case 1:
        *flags |= 1U << 1;
        break;
    case 2:
        *flags |= 1U << 2;
        break;
    case 3:
        *flags |= 1U << 3;
        break;
    case 4:
        *flags |= 1U << 4;
        break;
    case 5:
        *flags |= 1U << 5;
        break;
    case 6:
        *flags |= 1U << 6;
        break;
    case 7:
        *flags |= 1U << 7;
        break;
    case 8:
        *flags |= 1U << 8;
        break;
    case 9:
        *flags |= 1U << 9;
        break;
    case 10:
        *flags |= 1U << 10;
        break;
    case 11:
        *flags |= 1U << 11;
        break;
    case 12:
        *flags |= 1U << 12;
        break;
    case 13:
        *flags |= 1U << 13;
        break;
    case 14:
        *flags |= 1U << 14;
        break;
    case 15:
        *flags |= 1U << 15;
        break;
    case 16:
        *flags |= 1U << 16;
        break;
    case 17:
        *flags |= 1U << 17;
        break;
    case 18:
        *flags |= 1U << 18;
        break;
    case 19:
        *flags |= 1U << 19;
        break;
    case 20:
        *flags |= 1U << 20;
        break;
    case 21:
        *flags |= 1U << 21;
        break;
    case 22:
        *flags |= 1U << 22;
        break;
    case 23:
        *flags |= 1U << 23;
        break;
    case 24:
        *flags |= 1U << 24;
        break;
    }
}
/* localdecomp:end upnp_record_action */

/* localdecomp:start upnp_query_begin */
/* upnp_query_begin: Push name into parser and check the SOAP envelope and variable response
 * namespaces in attrs. */
void upnp_query_begin(const char *name, const char **attrs, XmlParser *parser) {
    u32 i;
    const char *local;

    if (parser->failed) {
        return;
    }
    if (!upnp_push_tag(parser->stack, &parser->used, name)) {
        parser->failed = 1;
    }
    local = name;
    while (*local != ':') {
        local++;
    }
    local++;
    if (!func_00120B70(upnp_envelope_name, local, 256)) {
        for (i = 0; attrs[i]; i++) {
            switch (i) {
            case 0:
                if (func_00120B70(upnp_namespace_attribute, attrs[i], 5)) {
                    parser->failed = 1;
                }
                break;
            case 1:
                if (func_00120B70(upnp_envelope_namespace, attrs[1], 256)) {
                    parser->failed = 1;
                }
                break;
            case 2:
                local = attrs[2];
                while (*local != ':') {
                    local++;
                }
                local++;
                if (func_00120B70(upnp_encoding_attribute, local, 256)) {
                    parser->failed = 1;
                }
                break;
            case 3:
                if (func_00120B70(upnp_encoding_value, attrs[3], 256)) {
                    parser->failed = 1;
                }
                break;
            }
        }
    } else if (!func_00120B70(upnp_query_response_name, name, 256)) {
        s32 idx;

        for (idx = 0; attrs[idx]; idx++) {
            switch (idx) {
            case 1:
                if (func_00120B70(upnp_namespace_attribute, attrs[1], 5)) {
                    parser->failed = 1;
                }
                break;
            case 2:
                if (func_00120B70(upnp_query_namespace, attrs[2], 256)) {
                    parser->failed = 1;
                }
                break;
            }
        }
    }
}
/* localdecomp:end upnp_query_begin */

extern s32 upnp_pop_tag(char *, u32 *, const char *);

/* localdecomp:start upnp_query_end */
/* upnp_query_end: Close the query element named by name and flag parser failure if the stack
 * disagrees. */
void upnp_query_end(const char *name, XmlParser *parser) {
    if (!parser->failed) {
        if (!upnp_pop_tag(parser->stack, &parser->used, name)) {
            parser->failed = 1;
        }
    }
}
/* localdecomp:end upnp_query_end */

extern const char upnp_query_value_tag[];
extern s32 func_00120B70(const char *, const char *, u32);
extern char *func_00120D28(char *, const char *, u32);

/* localdecomp:start upnp_query_text */
/* upnp_query_text: Copy length bytes of nonblank text into the parser result for the variable
 * response value. */
void upnp_query_text(const char *text, u32 length, XmlParser *parser) {
    void *result = parser->buffer;

    if (parser->failed != 0) {
        return;
    }
    if (length == 0) {
        return;
    }
    if (*text == ' ') {
        return;
    }
    if (func_00120B70(upnp_top_tag(parser->stack, parser->used), upnp_query_value_tag, 0x100) == 0) {
        func_00120D28(result, text, length);
    }
}
/* localdecomp:end upnp_query_text */

extern const char *upnp_envelope_namespace;
extern const char *upnp_encoding_value;
extern const char *upnp_action_namespace_prefix;
extern const char upnp_namespace_attribute[];
extern const char upnp_envelope_name[];
extern const char upnp_encoding_attribute[];
extern const char upnp_response_marker[];
extern u32 func_00120884(const char *);
extern s32 func_00120B70(const char *, const char *, u32);
extern char *func_00120D28(char *, const char *, u32);
extern char *func_00120EE8(const char *, const char *);

/* localdecomp:start upnp_action_begin */
/* upnp_action_begin: Check envelope and service attributes in attrs and track the response name
 * on the parser stack. */
void upnp_action_begin(const char *name, const char **attrs, XmlParser *parser) {
    u32 i;
    const char *local;

    if (parser->failed) {
        return;
    }
    if (!upnp_push_tag(parser->stack, &parser->used, name)) {
        parser->failed = 1;
    }
    local = name;
    while (*local != ':') {
        local++;
    }
    local++;
    if (!func_00120B70(upnp_envelope_name, local, 256)) {
        for (i = 0; attrs[i]; i++) {
            switch (i) {
            case 0:
                if (func_00120B70(upnp_namespace_attribute, attrs[i], 5)) {
                    parser->failed = 1;
                }
                break;
            case 1:
                if (func_00120B70(upnp_envelope_namespace, attrs[1], 256)) {
                    parser->failed = 1;
                }
                break;
            case 2:
                local = attrs[2];
                while (*local != ':') {
                    local++;
                }
                local++;
                if (func_00120B70(upnp_encoding_attribute, local, 256)) {
                    parser->failed = 1;
                }
                break;
            case 3:
                if (func_00120B70(upnp_encoding_value, attrs[3], 256)) {
                    parser->failed = 1;
                }
                break;
            }
        }
    } else if (func_00120EE8(upnp_response_marker, name)) {
        s32 idx;

        func_00120D28(parser->element, name, 256);
        for (idx = 0; attrs[idx]; idx++) {
            switch (idx) {
            case 1:
                if (func_00120B70(upnp_namespace_attribute, attrs[1], 5)) {
                    parser->failed = 1;
                }
                break;
            case 2:
                if (func_00120B70(upnp_action_namespace_prefix, attrs[2], func_00120884(upnp_action_namespace_prefix))) {
                    parser->failed = 1;
                }
                break;
            }
        }
    }
}
/* localdecomp:end upnp_action_begin */

extern const char upnp_response_marker[];
extern s32 upnp_pop_tag(char *, u32 *, const char *);
extern char *func_00120EE8(const char *, const char *);

/* localdecomp:start upnp_action_end */
/* upnp_action_end: Pop name and mark the end of the parser's active action response. Flag
 * mismatched tags. */
void upnp_action_end(const char *name, XmlParser *parser) {
    if (parser->failed != 0) {
        return;
    }
    if (upnp_pop_tag(parser->stack, &parser->used, name) == 0) {
        parser->failed = 1;
    }
    if (func_00120EE8(upnp_response_marker, name) != 0) {
        parser->element[0] = 10;
    }
}
/* localdecomp:end upnp_action_end */
