/* ---------- headers */

#include "blamlib\hs_dump.h"

#include <string.h>

#include "omaha\cseries\cseries_events.h"
#include "omaha\cseries\cseries_strings.h"
#include "omaha\hs\hs_scenario_definitions.h"
#include "omaha\scenario\scenario.h"
#include "omaha\toolbox\file_helpers.h"

/* ---------- public code */

void hs_scenario_report_scripts(void)
{
    scenario const * scenario_definition = global_scenario_get();
    for (long source_file_index = 0; source_file_index < scenario_definition->hs_source_files.count; source_file_index++)
    {
        hs_source_file const * source_file = static_cast<hs_source_file const *>(tag_block_get_element_with_size(
            &scenario_definition->hs_source_files, source_file_index, sizeof(hs_source_file)));
        s_file_reference file;
        create_report_file_reference(&file, c_string_builder("%s.hsc", source_file->name), true);
        hs_dump_script_to_file(global_scenario_index_get(), source_file_index, &file);
    }
}

void hs_dump_script_to_file(long scenario_index, long source_file_index, s_file_reference const * output_file)
{
    scenario const * scenario_definition = static_cast<scenario const *>(tag_get('scnr', scenario_index));
    if (source_file_index >= 0 && source_file_index < scenario_definition->hs_source_files.count)
    {
        hs_source_file const * source = static_cast<hs_source_file const *>(tag_block_get_element_with_size(
            &scenario_definition->hs_source_files, source_file_index, sizeof(hs_source_file)));
        char const * script = static_cast<char const *>(tag_data_get_pointer(&source->source, 0, source->source.size));
        c_transacted_file_reference file(output_file);
        unsigned long error_code = 0;
        file.begin();
        if (file_open(file.get_file(), _permission_write_bit, &error_code))
        {
            file_write(file.get_file(), strlen(script), script);
            file_close(file.get_file());
        }
        file.commit();
    }
}
