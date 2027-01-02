/* ---------- headers */

#define HK_MONITOR_STREAM_ANALYZER_INTERNAL
#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#define __FILE_HAVOK__ ".\\Monitor\\MonitorStreamAnalyzer\\hkMonitorStreamAnalyzer.cpp"

#include "havok/hkbase/hkAlgorithm.h"
#include "havok/hkbase/hkStringMap.h"
#include "havok/hkbase/hkPointerMap.h"
#include "havok/hkbase/hkMapInline.h"
#include "havok/hkbase/hkMonitorStreamAnalyzer.h"

template<typename Operations>
int hkCachedHashMap<Operations>::getSize() const
{
    return m_numElems;
}

template<typename T>
inline void hkArrayBase<T>::operator delete(void * p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkArrayBase<T>));
    }
}

/* ---------- constants */

/* ---------- definitions */

static hkUint32 s_digit0[7] = { 0x00000800, 0x00008080, 0x00080008, 0x00080008, 0x00080008, 0x00008080, 0x00000800 };
static hkUint32 s_digit1[7] = { 0x00008800, 0x00080800, 0x00000800, 0x00000800, 0x00000800, 0x00000800, 0x00088888 };
static hkUint32 s_digit2[7] = { 0x00008880, 0x00080008, 0x00000008, 0x00000080, 0x00000800, 0x00008000, 0x00088888 };
static hkUint32 s_digit3[7] = { 0x00088880, 0x00000008, 0x00000008, 0x00000888, 0x00000008, 0x00000008, 0x00088880 };
static hkUint32 s_digit4[7] = { 0x00000080, 0x00000880, 0x00008080, 0x00008080, 0x00088888, 0x00000080, 0x00000080 };
static hkUint32 s_digit5[7] = { 0x00008888, 0x00008000, 0x00008000, 0x00008880, 0x00000008, 0x00000008, 0x00008880 };
static hkUint32 s_digit6[7] = { 0x00000880, 0x00008000, 0x00080000, 0x00080880, 0x00088008, 0x00080008, 0x00008880 };
static hkUint32 s_digit7[7] = { 0x00088888, 0x00000008, 0x00000080, 0x00000800, 0x00008000, 0x00008000, 0x00008000 };
static hkUint32 s_digit8[7] = { 0x00008880, 0x00080008, 0x00080008, 0x00008880, 0x00080008, 0x00080008, 0x00008880 };
static hkUint32 s_digit9[7] = { 0x00008880, 0x00080008, 0x00080008, 0x00008888, 0x00000008, 0x00000080, 0x00088800 };

static hkUint32 * s_digits[10] =
{
    s_digit0, s_digit1, s_digit2, s_digit3, s_digit4,
    s_digit5, s_digit6, s_digit7, s_digit8, s_digit9
};

/* ---------- globals */

char const * const HK_CAPTURE_FRAME_STRING = "Fd";
char const * const HK_CAPTURE_PARAMS_STRING = "Ii";
float hkMonitorStreamAnalyzer::g_lastFrameTime = 16666.6f;

/* ---------- private helpers */

namespace
{
    class Indenter
    {
    public:
        Indenter()
        {
            m_array.reserve(64);
            m_array.pushBack('\0');
        }

        char const * get() const
        {
#line 1659
            HK_ASSERT(0x2d7d3f27, m_array.getSize());
            return m_array.begin();
        }

        void left()
        {
            m_array.popBack();
            m_array.popBack();
            m_array.back() = '\0';
        }

        void right()
        {
            m_array.back() = ' ';
            m_array.pushBack(' ');
            m_array.pushBack('\0');
        }

        void clear()
        {
            m_array.setSize(1);
            m_array[0] = '\0';
        }

    private:
        hkArray<char, hkContainerDebugAllocator> m_array;
    };
}

static void _byteSwapUint32(unsigned int & val)
{
    union { unsigned int i; char c[4]; } temp, result;
    temp.i = val;
    result.c[0] = temp.c[3];
    result.c[1] = temp.c[2];
    result.c[2] = temp.c[1];
    result.c[3] = temp.c[0];
    val = result.i;
}

static void _byteSwapFloat(float & val)
{
    union { float f; char c[4]; } temp, result;
    temp.f = val;
    result.c[0] = temp.c[3];
    result.c[1] = temp.c[2];
    result.c[2] = temp.c[1];
    result.c[3] = temp.c[0];
    val = result.f;
}

static float __hkMin(float a, float b)
{
    return a < b ? a : b;
}

static float __hkMax(float a, float b)
{
    return a > b ? a : b;
}

static unsigned int hkRoundUpPow2(unsigned int x)
{
    x--;
    x |= x >> 1;
    x |= x >> 2;
    x |= x >> 4;
    x |= x >> 8;
    x |= x >> 16;
    x++;
    return x;
}

static bool hkCompareInfosBySize(hkMonitorStreamAnalyzerPrintByTypeInfo const * a, hkMonitorStreamAnalyzerPrintByTypeInfo const * b)
{
    return (*a) < (*b);
}

static void reduceMainTree(hkMonitorStreamAnalyzer::Node * mainTree, int destTimerId, float smoothingFactor)
{
    mainTree->m_value[destTimerId] *= smoothingFactor;
    mainTree->m_count[destTimerId] = 0;

    for (int i = 0; i < mainTree->m_children.getSize(); ++i)
    {
        reduceMainTree(mainTree->m_children[i], destTimerId, smoothingFactor);
    }
}

static bool findChildWithHint(hkMonitorStreamAnalyzer::Node * parent, char const * name, int & childHint)
{
    if (parent->m_children.getSize() > childHint && hkString::strCmp(parent->m_children[childHint]->m_name, name) == 0)
    {
        return true;
    }

    for (int i = 0; i < parent->m_children.getSize(); ++i)
    {
        if (hkString::strCmp(parent->m_children[i]->m_name, name) == 0)
        {
            childHint = i;
            return true;
        }
    }

    return false;
}

static void mergeSubTree(hkMonitorStreamAnalyzer::Node * mainTree, hkMonitorStreamAnalyzer::Node * subTree, int destTimerId, int sourceTimerId, float smoothingFactor)
{
    if (destTimerId > 6)
    {
#line 477
        HK_WARN_ONCE(0x6945fade, "Only 6 threads are supported at the moment.");
        destTimerId = 6;
    }

    int childHint = 0;
    for (int i = 0; i < subTree->m_children.getSize(); ++i)
    {
        hkMonitorStreamAnalyzer::Node * destChild = HK_NULL;
        hkMonitorStreamAnalyzer::Node * srcChild = subTree->m_children[i];
        if (!findChildWithHint(mainTree, subTree->m_children[i]->m_name, childHint))
        {
            destChild = new hkMonitorStreamAnalyzer::Node(mainTree, srcChild->m_name, srcChild->m_type);
        }
        else
        {
            destChild = mainTree->m_children[childHint];
        }

        destChild->m_value[destTimerId] += (1.0f - smoothingFactor) * srcChild->m_value[sourceTimerId];
        destChild->m_count[destTimerId] = srcChild->m_count[sourceTimerId];

        mergeSubTree(destChild, srcChild, destTimerId, sourceTimerId, smoothingFactor);

        if (childHint < subTree->m_children.getSize() - 1)
        {
            childHint++;
        }
    }
}

static hkMonitorStreamAnalyzer::Node * createNewNode(hkMonitorStreamAnalyzer::Node * parent, char const * name, hkMonitorStreamAnalyzer::Node::NodeType type, bool reuseNodesIfPossible)
{
    if (reuseNodesIfPossible)
    {
        for (int i = 0; parent && name && i < parent->m_children.getSize(); ++i)
        {
            if (parent->m_children[i]->m_name && hkString::strCmp(parent->m_children[i]->m_name, name) == 0)
            {
                return parent->m_children[i];
            }
        }
    }
    return new hkMonitorStreamAnalyzer::Node(parent, name, type);
}

static void hkMakeSum(hkMonitorStreamAnalyzer::Node * dest, hkMonitorStreamAnalyzer::Node const * src)
{
    for (int i = 0; i < 8; ++i)
    {
        dest->m_value[i] += src->m_value[i];
        dest->m_count[i] = static_cast<unsigned short>(dest->m_count[i] + src->m_count[i]);
    }
}

static hkMonitorStreamAnalyzer::Node * hkFindChildByName(hkMonitorStreamAnalyzer::Node * node, char const * name, hkBool returnFirstIfNotFound)
{
    for (int i = 0; i < node->m_children.getSize(); ++i)
    {
        if (hkString::strCmp(name, node->m_children[i]->m_name) == 0)
        {
            return node->m_children[i];
        }
    }
    if (returnFirstIfNotFound && node->m_children.getSize() > 0)
    {
        return node->m_children[0];
    }
    return HK_NULL;
}

static hkMonitorStreamAnalyzer::Node * hkFindNextChildByName(hkMonitorStreamAnalyzer::Node * node, char const * name, hkMonitorStreamAnalyzer::Node const * prev)
{
    int i;
    for (i = 0; i < node->m_children.getSize(); ++i)
    {
        if (node->m_children[i] == prev)
        {
            break;
        }
    }
    for (i++; i < node->m_children.getSize(); ++i)
    {
        if (hkString::strCmp(name, node->m_children[i]->m_name) == 0)
        {
            return node->m_children[i];
        }
    }
    return HK_NULL;
}

static void hkMakeSumRecursive(hkMonitorStreamAnalyzer::Node * dest, hkMonitorStreamAnalyzer::Node * src)
{
    for (int i = 0; i < src->m_children.getSize(); ++i)
    {
        hkMonitorStreamAnalyzer::Node * child = src->m_children[i];
        hkMonitorStreamAnalyzer::Node * found = hkFindChildByName(dest, child->m_name, false);
        if (!found)
        {
            found = new hkMonitorStreamAnalyzer::Node(dest, child->m_name, child->m_type);
        }
        hkMakeSum(found, child);
        hkMakeSumRecursive(found, child);
    }
}

