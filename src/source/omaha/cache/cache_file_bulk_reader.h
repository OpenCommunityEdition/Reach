#ifndef __CACHE_FILE_BULK_READER_H__
#define __CACHE_FILE_BULK_READER_H__

/* ---------- headers */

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

/* ---------- definitions */

struct s_indirect_cache_file_read_request;
struct s_async_io_file;

class c_asynchronous_io_marker
{
public:
    c_asynchronous_io_marker(void);
    ~c_asynchronous_io_marker(void);
    void set_io_status(enum e_asynchronous_io_status status);
    void initialize(struct s_async_io_file const * file, unsigned long offset, unsigned long unaligned_io_size);
    enum e_asynchronous_io_status get_io_status(void) const;
    unsigned long get_unaligned_io_size(void) const;
    bool request_completed(void) const;

private:
    unsigned long m_storage[7];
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

/* ---------- prototypes */

extern char const * indirect_cache_file_result_describe(enum e_indirect_cache_file_read_result result);

/* ---------- globals */

/* ---------- public code */

#endif // __CACHE_FILE_BULK_READER_H__

#ifdef __CACHE_FILE_BULK_READER_IMPLEMENTATION__
class c_synchronous_bulk_reader_stream :
    public c_cache_file_read_stream
{
public:
    c_synchronous_bulk_reader_stream(
        c_asynchronous_io_arena * io_arena,
        c_indirect_cache_file_location_atlas * location_atlas,
        c_indirect_cache_file_bulk_read_iterator * iterator,
        s_indirect_cache_file_read_request const & read_request,
        unsigned long * out_total_bytes_read,
        c_stop_watch_template<c_default_stop_watch_traits> * io_blocking_timer);
    c_synchronous_bulk_reader_stream(
        c_asynchronous_io_arena * io_arena,
        c_indirect_cache_file_bulk_read_iterator * iterator,
        s_indirect_cache_file_location const * file_location,
        s_indirect_cache_file_read_request const & read_request,
        unsigned long * out_total_bytes_read,
        c_stop_watch_template<c_default_stop_watch_traits> * io_blocking_timer);

    virtual bool read(c_basic_buffer<void> buffer, unsigned long offset, unsigned long * out_bytes_to_read, unsigned long read_index);
    virtual void sync(unsigned long timeout_ms);
    virtual bool read_finished(unsigned long read_index, unsigned long * out_bytes_read, bool * out_read_actual_success);

private:
    s_static_array<c_asynchronous_io_marker, k_maximum_bulk_reader_io_markers> m_io_markers;
    c_flags<long, unsigned long, k_maximum_bulk_reader_io_markers> m_io_markers_in_use;
    c_asynchronous_io_arena * m_io_arena;
    c_indirect_cache_file_bulk_read_iterator * m_iterator;
    s_indirect_cache_file_location m_file_location;
    s_indirect_cache_file_read_request const * m_read_request;
    unsigned long * m_total_bytes_read;
    unsigned long m_reserved_field;
    c_stop_watch_template<c_default_stop_watch_traits> * m_io_blocking_timer;
};
#endif // __CACHE_FILE_BULK_READER_IMPLEMENTATION__
