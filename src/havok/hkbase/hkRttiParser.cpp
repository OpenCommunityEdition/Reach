/* ---------- headers */

#include "havok\hkbase\hkRttiParser.h"

#include "havok\hkbase\hkStandardRttiParser.h"
#include "havok\hkbase\hkOStream.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void hkRttiParser::dumpType(Node * node, hkOstream & stream)
{
    if (!node)
    {
        stream << "(Unknown)";
        return;
    }
    switch (node->m_type)
    {
    case TYPE_UNKNOWN:
        stream << "(Unknown)";
        break;
    case TYPE_POINTER:
        stream << "*";
        dumpType(node->m_contains, stream);
        break;
    case TYPE_REFERENCE:
        stream << "&";
        dumpType(node->m_contains, stream);
        break;
    case TYPE_TEMPLATE:
    {
        stream << node->m_name;
        stream << '<';
        Node * arg = node->m_contains;
        while (arg)
        {
            if (arg != node->m_contains)
            {
                stream << ',';
            }
            dumpType(arg, stream);
            arg = arg->m_next;
        }
        stream << '>';
        break;
    }
    case TYPE_INT8:
        stream << "int8";
        break;
    case TYPE_INT16:
        stream << "int16";
        break;
    case TYPE_INT32:
        stream << "int32";
        break;
    case TYPE_INT64:
        stream << "int64";
        break;
    case TYPE_UINT8:
        stream << "uint8";
        break;
    case TYPE_UINT16:
        stream << "uint16";
        break;
    case TYPE_UINT32:
        stream << "uint32";
        break;
    case TYPE_UINT64:
        stream << "uint64";
        break;
    case TYPE_FLOAT32:
        stream << "float32";
        break;
    case TYPE_FLOAT64:
        stream << "float64";
        break;
    case TYPE_BOOL:
        stream << "bool";
        break;
    case TYPE_VOID:
        stream << "void";
        break;
    case TYPE_CLASS:
    case TYPE_ENUM:
    case TYPE_NAMED:
        stream << node->m_name;
        break;
    case TYPE_ARRAY:
        stream << "[" << node->m_dimension << "]";
        dumpType(node->m_contains, stream);
        break;
    }
}

hkRttiParser::Node * hkRttiParser::parseType(type_info const & type, Allocator & allocator)
{
    hkSubString name(type.name());
    return hkStandardRttiParser::parseType(name, allocator);
}


/* ---------- private code */

/* ---------- reverse engineering */

// public: static void hkRttiParser::dumpType(struct hkRttiParser::Node *, class hkOstream &);
// public: static struct hkRttiParser::Node * hkRttiParser::parseType(class type_info const &, struct hkRttiParser::Allocator &);

//public: static void hkRttiParser::dumpType(struct hkRttiParser::Node *, class hkOstream &)
//{
//    mangled_ppc("?dumpType@hkRttiParser@@SAXPAUNode@1@AAVhkOstream@@@Z");
//};

//public: static struct hkRttiParser::Node * hkRttiParser::parseType(class type_info const &, struct hkRttiParser::Allocator &)
//{
//    mangled_ppc("?parseType@hkRttiParser@@SAPAUNode@1@ABVtype_info@@AAUAllocator@1@@Z");
//};

