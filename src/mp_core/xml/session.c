#include "common.h"
#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 xml_destroy_session(XmlSession *);
extern s32 xml_feed(XmlSession *, const char *, u32, s32);
extern u32 xml_is_complete(XmlSession *);
/* --- end of declarations from other files --- */

extern const char xml_diagnostic_format[];
extern const char xml_diagnostic_source[];
extern const char xml_missing_output_message[];
extern const char xml_encoding_error[];
extern const char xml_capacity_error[];
extern const char xml_missing_context_message[];
extern const char xml_allocation_error[];
extern const char xml_budget_diagnostic_guard[];
extern const char xml_budget_error[];
extern s32 func_0011E718(const char *, ...);
extern s32 dme_heap_alloc(void *, unsigned long);
extern s32 dme_heap_calloc(void *, unsigned long);
extern s32 dme_heap_free(void *);

/* localdecomp:start xml_create_session */
/* xml_create_session: Create a session in out for encoding zero and check that capacity bytes
 * can be allocated. Return zero or a parameter, encoding or allocation error. */
s32 xml_create_session(XmlSession **out, s32 encoding, u32 capacity) {
    XmlSession *session = 0;
    void *probe = 0;
    s32 status;

    if (!out) {
        func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 244, xml_missing_output_message);
        return 3;
    }
    *out = 0;
    if (encoding) {
        func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 246, xml_encoding_error);
        return 6;
    }
    if (!capacity) {
        func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 247, xml_capacity_error);
        return 3;
    }
    status = dme_heap_calloc(&session, sizeof(XmlSession));
    if (!session) {
        func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 251, xml_missing_context_message);
        return 2;
    }
    if (status) {
        func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 252, xml_allocation_error);
        return 2;
    }
    session->state = 24;
    session->capacity = capacity;
    status = dme_heap_alloc(&probe, session->capacity);
    if (!session || status) {
        /* The failure path tests the address of the diagnostic string. */
        if (xml_budget_diagnostic_guard) {
            func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 260, xml_budget_error);
        }
        dme_heap_free(&session);
        return 2;
    }
    dme_heap_free(&probe);
    *out = session;
    return 0;
}
/* localdecomp:end xml_create_session */

extern const char xml_diagnostic_format[];
extern const char xml_diagnostic_source[];
extern const char xml_missing_session_message[];
extern const char xml_operation_error[];
extern s32 func_0011E718(const char *, ...);
extern s32 dme_heap_free(void *);
extern s32 xml_destroy_tree(void *);

extern const char xml_diagnostic_format[];
extern const char xml_diagnostic_source[];
extern const char xml_missing_session_message[];
extern s32 func_0011E718(const char *, ...);
extern s32 xml_parse_chunk(void *, const char *, u32);
extern s32 xml_visit_tree(void *);

/* localdecomp:start xml_destroy_session */
/* xml_destroy_session: Free the parsed tree and release session. Return zero or 3 for null. */
s32 xml_destroy_session(XmlSession *session) {
    if (session == 0) {
        func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 278, xml_missing_session_message);
        return 3;
    }
    if (xml_destroy_tree(session) != 0) {
        func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 282, xml_operation_error);
    }
    dme_heap_free(&session);
    return 0;
}
/* localdecomp:end xml_destroy_session */

/* localdecomp:start xml_feed */
/* xml_feed: Process length bytes of data on session. If finalChunk is set, traverse the tree
 * and return that status. Otherwise return the parsing status. */
s32 xml_feed(XmlSession *session, const char *data, u32 length, s32 finalChunk) {
    s32 status = 0;

    if (session == 0) {
        func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 300, xml_missing_session_message);
        return 3;
    }
    if (data != 0 && length != 0) {
        status = xml_parse_chunk(session, data, length);
    }
    if (finalChunk != 0) {
        status = xml_visit_tree(session);
    }
    return status;
}
/* localdecomp:end xml_feed */

extern const char xml_diagnostic_format[];
extern const char xml_diagnostic_source[];
extern const char xml_missing_session_message[];
extern s32 func_0011E718(const char *format, ...);

/* localdecomp:start xml_set_user */
/* xml_set_user: Save user context for session callbacks. Return zero or 3 for null. */
s32 xml_set_user(XmlSession *session, s32 user) {
    if (!session) {
        func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 328, xml_missing_session_message);
        return 3;
    }
    session->field8c18 = user;
    return 0;
}
/* localdecomp:end xml_set_user */

/* localdecomp:start xml_set_element_enter */
/* xml_set_element_enter: Install the session callback for entering an XML element. Return zero
 * or 3 for null. */
s32 xml_set_element_enter(XmlSession *session, s32 callback) {
    if (!session) {
        func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 343, xml_missing_session_message);
        return 3;
    }
    session->field8c24 = callback;
    return 0;
}
/* localdecomp:end xml_set_element_enter */

/* localdecomp:start xml_set_element_leave */
/* xml_set_element_leave: Install the session callback for leaving an XML element. Return zero
 * or 3 for null. */
s32 xml_set_element_leave(XmlSession *session, s32 callback) {
    if (!session) {
        func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 358, xml_missing_session_message);
        return 3;
    }
    session->field8c28 = callback;
    return 0;
}
/* localdecomp:end xml_set_element_leave */

/* localdecomp:start xml_set_text_callbacks */
typedef struct { u8 pad0[0x8C1C]; void *onStart; u8 pad1[0xC]; void *onEnd; } XmlTextCallbacks;
extern const char xml_diagnostic_format[], xml_diagnostic_source[], xml_missing_session_message[];
extern s32 func_0011E718(const char *format, ...);

/* xml_set_text_callbacks: Install onStart and onEnd on session. The UPnP parser uses the second
 * slot for text. Return zero or 3 for null. */
s32 xml_set_text_callbacks(XmlTextCallbacks *session, void *onStart, void *onEnd)
{
    /* FAKEMATCH: register pins: retail copies session to $v1 and onEnd to $v0 at entry and sets
       the return value only after the stores; every plain form keeps session in $a0 or hoists
       the 0 into $v0 (10 to 25 diffs). */
    register XmlTextCallbacks *callbacks __asm__("$3") = session;
    /* FAKEMATCH: see above. */
    register void *endCallback __asm__("$2") = onEnd;

    if (!session) {
        func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 374, xml_missing_session_message);
        return 3;
    }
    callbacks->onStart = onStart;
    callbacks->onEnd = endCallback;
    return 0;
}
/* localdecomp:end xml_set_text_callbacks */

extern const char xml_diagnostic_format[];
extern const char xml_diagnostic_source[];
extern const char xml_missing_session_message[];
extern s32 func_0011E718(const char *format, ...);

/* localdecomp:start xml_is_complete */
/* xml_is_complete: Return whether session reached terminal state 26. Log and return zero for
 * null. */
u32 xml_is_complete(XmlSession *session) {
    if (!session) {
        func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 389, xml_missing_session_message);
        return 0;
    }
    return session->state == 26;
}
/* localdecomp:end xml_is_complete */
