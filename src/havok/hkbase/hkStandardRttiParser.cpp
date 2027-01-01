/* ---------- headers */

#include "havok\hkbase\hkStandardRttiParser.h"

#include "havok/hkbase/hkError.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkBool hkStandardRttiParser::parseTokens(hkSubString const & name, TokenContainer & tokens)
{
    char const * cur = name.m_start;
    char const * end = name.m_end;
    while (cur < end)
    {
        char c = *cur++;
        switch (c)
        {
        case '[':
            tokens.addToken(TOKEN_OPEN_BRACKET);
            break;
        case ']':
            tokens.addToken(TOKEN_CLOSE_BRACKET);
            break;
        case ',':
            tokens.addToken(TOKEN_COMMA);
            break;
        case '<':
            tokens.addToken(TOKEN_LESS);
            break;
        case '>':
            tokens.addToken(TOKEN_GREATER);
            break;
        case '*':
            tokens.addToken(TOKEN_POINTER);
            break;
        case '&':
            tokens.addToken(TOKEN_REFERENCE);
            break;
        case ' ':
            break;
        default:
            if (isLetter(c))
            {
                char const * start = cur - 1;
                while (cur < end && (isLetter(*cur) || isDigit(*cur) || *cur == ':' || *cur == '_'))
                {
                    ++cur;
                }
                hkSubString str(start, cur);
                if (str == "const")
                {
                    break;
                }
                if (str == "enum")
                {
                    tokens.addToken(TOKEN_ENUM, str);
                    break;
                }
                if (str == "struct" || str == "class")
                {
                    tokens.addToken(TOKEN_CLASS, str);
                    break;
                }
                if (str == "unsigned")
                {
                    tokens.addToken(TOKEN_UNSIGNED);
                    break;
                }
                hkRttiParser::Type builtInType = calcBuiltInType(str);
                if (builtInType != hkRttiParser::TYPE_UNKNOWN)
                {
                    tokens.addToken(TOKEN_BUILT_IN, str, builtInType);
                    break;
                }
                tokens.addToken(TOKEN_NAME, str);
            }
            else if (isDigit(c))
            {
                char const * start = cur - 1;
                while (cur < end && isDigit(*cur))
                {
                    ++cur;
                }
                tokens.addToken(TOKEN_NUMBER, hkSubString(start, cur));
            }
            else
            {
                return false;
            }
        }
    }
    tokens.addToken(TOKEN_END);
    return true;
}

hkRttiParser::Node * hkStandardRttiParser::_parseTerminalType(TokenRange & range, hkRttiParser::Allocator & allocator)
{
    if (range.m_start == range.m_end)
    {
        return HK_NULL;
    }
    Token const * token = range.m_start;
    switch (token->m_type)
    {
    default:
        return HK_NULL;
    case TOKEN_UNSIGNED:
        {
            ++range.m_start;
            if (range.m_start >= range.m_end || range.m_start->m_type != TOKEN_BUILT_IN)
            {
                return HK_NULL;
            }
            hkRttiParser::Type type = range.m_start->m_builtInType;
            ++range.m_start;
            if (type >= hkRttiParser::TYPE_INT8 && type <= hkRttiParser::TYPE_INT64)
            {
                type = static_cast<hkRttiParser::Type>(type - hkRttiParser::TYPE_INT8 + hkRttiParser::TYPE_UINT8);
            }
            return allocator.newNode(type);
        }
    case TOKEN_BUILT_IN:
        ++range.m_start;
        return allocator.newNode(token->m_builtInType);
    case TOKEN_ENUM:
        {
            if (token + 2 > range.m_end || token[1].m_type != TOKEN_NAME)
            {
                return HK_NULL;
            }
            range.m_start = token + 2;
            hkRttiParser::Node * node = allocator.newNode(hkRttiParser::TYPE_ENUM);
            node->m_name = token[1].m_text;
            return node;
        }
    case TOKEN_CLASS:
        {
            ++token;
            if (token >= range.m_end || token->m_type != TOKEN_NAME)
            {
                return HK_NULL;
            }
            hkRttiParser::Node * node = allocator.newNode(hkRttiParser::TYPE_NAMED);
            node->m_name = token->m_text;
            ++token;
            if (token >= range.m_end || token->m_type != TOKEN_LESS)
            {
                range.m_start = token;
                return node;
            }
            ++token;
            node->m_type = hkRttiParser::TYPE_TEMPLATE;
            hkRttiParser::Node ** next = &node->m_contains;
            range.m_start = token;
            for (;;)
            {
                hkRttiParser::Node * argument = _parseType(range, allocator);
                if (!argument)
                {
                    return HK_NULL;
                }
                *next = argument;
                next = &argument->m_next;
                if (range.m_start >= range.m_end)
                {
                    return HK_NULL;
                }
                if (range.m_start->m_type == TOKEN_COMMA)
                {
                    ++range.m_start;
                    if (range.m_start >= range.m_end)
                    {
                        return HK_NULL;
                    }
                    continue;
                }
                if (range.m_start->m_type == TOKEN_GREATER)
                {
                    ++range.m_start;
                    break;
                }
            }
            return node;
        }
    }
}

