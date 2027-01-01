#define HK_LIBRARY_BUILD
#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"

/* ---------- headers */

#include "havok/hkbase/hkStreamStatisticsCollector.h"
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkPointerMap.h"
#include "havok/hkbase/hkStatisticsCollectorUtil.h"
#include "havok/hkbase/hkString.h"
#include "havok/hkbase/hkStringPtr.h"
#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMemoryRouter.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\DebugUtil\\StatisticsCollector\\Stream\\hkStreamStatisticsCollector.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

void _byteSwapUint16(unsigned short & value);
hkStreamStatisticsCollector::Command * _newCommand(hkArray<char> & stream, int nameLen);
hkMonitorStreamAnalyzer::Node * _newNode(hkMonitorStreamAnalyzer::Node * parent, char const * name, int used, int allocated, hkArray<hkStringPtr> * strings);
void _sumNodes(hkMonitorStreamAnalyzer::Node * node, hkArray<hkStringPtr> * strings);

/* ---------- globals */

/* ---------- public code */

hkStreamStatisticsCollector::hkStreamStatisticsCollector(hkVtableClassRegistry * registry, int bufferSize)
    : hkStatisticsCollector(registry)
    , m_stream(bufferSize)
    , m_knownObjects()
{
    m_stream.setSize(0);
}

hkStreamStatisticsCollector::~hkStreamStatisticsCollector()
{
}

void hkStreamStatisticsCollector::setDataByCopying(char const * data, int size, hkBool byteSwap)
{
    m_stream.setSize(size);
    hkString::memCpy(m_stream.begin(), data, size);
    if (byteSwap)
    {
        int i = 0;
        while (i < m_stream.getSize())
        {
            Command * cmd = reinterpret_cast<Command *>(&m_stream[i]);
            _byteSwapUint16(cmd->m_used);
            _byteSwapUint16(cmd->m_allocated);
            i += cmd->m_nameLength + sizeof(Command);
        }
    }
}

void _sumNodes(hkMonitorStreamAnalyzer::Node * node, hkArray<hkStringPtr> * strings)
{
    if (node && node->m_children.getSize())
    {
        int i = 0;
        for (i = 0; i < node->m_children.getSize(); ++i)
        {
            _sumNodes(node->m_children[i], strings);
        }

        if (node->m_value[0] != 0.0f)
        {
            hkMonitorStreamAnalyzer::Node * self = _newNode(
                node,
                "self",
                static_cast<int>(node->m_value[0]),
                static_cast<int>(node->m_value[1]),
                strings);
            if (node->m_children.back() == self)
            {
                node->m_children.popBack();
                node->m_children.insertAt(0, self);
            }
        }

        node->m_value[0] = 0.0f;
        node->m_value[1] = 0.0f;
        for (i = 0; i < node->m_children.getSize(); ++i)
        {
            hkMonitorStreamAnalyzer::Node * child = node->m_children[i];
            node->m_value[0] += child->m_value[0];
            node->m_value[1] += child->m_value[1];
        }
    }
}

hkMonitorStreamAnalyzer::Node * _newNode(hkMonitorStreamAnalyzer::Node * parent, char const * name, int used, int allocated, hkArray<hkStringPtr> * strings)
{
    if (!allocated)
    {
        allocated = used;
    }
    if (!name)
    {
        name = "?";
    }

    hkMonitorStreamAnalyzer::Node * node = HK_NULL;
    for (int i = 0; parent && i < parent->m_children.getSize(); ++i)
    {
        if (hkString::strCmp(parent->m_children[i]->m_name, name) == 0)
        {
            node = parent->m_children[i];
            break;
        }
    }

    if (!node)
    {
        if (strings && name)
        {
            strings->pushBack(name);
            name = strings->back();
        }
        node = new hkMonitorStreamAnalyzer::Node(parent, name, hkMonitorStreamAnalyzer::Node::NODE_TYPE_DIRECTORY);
    }

    node->m_value[0] += used;
    node->m_value[1] += allocated;
    node->m_count[0] += 1;
    node->m_count[1] += 1;
    return node;
}

void hkStreamStatisticsCollector::makeTree(hkArray<hkMonitorStreamAnalyzer::Node *> & nodes, hkArray<hkStringPtr> * strings)
{
    bool hasRoot;
    {
        hkArray<hkMonitorStreamAnalyzer::Node *> stack;
        hasRoot = nodes.getSize() > 0;
        {
            hkMonitorStreamAnalyzer::Node * root = HK_NULL;
            if (hasRoot)
            {
                root = nodes[0];
                int diff = hkString::strCmp(root->m_name, "/");
#line 164
                HK_ASSERT2(0x6d0d92fa, diff == 0, "Root node give is not the proper root dir.");
                while (nodes.getSize() > 1)
                {
                    delete nodes.back();
                    nodes.popBack();
                }
            }
            else
            {
                root = new hkMonitorStreamAnalyzer::Node(HK_NULL, "/", hkMonitorStreamAnalyzer::Node::NODE_TYPE_DIRECTORY);
                nodes.pushBack(root);
            }

            stack.pushBack(root);

            int i = 0;
            while (i < m_stream.getSize())
            {
                char const * name;
                {
                    int size;
                    {
                        Command * cmd = reinterpret_cast<Command *>(&m_stream[i]);
                        name = cmd->m_nameLength > 0 ? reinterpret_cast<char const *>(cmd + 1) : HK_NULL;
                        size = cmd->m_nameLength + sizeof(Command);
                        switch (cmd->m_command)
                        {
                        case 'P':
                            {
                                hkMonitorStreamAnalyzer::Node * cur = stack.back();
                                hkMonitorStreamAnalyzer::Node * n = _newNode(cur, name, cmd->m_used, cmd->m_allocated, strings);
                                stack.pushBack(n);
                            }
                            break;
                        case 'C':
                            {
                                hkMonitorStreamAnalyzer::Node * cur = stack.back();
                                _newNode(cur, name, cmd->m_used, cmd->m_allocated, strings);
                            }
                            break;
                        case 'p':
                            stack.popBack();
                            break;
                        default:
#line 219
                            HK_ASSERT2(0xf0212f61, 0, "Invalid command stream");
                            return;
                        }
                    }
                    i += size;
                }
            }

            _sumNodes(root, strings);
        }
    }
}

void hkStreamStatisticsCollector::writeStatistics(hkOstream & out, int flags)
{
    hkArray<hkMonitorStreamAnalyzer::Node *> nodes;
    makeTree(nodes, HK_NULL);
    while (nodes.getSize())
    {
        delete nodes.back();
        nodes.popBack();
    }
}

void hkStreamStatisticsCollector::beginSnapshot(int flags)
{
    m_knownObjects.clear();
}

void hkStreamStatisticsCollector::endSnapshot()
{
    m_knownObjects.clear();
}

void hkStreamStatisticsCollector::reset()
{
    m_knownObjects.clear();
    m_stream.clear();
}

void hkStreamStatisticsCollector::addReferencedObject(char const * name, hkReferencedObject const * object, int flags)
{
    if (hasSpace())
    {
        if (!object || _isKnown(object))
        {
            return;
        }
        _addKnown(object);
        if (!(flags & OBJECT_IS_EMBEDDED))
        {
            _startObject(name, object, getReferencedObjectSize(object));
            object->calcContentStatistics(this, findClassType(object));
            _endObject();
        }
        else
        {
            object->calcContentStatistics(this, findClassType(object));
        }
    }
}

void hkStreamStatisticsCollector::addObject(hkClass const & cls, char const * name, void const * object, int flags)
{
    if (hasSpace())
    {
        if (!object || _isKnown(object))
        {
            return;
        }
        _addKnown(object);
        if (!(flags & OBJECT_IS_EMBEDDED))
        {
            _startObject(name, object, cls.getObjectSize());
            hkStatisticsCollectorUtil::addClassContentsAll(object, cls, this);
            _endObject();
        }
        else
        {
            hkStatisticsCollectorUtil::addClassContentsAll(object, cls, this);
        }
    }
}

void hkStreamStatisticsCollector::_startObject(char const * name, void const * obj, int size)
{
    int pad;
    {
        int nameLen;
        nameLen = 0;
        pad = 0;
        if (name)
        {
            nameLen = hkString::strLen(name) + 1;
            pad = nameLen % 2;
        }

        {
            Command * cmd = _newCommand(m_stream, nameLen + pad);
            cmd->m_command = 'P';
            cmd->m_nameLength = static_cast<unsigned char>(nameLen + pad);
            cmd->m_used = static_cast<unsigned short>(size);
            cmd->m_allocated = static_cast<unsigned short>(size == 0 ? 0 : hkMemoryRouter::getInstance().heap().getAllocatedSize(obj, size));

            if (nameLen > 0)
            {
                hkString::memCpy(cmd + 1, name, nameLen);
                if (pad)
                {
                    reinterpret_cast<char *>(cmd + 1)[nameLen] = 0;
                }
            }
        }
    }
}

hkStreamStatisticsCollector::Command * _newCommand(hkArray<char> & stream, int nameLen)
{
    char * dst;
    if (stream.getSize() > 0)
    {
        dst = &stream.back() + 1;
    }
    else
    {
        dst = &stream.expandOne();
        stream.setSize(0);
    }
    hkStreamStatisticsCollector::Command * cmd = reinterpret_cast<hkStreamStatisticsCollector::Command *>(dst);
    stream.setSize(stream.getSize() + sizeof(hkStreamStatisticsCollector::Command) + nameLen);
    return cmd;
}

void hkStreamStatisticsCollector::_endObject()
{
    popDir();
}

void hkStreamStatisticsCollector::addChunk(MemoryType type, char const * name, void const * address, int used, int allocated)
{
    if (hasSpace())
    {
        if (used == 0 && allocated == 0)
        {
            return;
        }
        int pad;
        {
            int nameLen;
            nameLen = 0;
            pad = 0;
            if (name)
            {
                nameLen = hkString::strLen(name) + 1;
                pad = nameLen % 2;
            }

            {
                Command * cmd = _newCommand(m_stream, nameLen + pad);
                cmd->m_command = 'C';
                cmd->m_nameLength = static_cast<unsigned char>(nameLen + pad);
                cmd->m_used = static_cast<unsigned short>(used);
                cmd->m_allocated = static_cast<unsigned short>(allocated == 0 ? 0 : hkMemoryRouter::getInstance().heap().getAllocatedSize(address, allocated));

                if (nameLen > 0)
                {
                    hkString::memCpy(cmd + 1, name, nameLen);
                    if (pad)
                    {
                        reinterpret_cast<char *>(cmd + 1)[nameLen] = 0;
                    }
                }
            }
        }
    }
}

void hkStreamStatisticsCollector::pushDir(char const * name)
{
    if (hasSpace())
    {
        int pad;
        {
            int nameLen;
            nameLen = 0;
            pad = 0;
            if (name)
            {
                nameLen = hkString::strLen(name) + 1;
                pad = nameLen % 2;
            }

            {
                Command * cmd = _newCommand(m_stream, nameLen + pad);
                cmd->m_command = 'P';
                cmd->m_nameLength = static_cast<unsigned char>(nameLen + pad);
                cmd->m_used = 0;
                cmd->m_allocated = 0;

                if (nameLen > 0)
                {
                    hkString::memCpy(cmd + 1, name, nameLen);
                    if (pad)
                    {
                        reinterpret_cast<char *>(cmd + 1)[nameLen] = 0;
                    }
                }
            }
        }
    }
}

void hkStreamStatisticsCollector::popDir()
{
    if (hasSpace())
    {
        Command * cmd = _newCommand(m_stream, 0);
        cmd->m_command = 'p';
        cmd->m_nameLength = 0;
        cmd->m_used = 0;
        cmd->m_allocated = 0;
    }
}

void _byteSwapUint16(unsigned short & value)
{
    unsigned char a[2];
    unsigned char b[2];
    *(unsigned short *)a = value;
    b[0] = a[1];
    b[1] = a[0];
    value = *(unsigned short *)b;
}
