#include "common.h"
#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern SocketApi *D_001A1B6C;
extern const HeaderNames D_001B72D8;
extern u32 func_00120884(const char *);
extern char *func_001209C0(char *, const char *, u32);
extern char *func_00120D28(char *, const char *, u32);
extern char *func_00120EE8(const char *, const char *);
/* The existing library wrappers expose these EE pointers as s32. */
extern char *func_00121EB0(char *, const char *);
extern long func_001221D0(s32, s32, s32);
extern u32 func_00151FA8(const char *);
extern s32 func_001532E0(DmeTime *, u32 *);
/* 00153838 in 153838.c folds ASCII using only the character argument. */
extern s8 func_00153838(s8) __attribute__((const));
extern s32 func_00153860(s8);
/* 00158F30 forwards data, length and finalChunk to 00159208. */
extern s32 func_00158F30(XmlParser *parser, const char *data, u32 length, s32 finalChunk);
extern s32 func_00158F58(XmlParser *, s32 *);
extern const char D_001B7250[];
extern const char D_001B7308[];
extern const char D_001B7310[];
extern const char D_001B7318[];
extern const char D_001B7320[];
extern const char D_001B7358[];
extern const char D_001B7360[];
extern const char D_001B7368[];

/* localdecomp:start func_00153890 */
/* Split at the next delimiter, retaining empty fields and advancing the caller's cursor. */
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
/* Compare at most count characters with the same ASCII fold as the HTTP parser. */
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

/* localdecomp:start func_00153A40 */
/* Split the URL in place and extract a numeric IPv4 host, port and relative path. */
s32 func_00153A40(char *url, char *path, u32 *address, s32 *port) {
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
                token = func_00153890(&host, D_001B7250);
                if ((u32)((u8)*token - '0') >= 10) {
                    return 11;
                }
                *address = func_00151FA8(token);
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
/* localdecomp:end func_00153A40 */

/* localdecomp:start func_00153BA0 */
/* Read the HTTP status line, then dispatch the fields in the header name table. */
s32 func_00153BA0(char *text, HttpHeaders *headers) {
    HeaderNames fields;
    char *value = 0;
    char *line;
    char *key;
    s32 status = -1;
    u32 number;
    s32 i;

    fields = D_001B72D8;
    for (number = 0, line = func_00121EB0((char *)text, D_001B7308); line;
         line = func_00121EB0(0, D_001B7308), number++) {
        if (!number) {
            if (!func_00153938(line, D_001B7310, 7)) {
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
            func_00153890(&value, D_001B7250);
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
                key = func_00153890(&value, D_001B7318);
                if (!func_00153938(key, D_001B7320, 7)) {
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
/* localdecomp:end func_00153BA0 */

/* localdecomp:start func_00153EB8 */
/* Resolve the service description URL against the device base. */
s32 func_00153EB8(DeviceDescription *device, u32 service, char *url) {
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
    if (!func_00153938(description, D_001B7358, 4)) {
        func_00120D28(url, description, 2048);
    } else {
        func_00120D28(url, device->base, 2048);
        func_001209C0(url, description, 2048);
    }
    return 0;
}
/* localdecomp:end func_00153EB8 */

/* localdecomp:start func_00153F70 */
/* For a relative control path, fall back to the host in the description URL. */
s32 func_00153F70(DeviceDescription *device, u32 service, char *url) {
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
    if (!func_00153938(control, D_001B7358, 4)) {
        func_00120D28(url, control, 2048);
    } else if (!func_00153938(device->base, D_001B7358, 4)) {
        func_00120D28(url, device->base, 2048);
        func_001209C0(url, control, 2048);
    } else {
        func_00153EB8(device, service, url);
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
/* localdecomp:end func_00153F70 */

/* localdecomp:start func_001540C0 */
/* Feed successive HTTP body fragments to the XML parser. */
s32 func_001540C0(DmeRequest *session, s32 *done) {
    u32 received;
    u32 elapsed;
    char *data;
    s32 status;
    s32 progress;

    status = D_001A1B6C->receive(session->transfer->socket, session->transfer->buffer, 2048, &received);
    if (status) {
        progress = 1;
        *done = progress;
        if (status != 13) {
            return 9;
        }
    } else if (received) {
        session->transfer->buffer[received] = 0;
        if (!session->transfer->hasHeaders) {
            data = func_00120EE8(session->transfer->buffer, D_001B7360);
            if (!data) {
                data = func_00120EE8(session->transfer->buffer, D_001B7368);
            }
            if (!data) {
                return 11;
            }
            *data = 0;
            /* Both separator searches use the same four-byte advance. */
            data += 4;
            received -= (u16)(data - session->transfer->buffer);
            func_00120D28(session->transfer->headerText, session->transfer->buffer, 512);
            func_00153BA0(session->transfer->headerText, &session->transfer->response);
            if (session->transfer->response.status != 200) {
                return 11;
            }
            session->transfer->hasHeaders = 1;
        } else {
            data = session->transfer->buffer;
        }
        if (func_00158F30(session->transfer->parser, data, received, 0)) {
            return 4;
        }
        progress = session->transfer->received + received;
        session->transfer->received = progress;
        if (progress == session->transfer->response.contentLength && progress > 0) {
            *done = 1;
            return 0;
        }
        if (func_00158F58(session->transfer->parser, done)) {
            return 4;
        }
    } else {
        func_001532E0(&session->transfer->timer, &elapsed);
        if (elapsed > 30000) {
            return 6;
        }
    }
    return 0;
}
/* localdecomp:end func_001540C0 */
