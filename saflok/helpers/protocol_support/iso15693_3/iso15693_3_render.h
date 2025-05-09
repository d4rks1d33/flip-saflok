#pragma once

#include <nfc/protocols/iso15693_3/iso15693_3.h>

#include "../saflok_protocol_support_render_common.h"

void saflok_render_iso15693_3_info(
    const Iso15693_3Data* data,
    SaflokProtocolFormatType format_type,
    FuriString* str);

void saflok_render_iso15693_3_brief(const Iso15693_3Data* data, FuriString* str);

void saflok_render_iso15693_3_extra(const Iso15693_3Data* data, FuriString* str);

void saflok_render_iso15693_3_system_info(const Iso15693_3Data* data, FuriString* str);