static void hkBuildSizePerName(hkMonitorStreamAnalyzer::Node const * node, hkStringMap<hkMonitorStreamAnalyzerPrintByTypeInfo *> & map)
{
    char const * name = node->m_name;
    hkMonitorStreamAnalyzerPrintByTypeInfo * info = map.getWithDefault(name, HK_NULL);
    if (!info)
    {
        info = new hkMonitorStreamAnalyzerPrintByTypeInfo();
        info->m_name = name;
        map.insert(name, info);
    }

    hkMakeSum(info, node);

    for (int i = 0; i < node->m_children.getSize(); ++i)
    {
        hkMonitorStreamAnalyzer::Node * child = node->m_children[i];
        hkBuildSizePerName(child, map);

        char const * childName = child->m_name;
        hkMonitorStreamAnalyzer::Node * childNode = HK_NULL;
        int k;
        for (k = info->m_children.getSize() - 1; k >= 0; --k)
        {
            childNode = &info->m_children[k];
            if (hkString::strCmp(childName, childNode->m_name) == 0)
            {
                break;
            }
        }
        if (k < 0)
        {
            childNode = new (info->m_children.expandBy(1)) hkMonitorStreamAnalyzer::Node(HK_NULL, childName, hkMonitorStreamAnalyzer::Node::NODE_TYPE_TIMER);
        }
        hkMakeSum(childNode, child);
    }

    if (node->m_parent)
    {
        char const * parentName = node->m_parent->m_name;
        hkMonitorStreamAnalyzer::Node * pInfo = HK_NULL;
        int j;
        for (j = info->m_parents.getSize() - 1; j >= 0; --j)
        {
            pInfo = &info->m_parents[j];
            if (hkString::strCmp(parentName, pInfo->m_name) == 0)
            {
                break;
            }
        }
        if (j < 0)
        {
            pInfo = new (info->m_parents.expandBy(1)) hkMonitorStreamAnalyzer::Node(HK_NULL, parentName, hkMonitorStreamAnalyzer::Node::NODE_TYPE_TIMER);
        }
        hkMakeSum(pInfo, node->m_parent);
    }
}

static void printSingleNodeValues(hkOstream & outstream, float totalTime, hkMonitorStreamAnalyzer::Node const * node)
{
    int count = 0;
    int numActive = 0;
    for (int i = 0; i < 8; ++i)
    {
        if (node->m_count[i] == 0)
        {
            continue;
        }
        numActive++;
        if (node->m_count[i] > count)
        {
            count = node->m_count[i];
        }
    }

    char const * tabs = "\t\t\t";
    char buf[256];
    if (totalTime > 0.0f)
    {
        hkString::snprintf(buf, 200, "%s (%i) %4.1f%%", node->m_name, count, 100.0f * node->m_value[1] / totalTime);
    }
    else
    {
        hkString::snprintf(buf, 200, "%s (%i)", node->m_name, count);
    }
    outstream.printf("%-34s%s", buf, tabs);

    for (int i = 0; i < 8; ++i)
    {
        if (node->m_count[i] == 0)
        {
            continue;
        }
        outstream.printf("% 12.3f: ", node->m_value[i]);
    }
    outstream.printf("\n");
}

static void printStatisticsByType(hkOstream & outstream, hkMonitorStreamAnalyzer::Node * node, float threshold)
{
    hkArray<hkMonitorStreamAnalyzerPrintByTypeInfo *, hkContainerTempAllocator> list;
    {
        hkStringMap<hkMonitorStreamAnalyzerPrintByTypeInfo *> map;

        hkBuildSizePerName(node, map);
        list.reserve(map.getSize());

        for (hkStringMap<hkMonitorStreamAnalyzerPrintByTypeInfo *>::Iterator it = map.getIterator(); map.isValid(it); it = map.getNext(it))
        {
            list.pushBackUnchecked(map.getValue(it));
        }

        hkAlgorithm::quickSort(list.begin(), list.getSize(), hkCompareInfosBySize);
    }

    float totalT = list.back()->m_value[1];

    outstream.printf("\n\n");
    outstream.printf("************************************\n");
    outstream.printf("********** Per Type Times    *******\n");
    outstream.printf("************************************\n");

    for (int i = list.getSize() - 1; i >= 0; --i)
    {
        hkMonitorStreamAnalyzerPrintByTypeInfo const * info = list[i];
        float time = info->m_value[1];
        if (time > totalT * threshold)
        {
            hkMonitorStreamAnalyzer::Node const * base = info;
            outstream.printf("\n");
            outstream.printf("************************************\n\n");
            for (int j = 0; j < info->m_parents.getSize(); ++j)
            {
                outstream.printf("\t\t");
                printSingleNodeValues(outstream, 0.0f, &info->m_parents[j]);
            }
            printSingleNodeValues(outstream, totalT, base);
            for (int j = 0; j < info->m_children.getSize(); ++j)
            {
                outstream.printf("\t\t");
                printSingleNodeValues(outstream, 0.0f, &info->m_children[j]);
            }
        }
        delete info;
    }
}

static void hkWriteRec(hkOstream & outstream, hkMonitorStreamAnalyzer::Node * node, int depth, float scale)
{
    if (depth)
    {
        for (int i = 1; i < depth; ++i)
        {
            outstream.printf("\t");
        }

        int maxCount = 0;
        int numActive = 0;
        for (int i = 0; i < 8; ++i)
        {
            if (node->m_count[i] == 0)
            {
                continue;
            }
            numActive++;
            if (node->m_count[i] > maxCount)
            {
                maxCount = node->m_count[i];
            }
        }

        char buf[256];
        hkString::snprintf(buf, 200, "%s(%i)", node->m_name, maxCount);
        if (maxCount <= 1)
        {
            hkString::snprintf(buf, 200, "%s", node->m_name);
        }
        else if (scale == 1.0f)
        {
            hkString::snprintf(buf, 200, "%s (%i)", node->m_name, maxCount);
        }
        else
        {
            hkString::snprintf(buf, 200, "%s (%4.1f)", node->m_name, maxCount * scale);
        }
        outstream.printf("%-32s", buf);

        for (int i = 5; i < 8; ++i)
        {
            outstream.printf("\t");
        }

        if (numActive > 0)
        {
            int remaining = numActive;
            for (int i = 0; i < 8; ++i)
            {
                int cnt = node->m_count[i];
                if (cnt == 0)
                {
                    continue;
                }
                float value = node->m_value[i] * scale;
                if (cnt < maxCount)
                {
                    value *= float(maxCount) / float(cnt);
                }
                remaining--;
                if (remaining)
                {
                    outstream.printf("% 12.3f: ", value);
                }
                else
                {
                    outstream.printf("% 12.3f\n", value);
                }
            }
        }
        else
        {
            outstream.printf("% 12.3f\n", 0.0);
        }
    }

    for (int i = 0; i < node->m_children.getSize(); ++i)
    {
        hkWriteRec(outstream, node->m_children[i], depth + 1, scale);
    }
}

static hkMonitorStreamAnalyzer::Node * findChildNode(hkMonitorStreamAnalyzer::Node * parent, double sampleTime, int timerIndex)
{
    int low = 0;
    int high = parent->m_children.getSize();
    while (high - low > 2)
    {
        int mid = (high + low) >> 1;
        hkMonitorStreamAnalyzer::Node * midNode = parent->m_children[mid];
        if (midNode->m_type == hkMonitorStreamAnalyzer::Node::NODE_TYPE_SINGLE)
        {
            break;
        }
        if (midNode->m_absoluteStartTime > sampleTime)
        {
            high = mid;
        }
        else
        {
            low = mid;
        }
    }

    for (int i = low; i < high; ++i)
    {
        hkMonitorStreamAnalyzer::Node * child = parent->m_children[i];
        if (child->m_type == hkMonitorStreamAnalyzer::Node::NODE_TYPE_SINGLE)
        {
            continue;
        }
        double endTime = child->m_absoluteStartTime + child->m_value[timerIndex];
        if (sampleTime <= endTime)
        {
            if (sampleTime >= child->m_absoluteStartTime)
            {
                return child;
            }
            return HK_NULL;
        }
    }

    return HK_NULL;
}

static hkMonitorStreamAnalyzer::Node * getNodeAtSample(hkMonitorStreamAnalyzer::Node * currentNode, hkMonitorStreamAnalyzer::Node * lastNode, double sampleTime, int timerIndex)
{
#line 1864
    HK_ASSERT(0x43cedd3e, currentNode->m_absoluteStartTime <= sampleTime);

    if (lastNode)
    {
        double endTime = lastNode->m_absoluteStartTime + lastNode->m_value[timerIndex];
        if (sampleTime <= endTime)
        {
            currentNode = lastNode;
        }
    }

    while (currentNode)
    {
        hkMonitorStreamAnalyzer::Node * child = findChildNode(currentNode, sampleTime, timerIndex);
        if (child)
        {
            currentNode = child;
            continue;
        }
        break;
    }

    return currentNode;
}

static void drawDigit(int digit, int height, int width, int * texture)
{
    unsigned int * rows = s_digits[digit];
    for (int y = 0; y < 8; ++y)
    {
        for (int x = 0; x < 7; ++x)
        {
            if ((rows[6 - x] << (y * 4)) & 0xf0000000)
            {
                texture[y + x * width] = 0xff000000;
            }
        }
    }
}

static void drawNumber(int number, int height, int width, int * texture)
{
    int x = 0;
    for (int div = 1000; div >= 1; div /= 10)
    {
        int digit = (number / div) % 10;
        drawDigit(digit, height, width, texture + x);
        x += 7;
    }
}

static void outputStatsForFrame(hkMonitorStreamAnalyzer::Node * frame, float startTime, float sampleStep, int numSamples, hkArray<hkMonitorStreamAnalyzer::Node *> & nodesOut, int timerIndex)
{
    hkMonitorStreamAnalyzer::Node * childNode = frame->m_children[0];
    hkMonitorStreamAnalyzer::Node * last = frame->m_children.back();
    double first = childNode->m_absoluteStartTime - startTime;
    double curTime = 0.0;
    int remaining = numSamples;
    while (remaining && first > curTime)
    {
        curTime += sampleStep;
        hkMonitorStreamAnalyzer::Node * nullNode = HK_NULL;
        nodesOut.pushBack(nullNode);
        remaining--;
    }

    double endOffset = last->m_absoluteStartTime + last->m_value[timerIndex] - startTime;
    frame->m_absoluteStartTime = childNode->m_absoluteStartTime;
    frame->m_value[timerIndex] = float((endOffset + startTime) - frame->m_absoluteStartTime + 1.0);

    hkMonitorStreamAnalyzer::Node * nextNode = HK_NULL;
    while (remaining && endOffset > curTime)
    {
        nextNode = getNodeAtSample(frame, nextNode, curTime + startTime, timerIndex);
        if (nextNode)
        {
            nodesOut.pushBack(nextNode);
        }
        curTime += sampleStep;
        remaining--;
    }
}

