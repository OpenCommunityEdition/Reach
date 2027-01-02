#pragma once
#ifndef __HKMONITORSTREAMANALYZER_H__
#define __HKMONITORSTREAMANALYZER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkMap.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkOStream.h"
#include "havok/hkbase/hkMonitorStreamAnalyzerClass.h"

class hkMonitorStreamAnalyzer
{
public:
    enum
    {
        REPORT_ALL = 0xF7,
        REPORT_SUMMARIES = 0x07,
        REPORT_TOTAL = 0x01,
        REPORT_PERFRAME_TIME = 0x02,
        REPORT_PERFRAME_SUMMARY = 0x04,
        REPORT_PERFRAME_PERTYPE = 0x08,
        REPORT_PERFRAME_DETAIL = 0x10
    };

    enum { NUM_VALUES = 8 };

    struct Node
    {
        enum NodeType
        {
            NODE_TYPE_TIMER,
            NODE_TYPE_DIRECTORY,
            NODE_TYPE_SINGLE
        };

#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/Monitor/MonitorStreamAnalyzer/hkMonitorStreamAnalyzer.h"
#line 345
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Node)
#pragma pop_macro("__FILE_HAVOK__")

        Node() {}
        Node(Node * parent, char const * name, NodeType type);
        ~Node();
        void setTimers(hkMonitorStreamFrameInfo const & frameInfo, hkMonitorStream::TimerCommand const & start, hkMonitorStream::TimerCommand const & end);

        float m_value[8];
        unsigned short m_count[8];
        hkArray<Node *> m_children;
        double m_absoluteStartTime;
        Node * m_parent;
        char const * m_name;
        unsigned int m_userFlags;
        hkEnum<NodeType, unsigned int> m_type;
    };

    struct CursorKeys
    {
        hkBool m_upPressed;
        hkBool m_downPressed;
        hkBool m_leftPressed;
        hkBool m_rightPressed;
    };

    struct CombinedThreadSummaryOptions
    {
        int m_indentationToFirstTimerValue;
        int m_timerColumnWidth;
        int m_tabSpacingForTimerNames;
        int m_tabSpacingForTimerValues;
        bool m_displayPartialTree;
        Node * m_activeNode;
        char m_rightArrowChar;
        char m_downArrowChar;
    };

    struct ThreadDrawInput
    {
        int m_frameStart;
        int m_numFrames;
        int m_heightPerThread;
        int m_gapBetweenThreads;
        int m_gapBetweenFrames;
        int m_outputPixelWidth;
        float m_limitFrameTime;
        float m_limitStartTime;
        hkBool m_warnAboutMissingTimers;
        hkMonitorStreamColorTable * m_colorTable;

        static int computePerThreadHeightToFit(int textureHeight, int numFrames, int numThreads, int frameGap, int threadGap);
    };

    struct SampleInfo
    {
        float m_maxSampleTime;
    };

    hkMonitorStreamAnalyzer(int maxMemorySize, int numThreads = 1, int numSpus = 0);
    hkBool captureFrameDetails(char const * monitorStreamBegin, char const * monitorStreamEnd, hkMonitorStreamFrameInfo & info);
    void resetNumThreads(int numThreads = 1, int numSpus = 0);
    void reset();
    char * getStreamBegin();

    void writeStatistics(hkOstream & outstream, int reportLevel = REPORT_ALL);
    void writeRawStatistics(hkOstream & outstream);
    void drawThreadsToTga(ThreadDrawInput const & input, hkOstream & outStream);

    static Node * makeStatisticsTreeForSingleFrame(char const * frameStart, char const * frameEnd, hkMonitorStreamFrameInfo const & info, char const * rootNodeName = "/", hkBool reuseNodesIfPossible = true);
    static void mergeTreesForCombinedThreadSummary(Node * mainTree, Node * subTree, int destTimerId, int sourceTimerId = 0, float smoothingFactor = 0.93f);
    static Node * navigateMonitors(CursorKeys const & keys, Node * activeNodeIn);
    static void showCombinedThreadSummaryForSingleFrame(Node * node, int numThreads, int numSpus, hkOstream & os, CombinedThreadSummaryOptions & options);
    static int findMaxTimerNameIndent(Node * node, int recursionDepth, int spacing, bool displayPartialTree);
    static void showCombinedThreadSummaryRec(hkOstream & os, Node * node, int recursionDepth, int numThreads, int numSpus, CombinedThreadSummaryOptions const & options);

    Node * makeStatisticsTreeForMultipleFrames(int threadId, hkBool reuseNodesIfPossible = false);
    void checkAllThreadsCapturedSameNumFrames() const;

    static void writeStatisticsDetails(hkOstream & outstream, hkArrayBase<Node *> & nodes, int numThreads, int numSpus, int reportLevel, char const * nodeIdForFrameOverview = "", bool showMultithreadedSummary = false);
    static void extractStringMap(char const * begin, char const * end, hkPointerMap<void const *, char const *> & strings);
    static void applyStringMap(char const * frameStart, char const * frameEnd, hkPointerMap<void const *, char const *> const & map, hkBool endianSwap);
    static void writeStatisticsDetailsToTexture(hkArray<Node *> & nodes, ThreadDrawInput const & input, hkArray<hkArray<hkMonitorStreamFrameInfo> > & frameInfos, int * & textureData, int & height, SampleInfo * sampleInfo = HK_NULL);
    static void writeStatisticsDetailsToTga(hkArray<Node *> & nodes, ThreadDrawInput const & input, hkArray<hkArray<hkMonitorStreamFrameInfo> > & frameInfos, hkOstream & outStream, SampleInfo * sampleInfo = HK_NULL);
    static Node * reverseLookupNodeAtTgaSample(int x, int y, hkArray<Node *> & nodes, ThreadDrawInput const & input, hkArray<hkArray<hkMonitorStreamFrameInfo> > & frameInfos);
    static void getTimerLimits(hkArray<Node *> & nodeList, ThreadDrawInput const & input, hkArray<hkArray<hkMonitorStreamFrameInfo> > & frameInfos, float & maxFrameTime, hkArray<float> & startTimes);

