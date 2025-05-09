#include "iso14443_4b_render.h"

#include "../iso14443_3b/iso14443_3b_render.h"

void saflok_render_iso14443_4b_info(
    const Iso14443_4bData* data,
    SaflokProtocolFormatType format_type,
    FuriString* str) {
    saflok_render_iso14443_3b_info(iso14443_4b_get_base_data(data), format_type, str);
}
