#include "common.h"
#include "structs/mp_upnp.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct { const char *names[20]; } DeviceNames;

extern const char *D_001A2828;
extern const char *D_001A282C;
extern const char *D_001A2830;
extern const char *D_001A2834;
extern const char *D_001A2838;
extern const char *D_001A283C;
extern const char *D_001A2840;
extern const char *D_001A2844;
extern const char *D_001A2848;
extern const char *D_001A284C;
extern const char *D_001A2850;
extern const char *D_001A2854;
extern const char *D_001A2858;
extern const char *D_001A285C;
extern const char D_001B80D0[];
extern const char D_001B80D8[];
extern const DeviceNames D_001B81F8;
extern const char D_001B82A0[];
extern const char D_001B82A8[];
extern const char D_001B82B0[];
extern s32 func_00120B70(const char *, const char *, u32);
extern char *func_00120D28(char *, const char *, u32);

/* localdecomp:start func_001575F0 */
/* Populate the device description from the current XML text node. */
void func_001575F0(const char *text, u32 length, XmlParser *parser) {
    DeviceNames fields;
    DeviceDescription *device = parser->buffer;
    u32 i = 0;
    char *name;

    fields = D_001B81F8;
    if (parser->failed || !length || *text == ' ') {
        return;
    }
    name = func_001573C8(parser->stack, parser->used);
    for (; fields.names[i]; i++) {
        if (!func_00120B70(fields.names[i], name, 256)) {
            break;
        }
    }
    switch (i) {
    case 0:
        if (func_00120B70(D_001B80D8, parser->element, 256) || *text != '1') {
            parser->failed = 1;
        }
        break;
    case 1:
        if (func_00120B70(D_001B80D8, parser->element, 256) || *text != '0') {
            parser->failed = 1;
        }
        break;
    case 2:
        func_00120D28(device->base, text, length);
        device->base[length] = 0;
        break;
    case 3:
        if (!func_00120B70(D_001A2828, text, length)) {
            device->services |= 1U << 0;
        } else if (!func_00120B70(D_001A282C, text, length)) {
            device->services |= 1U << 1;
        } else if (!func_00120B70(D_001A2830, text, length)) {
            device->services |= 1U << 2;
            func_00120D28(parser->element, text, length);
            parser->element[length] = 0;
        } else if (!func_00120B70(D_001A2834, text, length)) {
            device->services |= 1U << 4;
        }
        break;
    case 4:
        if (!func_00120B70(D_001A2830, parser->element, 256)) {
            func_00120D28(device->friendlyName, text, length);
            device->friendlyName[length] = 0;
        }
        break;
    case 5:
        if (!func_00120B70(D_001A2830, parser->element, 256)) {
            func_00120D28(device->manufacturer, text, length);
            device->manufacturer[length] = 0;
        }
        break;
    case 6:
        if (!func_00120B70(D_001A2830, parser->element, 256)) {
            func_00120D28(device->manufacturerUrl, text, length);
            device->manufacturerUrl[length] = 0;
        }
        break;
    case 7:
        if (!func_00120B70(D_001A2830, parser->element, 256)) {
            func_00120D28(device->modelDescription, text, length);
            device->modelDescription[length] = 0;
        }
        break;
    case 8:
        if (!func_00120B70(D_001A2830, parser->element, 256)) {
            func_00120D28(device->modelName, text, length);
            device->modelName[length] = 0;
        }
        break;
    case 9:
        if (!func_00120B70(D_001A2830, parser->element, 256)) {
            func_00120D28(device->modelNumber, text, length);
            device->modelNumber[length] = 0;
        }
        break;
    case 10:
        if (!func_00120B70(D_001A2830, parser->element, 256)) {
            func_00120D28(device->modelUrl, text, length);
            device->modelUrl[length] = 0;
        }
        break;
    case 11:
        if (!func_00120B70(D_001A2830, parser->element, 256)) {
            func_00120D28(device->serialNumber, text, length);
            device->serialNumber[length] = 0;
        }
        break;
    case 12:
        if (!func_00120B70(D_001A2830, parser->element, 256)) {
            func_00120D28(device->udn, text, length);
            device->udn[length] = 0;
        }
        break;
    case 13:
        if (!func_00120B70(D_001A2830, parser->element, 256)) {
            func_00120D28(device->upc, text, length);
            device->upc[length] = 0;
        }
        break;
    case 14:
        if (!func_00120B70(D_001A283C, text, length)) {
            device->services |= 1U << 5;
        } else if (!func_00120B70(D_001A2840, text, length)) {
            device->services |= 1U << 6;
        } else if (!func_00120B70(D_001A2844, text, length)) {
            device->services |= 1U << 7;
        } else if (!func_00120B70(D_001A2848, text, length)) {
            device->services |= 1U << 8;
        } else if (!func_00120B70(D_001A284C, text, length)) {
            device->services |= 1U << 9;
        } else if (!func_00120B70(D_001A2850, text, length)) {
            device->services |= 1U << 10;
        } else if (!func_00120B70(D_001A2854, text, length)) {
            device->services |= UPNP_WAN_PPP;
            func_00120D28(parser->element, text, length);
            parser->element[length] = 0;
        } else if (!func_00120B70(D_001A2858, text, length)) {
            device->services |= UPNP_WAN_IP;
            func_00120D28(parser->element, text, length);
            parser->element[length] = 0;
        } else if (!func_00120B70(D_001A285C, text, length)) {
            device->services |= 1U << 13;
        }
        break;
    case 15:
        if (!func_00120B70(D_001A2854, parser->element, 256)) {
            func_00120D28(device->ppp.serviceId, text, length);
            device->ppp.serviceId[length] = 0;
        } else if (!func_00120B70(D_001A2858, parser->element, 256)) {
            func_00120D28(device->ip.serviceId, text, length);
            device->ip.serviceId[length] = 0;
        }
        break;
    case 16:
        if (!func_00120B70(D_001A2854, parser->element, 256)) {
            func_00120D28(device->ppp.control, text, length);
            device->ppp.control[length] = 0;
        } else if (!func_00120B70(D_001A2858, parser->element, 256)) {
            func_00120D28(device->ip.control, text, length);
            device->ip.control[length] = 0;
        }
        break;
    case 17:
        if (!func_00120B70(D_001A2854, parser->element, 256)) {
            func_00120D28(device->ppp.events, text, length);
            device->ppp.events[length] = 0;
        } else if (!func_00120B70(D_001A2858, parser->element, 256)) {
            func_00120D28(device->ip.events, text, length);
            device->ip.events[length] = 0;
        }
        break;
    case 18:
        if (!func_00120B70(D_001A2854, parser->element, 256)) {
            func_00120D28(device->ppp.description, text, length);
            device->ppp.description[length] = 0;
        } else if (!func_00120B70(D_001A2858, parser->element, 256)) {
            func_00120D28(device->ip.description, text, length);
            device->ip.description[length] = 0;
        }
        break;
    }
}
/* localdecomp:end func_001575F0 */

/* localdecomp:start func_00157E70 */
/* Track the service version and action elements. */
void func_00157E70(const char *name, const char **attrs, XmlParser *parser) {
    u32 i;

    if (parser->failed) {
        return;
    }
    if (!func_001572B0(parser->stack, &parser->used, name)) {
        parser->failed = 1;
    }
    if (!func_00120B70(D_001B82A0, name, 256)) {
        for (i = 0; attrs[i]; i++) {
            switch (i) {
            case 0:
                if (func_00120B70(D_001B80D0, attrs[0], 256)) {
                    parser->failed = 1;
                }
                break;
            case 1:
                if (func_00120B70(D_001A2838, attrs[1], 256)) {
                    parser->failed = 1;
                }
                break;
            }
        }
    } else if (!func_00120B70(D_001B80D8, name, 256) || !func_00120B70(D_001B82A8, name, 256)) {
        func_00120D28(parser->element, name, 256);
    } else if (!func_00120B70(D_001B82B0, name, 256)) {
        func_00120D28(parser->element, name, 256);
    }
}
/* localdecomp:end func_00157E70 */