static void drawStatistics(hkMonitorStreamFrameInfo & info, int frameIndex, hkArrayBase<hkMonitorStreamAnalyzer::Node *> const & frameNodes, int * texture, int height, hkMonitorStreamColorTable & colorTable, int width, int drawWidth, float maxFrameTime, float startTime, hkPointerMap<char const *, int> & missingTimers)
{
    hkPointerMap<char const *, int> colorMap;
    float sampleStep = maxFrameTime / float(drawWidth);
    hkArray<hkMonitorStreamAnalyzer::Node *> sampledList;
    sampledList.reserveExactly(drawWidth);

    if (frameNodes[frameIndex]->m_children.getSize() > 0)
    {
        sampledList.clear();
#line 2263
        HK_ASSERT2(0x8f258165, info.m_absoluteTimeCounter != hkMonitorStreamFrameInfo::ABSOLUTE_TIME_NOT_TIMED, "You cannot draw statistics unless one of your timers is absolute time");
        int timerIndex = (info.m_absoluteTimeCounter == hkMonitorStreamFrameInfo::ABSOLUTE_TIME_TIMER_0) ? info.m_indexOfTimer0 : info.m_indexOfTimer1;
        outputStatsForFrame(frameNodes[frameIndex], startTime, sampleStep, drawWidth, sampledList, timerIndex);

        int numSampled = sampledList.getSize();
        for (int x = 0; x < numSampled && x < drawWidth; ++x)
        {
            int color = -1;
            if (sampledList[x])
            {
                hkMonitorStreamAnalyzer::Node * n = sampledList[x];
                while (n)
                {
                    char const * name = n->m_name;
                    if (colorMap.get(name, &color) == HK_FAILURE)
                    {
                        if (missingTimers.get(name, &color) != HK_FAILURE)
                        {
                            n = n->m_parent;
                            continue;
                        }
                        {
                            bool found = false;
                            for (int c = 0; c < colorTable.m_colorPairs.getSize(); ++c)
                            {
                                if (hkString::strCasecmp(colorTable.m_colorPairs[c].m_colorName, name) == 0)
                                {
                                    color = colorTable.m_colorPairs[c].m_color;
                                    found = true;
                                    break;
                                }
                            }
                            if (found)
                            {
                                colorMap.insert(name, color);
                                break;
                            }
                            else
                            {
                                missingTimers.insert(name, color);
                                n = n->m_parent;
                            }
                        }
                    }
                    else
                    {
                        break;
                    }
                }
            }

            for (int y = 0; y < height; ++y)
            {
                texture[y * width + x] = color;
            }
        }
    }
}

static hkMonitorStreamAnalyzer::Node * getNodeSampledAtTick(hkMonitorStreamFrameInfo & info, int frameIndex, int sampleX, hkArrayBase<hkMonitorStreamAnalyzer::Node *> const & frameNodes, int drawWidth, float maxFrameTime, float startTime)
{
    float dt = maxFrameTime / float(drawWidth);
    hkArray<hkMonitorStreamAnalyzer::Node *> samples;
    samples.reserveExactly(drawWidth);
    hkMonitorStreamAnalyzer::Node * res = HK_NULL;

    if (frameNodes[frameIndex]->m_children.getSize() > 0)
    {
        samples.clear();
#line 2220
        HK_ASSERT2(0x8f258165, info.m_absoluteTimeCounter != hkMonitorStreamFrameInfo::ABSOLUTE_TIME_NOT_TIMED, "You cannot draw statistics unless one of your timers is absolute time");
        int timerIndex = (info.m_absoluteTimeCounter == hkMonitorStreamFrameInfo::ABSOLUTE_TIME_TIMER_0) ? info.m_indexOfTimer0 : info.m_indexOfTimer1;
        outputStatsForFrame(frameNodes[frameIndex], startTime, dt, drawWidth, samples, timerIndex);

        int numSampled = samples.getSize();
        if (sampleX < numSampled)
        {
            res = samples[sampleX];
        }
    }

    return res;
}

static bool saveToTGA(int * pixels, hkOstream & outStream, int width, int height)
{
    unsigned char header[18];
    hkString::memSet(header, 0, sizeof(header));
    header[2] = 2;
    *reinterpret_cast<unsigned short *>(&header[14]) = static_cast<unsigned short>(((height & 0xff) << 8) | ((height & 0xff00) >> 8));
    *reinterpret_cast<unsigned short *>(&header[12]) = static_cast<unsigned short>(((width & 0xff) << 8) | ((width & 0xff00) >> 8));

    for (int y = 0; y < height; ++y)
    {
        for (int x = 0; x < width; ++x)
        {
            unsigned char * data = reinterpret_cast<unsigned char *>(&pixels[y * width + x]);
            unsigned char r = data[0];
            unsigned char g = data[1];
            unsigned char b = data[2];
            unsigned char a = data[3];
            data[0] = a;
            data[1] = b;
            data[2] = g;
            data[3] = r;
        }
    }

    header[16] = 32;
    outStream.write(reinterpret_cast<char const *>(header), sizeof(header));
    outStream.write(reinterpret_cast<char const *>(pixels), height * width * 4);
    return true;
}

/* ---------- public code */

hkMonitorStreamStringMap::hkMonitorStreamStringMap()
{
}

hkMonitorStreamStringMap::hkMonitorStreamStringMap(hkFinishLoadedObjectFlag flag)
    : m_map(flag)
{
}

hkMonitorStreamStringMap::StringMap::StringMap()
{
}

hkMonitorStreamStringMap::StringMap::StringMap(hkFinishLoadedObjectFlag flag)
    : m_string(flag)
{
}

hkMonitorStreamAnalyzer::Node::Node(Node * parent, char const * name, NodeType type)
    : m_parent(parent)
    , m_name(name)
    , m_userFlags(0)
    , m_type(type)
{
    if (parent)
    {
        parent->m_children.pushBack(this);
    }
    for (int i = 0; i < 8; ++i)
    {
        m_value[i] = 0.0f;
        m_count[i] = 0;
    }
    m_absoluteStartTime = 0.0;
}

hkMonitorStreamAnalyzer::Node::~Node()
{
    for (int i = 0; i < m_children.getSize(); ++i)
    {
        delete m_children[i];
    }
    m_children.clear();
}

char * hkMonitorStreamAnalyzer::getStreamBegin()
{
    if (m_data.getSize() == 0)
    {
        return HK_NULL;
    }
    else
    {
        return &m_data[0];
    }
}

hkMonitorStreamAnalyzer::hkMonitorStreamAnalyzer(int maxMemorySize, int numThreads, int numSpus)
{
    g_lastFrameTime = 16666.6f;
    m_data.reserve(maxMemorySize);
    m_nodeIdForFrameOverview = "Physics";
    resetNumThreads(numThreads, numSpus);
}

void hkMonitorStreamAnalyzer::resetNumThreads(int numThreads, int numSpus)
{
    m_frameInfos.setSize(numThreads + numSpus);
    m_numSpus = numSpus;
    m_numThreads = numThreads;
    reset();
#line 98
    HK_ASSERT2(0x9876fa45, numThreads + numSpus > 0 && numThreads + numSpus <= 8, "Num threads out of bounds");
}

void hkMonitorStreamAnalyzer::reset()
{
    m_data.clear();
    for (int i = 0; i < m_frameInfos.getSize(); ++i)
    {
        m_frameInfos[i].clear();
    }
}

hkMonitorStreamFrameInfo::hkMonitorStreamFrameInfo()
    : m_heading("Unknown Heading")
    , m_indexOfTimer0(0)
    , m_indexOfTimer1(1)
    , m_absoluteTimeCounter(ABSOLUTE_TIME_TIMER_0)
    , m_timerFactor0(1.0f)
    , m_timerFactor1(1.0f)
    , m_threadId(0)
    , m_frameStreamStart(0)
    , m_frameStreamEnd(0)
{
}

void hkMonitorStreamAnalyzer::applyStringMap(char const * frameStart, char const * frameEnd, hkPointerMap<void const *, char const *> const & map, hkBool endianSwap)
{
    char const * cur = frameStart;
    char const * end = frameEnd;
    while (cur < end)
    {
        hkMonitorStream::Command * com = const_cast<hkMonitorStream::Command *>(reinterpret_cast<hkMonitorStream::Command const *>(cur));
        if (!endianSwap && reinterpret_cast<unsigned int>(com->m_commandAndMonitor) < 10)
        {
            hkMonitorStream::Command const * c = com;
            cur = reinterpret_cast<char const *>(c + 1);
            continue;
        }
        else if (endianSwap)
        {
            unsigned int * ptr = reinterpret_cast<unsigned int *>(com);
            unsigned int raw = *ptr;
            _byteSwapUint32(raw);
            if (raw < 10)
            {
                *ptr = raw;
                cur = reinterpret_cast<char const *>(ptr + 1);
                continue;
            }
        }

        hkResult res = map.get(com->m_commandAndMonitor, &com->m_commandAndMonitor);
        if (res == HK_FAILURE)
        {
#line 201
            HK_WARN(0x00032154, "Got an unknown string in the command stream. Abortring.");
            return;
        }

        switch (com->m_commandAndMonitor[0])
        {
        case 'T':
        case 'E':
        case 'S':
        case 'l':
        {
            hkMonitorStream::TimerCommand * tc = reinterpret_cast<hkMonitorStream::TimerCommand *>(const_cast<char *>(cur));
            cur = reinterpret_cast<char const *>(tc + 1);
            if (endianSwap)
            {
                _byteSwapUint32(tc->m_time0);
                _byteSwapUint32(tc->m_time1);
            }
            break;
        }
        case 'O':
        {
            hkMonitorStream::TimerBeginObjectNameCommand * tc = reinterpret_cast<hkMonitorStream::TimerBeginObjectNameCommand *>(const_cast<char *>(cur));
            cur = reinterpret_cast<char const *>(tc + 1);
            hkResult res2 = map.get(tc->m_objectName, &tc->m_objectName);
#line 230
            HK_ASSERT(0x3d5cd8de, res2 != HK_FAILURE);
            if (endianSwap)
            {
                _byteSwapUint32(tc->m_time0);
                _byteSwapUint32(tc->m_time1);
            }
            break;
        }
        case 'L':
        {
            hkMonitorStream::TimerBeginListCommand * tc = reinterpret_cast<hkMonitorStream::TimerBeginListCommand *>(const_cast<char *>(cur));
            cur = reinterpret_cast<char const *>(tc + 1);
            hkResult res2 = map.get(tc->m_firstSplit, &tc->m_firstSplit);
#line 248
            HK_ASSERT(0x4bf11ff3, res2 != HK_FAILURE);
            if (endianSwap)
            {
                _byteSwapUint32(tc->m_time0);
                _byteSwapUint32(tc->m_time1);
            }
            break;
        }
        case 'M':
        {
            hkMonitorStream::AddValueCommand * ac = reinterpret_cast<hkMonitorStream::AddValueCommand *>(const_cast<char *>(cur));
            cur = reinterpret_cast<char const *>(ac + 1);
            if (endianSwap)
            {
                _byteSwapFloat(ac->m_value);
            }
            break;
        }
        case 'P':
        case 'p':
        {
            hkMonitorStream::Command * c = reinterpret_cast<hkMonitorStream::Command *>(const_cast<char *>(cur));
            cur = reinterpret_cast<char const *>(c + 1);
            break;
        }
        case 'N':
        case 'F':
        {
            hkMonitorStream::Command * c = reinterpret_cast<hkMonitorStream::Command *>(const_cast<char *>(cur));
            cur = reinterpret_cast<char const *>(c + 1);
            break;
        }
        default:
        {
#line 287
            HK_ASSERT2(0x3f2fecd9, 0, "Inconsistent Monitor capture data");
            return;
        }
        }
    }
}