hkRttiParser::Node * hkStandardRttiParser::_parseType(TokenRange & range, hkRttiParser::Allocator & allocator)
{
    hkRttiParser::Node * node = _parseTerminalType(range, allocator);
    if (!node)
    {
        return HK_NULL;
    }
    while (range.m_start < range.m_end)
    {
        Token const * token = range.m_start;
        switch (token->m_type)
        {
        case TOKEN_POINTER:
            {
                hkRttiParser::Node * pointer = allocator.newNode(hkRttiParser::TYPE_POINTER);
                pointer->m_contains = node;
                node = pointer;
                ++range.m_start;
                break;
            }
        case TOKEN_REFERENCE:
            {
                hkRttiParser::Node * reference = allocator.newNode(hkRttiParser::TYPE_REFERENCE);
                reference->m_contains = node;
                node = reference;
                ++range.m_start;
                break;
            }
        case TOKEN_OPEN_BRACKET:
            {
                if (range.m_start + 3 > range.m_end || range.m_start[1].m_type != TOKEN_NUMBER || range.m_start[2].m_type != TOKEN_CLOSE_BRACKET)
                {
                    return HK_NULL;
                }
                hkRttiParser::Node * array = allocator.newNode(hkRttiParser::TYPE_ARRAY);
                array->m_contains = node;
                array->m_dimension = range.m_start[1].m_text.getInt();
                node = array;
                range.m_start += 3;
                break;
            }
        default:
            return node;
        }
    }
    return node;
}

hkRttiParser::Type hkStandardRttiParser::calcBuiltInType(hkSubString const & text)
{
    if (text.length() <= 0)
    {
        return hkRttiParser::TYPE_UNKNOWN;
    }
    char c = text.m_start[0];
    switch (c)
    {
    case 'f':
        if (text == "float") return hkRttiParser::TYPE_FLOAT32;
        break;
    case 'd':
        if (text == "double") return hkRttiParser::TYPE_FLOAT64;
        break;
    case 's':
        if (text == "short") return hkRttiParser::TYPE_INT16;
        break;
    case 'i':
        if (text == "int") return hkRttiParser::TYPE_INT32;
        break;
    case 'l':
        if (text == "long") return hkRttiParser::TYPE_INT32;
        break;
    case '_':
        if (text == "__int8") return hkRttiParser::TYPE_INT8;
        if (text == "__int16") return hkRttiParser::TYPE_INT16;
        if (text == "__int32") return hkRttiParser::TYPE_INT32;
        if (text == "__int64") return hkRttiParser::TYPE_INT64;
        if (text == "__uint8") return hkRttiParser::TYPE_UINT8;
        if (text == "__uint16") return hkRttiParser::TYPE_UINT16;
        if (text == "__uint32") return hkRttiParser::TYPE_UINT32;
        if (text == "__uint64") return hkRttiParser::TYPE_UINT64;
        break;
    case 'c':
        if (text == "char") return hkRttiParser::TYPE_INT8;
        break;
    case 'v':
        if (text == "void") return hkRttiParser::TYPE_VOID;
        break;
    case 'b':
        if (text == "bool") return hkRttiParser::TYPE_BOOL;
        break;
    }
    return hkRttiParser::TYPE_UNKNOWN;
}

hkRttiParser::Node * hkStandardRttiParser::parseType(hkSubString const & name, hkRttiParser::Allocator & allocator)
{
    TokenContainer tokens;
    parseTokens(name, tokens);
    TokenRange range;
    range.m_start = tokens.m_tokens;
    range.m_end = tokens.m_tokens + tokens.m_numTokens - 1;
    hkRttiParser::Node * node = _parseType(range, allocator);
    if (range.m_start == range.m_end)
    {
        return node;
    }
    return HK_NULL;
}

#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/Reflection/Rtti/hkStandardRttiParser.h"

inline void hkStandardRttiParser::TokenContainer::addToken(TokenType type, hkSubString const & text, hkRttiParser::Type builtInType)
{
#line 66
    HK_ASSERT(0x02423423, m_numTokens < MAX_TOKENS);
    Token & token = m_tokens[m_numTokens++];
    token.m_type = type;
    token.m_text = text;
    token.m_builtInType = builtInType;
}

