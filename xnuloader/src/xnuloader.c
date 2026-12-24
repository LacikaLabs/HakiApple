#include "xnuloader.h"

#include <stddef.h>

xnuloader_status_t xnuloader_validate_handoff(
    const xnuloader_handoff_t *handoff
) {
    if (handoff == NULL) {
        return XNULOADER_ERROR_NULL_ARGUMENT;
    }

    if (handoff->magic != XNULOADER_HANDOFF_MAGIC) {
        return XNULOADER_ERROR_BAD_MAGIC;
    }

    if (handoff->version != XNULOADER_HANDOFF_VERSION) {
        return XNULOADER_ERROR_UNSUPPORTED_VERSION;
    }

    if (handoff->structure_size < (uint32_t)sizeof(*handoff)) {
        return XNULOADER_ERROR_BAD_STRUCTURE_SIZE;
    }

    if (handoff->memory_map_entry_count > 0U) {
        if (handoff->memory_map_address == 0U ||
            handoff->memory_map_entry_size == 0U) {
            return XNULOADER_ERROR_INVALID_MEMORY_MAP;
        }
    }

    if (handoff->framebuffer.width > 0U ||
        handoff->framebuffer.height > 0U ||
        handoff->framebuffer.stride_bytes > 0U) {
        if (handoff->framebuffer.physical_address == 0U ||
            handoff->framebuffer.width == 0U ||
            handoff->framebuffer.height == 0U ||
            handoff->framebuffer.stride_bytes == 0U) {
            return XNULOADER_ERROR_INVALID_FRAMEBUFFER;
        }
    }

    return XNULOADER_OK;
}

const char *xnuloader_status_string(xnuloader_status_t status) {
    switch (status) {
        case XNULOADER_OK:
            return "ok";
        case XNULOADER_ERROR_NULL_ARGUMENT:
            return "null argument";
        case XNULOADER_ERROR_BAD_MAGIC:
            return "invalid handoff magic";
        case XNULOADER_ERROR_UNSUPPORTED_VERSION:
            return "unsupported handoff version";
        case XNULOADER_ERROR_BAD_STRUCTURE_SIZE:
            return "handoff structure is too small";
        case XNULOADER_ERROR_INVALID_MEMORY_MAP:
            return "invalid memory map description";
        case XNULOADER_ERROR_INVALID_FRAMEBUFFER:
            return "invalid framebuffer description";
        default:
            return "unknown status";
    }
}
