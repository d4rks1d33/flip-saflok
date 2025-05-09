#pragma once

#include <nfc/protocols/iso14443_3b/iso14443_3b.h>

#include "../saflok_protocol_support_render_common.h"

void saflok_render_iso14443_3b_info(
    const Iso14443_3bData* data,
    SaflokProtocolFormatType format_type,
    FuriString* str);
