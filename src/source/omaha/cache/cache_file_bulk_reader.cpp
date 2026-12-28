/* ---------- headers */

#include <xtl.h>
#include <new>

#include "omaha\cache\cache_file_codec_work.h"
#include "omaha\cache\security_functions.h"
#include "omaha\cseries\cseries.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\profiler\profiler_stopwatch.h"
#include "omaha\tag_files\files.h"
#include "omaha\tag_files\files_windows.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "baselib\synchronized_value_windows.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\cache\\cache_file_bulk_reader.cpp"

/* ---------- constants */

enum e_asynchronous_io_status
{
    _asynchronous_io_status_failure = 0,
    _asynchronous_io_status_success = 1,
    _asynchronous_io_in_progress = 2,
};

enum e_indirect_cache_file_read_result
{
    _indirect_cache_file_read_result_ok = 0,
    _indirect_cache_file_read_result_location_invalid = 1,
    _indirect_cache_file_read_result_io_failure = 2,
    _indirect_cache_file_read_result_decompression_failure = 3,
    _indirect_cache_file_read_result_invalid_checksum = 4,
    _indirect_cache_file_read_result_pending = 5,
    k_number_of_indirect_cache_file_read_results = 6,
};

enum
{
    k_system_page_size = 4096,
    k_system_page_size_bits = 12,
    k_maximum_async_io_files = 32,
    k_maximum_bulk_reader_io_markers = 2,
    k_idle_io_buffer_size = 512,
    k_idle_io_timeout_milliseconds = 100,
};

extern unsigned long const k_recommended_decompression_buffer_size = 0x20000;

static char const * const k_indirect_cache_file_read_result_descriptions[k_number_of_indirect_cache_file_read_results] =
{
    "success",
    "location_invalid",
    "io_failure",
    "decompression_failure",
    "invalid_checksum",
    "failure_unknown",
};

/* ---------- definitions */

typedef unsigned long dword;

struct s_indirect_file;

struct s_async_io_file
{
    HANDLE file;
    unsigned long outstanding_io_count;
};

class c_asynchronous_io_marker
{
    friend class c_asynchronous_io_arena;
public:
    c_asynchronous_io_marker(void);
    ~c_asynchronous_io_marker(void);
    void set_io_status(enum e_asynchronous_io_status status);
    void initialize(struct s_async_io_file const * file, unsigned long offset, unsigned long unaligned_io_size);
    enum e_asynchronous_io_status get_io_status(void) const;
    unsigned long get_unaligned_io_size(void) const;
    bool request_completed(void) const;

private:
    OVERLAPPED m_overlapped;
    unsigned long m_unaligned_io_size;
    c_synchronized_int32 m_io_status;
};

class c_indirect_cache_file_bulk_read_iterator
{
public:
    c_indirect_cache_file_bulk_read_iterator(void) {}
    virtual void reset(void) = 0;
    virtual bool next(struct s_indirect_cache_file_read_request * out_request, unsigned long * out_request_identifier) = 0;
    virtual void finished(unsigned long request_identifier, enum e_indirect_cache_file_read_result result) = 0;
    virtual void read_progress(unsigned long bytes_read, bool unknown) = 0;
};

struct s_indirect_cache_file_location
{
    s_indirect_file * file_handle;
    unsigned long base_offset;
    unsigned long file_flags;
};

struct s_indirect_cache_file_sub_location
{
    unsigned long start_offset;
    unsigned long unaligned_read_size;
    unsigned long decompressed_size;
    long decompressor_index;
    bool verify_checksum;
    s_network_http_request_hash checksum;
};

struct s_indirect_cache_file_read_request
{
    s_indirect_cache_file_read_request(void);

    c_basic_buffer<void> destination_buffer;
    unsigned __int64 location_identifier;
    s_indirect_cache_file_sub_location sub_location;
};

class c_indirect_cache_file_location_atlas
{
public:
    virtual bool get_location(unsigned __int64 location_identifier, s_indirect_cache_file_location * out_location) = 0;
};

class c_indirect_cache_file_decompressor_service
{
public:
    virtual c_cache_file_decompressor * acquire_decompressor(unsigned __int64 location_identifier, long decompressor_index, c_basic_buffer<void> destination_buffer) = 0;
    virtual void release_decompressor(unsigned __int64 location_identifier, long decompressor_index, c_cache_file_decompressor * decompressor) = 0;
};

class c_file_scatter_gatherer
{
public:
    unsigned long get_bytes_to_read(void) const;
    unsigned long get_starting_offset(void) const;

private:
    s_static_array<FILE_SEGMENT_ELEMENT, 33> m_segments;
    unsigned long m_segment_count;
    unsigned long m_bytes_to_read;
    unsigned long m_current_offset;
    unsigned long m_starting_offset;
};

class c_asynchronous_io_arena
{
public:
    class c_idle_io_handler
    {
    public:
        enum e_state
        {
            _state_idle = 0,
            _state_waiting_for_idle = 1,
            _state_waiting_for_timeout = 2,
            _state_submitting_keepalive = 3,
        };

        c_idle_io_handler(void);
        ~c_idle_io_handler(void);
        void on_io_submit(long file_index, unsigned long offset);
        void handle_file_close(long file_index);
        void on_idle(c_asynchronous_io_arena * io_arena, bool idle);

    private:
        e_state m_state;
        unsigned long m_idle_start_time;
        long m_on_idle_file_index;
        unsigned long m_on_idle_offset;
        c_asynchronous_io_marker m_on_idle_io_marker;
        unsigned char m_on_idle_buffer[k_idle_io_buffer_size];
    };

    c_asynchronous_io_arena(void);
    ~c_asynchronous_io_arena(void);

