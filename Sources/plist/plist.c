// CoreFoundation-backed implementation of the libplist API surface.
// `plist_t` is a retained `CFTypeRef`; container APIs follow libplist's ownership rules
// (set/append transfer ownership of the child to the container,
// get returns a borrowed reference).

#include <plist/plist.h>

#include <CoreFoundation/CoreFoundation.h>

#include <stdlib.h>
#include <string.h>

static CFStringRef cf_string_from_utf8(const char *s) {
    if (!s) {
        return CFStringCreateWithCString(kCFAllocatorDefault, "", kCFStringEncodingUTF8);
    }
    CFStringRef r = CFStringCreateWithCString(kCFAllocatorDefault, s, kCFStringEncodingUTF8);
    if (!r) {
        r = CFStringCreateWithBytes(kCFAllocatorDefault, (const UInt8 *)s, (CFIndex)strlen(s), kCFStringEncodingUTF8, false);
    }
    return r;
}

static char *copy_utf8_from_cfstring(CFStringRef s) {
    if (!s) {
        return NULL;
    }
    CFIndex length = CFStringGetLength(s);
    CFIndex max = CFStringGetMaximumSizeForEncoding(length, kCFStringEncodingUTF8) + 1;
    char *buf = (char *)malloc((size_t)max);
    if (!buf) {
        return NULL;
    }
    if (!CFStringGetCString(s, buf, max, kCFStringEncodingUTF8)) {
        free(buf);
        return NULL;
    }
    return buf;
}

plist_t plist_new_dict(void) {
    return (plist_t)CFDictionaryCreateMutable(kCFAllocatorDefault, 0, &kCFTypeDictionaryKeyCallBacks, &kCFTypeDictionaryValueCallBacks);
}

plist_t plist_new_array(void) {
    return (plist_t)CFArrayCreateMutable(kCFAllocatorDefault, 0, &kCFTypeArrayCallBacks);
}

plist_t plist_new_string(const char *val) {
    return (plist_t)cf_string_from_utf8(val ? val : "");
}

plist_t plist_new_bool(uint8_t val) {
    CFBooleanRef b = val ? kCFBooleanTrue : kCFBooleanFalse;
    CFRetain(b);
    return (plist_t)b;
}

plist_t plist_new_uint(uint64_t val) {
    int64_t s = (int64_t)val;
    return (plist_t)CFNumberCreate(kCFAllocatorDefault, kCFNumberSInt64Type, &s);
}

plist_t plist_new_real(double val) {
    return (plist_t)CFNumberCreate(kCFAllocatorDefault, kCFNumberDoubleType, &val);
}

plist_t plist_new_data(const char *val, uint64_t length) {
    return (plist_t)CFDataCreate(kCFAllocatorDefault, (const UInt8 *)val, (CFIndex)length);
}

void plist_free(plist_t plist) {
    if (plist) {
        CFRelease((CFTypeRef)plist);
    }
}

uint32_t plist_array_get_size(plist_t node) {
    if (!node || CFGetTypeID((CFTypeRef)node) != CFArrayGetTypeID()) {
        return 0;
    }
    return (uint32_t)CFArrayGetCount((CFArrayRef)node);
}

plist_t plist_array_get_item(plist_t node, uint32_t n) {
    if (!node || CFGetTypeID((CFTypeRef)node) != CFArrayGetTypeID()) {
        return NULL;
    }
    CFArrayRef a = (CFArrayRef)node;
    if ((CFIndex)n >= CFArrayGetCount(a)) {
        return NULL;
    }
    return (plist_t)CFArrayGetValueAtIndex(a, (CFIndex)n);
}

void plist_array_append_item(plist_t node, plist_t item) {
    if (!node || !item || CFGetTypeID((CFTypeRef)node) != CFArrayGetTypeID()) {
        if (item) {
            CFRelease((CFTypeRef)item);
        }
        return;
    }
    CFArrayAppendValue((CFMutableArrayRef)node, (CFTypeRef)item);
    CFRelease((CFTypeRef)item);
}

plist_t plist_dict_get_item(plist_t node, const char *key) {
    if (!node || !key || CFGetTypeID((CFTypeRef)node) != CFDictionaryGetTypeID()) {
        return NULL;
    }
    CFStringRef k = cf_string_from_utf8(key);
    if (!k) {
        return NULL;
    }
    const void *v = CFDictionaryGetValue((CFDictionaryRef)node, k);
    CFRelease(k);
    return (plist_t)v;
}

void plist_dict_set_item(plist_t node, const char *key, plist_t item) {
    if (!node || !key || !item || CFGetTypeID((CFTypeRef)node) != CFDictionaryGetTypeID()) {
        if (item) {
            CFRelease((CFTypeRef)item);
        }
        return;
    }
    CFStringRef k = cf_string_from_utf8(key);
    if (!k) {
        CFRelease((CFTypeRef)item);
        return;
    }
    CFDictionarySetValue((CFMutableDictionaryRef)node, k, (CFTypeRef)item);
    CFRelease(k);
    CFRelease((CFTypeRef)item);
}

