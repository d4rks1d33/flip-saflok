#pragma once

#include <nfc/protocols/mf_plus/mf_plus.h>

#include "../saflok_protocol_support_render_common.h"

void saflok_render_mf_plus_info(
    const MfPlusData* data,
    SaflokProtocolFormatType format_type,
    FuriString* str);

void saflok_render_mf_plus_data(const MfPlusData* data, FuriString* str);

void saflok_render_mf_plus_version(const MfPlusVersion* data, FuriString* str);