    bool open_file(long file_index, s_file_reference const * directory, char const * filename);
    bool valid_file(long file_index) const;
    void close_file(long file_index);
    long get_file_index(s_indirect_file * file_handle) const;
    s_indirect_file * get_indirect_file_handle(long file_index) const;
    bool open_file_indirect(s_file_reference const * directory, char const * filename, s_indirect_file ** out_file_handle);
    void invalidate_indirect_file_handle(s_indirect_file ** file_handle) const;
    bool is_invalid_indirect_file_handle(s_indirect_file * file_handle) const;
    void close_file(s_indirect_file * file_handle);
    unsigned long get_file_sort_key_base(s_indirect_file * file_handle) const;
    void cancel_io(void);
    void fatal_io_error(char const * message);
    void update_with_quantum_entanglement(bool block_on_completion_port);
    bool submit_async_gather_read(long file_index, unsigned long file_offset, unsigned long page_aligned_size, c_wrapped_array<FILE_SEGMENT_ELEMENT> scatter_gather_entries, c_asynchronous_io_marker * in_out_asynchronous_marker, unsigned long usable_size);
    bool submit_async_read(long file_index, unsigned long file_offset, unsigned long unaligned_size, c_basic_buffer<void> output_buffer, c_asynchronous_io_marker * out_async_request_done);
    bool submit_indirect_async_read(c_indirect_cache_file_location_atlas * location_atlas, s_indirect_cache_file_read_request const * read_request, c_asynchronous_io_marker * out_async_request_done);
    bool submit_location_relative_async_read(s_indirect_cache_file_location const * file_location, s_indirect_cache_file_read_request const * read_request, c_asynchronous_io_marker * out_async_request_done);

private:
    bool create_io_completion_port(void);
    void * get_io_completion_port(void) const;
    void * get_file_handle(long file_index) const;
    void handle_io_submit_success(long file_index, c_asynchronous_io_marker const * io_marker);

    HANDLE m_io_completion_port;
    c_big_flags_typed_no_init<long, k_maximum_async_io_files> m_valid_files;
    s_static_array<s_async_io_file, k_maximum_async_io_files> m_files;
    unsigned long m_outstanding_io_requests;
    c_idle_io_handler m_idle_io_handler;
};

#define __CACHE_FILE_BULK_READER_H__
#define __CACHE_FILE_BULK_READER_IMPLEMENTATION__
#include "omaha\cache\cache_file_bulk_reader.h"
#undef __CACHE_FILE_BULK_READER_IMPLEMENTATION__
#undef __CACHE_FILE_BULK_READER_H__

/* ---------- prototypes */

extern unsigned long system_milliseconds(void);
extern void damaged_media_halt_and_display_error(char const * format, ...);
extern void main_loop_pregame(void);

unsigned long get_usable_size(s_indirect_cache_file_read_request const & read_request, s_indirect_cache_file_location const & file_location, c_file_scatter_gatherer const & scatter_gatherer);
void cache_file_read_build_single_sub_request(s_indirect_cache_file_read_request const & read_request, unsigned long offset, unsigned long subrequest_read_size, c_basic_buffer<void> * optional_storage_buffer, unsigned long * out_used_storage_buffer_size, s_indirect_cache_file_read_request * out_actual_read_request);
bool cache_file_read_single_request_initiate(c_asynchronous_io_arena * io_arena, c_indirect_cache_file_location_atlas * location_atlas, c_indirect_cache_file_bulk_read_iterator * iterator, s_indirect_cache_file_read_request const & read_request, unsigned long offset, unsigned long subrequest_read_size, c_basic_buffer<void> * optional_storage_buffer, unsigned long * out_used_storage_buffer_size, c_asynchronous_io_marker * out_async_request_done);
bool cache_file_read_single_request_initiate(c_asynchronous_io_arena * io_arena, c_indirect_cache_file_bulk_read_iterator * iterator, s_indirect_cache_file_location const & file_location, s_indirect_cache_file_read_request const & read_request, unsigned long offset, unsigned long subrequest_read_size, c_basic_buffer<void> * optional_storage_buffer, unsigned long * out_used_storage_buffer_size, c_asynchronous_io_marker * out_async_request_done);
e_indirect_cache_file_read_result cache_file_read_single_request_wait_for_completion(c_asynchronous_io_arena * io_arena, c_indirect_cache_file_bulk_read_iterator * iterator, c_asynchronous_io_marker * io_marker, unsigned long * out_bytes_read);
e_indirect_cache_file_read_result cache_file_read_single_request_synchronous(c_asynchronous_io_arena * io_arena, c_indirect_cache_file_location_atlas * location_atlas, c_indirect_cache_file_bulk_read_iterator * iterator, s_indirect_cache_file_read_request const & read_request, unsigned long offset, unsigned long subrequest_read_size, c_basic_buffer<void> * optional_storage_buffer, unsigned long * out_used_storage_buffer_size, unsigned long * out_bytes_read);
unsigned long get_sub_request_count(unsigned long total_size, unsigned long subrequest_size);
e_indirect_cache_file_read_result cache_file_read_decompression_request_synchronous(c_cache_file_read_stream * read_stream, c_indirect_cache_file_decompressor_service * decompression_service, s_indirect_cache_file_read_request const * read_request, c_basic_buffer<void> decompression_buffer);
void cache_file_read_multiple_requests_synchronous(c_asynchronous_io_arena * io_arena, c_indirect_cache_file_location_atlas * location_atlas, c_indirect_cache_file_decompressor_service * decompression_service, c_indirect_cache_file_bulk_read_iterator * iterator, c_basic_buffer<void> decompression_buffer);
void cache_file_read_single_request_scatter(void);

/* ---------- globals */

/* ---------- public code */

c_cache_file_read_stream::c_cache_file_read_stream(void)
{
}

void c_asynchronous_io_marker::set_io_status(e_asynchronous_io_status status)
{
    m_io_status.set(status);
}

void c_asynchronous_io_marker::initialize(s_async_io_file const * file, unsigned long offset, unsigned long unaligned_io_size)
{
    m_overlapped.Offset = offset;
    m_overlapped.OffsetHigh = 0;
    m_overlapped.hEvent = NULL;
    m_unaligned_io_size = unaligned_io_size;
}

e_asynchronous_io_status c_asynchronous_io_marker::get_io_status(void) const
{
    return static_cast<e_asynchronous_io_status>(m_io_status.peek());
}