plist_type plist_get_node_type(plist_t node) {
    if (!node) {
        return PLIST_NONE;
    }
    CFTypeID id = CFGetTypeID((CFTypeRef)node);
    if (id == CFDictionaryGetTypeID()) {
        return PLIST_DICT;
    }
    if (id == CFArrayGetTypeID()) {
        return PLIST_ARRAY;
    }
    if (id == CFStringGetTypeID()) {
        return PLIST_STRING;
    }
    if (id == CFBooleanGetTypeID()) {
        return PLIST_BOOLEAN;
    }
    if (id == CFNumberGetTypeID()) {
        return CFNumberIsFloatType((CFNumberRef)node) ? PLIST_REAL : PLIST_INT;
    }
    if (id == CFDataGetTypeID()) {
        return PLIST_DATA;
    }
    if (id == CFDateGetTypeID()) {
        return PLIST_DATE;
    }
    return PLIST_NONE;
}

void plist_get_string_val(plist_t node, char **val) {
    if (!val) {
        return;
    }
    *val = NULL;
    if (!node || CFGetTypeID((CFTypeRef)node) != CFStringGetTypeID()) {
        return;
    }
    *val = copy_utf8_from_cfstring((CFStringRef)node);
}

void plist_get_bool_val(plist_t node, uint8_t *val) {
    if (!val) {
        return;
    }
    if (!node || CFGetTypeID((CFTypeRef)node) != CFBooleanGetTypeID()) {
        return;
    }
    *val = CFBooleanGetValue((CFBooleanRef)node) ? 1 : 0;
}

void plist_get_uint_val(plist_t node, uint64_t *val) {
    if (!val) {
        return;
    }
    if (!node || CFGetTypeID((CFTypeRef)node) != CFNumberGetTypeID()) {
        return;
    }
    int64_t s = 0;
    CFNumberGetValue((CFNumberRef)node, kCFNumberSInt64Type, &s);
    *val = (uint64_t)s;
}

void plist_get_real_val(plist_t node, double *val) {
    if (!val) {
        return;
    }
    if (!node || CFGetTypeID((CFTypeRef)node) != CFNumberGetTypeID()) {
        return;
    }
    CFNumberGetValue((CFNumberRef)node, kCFNumberDoubleType, val);
}

void plist_get_data_val(plist_t node, char **val, uint64_t *length) {
    if (val) {
        *val = NULL;
    }
    if (length) {
        *length = 0;
    }
    if (!node || CFGetTypeID((CFTypeRef)node) != CFDataGetTypeID()) {
        return;
    }
    CFDataRef d = (CFDataRef)node;
    CFIndex n = CFDataGetLength(d);
    if (val) {
        char *buf = (char *)malloc((size_t)n);
        if (!buf) {
            return;
        }
        memcpy(buf, CFDataGetBytePtr(d), (size_t)n);
        *val = buf;
    }
    if (length) {
        *length = (uint64_t)n;
    }
}

const char *plist_get_data_ptr(plist_t node, uint64_t *length) {
    if (length) {
        *length = 0;
    }
    if (!node || CFGetTypeID((CFTypeRef)node) != CFDataGetTypeID()) {
        return NULL;
    }
    CFDataRef d = (CFDataRef)node;
    if (length) {
        *length = (uint64_t)CFDataGetLength(d);
    }
    return (const char *)CFDataGetBytePtr(d);
}

static plist_err_t serialize(plist_t plist, CFPropertyListFormat format, int null_terminate, char **out, uint32_t *length) {
    if (!plist || !out || !length) {
        return PLIST_ERR_INVALID_ARG;
    }
    *out = NULL;
    *length = 0;
    CFErrorRef err = NULL;
    CFDataRef data = CFPropertyListCreateData(kCFAllocatorDefault, (CFPropertyListRef)plist, format, 0, &err);
    if (!data) {
        if (err) {
            CFRelease(err);
        }
        return PLIST_ERR_FORMAT;
    }
    CFIndex n = CFDataGetLength(data);
    char *buf = (char *)malloc((size_t)n + (null_terminate ? 1 : 0));
    if (!buf) {
        CFRelease(data);
        return PLIST_ERR_NO_MEM;
    }
    memcpy(buf, CFDataGetBytePtr(data), (size_t)n);
    if (null_terminate) {
        buf[n] = '\0';
    }
    CFRelease(data);
    *out = buf;
    *length = (uint32_t)n;
    return PLIST_ERR_SUCCESS;
}

plist_err_t plist_to_xml(plist_t plist, char **plist_xml, uint32_t *length) {
    return serialize(plist, kCFPropertyListXMLFormat_v1_0, 1, plist_xml, length);
}

plist_err_t plist_to_bin(plist_t plist, char **plist_bin, uint32_t *length) {
    return serialize(plist, kCFPropertyListBinaryFormat_v1_0, 0, plist_bin, length);
}

plist_err_t plist_from_bin(const char *plist_bin, uint32_t length, plist_t *plist) {
    if (!plist) {
        return PLIST_ERR_INVALID_ARG;
    }
    *plist = NULL;
    if (!plist_bin || length == 0) {
        return PLIST_ERR_INVALID_ARG;
    }
    CFDataRef data = CFDataCreateWithBytesNoCopy(kCFAllocatorDefault, (const UInt8 *)plist_bin, (CFIndex)length, kCFAllocatorNull);
    if (!data) {
        return PLIST_ERR_NO_MEM;
    }
    CFErrorRef err = NULL;
    CFPropertyListRef p = CFPropertyListCreateWithData(kCFAllocatorDefault, data, kCFPropertyListMutableContainersAndLeaves, NULL, &err);
    CFRelease(data);
    if (!p) {
        if (err) {
            CFRelease(err);
        }
        return PLIST_ERR_PARSE;
    }
    *plist = (plist_t)p;
    return PLIST_ERR_SUCCESS;
}

void plist_mem_free(void *ptr) {
    if (ptr) {
        free(ptr);
    }
}
