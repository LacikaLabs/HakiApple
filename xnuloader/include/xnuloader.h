#ifndef HAKIAPPLE_XNULOADER_H
#define HAKIAPPLE_XNULOADER_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define XNULOADER_HANDOFF_MAGIC UINT64_C(0x48414B494150504C)
#define XNULOADER_HANDOFF_VERSION UINT32_C(1)

typedef enum xnuloader_status {
    XNULOADER_OK = 0,
    XNULOADER_ERROR_NULL_ARGUMENT,
    XNULOADER_ERROR_BAD_MAGIC,
    XNULOADER_ERROR_UNSUPPORTED_VERSION,
    XNULOADER_ERROR_BAD_STRUCTURE_SIZE,
    XNULOADER_ERROR_INVALID_MEMORY_MAP,
    XNULOADER_ERROR_INVALID_FRAMEBUFFER
} xnuloader_status_t;

typedef struct xnuloader_framebuffer {
    uint64_t physical_address;
    uint32_t width;
    uint32_t height;
    uint32_t stride_bytes;
    uint32_t pixel_format;
} xnuloader_framebuffer_t;

typedef struct xnuloader_handoff {
    uint64_t magic;
    uint32_t version;
    uint32_t structure_size;

    uint64_t memory_map_address;
    uint32_t memory_map_entry_count;
    uint32_t memory_map_entry_size;

    xnuloader_framebuffer_t framebuffer;
} xnuloader_handoff_t;

/*
 * Validate a handoff structure before any consumer uses its fields.
 * This function performs structural checks only; it does not prove that
 * physical addresses are mapped, readable, or safe on a target machine.
 */
xnuloader_status_t xnuloader_validate_handoff(
    const xnuloader_handoff_t *handoff
);

const char *xnuloader_status_string(xnuloader_status_t status);

#ifdef __cplusplus
}
#endif

#endif /* HAKIAPPLE_XNULOADER_H */