unsigned long c_asynchronous_io_marker::get_unaligned_io_size(void) const
{
    return m_unaligned_io_size;
}

bool c_asynchronous_io_marker::request_completed(void) const
{
    return get_io_status() == _asynchronous_io_in_progress && m_overlapped.Internal != STATUS_PENDING;
}

c_asynchronous_io_marker::c_asynchronous_io_marker(void)
{
}

c_asynchronous_io_marker::~c_asynchronous_io_marker(void)
{
}

c_asynchronous_io_arena::c_asynchronous_io_arena(void) :
    m_io_completion_port(INVALID_HANDLE_VALUE),
    m_outstanding_io_requests(0)
{
    m_valid_files.clear();
    bool io_completion_port_success = create_io_completion_port();
    assert_tag_debug_untracked_jul_11_2011(92, io_completion_port_success);
}

c_asynchronous_io_arena::~c_asynchronous_io_arena(void)
{
    for (long file_index = 0; file_index < m_files.get_count(); file_index++)
    {
        close_file(file_index);
    }
    assert_tag_debug_untracked_jul_11_2011(105, m_valid_files.is_clear());
    CloseHandle(m_io_completion_port);
}

c_asynchronous_io_arena::c_idle_io_handler::~c_idle_io_handler(void)
{
}

bool c_asynchronous_io_arena::create_io_completion_port(void)
{
    assert_tag_debug_untracked_jul_11_2011(115, m_io_completion_port==INVALID_HANDLE_VALUE);
    m_io_completion_port = CreateIoCompletionPort(INVALID_HANDLE_VALUE, NULL, 0, 1);
    return m_io_completion_port != INVALID_HANDLE_VALUE;
}

bool c_asynchronous_io_arena::open_file(long file_index, s_file_reference const * directory, char const * filename)
{
    bool success = false;
    assert_tag_debug_untracked_jul_11_2011(128, !m_valid_files.test(file_index));

    s_file_reference reference;
    file_reference_create(&reference, NONE);
    if (directory)
    {
        file_reference_copy(&reference, directory);
    }
    file_reference_set_name(&reference, filename);

    c_static_string<256> file_path;
    file_reference_get_fullpath(&reference, file_path.get_buffer());

    DWORD flags_and_attributes = FILE_FLAG_OVERLAPPED | FILE_FLAG_NO_BUFFERING | FILE_FLAG_RANDOM_ACCESS;
    HANDLE file_handle = CreateFileA(
        file_path,
        GENERIC_READ,
        FILE_SHARE_READ | FILE_SHARE_WRITE,
        NULL,
        OPEN_EXISTING,
        flags_and_attributes,
        NULL);
    if (file_handle != INVALID_HANDLE_VALUE)
    {
        HANDLE io_completion_port = CreateIoCompletionPort(
            file_handle,
            get_io_completion_port(),
            static_cast<ULONG_PTR>(file_index),
            1);
        assert_tag_debug_untracked_jul_11_2011(160, io_completion_port==get_io_completion_port());
        m_files[file_index].file = file_handle;
        m_files[file_index].outstanding_io_count = 0;
        m_valid_files.set(file_index, true);
        success = true;
    }
    else
    {
        fatal_io_error(c_static_string<256>().print("failed to open '%s', GetLastError()==%d", file_path.get_string(), GetLastError()));
    }

    return success;
}

bool c_asynchronous_io_arena::valid_file(long file_index) const
{
    bool valid = m_valid_files.test(file_index);
    return valid;
}

void c_asynchronous_io_arena::close_file(long file_index)
{
    if (m_valid_files.test(file_index))
    {
        assert_tag_debug_untracked_jul_11_2011(201, m_files[file_index].file!=INVALID_HANDLE_VALUE);
        m_idle_io_handler.handle_file_close(file_index);
        if (m_files[file_index].outstanding_io_count > 0)
        {
            assert_tag_debug_untracked_jul_11_2011(207, m_outstanding_io_requests>0);
            generate_event(_event_message, "system:async_io_arena: attempting to close a file with outstanding io!");
            generate_event(_event_message, "system:async_io_arena: THIS MAY RESULT IN AN INFINITE LOOP IF THE GAME IS IN A BAD STATE!");
            while (m_files[file_index].outstanding_io_count > 0)
            {
                update_with_quantum_entanglement(true);
            }
        }
        CloseHandle(m_files[file_index].file);
        m_valid_files.set(file_index, false);
    }
}

long c_asynchronous_io_arena::get_file_index(s_indirect_file * file_handle) const
{
    long file_index = reinterpret_cast<long>(file_handle);
    assert_tag_debug_untracked_jul_11_2011(230, m_valid_files.test(file_index));
    return file_index;
}

s_indirect_file * c_asynchronous_io_arena::get_indirect_file_handle(long file_index) const
{
    assert_tag_debug_untracked_jul_11_2011(238, m_valid_files.test(file_index));
    return reinterpret_cast<s_indirect_file *>(file_index);
}

bool c_asynchronous_io_arena::open_file_indirect(s_file_reference const * directory, char const * filename, s_indirect_file ** out_file_handle)
{
    assert_tag_debug_untracked_jul_11_2011(274, out_file_handle);
    bool success = false;
    for (long file_index = k_maximum_async_io_files - 1; file_index >= 0; file_index--)
    {
        if (!m_valid_files.test(file_index))
        {
            success = open_file(file_index, directory, filename);
            if (success)
            {
                *out_file_handle = get_indirect_file_handle(file_index);
            }
            break;
        }
    }
    return success;
}

void c_asynchronous_io_arena::invalidate_indirect_file_handle(s_indirect_file ** file_handle) const
{
    *file_handle = reinterpret_cast<s_indirect_file *>(NONE);
}

bool c_asynchronous_io_arena::is_invalid_indirect_file_handle(s_indirect_file * file_handle) const
{
    return file_handle == reinterpret_cast<s_indirect_file *>(NONE);
}

void c_asynchronous_io_arena::close_file(s_indirect_file * file_handle)
{
    long file_index = get_file_index(file_handle);
    close_file(file_index);
}

