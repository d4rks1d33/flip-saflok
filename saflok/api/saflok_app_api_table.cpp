#include <flipper_application/api_hashtable/api_hashtable.h>
#include <flipper_application/api_hashtable/compilesort.hpp>

#include "saflok_app_api_table_i.h"

static_assert(!has_hash_collisions(saflok_app_api_table), "Detected API method hash collision!");

constexpr HashtableApiInterface saflok_application_hashtable_api_interface{
    {
        .api_version_major = 0,
        .api_version_minor = 0,
        .resolver_callback = &elf_resolve_from_hashtable,
    },
    saflok_app_api_table.cbegin(),
    saflok_app_api_table.cend(),
};

extern "C" const ElfApiInterface* const saflok_application_api_interface =
    &saflok_application_hashtable_api_interface;