void hkMonitorStreamAnalyzer::extractStringMap(char const * frameStart, char const * frameEnd, hkPointerMap<void const *, char const *> & map)
{
    char const * cur = frameStart;
    char const * end = frameEnd;
    while (cur < end)
    {
        hkMonitorStream::Command const * com = reinterpret_cast<hkMonitorStream::Command const *>(cur);
        if (reinterpret_cast<unsigned int>(com->m_commandAndMonitor) < 10)
        {
            hkMonitorStream::Command const * c = com;
            cur = reinterpret_cast<char const *>(c + 1);
            continue;
        }

        char const * str = com->m_commandAndMonitor;
        map.insert(str, str);

        switch (com->m_commandAndMonitor[0])
        {
        case 'T':
        case 'E':
        case 'S':
        case 'l':
        {
            hkMonitorStream::TimerCommand const * tc = reinterpret_cast<hkMonitorStream::TimerCommand const *>(cur);
            cur = reinterpret_cast<char const *>(tc + 1);
            break;
        }
        case 'O':
        {
            hkMonitorStream::TimerBeginObjectNameCommand const * tc = reinterpret_cast<hkMonitorStream::TimerBeginObjectNameCommand const *>(cur);
            map.insert(tc->m_objectName, tc->m_objectName);
            cur = reinterpret_cast<char const *>(tc + 1);
            break;
        }
        case 'L':
        {
            hkMonitorStream::TimerBeginListCommand const * tc = reinterpret_cast<hkMonitorStream::TimerBeginListCommand const *>(cur);
            map.insert(tc->m_firstSplit, tc->m_firstSplit);
            cur = reinterpret_cast<char const *>(tc + 1);
            break;
        }
        case 'M':
        {
            hkMonitorStream::AddValueCommand const * ac = reinterpret_cast<hkMonitorStream::AddValueCommand const *>(cur);
            cur = reinterpret_cast<char const *>(ac + 1);
            break;
        }
        case 'P':
        case 'p':
        case 'N':
        {
            hkMonitorStream::Command const * c = reinterpret_cast<hkMonitorStream::Command const *>(cur);
            cur = reinterpret_cast<char const *>(c + 1);
            break;
        }
        default:
        {
#line 354
            HK_ASSERT2(0x5120d10a, 0, "Inconsistent Monitor capture data");
            return;
        }
        }
    }
}

hkBool hkMonitorStreamAnalyzer::captureFrameDetails(char const * monitorStreamBegin, char const * monitorStreamEnd, hkMonitorStreamFrameInfo & info)
{
    int nBytes = int(monitorStreamEnd - monitorStreamBegin);
    if (m_data.getCapacity() - m_data.getSize() < nBytes)
    {
#line 366
        HK_WARN_ONCE(0x98efaed7, "Out of memory in the monitor stream analyzer. Timer data will not be captured");
        return false;
    }

#line 370
    HK_ASSERT2(0xaceca543, info.m_threadId < m_frameInfos.getSize(), "hkMonitorStreamAnalyzer not initialized to the correct number of threads.");

    hkMonitorStreamFrameInfo & entry = m_frameInfos[info.m_threadId].expandOne();
    entry = info;
    entry.m_frameStreamStart = m_data.getSize();
    entry.m_frameStreamEnd = entry.m_frameStreamStart + nBytes;
    char * dest = m_data.expandByUnchecked(nBytes);
    hkString::memCpy(dest, monitorStreamBegin, nBytes);
    return true;
}

void hkMonitorStreamAnalyzer::Node::setTimers(hkMonitorStreamFrameInfo const & frameInfo, hkMonitorStream::TimerCommand const & start, hkMonitorStream::TimerCommand const & end)
{
    int tid0 = frameInfo.m_indexOfTimer0;
    if (tid0 >= 0 && tid0 < 8)
    {
        m_value[tid0] += frameInfo.m_timerFactor0 * float(end.m_time0 - start.m_time0);
        m_count[tid0] += 1;
    }

    int tid1 = frameInfo.m_indexOfTimer1;
    if (tid1 >= 0 && tid1 < 8)
    {
        m_value[tid1] += frameInfo.m_timerFactor1 * float(end.m_time1 - start.m_time1);
        m_count[tid1] += 1;
    }

    if (frameInfo.m_absoluteTimeCounter == hkMonitorStreamFrameInfo::ABSOLUTE_TIME_TIMER_0)
    {
        m_absoluteStartTime = frameInfo.m_timerFactor0 * double(start.m_time0);
    }
    else if (frameInfo.m_absoluteTimeCounter == hkMonitorStreamFrameInfo::ABSOLUTE_TIME_TIMER_1)
    {
        m_absoluteStartTime = frameInfo.m_timerFactor1 * double(start.m_time1);
    }
}

void hkMonitorStreamAnalyzer::mergeTreesForCombinedThreadSummary(Node * mainTree, Node * subTree, int destTimerId, int sourceTimerId, float smoothingFactor)
{
    reduceMainTree(mainTree, destTimerId, smoothingFactor);
    mergeSubTree(mainTree, subTree, destTimerId, sourceTimerId, smoothingFactor);
}

hkMonitorStreamAnalyzer::Node * hkMonitorStreamAnalyzer::navigateMonitors(CursorKeys const & keys, Node * activeNodeIn)
{
    Node * activeNode = activeNodeIn;
    if (!activeNode)
    {
        return HK_NULL;
    }

    if (keys.m_upPressed)
    {
        Node * newNode = activeNode->m_parent->m_children[0];
        if (newNode != activeNode)
        {
            for (int i = 0; i < activeNode->m_parent->m_children.getSize(); ++i)
            {
                if (activeNode->m_parent->m_children[i] == activeNode)
                {
                    newNode = activeNode->m_parent->m_children[i - 1];
                    break;
                }
            }
            while (true)
            {
                if (newNode->m_children.getSize() > 0 && (newNode->m_userFlags & 1))
                {
                    newNode = newNode->m_children[newNode->m_children.getSize() - 1];
                    continue;
                }
                break;
            }
            activeNode = newNode;
        }
        else if (activeNode->m_parent->m_parent)
        {
            activeNode = activeNode->m_parent;
        }
    }

    if (keys.m_downPressed)
    {
        Node * cur = activeNode;
        if (cur->m_children.getSize() > 0 && (cur->m_userFlags & 1))
        {
            activeNode = cur->m_children[0];
        }
        else
        {
            bool found = false;
            while (!found)
            {
                for (int i = 0; i < cur->m_parent->m_children.getSize(); ++i)
                {
                    if (cur->m_parent->m_children[i] == cur && i < cur->m_parent->m_children.getSize() - 1)
                    {
                        activeNode = cur->m_parent->m_children[i + 1];
                        found = true;
                        break;
                    }
                }
                if (!found && cur->m_parent->m_parent)
                {
                    cur = cur->m_parent;
                    continue;
                }
                break;
            }
        }
    }

    if (keys.m_leftPressed)
    {
        if (activeNode->m_userFlags & 1)
        {
            activeNode->m_userFlags &= ~1u;
        }
        else if (activeNode->m_parent->m_parent)
        {
            activeNode = activeNode->m_parent;
            activeNode->m_userFlags &= ~1u;
        }
    }

    if (keys.m_rightPressed)
    {
        if (!(activeNode->m_userFlags & 1))
        {
            activeNode->m_userFlags |= 1u;
        }
        activeNode->m_userFlags |= 1u;
    }

    return activeNode;
}

int hkMonitorStreamAnalyzer::findMaxTimerNameIndent(Node * node, int recursionDepth, int spacing, bool displayPartialTree)
{
    int maxIndent = spacing * recursionDepth + hkString::strLen(node->m_name) + 8;
    if (!displayPartialTree || (node->m_userFlags & 1))
    {
        for (int i = 0; i < node->m_children.getSize(); ++i)
        {
            int childIndent = findMaxTimerNameIndent(node->m_children[i], recursionDepth + 1, spacing, displayPartialTree);
            if (childIndent > maxIndent)
            {
                maxIndent = childIndent;
            }
        }
    }
    return maxIndent;
}

