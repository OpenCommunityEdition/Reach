#pragma once
#ifndef __CACHE_FILE_IO_FAILURE_H__
#define __CACHE_FILE_IO_FAILURE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_io_result
{
public:
    c_io_result(void);
    virtual void set_fail_boat(void) = 0;
    virtual void set_disk_failure(void) = 0;
    virtual void set_checksum_failure(void) = 0;
};

class c_simple_io_result : public c_io_result
{
public:
    c_simple_io_result(void);
    ~c_simple_io_result(void);
    bool check_success(void);
    bool disk_failure(void) const;
    bool checksum_failure(void) const;
    bool unknown_failure(void) const;
    virtual void set_fail_boat(void);
    virtual void set_disk_failure(void);
    virtual void set_checksum_failure(void);
    void handle_failure(void);

private:
    bool m_unknown; // Only initialized in this unit.
    bool m_fail_boat;
    bool m_disk_failure;
    bool m_checksum_failure;
    bool m_checked_for_failure;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CACHE_FILE_IO_FAILURE_H__
