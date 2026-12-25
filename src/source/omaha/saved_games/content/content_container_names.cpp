#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\saved_games\\content\\content_container_names.cpp"

/* ---------- headers */

#include "omaha\saved_games\content\content_container_names.h"

#include <string.h>
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\cseries\cseries.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void content_build_container_name_from_raw_container_name(
    c_static_string<k_content_container_name_length_with_null> * out_container_name,
    char const * const raw_container_name)
{
    out_container_name->set_bounded(raw_container_name, k_content_container_raw_name_length);
    unsigned char * container_name_buffer = reinterpret_cast<unsigned char *>(out_container_name->get_buffer());
    container_name_buffer[0] = container_name_buffer[0] & 0x7F;
    out_container_name->null_terminate();
}

void content_build_raw_container_name_from_container_name(
    char * const out_raw_container_name,
    c_static_string<k_content_container_name_length_with_null> const * container_name)
{
    memcpy(out_raw_container_name, container_name->get_string(), k_content_container_raw_name_length);
}

void content_extract_type_prefix_from_container_name(
    c_static_string<k_content_container_name_length_with_null> * out_type_prefix_string,
    c_static_string<k_content_container_name_length_with_null> const * container_name)
{
    container_name->substring(0, k_content_container_name_type_prefix_length_without_null, out_type_prefix_string);
}

void content_extract_encoded_portion_from_container_name(
    s_static_string<k_content_container_name_encoded_portion_length_with_null> * out_encoded_portion,
    c_static_string<k_content_container_name_length_with_null> const * container_name)
{
    long container_name_length = container_name->length();
    long chars_of_encoded_data = container_name_length - k_content_container_name_type_prefix_length_without_null;

    out_encoded_portion->clear();
    if (chars_of_encoded_data < 0 || chars_of_encoded_data > k_content_container_name_encoded_portion_length_with_null - 1)
    {
        generate_event(_event_error, "content:filenames: Filename %s doesn't have a valid encoded portion.", container_name->get_string());
    }
    else
    {
        char const * encoded_portion = container_name->get_string();
        encoded_portion += k_content_container_name_type_prefix_length_without_null;
        assert_tag_debug_untracked_jul_11_2011(82, chars_of_encoded_data < out_encoded_portion->max_length());
        out_encoded_portion->set(encoded_portion);
    }
}

void content_build_container_name_from_type_prefix_and_encoded_portion(
    c_static_string<k_content_container_name_length_with_null> * out_container_name,
    c_static_string<k_content_container_name_length_with_null> const * type_prefix_string,
    s_static_string<k_content_container_name_encoded_portion_length_with_null> const * encoded_portion)
{
    char * encoded_portion_buffer = out_container_name->get_buffer();
    encoded_portion_buffer += k_content_container_name_type_prefix_length_without_null;
    assert_tag_debug_untracked_jul_11_2011(110, type_prefix_string->length()==k_content_container_name_type_prefix_length_without_null);
    out_container_name->set(type_prefix_string->get_string());
    csstrnzcpy(encoded_portion_buffer, encoded_portion->get_string(), k_content_container_name_encoded_portion_length_with_null);
}

/* ---------- private code */
