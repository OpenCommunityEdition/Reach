#pragma once
#ifndef __FORMATTED_OUTPUT_H__
#define __FORMATTED_OUTPUT_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_formatted_output
{
public:
    virtual void print_line(char const * format, ...);
    virtual void print_line_va(char const * format, char * args);
    virtual void printf(char const * format, ...);
protected:
    virtual void print_va(char const * format, char * args) = 0;
};

struct s_file_reference;

class c_file_formatted_output : public c_formatted_output
{
public:
    explicit c_file_formatted_output(s_file_reference * file);
    ~c_file_formatted_output(void);

protected:
    void print_va(char const * format, char * args);

private:
    bool try_and_print(char const * format, char * args);
    void flush(void);

    char m_text[65536];
    long m_text_length;
    s_file_reference * m_file;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __FORMATTED_OUTPUT_H__