void hkMonitorStreamAnalyzer::showCombinedThreadSummaryRec(hkOstream & os, Node * node, int recursionDepth, int numThreads, int numSpus, CombinedThreadSummaryOptions const & options)
{
    hkArray<char> line;
    hkOstream lineStream(line);
    int numAllThreads = numThreads + numSpus;

    if (recursionDepth)
    {
        if (options.m_displayPartialTree)
        {
            lineStream << ((options.m_activeNode == node) ? options.m_rightArrowChar : ' ');
        }

        int nSpaces = options.m_tabSpacingForTimerNames * (recursionDepth - 1);
        for (int i = 0; i < nSpaces; ++i)
        {
            lineStream << ' ';
        }

        if (options.m_displayPartialTree)
        {
            if (node->m_children.getSize() > 0)
            {
                lineStream << ((node->m_userFlags & 1) ? options.m_downArrowChar : options.m_rightArrowChar);
            }
            else
            {
                lineStream << ' ';
            }
        }

        int count = 0;
        for (int i = 0; i < numAllThreads; ++i)
        {
            count += node->m_count[i];
        }

        lineStream.printf("%s (%i) ", node->m_name, count);

        float totalCpu = 0.0f;
        int countCpu = 0;
        float spuTotal = 0.0f;
        int totalSpuCount = 0;

        for (int i = 0; i < numAllThreads; ++i)
        {
            int pad = (options.m_indentationToFirstTimerValue + options.m_timerColumnWidth * i + options.m_tabSpacingForTimerValues * (recursionDepth - 1)) - line.getSize();
            for (int j = 0; j < pad; ++j)
            {
                lineStream << ' ';
            }
            lineStream.printf("%-6.3f (%i)", node->m_value[i], node->m_count[i]);
            if (i < numThreads)
            {
                totalCpu += node->m_value[i];
                countCpu += node->m_count[i];
            }
            else
            {
                spuTotal += node->m_value[i];
                totalSpuCount += node->m_count[i];
            }
        }

        int colIndex = numAllThreads;
        if (numThreads > 1)
        {
            int pad = (options.m_indentationToFirstTimerValue + options.m_timerColumnWidth * numAllThreads + options.m_tabSpacingForTimerValues * (recursionDepth - 1)) - line.getSize();
            for (int j = 0; j < pad; ++j)
            {
                lineStream << ' ';
            }
            colIndex++;
            lineStream.printf("%-6.3f (%i)", totalCpu / float(numThreads), countCpu);
        }

        if (numSpus > 1)
        {
            int pad = (options.m_indentationToFirstTimerValue + options.m_timerColumnWidth * colIndex + options.m_tabSpacingForTimerValues * (recursionDepth - 1)) - line.getSize();
            for (int j = 0; j < pad; ++j)
            {
                lineStream << ' ';
            }
            lineStream.printf("%-6.3f (%i)", spuTotal / float(numSpus), totalSpuCount);
        }

        os << line.begin();
        os << '\n';
    }

    if (!options.m_displayPartialTree || (node->m_userFlags & 1))
    {
        for (int i = 0; i < node->m_children.getSize(); ++i)
        {
            showCombinedThreadSummaryRec(os, node->m_children[i], recursionDepth + 1, numThreads, numSpus, options);
        }
    }
}

hkMonitorStreamAnalyzer::Node * hkMonitorStreamAnalyzer::makeStatisticsTreeForSingleFrame(char const * frameStart, char const * frameEnd, hkMonitorStreamFrameInfo const & info, char const * rootNodeName, hkBool reuseNodesIfPossible)
{
    char const * cmdPtr = frameStart;
    Node * currentNode = new Node(HK_NULL, rootNodeName, Node::NODE_TYPE_DIRECTORY);
    Node * rootNode = currentNode;

    hkInplaceArray<hkMonitorStream::TimerCommand, 16> timerStack;
    hkInplaceArray<hkMonitorStream::TimerCommand, 16> debugMismatchCheckerTimerStack;

    while (cmdPtr < frameEnd)
    {
        hkMonitorStream::Command const * com = reinterpret_cast<hkMonitorStream::Command const *>(cmdPtr);
        if (reinterpret_cast<unsigned int>(com->m_commandAndMonitor) < 10)
        {
            hkMonitorStream::Command const * c = com;
            cmdPtr = reinterpret_cast<char const *>(c + 1);
            continue;
        }

        char const * name = reinterpret_cast<hkMonitorStream::Command const *>(cmdPtr)->m_commandAndMonitor;
        switch (name[0])
        {
        case 'T':
        {
            currentNode = createNewNode(currentNode, name + 2, Node::NODE_TYPE_TIMER, reuseNodesIfPossible);
            hkMonitorStream::TimerCommand const * tc = reinterpret_cast<hkMonitorStream::TimerCommand const *>(cmdPtr);
            timerStack.pushBack(*tc);
            debugMismatchCheckerTimerStack.pushBack(*tc);
            cmdPtr = reinterpret_cast<char const *>(tc + 1);
            break;
        }
        case 'E':
        {
            if (timerStack.getSize() == 0)
            {
#line 800
                HK_WARN(0xfafe7975, "Unmatched HK_TIMER_END() macro (with no HK_TIMER_BEGIN()) in timed code");
                return rootNode;
            }
            hkMonitorStream::TimerCommand & startCmd = timerStack[timerStack.getSize() - 1];
            hkMonitorStream::TimerCommand const * end = reinterpret_cast<hkMonitorStream::TimerCommand const *>(cmdPtr);
            if (name[2] != '\0' && hkString::strCmp(startCmd.m_commandAndMonitor + 2, name + 2) != 0)
            {
#line 808
                HK_WARN(0xf03edefe, "Unmatched timercommand: '" << (startCmd.m_commandAndMonitor + 1) << "' =! '" << (name + 1));
                return rootNode;
            }
            currentNode->setTimers(info, startCmd, *end);
            currentNode = currentNode->m_parent;
            timerStack.popBack();
            debugMismatchCheckerTimerStack.setSize(debugMismatchCheckerTimerStack.getSize() - 1);
            cmdPtr = reinterpret_cast<char const *>(end + 1);
            break;
        }
        case 'O':
        {
            hkMonitorStream::TimerBeginObjectNameCommand const * tc = reinterpret_cast<hkMonitorStream::TimerBeginObjectNameCommand const *>(cmdPtr);
            timerStack.pushBack(*tc);
            currentNode = createNewNode(currentNode, tc->m_objectName, Node::NODE_TYPE_TIMER, reuseNodesIfPossible);
            debugMismatchCheckerTimerStack.pushBack(*tc);
            cmdPtr = reinterpret_cast<char const *>(tc + 1);
            break;
        }
        case 'L':
        {
            hkMonitorStream::TimerBeginListCommand const * listCmd = reinterpret_cast<hkMonitorStream::TimerBeginListCommand const *>(cmdPtr);
            timerStack.pushBack(*listCmd);
            debugMismatchCheckerTimerStack.pushBack(*listCmd);
            currentNode = createNewNode(currentNode, name + 2, Node::NODE_TYPE_TIMER, reuseNodesIfPossible);
            hkMonitorStream::TimerCommand split = *listCmd;
            split.m_commandAndMonitor = listCmd->m_firstSplit;
            timerStack.pushBack(split);
            debugMismatchCheckerTimerStack.pushBack(split);
            currentNode = createNewNode(currentNode, split.m_commandAndMonitor + 2, Node::NODE_TYPE_TIMER, reuseNodesIfPossible);
            cmdPtr = reinterpret_cast<char const *>(listCmd + 1);
            break;
        }
        case 'S':
        {
            if (timerStack.getSize() == 0)
            {
#line 852
                HK_WARN(0xfafe79fa, "Unmatched HK_TIMER_SPLIT_LIST() macro (with no HK_TIMER_BEGIN_LIST()) in timed code");
                return rootNode;
            }
            hkMonitorStream::TimerCommand & startCmd = timerStack[timerStack.getSize() - 1];
            hkMonitorStream::TimerCommand const * end = reinterpret_cast<hkMonitorStream::TimerCommand const *>(cmdPtr);
            currentNode->setTimers(info, startCmd, *end);
            currentNode = createNewNode(currentNode->m_parent, name + 2, Node::NODE_TYPE_TIMER, reuseNodesIfPossible);
            startCmd = *end;
            cmdPtr = reinterpret_cast<char const *>(end + 1);
            break;
        }
        case 'l':
        {
            hkMonitorStream::TimerCommand const * end = reinterpret_cast<hkMonitorStream::TimerCommand const *>(cmdPtr);
            if (timerStack.getSize() <= 1)
            {
#line 869
                HK_WARN(0xfafe79fb, "Unmatched HK_TIMER_END_LIST() macro (with no HK_TIMER_BEGIN_LIST()) in timed code");
                return rootNode;
            }
            hkMonitorStream::TimerCommand & lastSplit = timerStack[timerStack.getSize() - 1];
            if (lastSplit.m_commandAndMonitor[0] != 'S')
            {
#line 876
                HK_WARN(0xf0323454, "Mismatched HK_TIMER_END_LIST()/HK_TIMER_BEGIN_LIST() found. Probably missing a HK_TIMER_BEGIN_LIST() *or* timer '" << (lastSplit.m_commandAndMonitor + 2) << "' has no END macro. Otherwise check debugMismatchCheckerTimerStack in this function for likely culprits.");
                return rootNode;
            }
            currentNode->setTimers(info, lastSplit, *end);
            currentNode = currentNode->m_parent;
            timerStack.popBack();
            debugMismatchCheckerTimerStack.setSize(debugMismatchCheckerTimerStack.getSize() - 1);

            {
                hkMonitorStream::TimerCommand & start = timerStack[timerStack.getSize() - 1];
#line 887
                HK_ASSERT2(0xf0323454, start.m_commandAndMonitor[0] == 'L', "Mismatched HK_TIMER_END_LIST()/HK_TIMER_BEGIN_LIST() found. Probably missing a HK_TIMER_BEGIN_LIST() *or* timer '" << (start.m_commandAndMonitor + 2) << "' has no END macro. Otherwise check debugMismatchCheckerTimerStack in this function for likely culprits.");
                currentNode->setTimers(info, start, *end);
                currentNode = currentNode->m_parent;
                timerStack.popBack();
                debugMismatchCheckerTimerStack.setSize(debugMismatchCheckerTimerStack.getSize() - 1);
                cmdPtr = reinterpret_cast<char const *>(end + 1);
            }
            break;
        }
        case 'M':
        {
            hkMonitorStream::AddValueCommand const * addCmd = reinterpret_cast<hkMonitorStream::AddValueCommand const *>(cmdPtr);
            Node * n = createNewNode(currentNode, name + 2, Node::NODE_TYPE_SINGLE, reuseNodesIfPossible);
            n->m_value[0] += addCmd->m_value;
            n->m_count[0] += 1;
            cmdPtr = reinterpret_cast<char const *>(addCmd + 1);
            break;
        }
        case 'P':
        {
            hkMonitorStream::Command const * c = reinterpret_cast<hkMonitorStream::Command const *>(cmdPtr);
            currentNode = createNewNode(currentNode, name + 2, Node::NODE_TYPE_DIRECTORY, reuseNodesIfPossible);
            cmdPtr = reinterpret_cast<char const *>(c + 1);
            break;
        }
        case 'p':
        {
            hkMonitorStream::Command const * c = reinterpret_cast<hkMonitorStream::Command const *>(cmdPtr);
            currentNode = currentNode->m_parent;
            if (!currentNode)
            {
#line 918
                HK_WARN(0xf023df45, "Mismatched HK_TIMER_POP() function");
                return rootNode;
            }
            cmdPtr = reinterpret_cast<char const *>(c + 1);
            break;
        }
        case 'F':
        {
#line 926
            HK_ASSERT(0x39129e52, 0);
            break;
        }
        case 'N':
        {
            hkMonitorStream::Command const * c = reinterpret_cast<hkMonitorStream::Command const *>(cmdPtr);
            cmdPtr = reinterpret_cast<char const *>(c + 1);
            break;
        }
        case 'm':
        {
            hkMonitorStream::MemoryCommand const * mc = reinterpret_cast<hkMonitorStream::MemoryCommand const *>(cmdPtr);
            cmdPtr = reinterpret_cast<char const *>(mc + 1);
            break;
        }
        default:
        {
#line 943
            HK_WARN(0x3d7745e3, "Inconsistent Monitor capture data");
            return rootNode;
        }
        }
    }

    if (timerStack.getSize() != 0)
    {
#line 950
        HK_WARN(0x3d7745e3, "Inconsistent Monitor capture data. Probably missing HK_TIMER_END*s eg. for timer '" << (timerStack[timerStack.getSize() - 1].m_commandAndMonitor + 2) << "' Check timerStack in this function for likely culprits.");
    }

    return rootNode;
}

hkMonitorStreamAnalyzer::Node * hkMonitorStreamAnalyzer::makeStatisticsTreeForMultipleFrames(int threadId, hkBool reuseNodesIfPossible)
{
    Node * root = new Node(HK_NULL, "/", Node::NODE_TYPE_DIRECTORY);
    root->m_children.setSize(m_frameInfos[threadId].getSize());

    for (int i = 0; i < m_frameInfos[threadId].getSize(); ++i)
    {
        hkMonitorStreamFrameInfo & info = m_frameInfos[threadId][i];
        char const * frameStart = m_data.begin() + info.m_frameStreamStart;
        char const * frameEnd = m_data.begin() + info.m_frameStreamEnd;
        root->m_children[i] = makeStatisticsTreeForSingleFrame(frameStart, frameEnd, info, info.m_heading, reuseNodesIfPossible);
    }

    return root;
}

void hkMonitorStreamAnalyzer::showCombinedThreadSummaryForSingleFrame(Node * node, int numThreads, int numSpus, hkOstream & os, CombinedThreadSummaryOptions & options)
{
    options.m_indentationToFirstTimerValue = findMaxTimerNameIndent(node, 0, options.m_tabSpacingForTimerNames, options.m_displayPartialTree);
    hkArray<char> line;
    hkOstream lineStream(line);
    lineStream.printf("Timer Name");

    if (numThreads > 1 || numSpus > 0)
    {
        for (int i = 0; i < numThreads; ++i)
        {
            int pad = options.m_indentationToFirstTimerValue + options.m_timerColumnWidth * i - line.getSize();
            for (int j = 0; j < pad; ++j)
            {
                lineStream << ' ';
            }
            lineStream.printf("Thread %d", i);
        }

        for (int i = 0; i < numSpus; ++i)
        {
            int pad = options.m_indentationToFirstTimerValue + options.m_timerColumnWidth * (i + numThreads) - line.getSize();
            for (int j = 0; j < pad; ++j)
            {
                lineStream << ' ';
            }
            lineStream.printf("Spu %d", i);
        }

        int col = numThreads + numSpus;
        if (numThreads > 1)
        {
            int pad = options.m_indentationToFirstTimerValue + options.m_timerColumnWidth * col - line.getSize();
            for (int j = 0; j < pad; ++j)
            {
                lineStream << ' ';
            }
            col++;
            lineStream.printf("Average Cpu");
        }

        if (numSpus > 1)
        {
            int pad = options.m_indentationToFirstTimerValue + options.m_timerColumnWidth * col - line.getSize();
            for (int j = 0; j < pad; ++j)
            {
                lineStream << ' ';
            }
            col++;
            lineStream.printf("Average Spu");
        }
    }

    os << line.begin();
    os.printf("\n\n");
    showCombinedThreadSummaryRec(os, node, 0, numThreads, numSpus, options);
}

void hkMonitorStreamAnalyzer::writeStatisticsDetails(hkOstream & outstream, hkArrayBase<Node *> & nodes, int numThreads, int numSpus, int reportLevel, char const * nodeIdForFrameOverview, bool showMultithreadedSummary)
{
    outstream.printf("Havok version: %s\n", "Havok-7.0.0-r1");
    hkArray<Node *> const & frames = nodes[0]->m_children;
    float totalFrameTime = 0.0f;
    {
        Node sum(HK_NULL, "Sum", Node::NODE_TYPE_DIRECTORY);
        float invNum = 1.0f / float(frames.getSize());

        for (int i = 0; i < frames.getSize(); ++i)
        {
            hkMakeSumRecursive(&sum, frames[i]);
        }

        for (Node * n = hkFindChildByName(&sum, nodeIdForFrameOverview, true); n; n = hkFindNextChildByName(&sum, nodeIdForFrameOverview, n))
        {
            totalFrameTime += n->m_value[0] * invNum;
        }
        if (!(totalFrameTime > 0.0f))
        {
            totalFrameTime = 1000.0f;
        }

        if (reportLevel & REPORT_TOTAL)
        {
            outstream.printf("\n\n");
            outstream.printf("*********************************\n");
            outstream.printf("********** Total Times    *******\n");
            outstream.printf("*********************************\n");
            outstream.printf("Timers are added together\n");
            hkWriteRec(outstream, &sum, 0, invNum);
        }
    }

    if (reportLevel & REPORT_PERFRAME_TIME)
    {
        outstream.printf("\n\n");
        outstream.printf("*********************************\n");
        outstream.printf("********** Per Frame Time *******\n");
        outstream.printf("*********************************\n");
        outstream.printf("Ascii Art all frames overview\n");

        int const barWidth = 40;
        char bar[50];
        hkString::memSet(bar, ' ', barWidth);
        bar[barWidth] = '\0';

        for (int i = 0; i < frames.getSize(); ++i)
        {
            Node * cur = frames[i];
            if (cur->m_children.getSize() == 0)
            {
                continue;
            }
            float frameMs = 0.0f;
            char const * frameName = "Unknown";
            Node * nFound;
            for (nFound = hkFindChildByName(cur, nodeIdForFrameOverview, true); nFound; nFound = hkFindNextChildByName(cur, nodeIdForFrameOverview, nFound))
            {
                frameName = nFound->m_name;
                frameMs += nFound->m_value[0];
            }
            float pctVal = 20.0f * frameMs / totalFrameTime;
            int barCol = int(pctVal);
            if (barCol < 0) barCol = 0;
            if (barCol >= barWidth) barCol = barWidth - 1;

            char * barOut = bar;
            int tabPosIdx;
            for (tabPosIdx = 0; tabPosIdx + 4 < barCol; tabPosIdx += 4)
            {
                *barOut++ = '\t';
            }
            int c;
            for (c = tabPosIdx; c < barCol; ++c)
            {
                *barOut++ = ' ';
            }
            *barOut++ = '#';
            c++;
            tabPosIdx += 4;
            for (; c < tabPosIdx; ++c)
            {
                *barOut++ = ' ';
            }
            for (; tabPosIdx < barWidth; tabPosIdx += 4)
            {
                *barOut++ = '\t';
            }
            *barOut = '\0';
            outstream.printf(bar);
            outstream.printf("%i %-12s %f\n", i, frameName, frameMs);
        }
    }

    if (reportLevel & REPORT_PERFRAME_SUMMARY)
    {
        if (nodes.getSize() == 1 || !showMultithreadedSummary)
        {
            for (int f = 0; f < nodes[0]->m_children.getSize(); ++f)
            {
                for (int t = 0; t < nodes.getSize(); ++t)
                {
                    Node * threadRoot = nodes[t];
                    if (f < threadRoot->m_children.getSize())
                    {
                        Node frameSum(HK_NULL, "Sum", Node::NODE_TYPE_DIRECTORY);
                        hkMakeSumRecursive(&frameSum, threadRoot->m_children[f]);
                        outstream.printf("\n");
                        outstream.printf("****************************************\n");
                        outstream.printf("****** Summary Frame:%i Thread:%i ******\n", f, t);
                        outstream.printf("****************************************\n");
                        outstream.printf("%s\n", threadRoot->m_children[f]->m_name);
                        hkWriteRec(outstream, &frameSum, 0, 1.0f);
                        if (reportLevel & REPORT_PERFRAME_PERTYPE)
                        {
                            printStatisticsByType(outstream, &frameSum, 0.01f);
                        }
                    }
                }
            }
        }
        else
        {
            for (int f = 0; f < nodes[0]->m_children.getSize(); ++f)
            {
                outstream.printf("\n");
                outstream.printf("****************************************\n");
                outstream.printf("****** Summary Frame:%i ******\n", f);
                outstream.printf("****************************************\n");

                hkLocalArray<Node *> sums(nodes.getSize());
                sums.setSize(nodes.getSize());
                for (int t = 0; t < nodes.getSize(); ++t)
                {
                    sums[t] = new Node(HK_NULL, "", Node::NODE_TYPE_DIRECTORY);
                    if (nodes[t]->m_children.getSize() > f)
                    {
                        hkMakeSumRecursive(sums[t], nodes[t]->m_children[f]);
                    }
                }

                CombinedThreadSummaryOptions options;
                options.m_tabSpacingForTimerNames = 4;
                options.m_tabSpacingForTimerValues = 2;
                options.m_timerColumnWidth = 16;
                options.m_displayPartialTree = false;

                for (int t = 1; t < sums.getSize(); ++t)
                {
                    mergeTreesForCombinedThreadSummary(sums[0], sums[t], t, 0, 0.0f);
                }

                showCombinedThreadSummaryForSingleFrame(sums[0], numThreads, numSpus, outstream, options);
                if (reportLevel & REPORT_PERFRAME_PERTYPE)
                {
                    printStatisticsByType(outstream, sums[0], 0.01f);
                }

                for (int t = 0; t < nodes.getSize(); ++t)
                {
                    delete sums[t];
                }
            }
        }
    }

    if (reportLevel & REPORT_PERFRAME_DETAIL)
    {
        for (int f = 0; f < nodes[0]->m_children.getSize(); ++f)
        {
            for (int t = 0; t < nodes.getSize(); ++t)
            {
                Node * threadRoot = nodes[t];
                if (f < threadRoot->m_children.getSize())
                {
                    outstream.printf("\n\n");
                    outstream.printf("***************************************\n");
                    if (t < numThreads)
                    {
                        outstream.printf("***** Details Frame-%i Thread:%i ******\n", f, t);
                    }
                    else
                    {
                        outstream.printf("***** Details Frame-%i Spu:%i ******\n", f, t - numThreads);
                    }
                    outstream.printf("***************************************\n");
                    outstream.printf("%s\n", threadRoot->m_children[f]->m_name);
                    hkWriteRec(outstream, threadRoot->m_children[f], 0, 1.0f);
                }
            }
        }
    }
}

