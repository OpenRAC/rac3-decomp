#include "common.h"
#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00153838 */
/* tolower: Return the lowercase ASCII equivalent of ch or the original byte outside A through
 * Z. */
s8 func_00153838(s8 ch) {
    if (ch >= 'A' && ch <= 'Z') {
        ch += 'a' - 'A';
    }
    return ch;
}
/* localdecomp:end func_00153838 */

/* localdecomp:start func_00153860 */
/* isspace: Return 1 for a space or an ASCII control from tab through carriage return and zero
 * otherwise. */
s32 func_00153860(s8 ch) {
    s32 space = 0;

    if (ch == ' ' || (ch >= '\t' && ch <= '\r')) {
        space = 1;
    }
    return space;
}
/* localdecomp:end func_00153860 */

extern SocketApi *dme_socket_api;
extern const HeaderNames upnp_header_names;
extern u32 func_00120884(const char *);
extern char *func_001209C0(char *, const char *, u32);
extern char *func_00120D28(char *, const char *, u32);
extern char *func_00120EE8(const char *, const char *);
/* The existing library wrappers expose these EE pointers as s32. */
extern char *func_00121EB0(char *, const char *);
extern long func_001221D0(s32, s32, s32);
extern u32 dme_pack_ipv4(const char *);
extern s32 dme_timer_elapsed(DmeTime *, u32 *);
/* 00153838 in 153838.c folds ASCII using only the character argument. */
extern s8 func_00153838(s8) __attribute__((const));
extern s32 func_00153860(s8);
/* 00158F30 forwards data, length and finalChunk to 00159208. */
extern s32 upnp_parser_feed(XmlParser *parser, const char *data, u32 length, s32 finalChunk);
extern s32 upnp_parser_done(XmlParser *, s32 *);
extern const char upnp_colon_separator[];
extern const char upnp_header_delimiters[];
extern const char upnp_http_prefix[];
extern const char upnp_cache_separator[];
extern const char upnp_max_age_key[];
extern const char upnp_http_scheme[];
extern const char upnp_header_end[];
extern const char upnp_alternate_header_end[];

/* localdecomp:start func_00153890 */
/* strsep: Split text in place at the next character in delimiters. Advance the cursor and
 * return the token, including empty tokens, or null at the end. */
char *func_00153890(char **text, const char *delimiters) {
    char *start = *text;
    const char *sep;

    if (!start) {
        return 0;
    }
    if (!delimiters) {
        return start;
    }
    while (**text) {
        for (sep = delimiters; *sep; sep++) {
            if (**text == *sep) {
                **text = 0;
                (*text)++;
                return start;
            }
        }
        (*text)++;
    }
    *text = 0;
    return start;
}
/* localdecomp:end func_00153890 */

/* localdecomp:start func_00153938 */
/* strncasecmp: Compare up to count bytes of left and right using the HTTP parser's ASCII case
 * fold. Return zero or the difference at the first mismatch. */
s32 func_00153938(const char *left, const char *right, u32 count) {
    if (!count) {
        return 0;
    }
    while (count-- && func_00153838(*left) == func_00153838(*right)) {
        if (!count || !*left || !*right) {
            return 0;
        }
        left++;
        right++;
    }
    return func_00153838(*left) - func_00153838(*right);
}
/* localdecomp:end func_00153938 */

/* localdecomp:start upnp_split_url */
/* upnp_split_url: Split url in place at the third slash. Copy path and parse the numeric IPv4
 * host into address and port, defaulting to port 80. Return zero, 2 for missing inputs or 11
 * for a nonnumeric host. */
s32 upnp_split_url(char *url, char *path, u32 *address, s32 *port) {
    char *host = 0;
    char *token;
    s32 slashes = 0;
    u32 i = 0;

    if (!url) {
        return 2;
    }
    if (!path) {
        return 2;
    }
    for (; i < func_00120884(url); i++) {
        if (url[i] == '/') {
            slashes++;
            if (slashes == 2) {
                host = url + i + 1;
            } else if (slashes == 3) {
                func_00120D28(path, url + i + 1, 512);
                url[i] = 0;
                token = func_00153890(&host, upnp_colon_separator);
                if ((u32)((u8)*token - '0') >= 10) {
                    return 11;
                }
                *address = dme_pack_ipv4(token);
                if (host) {
                    *port = func_001221D0((s32)host, 0, 10);
                } else {
                    *port = 80;
                }
            }
        }
    }
    return 0;
}
/* localdecomp:end upnp_split_url */

/* localdecomp:start upnp_parse_headers */
/* upnp_parse_headers: Split text in place. Read the HTTP status line and fill headers from the
 * recognized HTTP or discovery fields. Return the HTTP status or -1 for an unrecognized
 * response. */