protected:
    hkArray<hkArray<hkMonitorStreamFrameInfo> > m_frameInfos;
    hkArray<char> m_data;
    int m_numThreads;
    int m_numSpus;

public:
    static float g_lastFrameTime;
    char const * m_nodeIdForFrameOverview;
};

#ifdef HK_MONITOR_STREAM_ANALYZER_INTERNAL
struct hkMonitorStreamAnalyzerPrintByTypeInfo : public hkMonitorStreamAnalyzer::Node
{
    static void * operator new(unsigned int nbytes)
    {
#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Monitor\\MonitorStreamAnalyzer\\hkMonitorStreamAnalyzer.cpp"
#line 1069
        HK_ASSERT(0x6c787b7f, nbytes == sizeof(hkMonitorStreamAnalyzerPrintByTypeInfo));
#pragma pop_macro("__FILE_HAVOK__")
        void * p = hkMemoryRouter::getInstance().debug().blockAlloc(nbytes);
        return p;
    }

    static void operator delete(void * p)
    {
        if (p)
        {
            hkMemoryRouter::getInstance().debug().blockFree(p, sizeof(hkMonitorStreamAnalyzerPrintByTypeInfo));
        }
    }

    hkMonitorStreamAnalyzerPrintByTypeInfo()
        : hkMonitorStreamAnalyzer::Node(HK_NULL, HK_NULL, NODE_TYPE_TIMER)
    {
    }

    bool operator<(hkMonitorStreamAnalyzerPrintByTypeInfo const & other) const
    {
        return m_value[1] < other.m_value[1];
    }

    hkArray<hkMonitorStreamAnalyzer::Node, hkContainerDebugAllocator> m_parents;
    hkArray<hkMonitorStreamAnalyzer::Node, hkContainerDebugAllocator> m_children;
};
#endif

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKMONITORSTREAMANALYZER_H__
