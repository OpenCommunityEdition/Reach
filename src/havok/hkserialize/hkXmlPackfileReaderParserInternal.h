#pragma once
#ifdef HK_XMLPACKFILEREADER_PARSER_INTERNAL
namespace
{
    class hkPatchClassInstanceXmlParser : public hkXmlParser
    {
    public:
        hkPatchClassInstanceXmlParser()
            : m_classInstanceNodesCount(0)
            , m_skipClassInstances(0)
            , m_allowAllNodes(1)
        {
        }

        virtual hkResult nextNode(Node ** nodeOut, hkStreamReader * reader)
        {
            hkResult res = hkXmlParser::nextNode(nodeOut, reader);
            if (res == HK_SUCCESS && !m_allowAllNodes)
            {
                StartElement * start = (*nodeOut)->asStart();
                if (start)
                {
                    char const * className = start->getAttribute("class", HK_NULL);
                    if (m_classInstanceNodesCount > 0
                        || (start->m_name == "hkobject" && !xmlPackFileReader_IsPublicClassObject(className)))
                    {
                        ++m_classInstanceNodesCount;
                        if (start->m_name == "hkparam")
                        {
                            char const * paramName = start->getAttribute("name", HK_NULL);
#line 136
                            HK_ASSERT2(0x6088e490, paramName != HK_NULL, "Found XML element with no 'name' attribute.");
                            if (hkString::strCmp("attributes", paramName) == 0)
                            {
                                --m_classInstanceNodesCount;
                                res = getNextCorrectNode(start, nodeOut, reader);
                            }
                        }
                    }
                    else if (m_skipClassInstances
                        && start->m_name == "hkobject"
                        && xmlPackFileReader_IsPublicClassObject(className))
                    {
                        res = getNextCorrectNode(start, nodeOut, reader);
                    }
                }
                else if ((*nodeOut)->asEnd() && m_classInstanceNodesCount > 0)
                {
                    --m_classInstanceNodesCount;
                }
            }
            return res;
        }

        virtual void putBack(Node * node)
        {
            if (m_classInstanceNodesCount > 0)
            {
                if (node->asStart())
                {
                    --m_classInstanceNodesCount;
                }
                else if (node->asEnd())
                {
                    ++m_classInstanceNodesCount;
                }
            }
            hkXmlParser::putBack(node);
        }

        virtual hkResult expandNode(StartElement * s, hkTree<Node *> & tree, hkStreamReader * reader)
        {
            ++m_allowAllNodes;
            hkResult res = hkXmlParser::expandNode(s, tree, reader);
            --m_allowAllNodes;
            return res;
        }

        void allowClassInstancesOnly(int allow)
        {
#line 183
            HK_ASSERT(0x256758e7, m_classInstanceNodesCount == 0);
            m_skipClassInstances = allow;
            m_allowAllNodes += m_skipClassInstances ? -1 : 1;
        }

    private:
        hkResult getNextCorrectNode(StartElement * start, Node ** nodeOut, hkStreamReader * reader)
        {
            Tree tree;
            hkResult res = expandNode(start, tree, reader);
            if (res == HK_SUCCESS)
            {
                return nextNode(nodeOut, reader);
            }
            return res;
        }

        unsigned int m_classInstanceNodesCount;
        int m_skipClassInstances;
        unsigned int m_allowAllNodes;
    };

}
#endif
