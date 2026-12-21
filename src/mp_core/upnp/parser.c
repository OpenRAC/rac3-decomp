#include "structs/mp_dme_item.h"
#include "common.h"
#include "structs/mp_upnp.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start net_set_xml_budget */
/* net_set_xml_budget: Set the XML memory budget in bytes on record. Return zero or 2 for null. */
s32 net_set_xml_budget(DmeRequest *record, u32 bytes) {
    if (!record) {
        return 2;
    }
    record->context = bytes;
    return 0;
}
/* localdecomp:end net_set_xml_budget */

extern u32 func_00120884(const char *);
extern char *func_00120D28(char *, const char *, u32);

/* localdecomp:start upnp_push_tag */
/* upnp_push_tag: Append name and its terminator to the 256-byte tag stack and advance offset.
 * Return 1 if it fits or zero otherwise. */
s32 upnp_push_tag(char *stack, u32 *offset, const char *name) {
    u32 len;

    len = func_00120884(name) + 1;
    if (*offset + len < 0x100) {
        func_00120D28(stack + *offset, name, len);
        *offset += len;
        return 1;
    }
    return 0;
}
/* localdecomp:end upnp_push_tag */

extern u32 func_00120884(const char *);
extern s32 func_00120B70(const char *, const char *, u32);

/* localdecomp:start upnp_pop_tag */
/* upnp_pop_tag: Remove the last string from stack when it matches name over the supplied name's
 * length. Update length and return 1 on success or zero on mismatch. */
s32 upnp_pop_tag(char *stack, u32 *length, const char *name) {
    const char *tail = upnp_top_tag(stack, *length);
    u32 size = func_00120884(name);
    u32 newLength;

    if (func_00120B70(name, tail, size) == 0) {
        newLength = *length - size - 1;
        *length = newLength;
        stack[newLength] = 0;
        return 1;
    }
    return 0;
}
/* localdecomp:end upnp_pop_tag */

/* localdecomp:start upnp_top_tag */
/* upnp_top_tag: Return the last string in used bytes of stack by scanning back to a terminator.
 * Return null for no stack. */
char *upnp_top_tag(char *stack, u32 used) {
    if (stack == 0) {
        return 0;
    }
    if (used != 0) {
        used--;
    }
    while (used != 0 && stack[used - 1] != 0) {
        used--;
    }
    return stack + used;
}
/* localdecomp:end upnp_top_tag */

extern const char *upnp_device_namespace;
extern const char upnp_device_root_tag[];
extern const char upnp_namespace_attribute[];
extern const char upnp_version_tag[];
extern s32 func_00120B70(const char *, const char *, u32);
extern char *func_00120D28(char *, const char *, u32);

/* localdecomp:start upnp_device_begin */
/* upnp_device_begin: Push name on the parser stack and check the root namespace in attrs. Track
 * the version element. */
void upnp_device_begin(const char *name, const char **attrs, XmlParser *parser) {
    u32 i;

    if (parser->failed) {
        return;
    }
    if (!upnp_push_tag(parser->stack, &parser->used, name)) {
        parser->failed = 1;
    }
    if (!func_00120B70(upnp_device_root_tag, name, 256)) {
        for (i = 0; attrs[i]; i++) {
            switch (i) {
            case 0:
                if (func_00120B70(upnp_namespace_attribute, attrs[0], 256)) {
                    parser->failed = 1;
                }
                break;
            case 1:
                if (func_00120B70(upnp_device_namespace, attrs[1], 256)) {
                    parser->failed = 1;
                }
                break;
            }
        }
    } else if (!func_00120B70(upnp_version_tag, name, 256)) {
        func_00120D28(parser->element, name, 256);
    }
}
/* localdecomp:end upnp_device_begin */

extern const char upnp_device_context_end[];
extern s32 upnp_pop_tag(char *, u32 *, const char *);
extern s32 func_00120B70(const char *, const char *, u32);

/* localdecomp:start upnp_device_end */
/* upnp_device_end: Pop name from the parser stack. Mark mismatches and clear the active element
 * at the end of a service. */
void upnp_device_end(const char *name, XmlParser *parser) {
    if (parser->failed == 0) {
        if (upnp_pop_tag(parser->stack, &parser->used, name) == 0) {
            parser->failed = 1;
        }
        if (func_00120B70(upnp_device_context_end, name, 0x100) == 0) {
            parser->element[0] = 0;
        }
    }
}
/* localdecomp:end upnp_device_end */

typedef struct { const char *names[20]; } DeviceNames;

extern const char *upnp_device_type_bit_0;
extern const char *upnp_device_type_bit_1;
extern const char *upnp_product_device_type;
extern const char *upnp_device_type_bit_4;
extern const char *upnp_service_namespace;
extern const char *upnp_layer3_forwarding_type;
extern const char *upnp_wan_common_type;
extern const char *upnp_service_type_bit_7;
extern const char *upnp_service_type_bit_8;
extern const char *upnp_service_type_bit_9;
extern const char *upnp_service_type_bit_10;
extern const char *upnp_ppp_service_type;
extern const char *upnp_ip_service_type;
extern const char *upnp_service_type_bit_13;
extern const char upnp_namespace_attribute[];
extern const char upnp_version_tag[];
extern const DeviceNames upnp_device_field_names;
extern const char upnp_service_root_tag[];
extern const char upnp_action_tag[];
extern const char D_001B82B0[];
extern s32 func_00120B70(const char *, const char *, u32);
extern char *func_00120D28(char *, const char *, u32);

/* localdecomp:start upnp_device_text */
/* upnp_device_text: Apply length bytes of text to the parser's current device element. Check
 * version 1.0 and collect device details, service flags and URLs. */
void upnp_device_text(const char *text, u32 length, XmlParser *parser) {
    DeviceNames fields;
    DeviceDescription *device = parser->buffer;
    u32 i = 0;
    char *name;

    fields = upnp_device_field_names;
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
        func_00120D28(device->base, text, length);
        device->base[length] = 0;
        break;
    case 3:
        if (!func_00120B70(upnp_device_type_bit_0, text, length)) {
            device->services |= 1U << 0;
        } else if (!func_00120B70(upnp_device_type_bit_1, text, length)) {
            device->services |= 1U << 1;
        } else if (!func_00120B70(upnp_product_device_type, text, length)) {
            device->services |= 1U << 2;
            func_00120D28(parser->element, text, length);
            parser->element[length] = 0;
        } else if (!func_00120B70(upnp_device_type_bit_4, text, length)) {
            device->services |= 1U << 4;
        }
        break;
    case 4:
        if (!func_00120B70(upnp_product_device_type, parser->element, 256)) {
            func_00120D28(device->friendlyName, text, length);
            device->friendlyName[length] = 0;
        }
        break;
    case 5:
        if (!func_00120B70(upnp_product_device_type, parser->element, 256)) {
            func_00120D28(device->manufacturer, text, length);
            device->manufacturer[length] = 0;
        }
        break;
    case 6:
        if (!func_00120B70(upnp_product_device_type, parser->element, 256)) {
            func_00120D28(device->manufacturerUrl, text, length);
            device->manufacturerUrl[length] = 0;
        }
        break;
    case 7:
        if (!func_00120B70(upnp_product_device_type, parser->element, 256)) {
            func_00120D28(device->modelDescription, text, length);
            device->modelDescription[length] = 0;
        }
        break;
    case 8:
        if (!func_00120B70(upnp_product_device_type, parser->element, 256)) {
            func_00120D28(device->modelName, text, length);
            device->modelName[length] = 0;
        }
        break;
    case 9:
        if (!func_00120B70(upnp_product_device_type, parser->element, 256)) {
            func_00120D28(device->modelNumber, text, length);
            device->modelNumber[length] = 0;
        }
        break;
    case 10:
        if (!func_00120B70(upnp_product_device_type, parser->element, 256)) {
            func_00120D28(device->modelUrl, text, length);
            device->modelUrl[length] = 0;
        }
        break;
    case 11:
        if (!func_00120B70(upnp_product_device_type, parser->element, 256)) {
            func_00120D28(device->serialNumber, text, length);
            device->serialNumber[length] = 0;
        }
        break;
    case 12:
        if (!func_00120B70(upnp_product_device_type, parser->element, 256)) {
            func_00120D28(device->udn, text, length);
            device->udn[length] = 0;
        }
        break;
    case 13:
        if (!func_00120B70(upnp_product_device_type, parser->element, 256)) {
            func_00120D28(device->upc, text, length);
            device->upc[length] = 0;
        }
        break;
    /* A recognized WAN service selects which set of URLs the next fields describe. */
    case 14:
        if (!func_00120B70(upnp_layer3_forwarding_type, text, length)) {
            device->services |= 1U << 5;
        } else if (!func_00120B70(upnp_wan_common_type, text, length)) {
            device->services |= 1U << 6;
        } else if (!func_00120B70(upnp_service_type_bit_7, text, length)) {
            device->services |= 1U << 7;
        } else if (!func_00120B70(upnp_service_type_bit_8, text, length)) {
            device->services |= 1U << 8;
        } else if (!func_00120B70(upnp_service_type_bit_9, text, length)) {
            device->services |= 1U << 9;
        } else if (!func_00120B70(upnp_service_type_bit_10, text, length)) {
            device->services |= 1U << 10;
        } else if (!func_00120B70(upnp_ppp_service_type, text, length)) {
            device->services |= UPNP_WAN_PPP;
            func_00120D28(parser->element, text, length);
            parser->element[length] = 0;
        } else if (!func_00120B70(upnp_ip_service_type, text, length)) {
            device->services |= UPNP_WAN_IP;
            func_00120D28(parser->element, text, length);
            parser->element[length] = 0;
        } else if (!func_00120B70(upnp_service_type_bit_13, text, length)) {
            device->services |= 1U << 13;
        }
        break;
    case 15:
        if (!func_00120B70(upnp_ppp_service_type, parser->element, 256)) {
            func_00120D28(device->ppp.serviceId, text, length);
            device->ppp.serviceId[length] = 0;
        } else if (!func_00120B70(upnp_ip_service_type, parser->element, 256)) {
            func_00120D28(device->ip.serviceId, text, length);
            device->ip.serviceId[length] = 0;
        }
        break;
    case 16:
        if (!func_00120B70(upnp_ppp_service_type, parser->element, 256)) {
            func_00120D28(device->ppp.control, text, length);
            device->ppp.control[length] = 0;
        } else if (!func_00120B70(upnp_ip_service_type, parser->element, 256)) {
            func_00120D28(device->ip.control, text, length);
            device->ip.control[length] = 0;
        }
        break;
    case 17:
        if (!func_00120B70(upnp_ppp_service_type, parser->element, 256)) {
            func_00120D28(device->ppp.events, text, length);
            device->ppp.events[length] = 0;
        } else if (!func_00120B70(upnp_ip_service_type, parser->element, 256)) {
            func_00120D28(device->ip.events, text, length);
            device->ip.events[length] = 0;
        }
        break;
    case 18:
        if (!func_00120B70(upnp_ppp_service_type, parser->element, 256)) {
            func_00120D28(device->ppp.description, text, length);
            device->ppp.description[length] = 0;
        } else if (!func_00120B70(upnp_ip_service_type, parser->element, 256)) {
            func_00120D28(device->ip.description, text, length);
            device->ip.description[length] = 0;
        }
        break;
    }
}
/* localdecomp:end upnp_device_text */