unsigned long c_asynchronous_io_arena::get_file_sort_key_base(s_indirect_file * file_handle) const
{
    long file_index = get_file_index(file_handle);
    return file_index * 0x00800000;
}

void * c_asynchronous_io_arena::get_io_completion_port(void) const
{
    assert_tag_debug_untracked_jul_11_2011(363, m_io_completion_port!=INVALID_HANDLE_VALUE);
    return m_io_completion_port;
}

void * c_asynchronous_io_arena::get_file_handle(long file_index) const
{
    assert_tag_debug_untracked_jul_11_2011(370, m_io_completion_port!=INVALID_HANDLE_VALUE);
    assert_tag_debug_untracked_jul_11_2011(371, m_valid_files.test(file_index));
    assert_tag_debug_untracked_jul_11_2011(372, m_files.valid(file_index));
    assert_tag_debug_untracked_jul_11_2011(373, m_files[file_index].file!=INVALID_HANDLE_VALUE);
    return m_files[file_index].file;
}

void c_asynchronous_io_arena::cancel_io(void)
{
    for (long file_index = 0; file_index < m_files.get_count(); file_index++)
    {
        if (m_valid_files.test(file_index))
        {
            BOOL cancel_success = CancelIo(get_file_handle(file_index));
            if (!cancel_success)
            {
                DWORD last_error = GetLastError();
                last_error = last_error;
            }
        }
    }
}

void c_asynchronous_io_arena::fatal_io_error(char const * message)
{
    damaged_media_halt_and_display_error("system:async_io_arena: %s", message);
}

void c_asynchronous_io_arena::update_with_quantum_entanglement(bool block_on_completion_port)
{
    if (!block_on_completion_port)
    {
        m_idle_io_handler.on_idle(this, m_outstanding_io_requests == 0);
    }
    else
    {
        main_loop_pregame();
    }

    while (m_outstanding_io_requests > 0)
    {
        DWORD bytes_transferred;
        ULONG_PTR file_index;
        DWORD last_error;
        LPOVERLAPPED completed_overlapped;
        BOOL io_success = GetQueuedCompletionStatus(
            m_io_completion_port,
            &bytes_transferred,
            &file_index,
            &completed_overlapped,
            block_on_completion_port ? INFINITE : 0);

        last_error = io_success ? 0 : GetLastError();
        if (!io_success && last_error != WAIT_TIMEOUT)
        {
            generate_event(
                block_on_completion_port ? _event_critical : _event_warning,
                "system:cache:io:failure: IO FAILED: GetLastError()= %d",
                last_error);
            if (completed_overlapped)
            {
                generate_event(
                    block_on_completion_port ? _event_critical : _event_warning,
                    "system:cache:io:failure: OVERLAPPED::Internal= 0x%08x",
                    completed_overlapped->Internal);
            }
        }

        assert_tag_debug_untracked_jul_11_2011(453, completed_overlapped || !block_on_completion_port);
        if (completed_overlapped)
        {
            assert_tag_debug_untracked_jul_11_2011(457, m_valid_files.test(file_index));
            assert_tag_debug_untracked_jul_11_2011(458, m_files[file_index].outstanding_io_count>0);
            assert_tag_debug_untracked_jul_11_2011(459, m_outstanding_io_requests>0);

            m_files[file_index].outstanding_io_count--;
            m_outstanding_io_requests--;

            c_asynchronous_io_marker * io_marker = reinterpret_cast<c_asynchronous_io_marker *>(completed_overlapped);
            assert_tag_debug_untracked_jul_11_2011(466, io_marker->get_io_status()==_asynchronous_io_in_progress);
            if (io_success && io_marker->m_unaligned_io_size <= bytes_transferred)
            {
                io_marker->set_io_status(_asynchronous_io_status_success);
                generate_event(
                    _event_status,
                    "system:cache:io:success: OVERLAPPED= %p, time= %d",
                    completed_overlapped,
                    system_milliseconds());
            }
            else
            {
                generate_event(
                    block_on_completion_port ? _event_critical : _event_warning,
                    "system:cache:io:failure: OVERLAPPED::Internal= 0x%08x, requested= %d, bytes_transferred= %d",
                    completed_overlapped->Internal,
                    io_marker->m_unaligned_io_size,
                    bytes_transferred);
                io_marker->set_io_status(_asynchronous_io_status_failure);
                vassert_tag_debug_untracked_jul_11_2011(
                    483,
                    !block_on_completion_port,
                    c_string_builder("IO error! GetLastError()= %d, OVERLAPPED::Internal= 0x%08x", last_error, completed_overlapped->Internal));
            }
        }

        if (!io_success || block_on_completion_port)
        {
            break;
        }
    }
}

bool c_asynchronous_io_arena::submit_async_gather_read(
    long file_index,
    unsigned long file_offset,
    unsigned long page_aligned_size,
    c_wrapped_array<FILE_SEGMENT_ELEMENT> scatter_gather_entries,
    c_asynchronous_io_marker * in_out_asynchronous_marker,
    unsigned long usable_size)
{
    bool success = false;
    assert_tag_debug_untracked_jul_11_2011(508, (dword)scatter_gather_entries.count()==page_aligned_size/k_system_page_size + 1);
    assert_tag_debug_untracked_jul_11_2011(509, scatter_gather_entries[scatter_gather_entries.count()-1].Buffer==NULL);
    assert_tag_debug_untracked_jul_11_2011(510, in_out_asynchronous_marker);
    assert_tag_debug_untracked_jul_11_2011(511, usable_size<=page_aligned_size);

    HANDLE file_handle = get_file_handle(file_index);
    FILE_SEGMENT_ELEMENT * segment_elements = scatter_gather_entries.get_elements();
    assert_tag_debug_untracked_jul_11_2011(516, file_handle!=INVALID_HANDLE_VALUE);

    in_out_asynchronous_marker->initialize(&m_files[file_index], file_offset, usable_size);
    DWORD last_error;
    BOOL scatter_success;
    scatter_success = ReadFileScatter(
        file_handle,
        segment_elements,
        page_aligned_size,
        NULL,
        reinterpret_cast<LPOVERLAPPED>(in_out_asynchronous_marker));
    last_error = GetLastError();
    success = scatter_success != FALSE || last_error == ERROR_IO_PENDING;
    vassert_tag_debug_untracked_jul_11_2011(
        524,
        success,
        c_string_builder("ReadFileScatter failed, read_success=='%d', GetLastError()=='%d'", scatter_success, last_error));

    if (success)
    {
        handle_io_submit_success(file_index, in_out_asynchronous_marker);
        in_out_asynchronous_marker->set_io_status(_asynchronous_io_in_progress);
    }
    else
    {
        in_out_asynchronous_marker->set_io_status(_asynchronous_io_status_failure);
    }

    return success;
}