void hkMonitorStreamAnalyzer::writeStatistics(hkOstream & outstream, int reportLevel)
{
    checkAllThreadsCapturedSameNumFrames();
    hkArray<Node *> nodes;
    for (int t = 0; t < m_frameInfos.getSize(); ++t)
    {
        Node * tree = makeStatisticsTreeForMultipleFrames(t, false);
        nodes.pushBack(tree);
    }
    writeStatisticsDetails(outstream, nodes, m_numThreads, m_numSpus, reportLevel, m_nodeIdForFrameOverview, true);
    for (int j = 0; j < nodes.getSize(); ++j)
    {
        delete nodes[j];
    }
}

void hkMonitorStreamAnalyzer::writeRawStatistics(hkOstream & outstream)
{
    checkAllThreadsCapturedSameNumFrames();
    Indenter indenter;
    outstream.printf("StatisticsDumpInfo(num_threads=%i, num_spus=%i, num_frames=%i)\n", m_numThreads, m_numSpus, m_frameInfos[0].getSize());

    for (int t = 0; t < m_frameInfos.getSize(); ++t)
    {
        hkArray<hkMonitorStreamFrameInfo> const & frames = m_frameInfos[t];
        for (int f = 0; f < frames.getSize(); ++f)
        {
            hkMonitorStreamFrameInfo const & info = frames[f];
            outstream.printf("FrameInfo(heading='%s', frame=%i, thread_id=%i, time_counter=%i)\n", info.m_heading, f, info.m_threadId, hkMonitorStreamFrameInfo::AbsoluteTimeCounter(info.m_absoluteTimeCounter));

            char const * cur = m_data.begin() + info.m_frameStreamStart;
            char const * end = m_data.begin() + info.m_frameStreamEnd;
            indenter.clear();

            while (cur < end)
            {
                switch (reinterpret_cast<hkMonitorStream::Command const *>(cur)->m_commandAndMonitor[0])
                {
                case 'T':
                {
                    hkMonitorStream::TimerCommand const * com = reinterpret_cast<hkMonitorStream::TimerCommand const *>(cur);
#line 1709
                    HK_ASSERT(0x70220c6d, com->m_commandAndMonitor[1] == 't');
                    outstream.printf("%sTimerBegin('%s',%u,%u)\n", indenter.get(), com->m_commandAndMonitor + 2, com->m_time0, com->m_time1);
                    indenter.right();
                    cur = reinterpret_cast<char const *>(com + 1);
                    break;
                }
                case 'E':
                {
                    hkMonitorStream::TimerCommand const * com = reinterpret_cast<hkMonitorStream::TimerCommand const *>(cur);
#line 1718
                    HK_ASSERT(0x70220c6d, com->m_commandAndMonitor[1] == 't');
                    indenter.left();
                    outstream.printf("%sTimerEnd('%s',%u,%u)\n", indenter.get(), com->m_commandAndMonitor + 2, com->m_time0, com->m_time1);
                    cur = reinterpret_cast<char const *>(com + 1);
                    break;
                }
                case 'O':
                {
#line 1726
                    HK_ASSERT(0x4eca986c, 0);
                    break;
                }
                case 'L':
                {
                    hkMonitorStream::TimerBeginListCommand const * com = reinterpret_cast<hkMonitorStream::TimerBeginListCommand const *>(cur);
#line 1732
                    HK_ASSERT(0x70220c6d, com->m_commandAndMonitor[1] == 't');
                    outstream.printf("%sTimerBegin('%s', %u, %u)\n", indenter.get(), com->m_commandAndMonitor + 2, com->m_time0, com->m_time1);
#line 1734
                    if (!(com->m_firstSplit[1] == 't') && hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0x70220c6d, "com->m_nameOfFirstSplit[1] == 't'", __FILE_HAVOK__, __LINE__))
                    {
                        __debugbreak();
                    }
                    outstream.printf("%sTimerSplit('%s', %u, %u)\n", indenter.get(), com->m_firstSplit + 2, com->m_time0, com->m_time1);
                    indenter.right();
                    cur = reinterpret_cast<char const *>(com + 1);
                    break;
                }
                case 'S':
                {
                    hkMonitorStream::TimerCommand const * com = reinterpret_cast<hkMonitorStream::TimerCommand const *>(cur);
#line 1743
                    HK_ASSERT(0x70220c6d, com->m_commandAndMonitor[1] == 't');
                    indenter.left();
                    outstream.printf("%sTimerSplit('%s', %u, %u)\n", indenter.get(), com->m_commandAndMonitor + 2, com->m_time0, com->m_time1);
                    indenter.right();
                    cur = reinterpret_cast<char const *>(com + 1);
                    break;
                }
                case 'l':
                {
                    hkMonitorStream::TimerCommand const * com = reinterpret_cast<hkMonitorStream::TimerCommand const *>(cur);
#line 1753
                    HK_ASSERT(0x70220c6d, com->m_commandAndMonitor[1] == 't');
                    indenter.left();
                    outstream.printf("%sTimerEnd('%s', %u, %u)\n", indenter.get(), com->m_commandAndMonitor + 2, com->m_time0, com->m_time1);
                    cur = reinterpret_cast<char const *>(com + 1);
                    break;
                }
                case 'M':
                {
                    hkMonitorStream::AddValueCommand const * ac = reinterpret_cast<hkMonitorStream::AddValueCommand const *>(cur);
                    outstream.printf("%sAddValue(%s,%f)\n", indenter.get(), ac->m_commandAndMonitor + 1, ac->m_value);
                    cur = reinterpret_cast<char const *>(ac + 1);
                    break;
                }
                case 'P':
                {
#line 1768
                    HK_ASSERT(0x7a28795d, 0);
                    break;
                }
                case 'p':
                {
#line 1773
                    HK_ASSERT(0x43e6b574, 0);
                    break;
                }
                case 'F':
                {
#line 1778
                    HK_ASSERT(0x79d692f3, 0);
                    break;
                }
                case 'N':
                {
                    hkMonitorStream::Command const * c = reinterpret_cast<hkMonitorStream::Command const *>(cur);
                    cur = reinterpret_cast<char const *>(c + 1);
                    break;
                }
                case 'm':
                {
                    hkMonitorStream::MemoryCommand const * memCommand = reinterpret_cast<hkMonitorStream::MemoryCommand const *>(cur);
                    int nbytes = memCommand->m_sizeAndFlags & 0x7fffffff;
                    int isFree = memCommand->m_sizeAndFlags & 0x80000000;
                    char const * opName = isFree ? "Free" : "Alloc";
                    outstream.printf("%s%s%s(ptr=0x%p, nbytes=%i)\n", indenter.get(), opName, memCommand->m_commandAndMonitor + 1, memCommand->m_ptr, nbytes);
                    cur = reinterpret_cast<char const *>(memCommand + 1);
                    break;
                }
                default:
                {
#line 1799
                    HK_WARN(0x3d7745e3, "Inconsistent Monitor capture data");
                    return;
                }
                }
            }
        }
    }
}

void hkMonitorStreamColorTable::setupDefaultColorTable()
{
    addColor("Physics", hkColor::GREY25);
    addColor("Narrowphase", hkColor::CORNFLOWERBLUE);
    addColor("Broadphase", hkColor::BLUE);
    addColor("3AxisSweep", hkColor::MIDNIGHTBLUE);
    addColor("WaitForExport", hkColor::DARKSLATEBLUE);
    addColor("SplitIsle", hkColor::BROWN);
    addColor("PostCollide", hkColor::BEIGE);
    addColor("Maintenance", hkColor::YELLOW);
    addColor("InterIsland", hkColor::YELLOW);
    addColor("PendingOps", hkColor::YELLOW);
    addColor("ConstraintCallbacks", hkColor::YELLOW);
    addColor("SingleObj", hkColor::TAN);
    addColor("TOIs", hkColor::GOLD);
    addColor("PostSimCB", hkColor::WHEAT);
    addColor("Integrate", hkColor::GREEN);
    addColor("Actions", hkColor::SPRINGGREEN);
    addColor("SetupJobs", hkColor::LIMEGREEN);
    addColor("BuildJacTask", hkColor::SEAGREEN);
    addColor("BuildAccumulators", hkColor::OLIVE);
    addColor("BuildJacobians", hkColor::FORESTGREEN);
    addColor("Solver", hkColor::PALEGREEN);
    addColor("Solve", hkColor::PALEGREEN);
    addColor("IntegrateMotions", hkColor::LIGHTGREEN);
    addColor("SolverExport", hkColor::DARKSEAGREEN);
    addColor("GetNextJob", hkColor::DARKRED);
    addColor("WaitForSignal", hkColor::MAROON);
    addColor("LockQueue", hkColor::RED);
    addColor("CriticalLock", hkColor::CRIMSON);
    addColor("AnimationJobs", hkColor::PURPLE);
    addColor("SampComb", hkColor::ORCHID);
    addColor("Sample", hkColor::MEDIUMTURQUOISE);
    addColor("Combine", hkColor::MEDIUMVIOLETRED);
    addColor("Display Prepare", hkColor::DARKBLUE);
    addColor("Display Release", hkColor::DARKBLUE);
    addColor("Collide", hkColor::DARKGREEN);
    addColor("hkSpuMoppRaycastQuery", hkColor::MEDIUMPURPLE);
    addColor("KdBuildSetupJob", hkColor::DARKBLUE);
    addColor("KdBuildFastDist", hkColor::MIDNIGHTBLUE);
    addColor("KdBuildFastDistSub", hkColor::CORNFLOWERBLUE);
}

unsigned int hkMonitorStreamColorTable::findColor(char const * color)
{
    for (int i = 0; i < m_colorPairs.getSize(); ++i)
    {
        if (hkString::strCasecmp(m_colorPairs[i].m_colorName, color) == 0)
        {
            return m_colorPairs[i].m_color;
        }
    }
    return m_defaultColor;
}