/* localdecomp:start upnp_service_begin */
/* upnp_service_begin: Push name into parser and check the service namespace from attrs. Track
 * version and action elements. */
void upnp_service_begin(const char *name, const char **attrs, XmlParser *parser) {
    u32 i;

    if (parser->failed) {
        return;
    }
    if (!upnp_push_tag(parser->stack, &parser->used, name)) {
        parser->failed = 1;
    }
    if (!func_00120B70(upnp_service_root_tag, name, 256)) {
        for (i = 0; attrs[i]; i++) {
            switch (i) {
            case 0:
                if (func_00120B70(upnp_namespace_attribute, attrs[0], 256)) {
                    parser->failed = 1;
                }
                break;
            case 1:
                if (func_00120B70(upnp_service_namespace, attrs[1], 256)) {
                    parser->failed = 1;
                }
                break;
            }
        }
    } else if (!func_00120B70(upnp_version_tag, name, 256) || !func_00120B70(upnp_action_tag, name, 256)) {
        func_00120D28(parser->element, name, 256);
    } else if (!func_00120B70(D_001B82B0, name, 256)) {
        func_00120D28(parser->element, name, 256);
    }
}
/* localdecomp:end upnp_service_begin */

extern s32 upnp_pop_tag(char *, u32 *, const char *);

/* localdecomp:start upnp_service_end */
/* upnp_service_end: Match name against the last open service element and flag parser failure on
 * mismatch. */
void upnp_service_end(const char *name, XmlParser *parser) {
    if (!parser->failed) {
        if (!upnp_pop_tag(parser->stack, &parser->used, name)) {
            parser->failed = 1;
        }
    }
}
/* localdecomp:end upnp_service_end */