bool c_asynchronous_io_arena::submit_async_read(
    long file_index,
    unsigned long file_offset,
    unsigned long unaligned_size,
    c_basic_buffer<void> output_buffer,
    c_asynchronous_io_marker * out_async_request_done)
{
    assert_tag_debug_untracked_jul_11_2011(547, output_buffer.size()>=unaligned_size);
    HANDLE file_handle = get_file_handle(file_index);
    assert_tag_debug_untracked_jul_11_2011(550, file_handle!=INVALID_HANDLE_VALUE);

    out_async_request_done->initialize(&m_files[file_index], file_offset, unaligned_size);
    DWORD bytes_to_read;
    unsigned long aligned_size = align_up(unaligned_size, k_system_page_size_bits) > output_buffer.size() ?
        output_buffer.size() :
        align_up(unaligned_size, k_system_page_size_bits);
    BOOL read_success = ReadFile(
        file_handle,
        output_buffer.get_range(0, aligned_size),
        aligned_size,
        &bytes_to_read,
        reinterpret_cast<LPOVERLAPPED>(out_async_request_done));
    DWORD last_error = GetLastError();
    bool success = read_success != FALSE || last_error == ERROR_IO_PENDING;
    vassert_tag_debug_untracked_jul_11_2011(
        564,
        success,
        c_string_builder("ReadFile failed, read_success=='%d', GetLastError()=='%d'", read_success, last_error));

    if (success)
    {
        handle_io_submit_success(file_index, out_async_request_done);
        out_async_request_done->set_io_status(_asynchronous_io_in_progress);
    }
    else
    {
        out_async_request_done->set_io_status(_asynchronous_io_status_failure);
    }

    return success;
}

void c_asynchronous_io_arena::handle_io_submit_success(long file_index, c_asynchronous_io_marker const * io_marker)
{
    assert_tag_debug_untracked_jul_11_2011(592, m_valid_files.test(file_index));
    m_outstanding_io_requests++;
    m_files[file_index].outstanding_io_count++;
    assert_tag_debug_untracked_jul_11_2011(596, m_files[file_index].outstanding_io_count>0);
    generate_event(
        _event_status,
        "system:cache:io:starting: OVERLAPPED= %p, file= %d, offset= %08x, time= %d",
        io_marker,
        file_index,
        reinterpret_cast<OVERLAPPED const *>(io_marker)->Offset,
        system_milliseconds());
    m_idle_io_handler.on_io_submit(file_index, reinterpret_cast<OVERLAPPED const *>(io_marker)->Offset);
}

bool c_asynchronous_io_arena::submit_indirect_async_read(
    c_indirect_cache_file_location_atlas * location_atlas,
    s_indirect_cache_file_read_request const * read_request,
    c_asynchronous_io_marker * out_async_request_done)
{
    bool success = false;
    assert_tag_debug_untracked_jul_11_2011(615, location_atlas);
    assert_tag_debug_untracked_jul_11_2011(616, read_request);
    assert_tag_debug_untracked_jul_11_2011(617, out_async_request_done);

    s_indirect_cache_file_location file_location;
    if (location_atlas->get_location(read_request->location_identifier, &file_location))
    {
        long file_index = get_file_index(file_location.file_handle);
        assert_tag_debug_untracked_jul_11_2011(623, m_valid_files.test(file_index));
        success = submit_async_read(
            file_index,
            file_location.base_offset + read_request->sub_location.start_offset,
            read_request->sub_location.unaligned_read_size,
            read_request->destination_buffer,
            out_async_request_done);
    }

    return success;
}

bool c_asynchronous_io_arena::submit_location_relative_async_read(
    s_indirect_cache_file_location const * file_location,
    s_indirect_cache_file_read_request const * read_request,
    c_asynchronous_io_marker * out_async_request_done)
{
    assert_tag_debug_untracked_jul_11_2011(635, file_location);
    assert_tag_debug_untracked_jul_11_2011(636, read_request);
    assert_tag_debug_untracked_jul_11_2011(637, out_async_request_done);

    long file_index = get_file_index(file_location->file_handle);
    assert_tag_debug_untracked_jul_11_2011(640, m_valid_files.test(file_index));
    bool success = submit_async_read(
        file_index,
        file_location->base_offset + read_request->sub_location.start_offset,
        read_request->sub_location.unaligned_read_size,
        read_request->destination_buffer,
        out_async_request_done);
    return success;
}

c_asynchronous_io_arena::c_idle_io_handler::c_idle_io_handler(void) :
    m_state(_state_idle),
    m_on_idle_file_index(NONE),
    m_on_idle_offset(0)
{
}

void c_asynchronous_io_arena::c_idle_io_handler::on_io_submit(long file_index, unsigned long offset)
{
    if (m_state < _state_submitting_keepalive)
    {
        m_on_idle_file_index = file_index;
        m_on_idle_offset = offset;
        if (m_state < _state_waiting_for_idle)
        {
            m_state = _state_waiting_for_idle;
        }
    }
}

void c_asynchronous_io_arena::c_idle_io_handler::handle_file_close(long file_index)
{
    if (file_index == m_on_idle_file_index)
    {
        m_state = _state_idle;
        m_on_idle_file_index = NONE;
    }
}