s32 upnp_parse_headers(char *text, HttpHeaders *headers) {
    HeaderNames fields;
    char *value = 0;
    char *line;
    char *key;
    s32 status = -1;
    u32 number;
    s32 i;

    fields = upnp_header_names;
    for (number = 0, line = func_00121EB0((char *)text, upnp_header_delimiters); line;
         line = func_00121EB0(0, upnp_header_delimiters), number++) {
        if (!number) {
            if (!func_00153938(line, upnp_http_prefix, 7)) {
                value = line + 9;
                status = (s16)func_001221D0((s32)value, 0, 10);
                headers->status = status;
                if (status != 200) {
                    return status;
                }
            } else {
                return status;
            }
        } else {
            value = line;
            func_00153890(&value, upnp_colon_separator);
            while (func_00153860(*(key = value))) {
                value = key + 1;
            }
            i = func_00120884(line);
            while (i-- > 0) {
                if (func_00153860(line[i])) {
                    line[i] = 0;
                } else {
                    break;
                }
            }
            for (i = 0; fields.names[i]; i++) {
                if (!func_00153938(fields.names[i], line, func_00120884(fields.names[i]))) {
                    break;
                }
            }
            switch (i) {
            case 0:
                key = func_00153890(&value, upnp_cache_separator);
                if (!func_00153938(key, upnp_max_age_key, 7)) {
                    headers->maxAge = func_001221D0((s32)value, 0, 10);
                }
                break;
            case 1:
                func_00120D28(headers->usn, value, 512);
                break;
            case 2:
                func_00120D28(headers->location, value, 512);
                break;
            case 3:
                func_00120D28(headers->server, value, 512);
                break;
            case 4:
                func_00120D28(headers->target, value, 512);
                break;
            case 5:
                func_00120D28(headers->ext, value, 512);
                break;
            case 6:
                func_00120D28(headers->date, value, 512);
                break;
            case 7:
                headers->contentLength = func_001221D0((s32)value, 0, 10);
                break;
            case 8:
                func_00120D28(headers->contentLanguage, value, 512);
                break;
            case 9:
                func_00120D28(headers->contentType, value, 512);
                break;
            }
        }
    }
    return status;
}
/* localdecomp:end upnp_parse_headers */

/* localdecomp:start upnp_description_url */
/* upnp_description_url: Build the WAN service description URL from device, resolving a relative
 * path against the base. Write the result to url. Return zero or 2 for invalid input. */
s32 upnp_description_url(DeviceDescription *device, u32 service, char *url) {
    char *description;

    if (!device) {
        return 2;
    }
    if (!url) {
        return 2;
    }
    if (service == UPNP_WAN_IP) {
        description = device->ip.description;
    } else if (service == UPNP_WAN_PPP) {
        description = device->ppp.description;
    } else {
        return 2;
    }
    if (!func_00153938(description, upnp_http_scheme, 4)) {
        func_00120D28(url, description, 2048);
    } else {
        func_00120D28(url, device->base, 2048);
        func_001209C0(url, description, 2048);
    }
    return 0;
}
/* localdecomp:end upnp_description_url */

/* localdecomp:start upnp_control_url */
/* upnp_control_url: Write the WAN service control URL to url. Resolve a relative path against
 * the device base or the description host. Return zero or 2 for an unknown service. */
s32 upnp_control_url(DeviceDescription *device, u32 service, char *url) {
    char *control;
    u32 i;
    s32 slashes;

    if (service == UPNP_WAN_IP) {
        control = device->ip.control;
    } else if (service == UPNP_WAN_PPP) {
        control = device->ppp.control;
    } else {
        return 2;
    }
    if (!func_00153938(control, upnp_http_scheme, 4)) {
        func_00120D28(url, control, 2048);
    } else if (!func_00153938(device->base, upnp_http_scheme, 4)) {
        func_00120D28(url, device->base, 2048);
        func_001209C0(url, control, 2048);
    } else {
        upnp_description_url(device, service, url);
        slashes = 0;
        for (i = 0; i < func_00120884(url); i++) {
            if (url[i] == '/' && ++slashes == 3) {
                func_00120D28(url + i, control, 2048 - i);
                break;
            }
        }
    }
    return 0;
}
/* localdecomp:end upnp_control_url */

/* localdecomp:start upnp_receive_http */
/* upnp_receive_http: Feed one session response chunk to the XML parser. Set done on completion.
 * Return zero or a socket, timeout, header or parser error. */
s32 upnp_receive_http(DmeRequest *session, s32 *done) {
    u32 received;
    u32 elapsed;
    char *data;
    s32 status;
    s32 progress;

    status = dme_socket_api->receive(session->transfer->socket, session->transfer->buffer, 2048, &received);
    if (status) {
        progress = 1;
        *done = progress;
        if (status != 13) {
            return 9;
        }
    } else if (received) {
        session->transfer->buffer[received] = 0;
        if (!session->transfer->hasHeaders) {
            data = func_00120EE8(session->transfer->buffer, upnp_header_end);
            if (!data) {
                data = func_00120EE8(session->transfer->buffer, upnp_alternate_header_end);
            }
            if (!data) {
                return 11;
            }
            *data = 0;
            /* Both separator searches use the same four-byte advance. */
            data += 4;
            received -= (u16)(data - session->transfer->buffer);
            func_00120D28(session->transfer->headerText, session->transfer->buffer, 512);
            upnp_parse_headers(session->transfer->headerText, &session->transfer->response);
            if (session->transfer->response.status != 200) {
                return 11;
            }
            session->transfer->hasHeaders = 1;
        } else {
            data = session->transfer->buffer;
        }
        if (upnp_parser_feed(session->transfer->parser, data, received, 0)) {
            return 4;
        }
        progress = session->transfer->received + received;
        session->transfer->received = progress;
        if (progress == session->transfer->response.contentLength && progress > 0) {
            *done = 1;
            return 0;
        }
        if (upnp_parser_done(session->transfer->parser, done)) {
            return 4;
        }
    } else {
        dme_timer_elapsed(&session->transfer->timer, &elapsed);
        /* An idle response times out after 30 seconds. */
        if (elapsed > 30000) {
            return 6;
        }
    }
    return 0;
}
/* localdecomp:end upnp_receive_http */
