/* ---------- headers */

#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok\hkSceneData\hkxEnvironment.h"

#include "havok/hkbase/hkString.h"
#include "havok/hkbase/hkStringBuf.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkxEnvironment::hkxEnvironment()
{
}

hkxEnvironment::hkxEnvironment(hkFinishLoadedObjectFlag flag)
    : hkReferencedObject(flag), m_variables(flag)
{
}

hkResult hkxEnvironment::setVariable(char const * name, char const * value)
{
    int index = findVariableByName(name);
    if (!value)
    {
        if (index == -1)
            return HK_FAILURE;
        else
        {
            m_variables.removeAt(index);
            return HK_SUCCESS;
        }
    }
    if (index != -1)
        m_variables[index].m_value = value;
    else
    {
        Variable variable;
        variable.m_name = name;
        variable.m_value = value;
        m_variables.pushBack(variable);
    }
    return HK_SUCCESS;
}

char const * hkxEnvironment::getVariableValue(char const * name) const
{
    int index = findVariableByName(name);
    if (index != -1)
        return m_variables[index].m_value;
    else
        return HK_NULL;
}

void hkxEnvironment::clear()
{
    m_variables.clear();
}

int hkxEnvironment::findVariableByName(char const * name) const
{
    for (int i = 0; i < m_variables.getSize(); ++i)
        if (hkString::strCasecmp(m_variables[i].m_name, name) == 0)
            return i;
    return -1;
}

int hkxEnvironment::getNumVariables() const
{
    return m_variables.getSize();
}

char const * hkxEnvironment::getVariableName(int index) const
{
    return m_variables[index].m_name;
}

char const * hkxEnvironment::getVariableValue(int index) const
{
    return m_variables[index].m_value;
}

bool _needsQuotes(char const * text)
{
    while (*text)
    {
        if (*text <= ' ')
            return true;
        if (*text == '=')
            return true;
        if (*text == ';')
            return true;
        ++text;
    }
    return false;
}

void hkxEnvironment::convertToString(hkStringBuf & out) const
{
    out.clear();
    for (int i = 0; i < m_variables.getSize(); ++i)
    {
        char const * name = m_variables[i].m_name;
        char const * value = m_variables[i].m_value;
        char const * nameQuote = _needsQuotes(name) ? "\"" : "";
        char const * quoteValue = _needsQuotes(value) ? "\"" : "";
        out.appendPrintf("%s%s%s=%s%s%s", nameQuote, name, nameQuote, quoteValue, value, quoteValue);
        if (i < m_variables.getSize() - 1)
            out += "; ";
    }
}