void c_asynchronous_io_arena::c_idle_io_handler::on_idle(c_asynchronous_io_arena * io_arena, bool idle)
{
    switch (m_state)
    {
    case _state_idle:
        break;
    case _state_waiting_for_idle:
        assert_tag_debug_untracked_jul_11_2011(697, io_arena->valid_file(m_on_idle_file_index));
        if (idle)
        {
            m_idle_start_time = system_milliseconds();
            m_state = _state_waiting_for_timeout;
        }
        break;
    case _state_waiting_for_timeout:
        assert_tag_debug_untracked_jul_11_2011(707, io_arena->valid_file(m_on_idle_file_index));
        if (!idle)
        {
            m_state = _state_waiting_for_idle;
        }
        else if (system_milliseconds() - m_idle_start_time > k_idle_io_timeout_milliseconds)
        {
            m_state = _state_submitting_keepalive;
            io_arena->submit_async_read(
                m_on_idle_file_index,
                m_on_idle_offset,
                sizeof(m_on_idle_buffer),
                c_basic_buffer<void>(m_on_idle_buffer, sizeof(m_on_idle_buffer)),
                &m_on_idle_io_marker);
            m_state = _state_waiting_for_idle;
        }
        break;
    default:
        halt_tag_debug_untracked_jul_11_2011(722, "unreachable");
        break;
    }

    if (!idle)
    {
        assert_tag_debug_untracked_jul_11_2011(727, m_state<_state_waiting_for_timeout);
    }

    if (m_state >= _state_waiting_for_idle)
    {
        assert_tag_debug_untracked_jul_11_2011(732, io_arena->valid_file(m_on_idle_file_index));
    }
}

unsigned long get_usable_size(
    s_indirect_cache_file_read_request const & read_request,
    s_indirect_cache_file_location const & file_location,
    c_file_scatter_gatherer const & scatter_gatherer)
{
    unsigned long usable_size;
    if (read_request.sub_location.unaligned_read_size - (scatter_gatherer.get_starting_offset() - (file_location.base_offset + read_request.sub_location.start_offset)) > scatter_gatherer.get_bytes_to_read())
    {
        usable_size = scatter_gatherer.get_bytes_to_read();
    }
    else
    {
        usable_size = read_request.sub_location.unaligned_read_size - (scatter_gatherer.get_starting_offset() - (file_location.base_offset + read_request.sub_location.start_offset));
    }
    return usable_size;
}

unsigned long c_file_scatter_gatherer::get_bytes_to_read(void) const
{
    return m_bytes_to_read;
}

unsigned long c_file_scatter_gatherer::get_starting_offset(void) const
{
    return m_starting_offset;
}

void cache_file_read_build_single_sub_request(
    s_indirect_cache_file_read_request const & read_request,
    unsigned long offset,
    unsigned long subrequest_read_size,
    c_basic_buffer<void> * optional_storage_buffer,
    unsigned long * out_used_storage_buffer_size,
    s_indirect_cache_file_read_request * out_actual_read_request)
{
    assert_tag_debug_untracked_jul_11_2011(842, !optional_storage_buffer || optional_storage_buffer->size()>=subrequest_read_size);
    assert_tag_debug_untracked_jul_11_2011(843, !optional_storage_buffer || out_used_storage_buffer_size);

    s_indirect_cache_file_read_request actual_read_request = read_request;
    actual_read_request.sub_location.start_offset += offset;

    c_basic_buffer<void> * destination_buffer = optional_storage_buffer ?
        optional_storage_buffer :
        &c_basic_buffer<void>(
            read_request.destination_buffer,
            offset,
            subrequest_read_size > (read_request.destination_buffer.size() - offset) ?
                (read_request.destination_buffer.size() - offset) :
                subrequest_read_size);
    actual_read_request.destination_buffer = *destination_buffer;

    actual_read_request.sub_location.unaligned_read_size =
        subrequest_read_size > (read_request.sub_location.unaligned_read_size - offset) ?
            (read_request.sub_location.unaligned_read_size - offset) :
            subrequest_read_size;
    assert_tag_debug_untracked_jul_11_2011(854, actual_read_request.sub_location.unaligned_read_size<=read_request.sub_location.unaligned_read_size);

    if (optional_storage_buffer)
    {
        *out_used_storage_buffer_size = actual_read_request.sub_location.unaligned_read_size;
    }
    *out_actual_read_request = actual_read_request;
}

bool cache_file_read_single_request_initiate(
    c_asynchronous_io_arena * io_arena,
    c_indirect_cache_file_location_atlas * location_atlas,
    c_indirect_cache_file_bulk_read_iterator * iterator,
    s_indirect_cache_file_read_request const & read_request,
    unsigned long offset,
    unsigned long subrequest_read_size,
    c_basic_buffer<void> * optional_storage_buffer,
    unsigned long * out_used_storage_buffer_size,
    c_asynchronous_io_marker * out_async_request_done)
{
    s_indirect_cache_file_read_request actual_read_request;
    cache_file_read_build_single_sub_request(
        read_request,
        offset,
        subrequest_read_size,
        optional_storage_buffer,
        out_used_storage_buffer_size,
        &actual_read_request);
    assert_tag_debug_untracked_jul_11_2011(881, actual_read_request.sub_location.unaligned_read_size<=read_request.sub_location.unaligned_read_size);

    bool bulk_io_pending = false;
    s_indirect_cache_file_location file_location;
    if (location_atlas->get_location(read_request.location_identifier, &file_location))
    {
        bulk_io_pending = io_arena->submit_location_relative_async_read(&file_location, &actual_read_request, out_async_request_done);
    }
    assert_tag_debug_untracked_jul_11_2011(891, bulk_io_pending);

    if (iterator)
    {
        iterator->read_progress(actual_read_request.sub_location.unaligned_read_size, bulk_io_pending);
    }
    if (bulk_io_pending)
    {
    }
    else if (iterator)
    {
        iterator->read_progress(0, false);
    }
    return bulk_io_pending;
}