void hkMonitorStreamColorTable::addColor(char const * name, hkColor::ExtendedColors color)
{
    m_colorPairs.pushBack(ColorPair(name, color));
}

void hkMonitorStreamAnalyzer::checkAllThreadsCapturedSameNumFrames() const
{
    int numFrames = m_frameInfos[0].getSize();
    for (int i = 1; i < m_frameInfos.getSize(); ++i)
    {
        if (m_frameInfos[i].getSize() != numFrames)
        {
#line 2347
            HK_WARN_ONCE(0xbebf8746, "Inconsistent number of captured frames between threads, timer analysis data may be corrupt");
        }
    }
}

int hkMonitorStreamAnalyzer::ThreadDrawInput::computePerThreadHeightToFit(int textureHeight, int numFrames, int numThreads, int frameGap, int threadGap)
{
    int heightPerFrame = textureHeight / numFrames - frameGap;
    int heightPerThread = heightPerFrame / numThreads - threadGap;
    return heightPerThread;
}

void hkMonitorStreamAnalyzer::getTimerLimits(hkArray<Node *> & nodeList, ThreadDrawInput const & input, hkArray<hkArray<hkMonitorStreamFrameInfo> > & frameInfos, float & maxFrameTime, hkArray<float> & startTimes)
{
    int numThreads = nodeList.getSize();
    int frameEnd = input.m_frameStart + input.m_numFrames;
    int totalFrames = nodeList[0]->m_children.getSize();
    int numFrames = input.m_numFrames;
    if (frameEnd > totalFrames)
    {
        numFrames = totalFrames - input.m_frameStart;
        frameEnd = totalFrames;
    }
    if (numFrames <= 0)
    {
        return;
    }

    startTimes.setSize(input.m_numFrames, 0.0f);
    maxFrameTime = 0.0f;

    for (int f = input.m_frameStart; f < frameEnd; ++f)
    {
        int fi = f - input.m_frameStart;
        int timerIndex = (frameInfos[0][f].m_absoluteTimeCounter == hkMonitorStreamFrameInfo::ABSOLUTE_TIME_TIMER_0)
            ? frameInfos[0][f].m_indexOfTimer0
            : frameInfos[0][f].m_indexOfTimer1;
        startTimes[fi] = 1e30f;

        for (int t = 0; t < numThreads; ++t)
        {
            hkArray<Node *> & children = nodeList[t]->m_children[f]->m_children;
            if (children.getSize() > 0)
            {
                for (int c = 0; c < children.getSize(); ++c)
                {
                    startTimes[fi] = __hkMin(float(children[c]->m_absoluteStartTime), startTimes[fi]);
                }
                for (int c = 0; c < children.getSize(); ++c)
                {
                    double endTime = children[c]->m_absoluteStartTime + children[c]->m_value[timerIndex] - startTimes[fi];
                    maxFrameTime = __hkMax(float(endTime), maxFrameTime);
                }
            }
        }
    }

    if (input.m_limitStartTime > 0.0f)
    {
        for (int f = input.m_frameStart; f < frameEnd; ++f)
        {
            int fi = f - input.m_frameStart;
            startTimes[fi] += input.m_limitStartTime;
        }
    }

    if (input.m_limitFrameTime > 0.0f)
    {
        maxFrameTime = input.m_limitFrameTime;
    }
    else if (numFrames == 1)
    {
        float rounded = float(hkRoundUpPow2(int(maxFrameTime / 1000.0f) + 1)) * 1000.0f;
        maxFrameTime = g_lastFrameTime + __hkMin(g_lastFrameTime / 4.0f, rounded - g_lastFrameTime) * 0.05f;
        maxFrameTime = __hkMax(16666.0f, maxFrameTime);
        g_lastFrameTime = maxFrameTime;
    }
}

void hkMonitorStreamAnalyzer::writeStatisticsDetailsToTexture(hkArray<Node *> & nodes, ThreadDrawInput const & input, hkArray<hkArray<hkMonitorStreamFrameInfo> > & frameInfos, int * & textureData, int & height, SampleInfo * sampleInfo)
{
    int nThr = nodes.getSize();
    if (nThr < 1)
    {
        return;
    }

    float mFT = -1.0f;
    hkArray<float> startTimes;
    getTimerLimits(nodes, input, frameInfos, mFT, startTimes);

    int frameLim = frameInfos[0].getSize() - input.m_frameStart;
    int numFrames = (input.m_numFrames > frameLim) ? frameLim : input.m_numFrames;
    int frameEndIdx = input.m_frameStart + numFrames;
    int strd = input.m_heightPerThread + input.m_gapBetweenThreads;
    int hFrm = strd * nThr + input.m_gapBetweenFrames;
    int rowH = hFrm * numFrames;
    int yCurrent = rowH;
    int marginLeftPx = (numFrames > 1) ? 32 : 0;
    int width = input.m_outputPixelWidth - marginLeftPx;
    int numPixCount = rowH * input.m_outputPixelWidth;

    textureData = hkAllocate<int>(numPixCount, 20);
    height = rowH;
    hkString::memSet(textureData, 0, numPixCount * 4);
    if (sampleInfo)
    {
        sampleInfo->m_maxSampleTime = mFT;
    }

    hkPointerMap<char const *, int> missingTimers;
    for (int f = input.m_frameStart; f < frameEndIdx; ++f)
    {
        yCurrent -= input.m_gapBetweenFrames;
        if (numFrames > 1)
        {
            drawNumber(f, yCurrent, input.m_outputPixelWidth, textureData + (yCurrent - strd) * input.m_outputPixelWidth);
        }
        for (int t = 0; t < nThr; ++t)
        {
            yCurrent -= strd;
            int * row = textureData + (yCurrent * input.m_outputPixelWidth + marginLeftPx);
            drawStatistics(frameInfos[t][0], f, nodes[t]->m_children, row, input.m_heightPerThread, *input.m_colorTable, input.m_outputPixelWidth, width, mFT, startTimes[f - input.m_frameStart], missingTimers);
        }
    }

#line 2509
    if (!(yCurrent == 0) && hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0xf0212343, "currentY == 0", __FILE_HAVOK__, __LINE__))
    {
        __debugbreak();
    }

    float pixPerMs = float(width * 1000) / mFT;
    int startOff = int((int(input.m_limitStartTime) % 1000) * 0.001f * pixPerMs);
    if (pixPerMs > 5.0f)
    {
        int x = marginLeftPx - startOff;
        int ms = 0;
        while (x < input.m_outputPixelWidth)
        {
            if (x >= 0)
            {
                for (int y = 0; y < rowH; ++y)
                {
                    textureData[y * input.m_outputPixelWidth + x] = 0xff0000ff;
                }
            }
            ms++;
            x = (marginLeftPx - startOff) + int(float(ms) * pixPerMs);
        }
    }

    {
        int sixtyHzStep = int(float(width * 16666) / mFT);
        if (sixtyHzStep > 0)
        {
            for (int x = marginLeftPx - startOff; x < input.m_outputPixelWidth; x += sixtyHzStep)
            {
                if (x < 0)
                {
                    continue;
                }
                for (int y = 0; y < rowH; ++y)
                {
                    textureData[y * input.m_outputPixelWidth + x] = 0xff00ff00;
                    textureData[y * input.m_outputPixelWidth + x + 1] = 0xff00ff00;
                }
            }
        }
    }

    if (input.m_warnAboutMissingTimers)
    {
        for (hkPointerMap<char const *, int>::Iterator it = missingTimers.getIterator(); missingTimers.isValid(it); it = missingTimers.getNext(it))
        {
#line 2562
            HK_WARN(0x94696eee, "Unknown timer when drawing monitor output: " << missingTimers.getKey(it));
        }
    }
}

void hkMonitorStreamAnalyzer::writeStatisticsDetailsToTga(hkArray<Node *> & nodes, ThreadDrawInput const & input, hkArray<hkArray<hkMonitorStreamFrameInfo> > & frameInfos, hkOstream & outStream, SampleInfo * sampleInfo)
{
    int * textureData = HK_NULL;
    int height = 0;
    writeStatisticsDetailsToTexture(nodes, input, frameInfos, textureData, height, sampleInfo);
    if (textureData)
    {
        saveToTGA(textureData, outStream, input.m_outputPixelWidth, height);
        hkDeallocate<int>(textureData);
    }
}

void hkMonitorStreamAnalyzer::drawThreadsToTga(ThreadDrawInput const & input, hkOstream & outStream)
{
    checkAllThreadsCapturedSameNumFrames();
    hkInplaceArray<Node *, 6> threadTrees;
    int numThreads = m_frameInfos.getSize();
    threadTrees.setSize(numThreads);
    for (int t = 0; t < numThreads; ++t)
    {
        threadTrees[t] = makeStatisticsTreeForMultipleFrames(t, false);
    }
    writeStatisticsDetailsToTga(threadTrees, input, m_frameInfos, outStream, HK_NULL);
    for (int t = 0; t < numThreads; ++t)
    {
        delete threadTrees[t];
    }
}

hkMonitorStreamAnalyzer::Node * hkMonitorStreamAnalyzer::reverseLookupNodeAtTgaSample(int x, int y, hkArray<Node *> & nodes, ThreadDrawInput const & input, hkArray<hkArray<hkMonitorStreamFrameInfo> > & frameInfos)
{
    int numOfFrames = input.m_numFrames;
    int numThreads = nodes.getSize();
    if (numThreads < 1)
    {
        return HK_NULL;
    }

    int marginX = (numOfFrames > 1) ? 32 : 0;
    if (x < marginX || x >= input.m_outputPixelWidth)
    {
        return HK_NULL;
    }

    int width = input.m_outputPixelWidth - marginX;
    x -= marginX;

    int stride = input.m_heightPerThread + input.m_gapBetweenThreads;
    int hFrame = stride * numThreads + input.m_gapBetweenFrames;
    int hTotal = hFrame * numOfFrames;
    if (y < 0 || y >= hTotal)
    {
        return HK_NULL;
    }

    y = (hTotal - 1) - y;
    int frameIdx = y / hFrame;
    int threadIdx = (y % hFrame) / stride;

    float maxFrameTimeVal = -1.0f;
    hkArray<float> startTimes;
    getTimerLimits(nodes, input, frameInfos, maxFrameTimeVal, startTimes);

    hkMonitorStreamAnalyzer::Node * outNode = getNodeSampledAtTick(frameInfos[threadIdx][0], frameIdx, x, nodes[threadIdx]->m_children, width, maxFrameTimeVal, startTimes[frameIdx]);
    return outNode;
}