inline hkBool hkStandardRttiParser::isLetter(char c)
{
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

inline hkBool hkStandardRttiParser::isDigit(char c)
{
    return c >= '0' && c <= '9';
}

/* ---------- private code */

/* ---------- reverse engineering */

// protected: static class hkBool hkStandardRttiParser::parseTokens(struct hkSubString const &, struct hkStandardRttiParser::TokenContainer &);
// protected: static struct hkRttiParser::Node * hkStandardRttiParser::_parseTerminalType(struct hkStandardRttiParser::TokenRange &, struct hkRttiParser::Allocator &);
// protected: static struct hkRttiParser::Node * hkStandardRttiParser::_parseType(struct hkStandardRttiParser::TokenRange &, struct hkRttiParser::Allocator &);
// protected: static enum hkRttiParser::Type hkStandardRttiParser::calcBuiltInType(struct hkSubString const &);
// public: static struct hkRttiParser::Node * hkStandardRttiParser::parseType(struct hkSubString const &, struct hkRttiParser::Allocator &);
// public: hkSubString::hkSubString(char const *, char const *);
// public: hkSubString::hkSubString(void);
// public: void hkStandardRttiParser::TokenContainer::addToken(enum hkStandardRttiParser::TokenType, struct hkSubString const &, enum hkRttiParser::Type);
// public: void hkSubString::operator=(struct hkSubString const &);
// protected: static class hkBool hkStandardRttiParser::isLetter(char);
// protected: static class hkBool hkStandardRttiParser::isDigit(char);
// public: hkStandardRttiParser::TokenContainer::TokenContainer(void);
// public: hkStandardRttiParser::Token::Token(void);

//protected: static class hkBool hkStandardRttiParser::parseTokens(struct hkSubString const &, struct hkStandardRttiParser::TokenContainer &)
//{
//    mangled_ppc("?parseTokens@hkStandardRttiParser@@KA?AVhkBool@@ABUhkSubString@@AAUTokenContainer@1@@Z");
//};

//protected: static struct hkRttiParser::Node * hkStandardRttiParser::_parseTerminalType(struct hkStandardRttiParser::TokenRange &, struct hkRttiParser::Allocator &)
//{
//    mangled_ppc("?_parseTerminalType@hkStandardRttiParser@@KAPAUNode@hkRttiParser@@AAUTokenRange@1@AAUAllocator@3@@Z");
//};

//protected: static struct hkRttiParser::Node * hkStandardRttiParser::_parseType(struct hkStandardRttiParser::TokenRange &, struct hkRttiParser::Allocator &)
//{
//    mangled_ppc("?_parseType@hkStandardRttiParser@@KAPAUNode@hkRttiParser@@AAUTokenRange@1@AAUAllocator@3@@Z");
//};

//protected: static enum hkRttiParser::Type hkStandardRttiParser::calcBuiltInType(struct hkSubString const &)
//{
//    mangled_ppc("?calcBuiltInType@hkStandardRttiParser@@KA?AW4Type@hkRttiParser@@ABUhkSubString@@@Z");
//};

//public: static struct hkRttiParser::Node * hkStandardRttiParser::parseType(struct hkSubString const &, struct hkRttiParser::Allocator &)
//{
//    mangled_ppc("?parseType@hkStandardRttiParser@@SAPAUNode@hkRttiParser@@ABUhkSubString@@AAUAllocator@3@@Z");
//};

//public: hkSubString::hkSubString(char const *, char const *)
//{
//    mangled_ppc("??0hkSubString@@QAA@PBD0@Z");
//};

//public: hkSubString::hkSubString(void)
//{
//    mangled_ppc("??0hkSubString@@QAA@XZ");
//};

//public: void hkStandardRttiParser::TokenContainer::addToken(enum hkStandardRttiParser::TokenType, struct hkSubString const &, enum hkRttiParser::Type)
//{
//    mangled_ppc("?addToken@TokenContainer@hkStandardRttiParser@@QAAXW4TokenType@2@ABUhkSubString@@W4Type@hkRttiParser@@@Z");
//};

//public: void hkSubString::operator=(struct hkSubString const &)
//{
//    mangled_ppc("??4hkSubString@@QAAXABU0@@Z");
//};

//protected: static class hkBool hkStandardRttiParser::isLetter(char)
//{
//    mangled_ppc("?isLetter@hkStandardRttiParser@@KA?AVhkBool@@D@Z");
//};

//protected: static class hkBool hkStandardRttiParser::isDigit(char)
//{
//    mangled_ppc("?isDigit@hkStandardRttiParser@@KA?AVhkBool@@D@Z");
//};

//public: hkStandardRttiParser::TokenContainer::TokenContainer(void)
//{
//    mangled_ppc("??0TokenContainer@hkStandardRttiParser@@QAA@XZ");
//};

//public: hkStandardRttiParser::Token::Token(void)
//{
//    mangled_ppc("??0Token@hkStandardRttiParser@@QAA@XZ");
//};

