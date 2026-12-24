#include "xnuloader.h"

#include <assert.h>
#include <stddef.h>
#include <stdio.h>

static xnuloader_handoff_t valid_handoff(void) {
    xnuloader_handoff_t handoff = {0};
    handoff.magic = XNULOADER_HANDOFF_MAGIC;
    handoff.version = XNULOADER_HANDOFF_VERSION;
    handoff.structure_size = (uint32_t)sizeof(handoff);
    return handoff;
}

int main(void) {
    xnuloader_handoff_t handoff = valid_handoff();

    assert(xnuloader_validate_handoff(NULL) == XNULOADER_ERROR_NULL_ARGUMENT);
    assert(xnuloader_validate_handoff(&handoff) == XNULOADER_OK);

    handoff.magic = 0U;
    assert(xnuloader_validate_handoff(&handoff) == XNULOADER_ERROR_BAD_MAGIC);

    handoff = valid_handoff();
    handoff.version++;
    assert(xnuloader_validate_handoff(&handoff) == XNULOADER_ERROR_UNSUPPORTED_VERSION);

    handoff = valid_handoff();
    handoff.structure_size = 1U;
    assert(xnuloader_validate_handoff(&handoff) == XNULOADER_ERROR_BAD_STRUCTURE_SIZE);

    handoff = valid_handoff();
    handoff.memory_map_entry_count = 1U;
    assert(xnuloader_validate_handoff(&handoff) == XNULOADER_ERROR_INVALID_MEMORY_MAP);

    handoff = valid_handoff();
    handoff.framebuffer.width = 800U;
    handoff.framebuffer.height = 600U;
    handoff.framebuffer.stride_bytes = 3200U;
    assert(xnuloader_validate_handoff(&handoff) == XNULOADER_ERROR_INVALID_FRAMEBUFFER);

    puts("XNULoader validation tests: PASS");
    return 0;
}
