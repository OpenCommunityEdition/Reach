#pragma once
#ifndef __HKSTANDARDRTTIPARSER_H__
#define __HKSTANDARDRTTIPARSER_H__

/* ---------- headers */

#include "havok\hkbase\hkRttiParser.h"

/* ---------- constants */

/* ---------- definitions */

class hkStandardRttiParser
{
public:
    static hkRttiParser::Node * parseType(hkSubString const & name, hkRttiParser::Allocator & allocator);

protected:
    enum TokenType
    {
        TOKEN_REFERENCE,
        TOKEN_POINTER,
        TOKEN_NAME,
        TOKEN_CLASS,
        TOKEN_ENUM,
        TOKEN_BUILT_IN,
        TOKEN_UNSIGNED,
        TOKEN_LESS,
        TOKEN_GREATER,
        TOKEN_COMMA,
        TOKEN_END,
        TOKEN_OPEN_BRACKET,
        TOKEN_CLOSE_BRACKET,
        TOKEN_NUMBER
    };

    struct Token
    {
        TokenType m_type;
        hkRttiParser::Type m_builtInType;
        hkSubString m_text;
    };

    struct TokenContainer
    {
        enum { MAX_TOKENS = 64 };
        TokenContainer() : m_numTokens(0) {}
        void addToken(TokenType type, hkSubString const & text = hkSubString(), hkRttiParser::Type builtInType = hkRttiParser::TYPE_UNKNOWN);

        int m_numTokens;
        Token m_tokens[MAX_TOKENS];
    };

    struct TokenRange
    {
        Token const * m_start;
        Token const * m_end;
    };

    static hkBool parseTokens(hkSubString const & name, TokenContainer & tokens);
    static hkRttiParser::Node * _parseTerminalType(TokenRange & range, hkRttiParser::Allocator & allocator);
    static hkRttiParser::Node * _parseType(TokenRange & range, hkRttiParser::Allocator & allocator);
    static hkRttiParser::Type calcBuiltInType(hkSubString const & text);
    static hkBool isLetter(char c);
    static hkBool isDigit(char c);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKSTANDARDRTTIPARSER_H__

