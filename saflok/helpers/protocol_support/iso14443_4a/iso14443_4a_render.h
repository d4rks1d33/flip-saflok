#pragma once

#include <nfc/protocols/iso14443_4a/iso14443_4a.h>

#include "../saflok_protocol_support_render_common.h"

void saflok_render_iso14443_4a_info(
    const Iso14443_4aData* data,
    SaflokProtocolFormatType format_type,
    FuriString* str);

void saflok_render_iso14443_4a_brief(const Iso14443_4aData* data, FuriString* str);

void saflok_render_iso14443_4a_extra(const Iso14443_4aData* data, FuriString* str);