bool cache_file_read_single_request_initiate(
    c_asynchronous_io_arena * io_arena,
    c_indirect_cache_file_bulk_read_iterator * iterator,
    s_indirect_cache_file_location const & file_location,
    s_indirect_cache_file_read_request const & read_request,
    unsigned long offset,
    unsigned long subrequest_read_size,
    c_basic_buffer<void> * optional_storage_buffer,
    unsigned long * out_used_storage_buffer_size,
    c_asynchronous_io_marker * out_async_request_done)
{
    s_indirect_cache_file_read_request actual_read_request;
    cache_file_read_build_single_sub_request(
        read_request,
        offset,
        subrequest_read_size,
        optional_storage_buffer,
        out_used_storage_buffer_size,
        &actual_read_request);
    assert_tag_debug_untracked_jul_11_2011(927, actual_read_request.sub_location.unaligned_read_size<=read_request.sub_location.unaligned_read_size);

    bool bulk_io_pending = false;
    bulk_io_pending = io_arena->submit_location_relative_async_read(&file_location, &actual_read_request, out_async_request_done);
    assert_tag_debug_untracked_jul_11_2011(933, bulk_io_pending);

    if (bulk_io_pending)
    {
    }
    else if (iterator)
    {
        iterator->read_progress(0, false);
    }
    return bulk_io_pending;
}

e_indirect_cache_file_read_result cache_file_read_single_request_wait_for_completion(
    c_asynchronous_io_arena * io_arena,
    c_indirect_cache_file_bulk_read_iterator * iterator,
    c_asynchronous_io_marker * io_marker,
    unsigned long * out_bytes_read)
{
    e_indirect_cache_file_read_result read_result = _indirect_cache_file_read_result_pending;
    while (io_marker->get_io_status() == _asynchronous_io_in_progress)
    {
        io_arena->update_with_quantum_entanglement(false);
        if (iterator)
        {
            iterator->read_progress(0, true);
        }
    }

    bool read_succeeded = io_marker->get_io_status() == _asynchronous_io_status_success;
    read_result = read_succeeded ? _indirect_cache_file_read_result_ok : _indirect_cache_file_read_result_io_failure;

    unsigned long bytes_read;
    if (iterator)
    {
        bytes_read = io_marker->get_unaligned_io_size();
    }
    else
    {
        bytes_read = align_up(io_marker->get_unaligned_io_size(), k_system_page_size_bits);
    }
    *out_bytes_read += bytes_read;
    return read_result;
}

e_indirect_cache_file_read_result cache_file_read_single_request_synchronous(
    c_asynchronous_io_arena * io_arena,
    c_indirect_cache_file_location_atlas * location_atlas,
    c_indirect_cache_file_bulk_read_iterator * iterator,
    s_indirect_cache_file_read_request const & read_request,
    unsigned long offset,
    unsigned long subrequest_read_size,
    c_basic_buffer<void> * optional_storage_buffer,
    unsigned long * out_used_storage_buffer_size,
    unsigned long * out_bytes_read)
{
    e_indirect_cache_file_read_result read_result = _indirect_cache_file_read_result_pending;
    c_asynchronous_io_marker io_marker;
    if (cache_file_read_single_request_initiate(
        io_arena,
        location_atlas,
        iterator,
        read_request,
        offset,
        subrequest_read_size,
        optional_storage_buffer,
        out_used_storage_buffer_size,
        &io_marker))
    {
        read_result = cache_file_read_single_request_wait_for_completion(io_arena, iterator, &io_marker, out_bytes_read);
    }
    else
    {
        read_result = _indirect_cache_file_read_result_pending;
    }
    return read_result;
}

unsigned long get_sub_request_count(unsigned long total_size, unsigned long subrequest_size)
{
    unsigned long result = (total_size + subrequest_size - 1) / subrequest_size;
    return result;
}

c_synchronous_bulk_reader_stream::c_synchronous_bulk_reader_stream(
    c_asynchronous_io_arena * io_arena,
    c_indirect_cache_file_location_atlas * location_atlas,
    c_indirect_cache_file_bulk_read_iterator * iterator,
    s_indirect_cache_file_read_request const & read_request,
    unsigned long * out_total_bytes_read,
    c_stop_watch_template<c_default_stop_watch_traits> * io_blocking_timer) :
    m_io_arena(io_arena),
    m_iterator(iterator),
    m_read_request(&read_request),
    m_total_bytes_read(out_total_bytes_read),
    m_io_blocking_timer(io_blocking_timer)
{
    bool location_success = location_atlas->get_location(read_request.location_identifier, &m_file_location);
    assert_tag_debug_untracked_jul_11_2011(1030, location_success);
    m_io_markers_in_use.clear();
}

c_synchronous_bulk_reader_stream::c_synchronous_bulk_reader_stream(
    c_asynchronous_io_arena * io_arena,
    c_indirect_cache_file_bulk_read_iterator * iterator,
    s_indirect_cache_file_location const * file_location,
    s_indirect_cache_file_read_request const & read_request,
    unsigned long * out_total_bytes_read,
    c_stop_watch_template<c_default_stop_watch_traits> * io_blocking_timer) :
    m_io_arena(io_arena),
    m_iterator(iterator),
    m_file_location(*file_location),
    m_read_request(&read_request),
    m_total_bytes_read(out_total_bytes_read),
    m_io_blocking_timer(io_blocking_timer)
{
    m_io_markers_in_use.clear();
}

bool c_synchronous_bulk_reader_stream::read(
    c_basic_buffer<void> buffer,
    unsigned long offset,
    unsigned long * out_bytes_to_read,
    unsigned long read_index)
{
    assert_tag_debug_untracked_jul_11_2011(
        1061,
        !m_io_markers_in_use.test(read_index) || m_io_markers[read_index].get_io_status()!=_asynchronous_io_in_progress);
    bool initiated = cache_file_read_single_request_initiate(
        m_io_arena,
        m_iterator,
        m_file_location,
        *m_read_request,
        offset,
        buffer.size(),
        &buffer,
        out_bytes_to_read,
        &m_io_markers[read_index]);
    if (initiated)
    {
        *m_total_bytes_read += *out_bytes_to_read;
        m_io_markers_in_use.set(read_index, true);
    }
    return initiated;
}