hkResult hkxEnvironment::interpretString(char const * text)
{
    static Transition const transitions[] =
    {
        { START, SPACE, START, SKIP },
        { START, SEPARATOR, START, SKIP },
        { START, QUOTE, QUOTED_NAME, SKIP },
        { START, CHARACTER, NAME, ADD_NAME },
        { START, END, DONE, FINISH },
        { NAME, CHARACTER, NAME, ADD_NAME },
        { NAME, SPACE, AFTER_NAME, SKIP },
        { NAME, EQUALS, BEFORE_VALUE, SKIP },
        { QUOTED_NAME, QUOTE, AFTER_NAME, SKIP },
        { QUOTED_NAME, CHARACTER, QUOTED_NAME, ADD_NAME },
        { QUOTED_NAME, SPACE, QUOTED_NAME, ADD_NAME },
        { QUOTED_NAME, SEPARATOR, QUOTED_NAME, ADD_NAME },
        { QUOTED_NAME, EQUALS, QUOTED_NAME, ADD_NAME },
        { AFTER_NAME, SPACE, AFTER_NAME, SKIP },
        { AFTER_NAME, EQUALS, BEFORE_VALUE, SKIP },
        { BEFORE_VALUE, SPACE, BEFORE_VALUE, SKIP },
        { BEFORE_VALUE, QUOTE, QUOTED_VALUE, SKIP },
        { BEFORE_VALUE, CHARACTER, VALUE, ADD_VALUE },
        { BEFORE_VALUE, END, DONE, REMOVE },
        { BEFORE_VALUE, SEPARATOR, START, REMOVE },
        { VALUE, CHARACTER, VALUE, ADD_VALUE },
        { VALUE, SEPARATOR, START, SET },
        { VALUE, SPACE, AFTER_VALUE, SET },
        { VALUE, END, DONE, SET },
        { QUOTED_VALUE, QUOTE, AFTER_VALUE, SET },
        { QUOTED_VALUE, CHARACTER, QUOTED_VALUE, ADD_VALUE },
        { QUOTED_VALUE, SPACE, QUOTED_VALUE, ADD_VALUE },
        { QUOTED_VALUE, SEPARATOR, QUOTED_VALUE, ADD_VALUE },
        { QUOTED_VALUE, EQUALS, QUOTED_VALUE, ADD_VALUE },
        { AFTER_VALUE, SPACE, AFTER_VALUE, SKIP },
        { AFTER_VALUE, END, DONE, FINISH },
        { AFTER_VALUE, SEPARATOR, START, SKIP }
    };
    State currentState = START;
    int position = 0; // Number of input characters consumed.
    {
        hkStringBuf variableName;
        hkStringBuf variableValue;
        int n = hkString::strLen(text); // End of input.
        for (;;)
        {
            Token input = CHARACTER;
            if (position >= n)
                input = END;
            else
            {
                char c = text[position];
                if (c <= ' ') input = SPACE;
                if (c == '"') input = QUOTE;
                if (c == '=') input = EQUALS;
                if (c == ';') input = SEPARATOR;
            }
            Action action = ERROR;
            State nextState = INVALID;
            int const count = sizeof(transitions) / sizeof(transitions[0]);
            for (int row = 0; row < count; ++row)
            {
                if (transitions[row].from == currentState && transitions[row].token == input)
                {
                    nextState = transitions[row].to;
                    action = transitions[row].action;
                }
            }

            switch (action)
            {
            case SKIP:
                ++position;
                break;
            case ADD_NAME:
                {
                    char ch[2] = { text[position], 0 };
                    variableName += ch;
                    ++position;
                }
                break;
            case ADD_VALUE:
                {
                    char ch[2] = { text[position], 0 };
                    variableValue += ch;
                    ++position;
                }
                break;
            case SET:
                setVariable(variableName.cString(), variableValue.cString());
                variableName = variableValue = "";
                ++position;
                break;
            case REMOVE:
                setVariable(variableName.cString(), HK_NULL);
                variableName = variableValue = "";
                ++position;
                break;
            case ERROR:
                {
                    char buf[512];
                    hkErrStream ostr(buf, sizeof(buf));
                    ostr << "Error parsing environment string: '" << text << "'";
                    hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_WARNING, 0xabba7881, buf, ".\\Environment\\hkxEnvironment.cpp", 308);
                }
                return HK_FAILURE;
                break;
            case FINISH:
                break;
            default:
                {
                    char buf[512];
                    hkErrStream ostr(buf, sizeof(buf));
                    ostr << "Internal Error: Unknown action parsing environment string: '" << text << "'";
                    hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_WARNING, 0xabba0032, buf, ".\\Environment\\hkxEnvironment.cpp", 320);
                }
                return HK_FAILURE;
            }
            currentState = nextState;
            if (currentState == DONE)
                return HK_SUCCESS;
        }
    }
}


/* ---------- private code */

/* ---------- reverse engineering */

// const hkxEnvironment::`RTTI Complete Object Locator'; // "??_R4hkxEnvironment@@6B@"
// hkxEnvironment::`RTTI Class Hierarchy Descriptor'; // "??_R3hkxEnvironment@@8"
// hkxEnvironment::`RTTI Base Class Array'; // "??_R2hkxEnvironment@@8"
// hkxEnvironment::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkxEnvironment@@8"
// class hkxEnvironment::`RTTI Type Descriptor'; // "??_R0?AVhkxEnvironment@@@8"

// public: hkxEnvironment::hkxEnvironment(void);
// public: hkxEnvironment::hkxEnvironment(class hkFinishLoadedObjectFlag);
// public: enum hkResult hkxEnvironment::setVariable(char const *, char const *);
// public: char const * hkxEnvironment::getVariableValue(char const *) const;
// public: void hkxEnvironment::clear(void);
// private: int hkxEnvironment::findVariableByName(char const *) const;
// public: int hkxEnvironment::getNumVariables(void) const;
// public: char const * hkxEnvironment::getVariableName(int) const;
// public: char const * hkxEnvironment::getVariableValue(int) const;
// public: 