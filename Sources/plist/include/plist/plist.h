/*
 * CoreFoundation-backed compatibility shim for the libplist API surface
 * required by libairplay. Only the functions, types, and macros actually
 * used by libairplay are declared here.
 */

#ifndef LIBPLIST_COMPAT_H
#define LIBPLIST_COMPAT_H

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef void *plist_t;

typedef enum {
    PLIST_NONE = -1,
    PLIST_BOOLEAN,
    PLIST_INT,
    PLIST_REAL,
    PLIST_STRING,
    PLIST_ARRAY,
    PLIST_DICT,
    PLIST_DATE,
    PLIST_DATA,
    PLIST_KEY,
    PLIST_UID,
    PLIST_NULL,
} plist_type;

#define PLIST_UINT PLIST_INT

typedef enum {
    PLIST_ERR_SUCCESS     =  0,
    PLIST_ERR_INVALID_ARG = -1,
    PLIST_ERR_FORMAT      = -2,
    PLIST_ERR_PARSE       = -3,
    PLIST_ERR_NO_MEM      = -4,
    PLIST_ERR_IO          = -5,
    PLIST_ERR_UNKNOWN     = -255,
} plist_err_t;

plist_t plist_new_dict(void);
plist_t plist_new_array(void);
plist_t plist_new_string(const char *val);
plist_t plist_new_bool(uint8_t val);
plist_t plist_new_uint(uint64_t val);
plist_t plist_new_real(double val);
plist_t plist_new_data(const char *val, uint64_t length);

void plist_free(plist_t plist);

uint32_t plist_array_get_size(plist_t node);
plist_t  plist_array_get_item(plist_t node, uint32_t n);
void     plist_array_append_item(plist_t node, plist_t item);

plist_t plist_dict_get_item(plist_t node, const char *key);
void    plist_dict_set_item(plist_t node, const char *key, plist_t item);

plist_type plist_get_node_type(plist_t node);

void plist_get_string_val(plist_t node, char **val);
void plist_get_bool_val(plist_t node, uint8_t *val);
void plist_get_uint_val(plist_t node, uint64_t *val);
void plist_get_real_val(plist_t node, double *val);
void plist_get_data_val(plist_t node, char **val, uint64_t *length);
const char *plist_get_data_ptr(plist_t node, uint64_t *length);

plist_err_t plist_to_xml(plist_t plist, char **plist_xml, uint32_t *length);
plist_err_t plist_to_bin(plist_t plist, char **plist_bin, uint32_t *length);
plist_err_t plist_from_bin(const char *plist_bin, uint32_t length, plist_t *plist);

void plist_mem_free(void *ptr);

#define _PLIST_IS_TYPE(__plist, __plist_type) ((__plist) && (plist_get_node_type(__plist) == PLIST_##__plist_type))
#define PLIST_IS_BOOLEAN(__plist) _PLIST_IS_TYPE(__plist, BOOLEAN)
#define PLIST_IS_INT(__plist)     _PLIST_IS_TYPE(__plist, INT)
#define PLIST_IS_REAL(__plist)    _PLIST_IS_TYPE(__plist, REAL)
#define PLIST_IS_STRING(__plist)  _PLIST_IS_TYPE(__plist, STRING)
#define PLIST_IS_ARRAY(__plist)   _PLIST_IS_TYPE(__plist, ARRAY)
#define PLIST_IS_DICT(__plist)    _PLIST_IS_TYPE(__plist, DICT)
#define PLIST_IS_DATE(__plist)    _PLIST_IS_TYPE(__plist, DATE)
#define PLIST_IS_DATA(__plist)    _PLIST_IS_TYPE(__plist, DATA)
#define PLIST_IS_KEY(__plist)     _PLIST_IS_TYPE(__plist, KEY)
#define PLIST_IS_UID(__plist)     _PLIST_IS_TYPE(__plist, UID)
#define PLIST_IS_UINT             PLIST_IS_INT

#ifdef __cplusplus
}
#endif

#endif