bool c_synchronous_bulk_reader_stream::read_finished(
    unsigned long read_index,
    unsigned long * out_bytes_read,
    bool * out_read_actual_success)
{
    bool finished = false;
    if (m_io_markers_in_use.test(read_index))
    {
        if (m_io_markers[read_index].get_io_status() != _asynchronous_io_in_progress)
        {
            finished = true;
            if (m_io_markers[read_index].get_io_status() == _asynchronous_io_status_success)
            {
                *out_bytes_read = m_io_markers[read_index].get_unaligned_io_size();
                *out_read_actual_success = true;
            }
            else
            {
                *out_read_actual_success = false;
            }
        }
    }
    return finished;
}

void c_synchronous_bulk_reader_stream::sync(unsigned long timeout_ms)
{
    m_io_blocking_timer->start();
    m_io_arena->update_with_quantum_entanglement(timeout_ms == INFINITE);
    m_io_blocking_timer->hold();
}

e_indirect_cache_file_read_result cache_file_read_decompression_request_synchronous(
    c_cache_file_read_stream * read_stream,
    c_indirect_cache_file_decompressor_service * decompression_service,
    s_indirect_cache_file_read_request const * read_request,
    c_basic_buffer<void> decompression_buffer)
{
    e_indirect_cache_file_read_result read_result = _indirect_cache_file_read_result_pending;
    assert_tag_debug_untracked_jul_11_2011(1353, decompression_service);
    assert_tag_debug_untracked_jul_11_2011(1354, !decompression_buffer.empty());
    vassert_tag_debug_untracked_jul_11_2011(
        1355,
        decompression_buffer.size()>=k_recommended_decompression_buffer_size,
        c_string_builder("decompression buffer should be at least 0x%08x bytes, is 0x%08x bytes", k_recommended_decompression_buffer_size, decompression_buffer.size()));

    bool done_ok = false;
    e_indirect_cache_file_read_result failure_reason = _indirect_cache_file_read_result_decompression_failure;
    c_basic_buffer<void> output_buffer(read_request->destination_buffer, 0, read_request->sub_location.decompressed_size);
    c_cache_file_decompressor * decompressor = decompression_service->acquire_decompressor(
        read_request->location_identifier,
        read_request->sub_location.decompressor_index,
        output_buffer);
    assert_tag_debug_untracked_jul_11_2011(1363, decompressor);

    bool verify_checksum = read_request->sub_location.verify_checksum;
    c_cache_file_decompression_task decompression_task(read_request->sub_location.unaligned_read_size, decompression_buffer, decompressor, verify_checksum);
    while (!decompression_task.done())
    {
        decompression_task.run_decompression_loop(read_stream);
    }

    if (decompression_task.success())
    {
        if (!verify_checksum || decompression_task.finish_and_verify_hash(&read_request->sub_location.checksum))
        {
            done_ok = true;
        }
        else
        {
            failure_reason = _indirect_cache_file_read_result_invalid_checksum;
        }
    }

    decompression_task.verify_done(read_stream);
    if (done_ok)
    {
        read_result = _indirect_cache_file_read_result_ok;
    }
    else
    {
        read_result = failure_reason;
    }
    decompression_service->release_decompressor(
        read_request->location_identifier,
        read_request->sub_location.decompressor_index,
        decompressor);
    return read_result;
}

void cache_file_read_multiple_requests_synchronous(
    c_asynchronous_io_arena * io_arena,
    c_indirect_cache_file_location_atlas * location_atlas,
    c_indirect_cache_file_decompressor_service * decompression_service,
    c_indirect_cache_file_bulk_read_iterator * iterator,
    c_basic_buffer<void> decompression_buffer)
{
    iterator->reset();

    c_stop_watch_template<c_default_stop_watch_traits> total_watch;
    c_stop_watch_template<c_default_stop_watch_traits> block_timer(true);
    unsigned long total_bytes_read = 0;

    s_indirect_cache_file_read_request read_request;
    unsigned long request_identifier;
    while (iterator->next(&read_request, &request_identifier))
    {
        e_indirect_cache_file_read_result result = _indirect_cache_file_read_result_pending;
        c_synchronous_bulk_reader_stream read_stream(
            io_arena,
            location_atlas,
            iterator,
            read_request,
            &total_bytes_read,
            &block_timer);
        result = cache_file_read_decompression_request_synchronous(
            &read_stream,
            decompression_service,
            &read_request,
            decompression_buffer);
        iterator->finished(request_identifier, result);
    }

    total_watch.hold();
    block_timer.hold();

    generate_event(_event_message, "system:bulk_read: size: %.2f kB", static_cast<float>(total_bytes_read) / 1024.0f);
    generate_event(_event_message, "system:bulk_read: %.2f seconds", total_watch.total_elapsed_time_in_seconds());
    generate_event(_event_message, "system:bulk_read: io blocking time %.2f seconds", block_timer.total_elapsed_time_in_seconds());
    generate_event(
        _event_message,
        "system:bulk_read: bandwidth: %.2f kB/sec",
        (static_cast<float>(total_bytes_read) / (total_watch.total_elapsed_time_in_seconds() > 0.001f ? total_watch.total_elapsed_time_in_seconds() : 0.001f)) / 1024.0f);
}

char const * indirect_cache_file_result_describe(e_indirect_cache_file_read_result read_result)
{
    char const * result = "$$$INVALID!!!$$$";
    assert_tag_debug_untracked_jul_11_2011(1600, VALID_INDEX(read_result, k_number_of_indirect_cache_file_read_results));
    if (read_result >= 0 && read_result < k_number_of_indirect_cache_file_read_results)
    {
        result = k_indirect_cache_file_read_result_descriptions[read_result];
    }
    return result;
}

void cache_file_read_single_request_scatter(void)
{
    if (false)
    {
        halt_tag_debug_untracked_jul_11_2011(1617, "halt()");
    }
}

/* ---------- private code */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
