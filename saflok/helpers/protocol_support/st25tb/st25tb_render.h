#pragma once

#include <nfc/protocols/st25tb/st25tb.h>

#include "../saflok_protocol_support_render_common.h"

void saflok_render_st25tb_info(
    const St25tbData* data,
    SaflokProtocolFormatType format_type,
    FuriString* str);
