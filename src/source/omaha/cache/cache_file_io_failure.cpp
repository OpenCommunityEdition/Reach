/* ---------- headers */

#include "omaha\cache\cache_file_io_failure.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\interface\damaged_media.h"

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\cache\\cache_file_io_failure.cpp"

/* ---------- public code */

c_simple_io_result::c_simple_io_result(void) :
    m_unknown(false),
    m_fail_boat(false),
    m_disk_failure(false),
    m_checksum_failure(false),
    m_checked_for_failure(false)
{
}

c_io_result::c_io_result(void)
{
}

c_simple_io_result::~c_simple_io_result(void)
{
    vassert_tag_debug_untracked_jul_11_2011(24, m_checked_for_failure, "you must check for failure!");
}

bool c_simple_io_result::check_success(void)
{
    m_checked_for_failure = true;
    return !m_disk_failure && !m_fail_boat && !m_checksum_failure;
}

bool c_simple_io_result::disk_failure(void) const
{
    return m_disk_failure;
}

bool c_simple_io_result::checksum_failure(void) const
{
    return m_checksum_failure;
}

bool c_simple_io_result::unknown_failure(void) const
{
    return m_fail_boat && !m_disk_failure && !m_checksum_failure;
}

void c_simple_io_result::set_fail_boat(void)
{
    m_fail_boat = true;
}

void c_simple_io_result::set_disk_failure(void)
{
    m_disk_failure = true;
}

void c_simple_io_result::set_checksum_failure(void)
{
    m_checksum_failure = true;
}

void c_simple_io_result::handle_failure(void)
{
    damaged_media_halt_and_display_error(
        "c_simple_io_result: i/o failed: fail_boat %d, disk %d, checksum %d",
        m_fail_boat, m_disk_failure, m_checksum_failure);
}
