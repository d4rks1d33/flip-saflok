#pragma once

#include <nfc/protocols/iso14443_4b/iso14443_4b.h>

#include "../saflok_protocol_support_render_common.h"

void saflok_render_iso14443_4b_info(
    const Iso14443_4bData* data,
    SaflokProtocolFormatType format_type,
    FuriString* str);
