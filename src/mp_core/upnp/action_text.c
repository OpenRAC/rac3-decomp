#include "structs/mp_dme_item.h"
#include "common.h"
#include "structs/mp_upnp.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 upnp_parser_feed(XmlParser *parser, const char *data, u32 length, s32 finalChunk);
extern s32 upnp_parser_done(XmlParser *, s32 *);
extern s32 upnp_parser_create(XmlParser **, s32, u32);
extern s32 upnp_parser_result(XmlParser *, void *);
extern s32 upnp_parser_destroy(XmlParser *);
/* --- end of declarations from other files --- */

extern const char upnp_response_marker[];
extern char *func_00120D28(char *, const char *, u32);
extern char *func_00120EE8(const char *, const char *);
extern s32 dme_heap_calloc(void *, unsigned long);
extern void upnp_device_begin(const char *, const char **, XmlParser *);
extern void upnp_device_end(const char *, XmlParser *);
extern void upnp_device_text(const char *, u32, XmlParser *);
extern void upnp_service_begin(const char *, const char **, XmlParser *);
extern void upnp_service_end(const char *, XmlParser *);
extern void upnp_service_text(const char *, u32, XmlParser *);
extern void upnp_query_begin(const char *, const char **, XmlParser *);
extern void upnp_query_end(const char *, XmlParser *);
extern void upnp_query_text(const char *, u32, XmlParser *);
extern void upnp_action_begin(const char *, const char **, XmlParser *);
extern void upnp_action_end(const char *, XmlParser *);

/* localdecomp:start upnp_action_text */
/* upnp_action_text: Append the open element name and length bytes of text to the parser's SOAP
 * field list. */
void upnp_action_text(const char *text, u32 length, XmlParser *parser) {
    SoapFields *fields = parser->buffer;
    char *name;

    if (parser->failed || !length || *text == ' ') {
        return;
    }
    name = upnp_top_tag(parser->stack, parser->used);
    if (func_00120EE8(upnp_response_marker, parser->element)) {
        func_00120D28(fields->names[fields->count], name, 256);
        func_00120D28(fields->values[fields->count], text, length);
        fields->values[fields->count][length] = 0;
        fields->count++;
    }
}
/* localdecomp:end upnp_action_text */

/* localdecomp:start upnp_parser_create */
/* upnp_parser_create: Create an XML parser with a budget of capacity bytes. Choose the output
 * and callbacks by mode. All modes share failure cleanup. Return zero with the parser in out or
 * an argument, mode or allocation error. */
s32 upnp_parser_create(XmlParser **out, s32 mode, u32 capacity) {
    XmlParser *parser = 0;
    s32 status = 0;
    s32 result;

    if (!out) {
        return 5;
    }
    do {
        if (dme_heap_calloc(&parser, sizeof(XmlParser))) {
            status = 3;
            break;
        }
        result = xml_create_session(&parser->session, 0, capacity);
        if (!parser->session || result) {
            status = 3;
            break;
        }
        parser->mode = mode;
        xml_set_user(parser->session, (s32)parser);
        switch (mode) {
        case 0:
            if (dme_heap_calloc(&parser->buffer, sizeof(DeviceDescription))) {
                status = 3;
                break;
            }
            xml_set_element_enter(parser->session, (s32)upnp_device_begin);
            xml_set_element_leave(parser->session, (s32)upnp_device_end);
            xml_set_text_callbacks(parser->session, 0, upnp_device_text);
            break;
        case 8:
            if (dme_heap_calloc(&parser->buffer, sizeof(u32))) {
                status = 3;
                break;
            }
            xml_set_element_enter(parser->session, (s32)upnp_service_begin);
            xml_set_element_leave(parser->session, (s32)upnp_service_end);
            xml_set_text_callbacks(parser->session, 0, upnp_service_text);
            break;
        case 7:
            if (dme_heap_calloc(&parser->buffer, sizeof(u32))) {
                status = 3;
                break;
            }
            xml_set_element_enter(parser->session, (s32)upnp_service_begin);
            xml_set_element_leave(parser->session, (s32)upnp_service_end);
            xml_set_text_callbacks(parser->session, 0, upnp_service_text);
            break;
        /* Mode 10 extracts one variable. Mode 11 collects named SOAP values. */
        case 10:
            if (dme_heap_calloc(&parser->buffer, 256)) {
                status = 3;
                break;
            }
            xml_set_element_enter(parser->session, (s32)upnp_query_begin);
            xml_set_element_leave(parser->session, (s32)upnp_query_end);
            xml_set_text_callbacks(parser->session, 0, upnp_query_text);
            break;
        case 11:
            if (dme_heap_calloc(&parser->buffer, sizeof(SoapFields))) {
                status = 3;
                break;
            }
            xml_set_element_enter(parser->session, (s32)upnp_action_begin);
            xml_set_element_leave(parser->session, (s32)upnp_action_end);
            xml_set_text_callbacks(parser->session, 0, upnp_action_text);
            break;
        default:
            status = 6;
            break;
        }
        if (!status) {
            *out = parser;
            return 0;
        }
    } while (0);
    upnp_parser_destroy(parser);
    return status;
}
/* localdecomp:end upnp_parser_create */

extern s32 xml_destroy_session(XmlSession *);
extern s32 dme_heap_free(void *);

/* localdecomp:start upnp_parser_destroy */
/* upnp_parser_destroy: Release the result buffer, XML session and parser at handle. Return zero
 * or 5 for null. */
s32 upnp_parser_destroy(XmlParser *handle) {
    XmlParser *parser = 0;

    if (!handle) {
        return 5;
    }
    parser = handle;
    if (parser->buffer) {
        dme_heap_free(&parser->buffer);
    }
    if (parser->session) {
        xml_destroy_session(parser->session);
    }
    dme_heap_free(&parser);
    return 0;
}
/* localdecomp:end upnp_parser_destroy */

extern s32 xml_feed(XmlSession *, const char *, u32, s32);

/* localdecomp:start upnp_parser_feed */
/* upnp_parser_feed: Send length bytes of data to parser and walk the tree on finalChunk. Return
 * zero on success, 1 on parse failure or 5 for null. */
s32 upnp_parser_feed(XmlParser *parser, const char *data, u32 length, s32 finalChunk) {
    if (!parser) {
        return 5;
    }
    return xml_feed(parser->session, data, length, finalChunk) != 0;
}
/* localdecomp:end upnp_parser_feed */

extern u32 xml_is_complete(XmlSession *);

/* localdecomp:start upnp_parser_done */
/* upnp_parser_done: Store the completion flag of context in out. Return zero or 5 for null. */
s32 upnp_parser_done(XmlParser *context, s32 *out) {
    if (!context) {
        return 5;
    }
    if (!out) {
        return 5;
    }
    *out = xml_is_complete(context->session);
    return 0;
}
/* localdecomp:end upnp_parser_done */
TEXT_PADDING(2);

/* localdecomp:start upnp_parser_result */
/* upnp_parser_result: Expose the result buffer owned by record through out. Return zero or 5
 * for no parser. */
s32 upnp_parser_result(XmlParser *record, void *out) {
    if (!record) {
        return 5;
    }
    *(void **)out = record->buffer;
    return 0;
}
/* localdecomp:end upnp_parser_result */
TEXT_FILL(1);
