// c5d-cflags: -/EHsc -/GL +/GS- -/arch:SSE2 +/arch:SSE
// c5d-review: UseNumbers only makes the compiler count more temporaries, which decides the order of the operands.
// Makes the graph of cracks of the sea ice: keeps the corners that are still whole, cuts the others off, and gives every point
// the list of its links.
#include <string.h>

// Only names for the compiler to number: it orders operands by these numbers, and the original's accessors, which are in line
// there, use up more of them than the ones in this file.
// src: GUESS (confidence: low)
__forceinline void UseNumbers_00546350(int i)
{
    const int i0 = i, i1 = i0, i2 = i1, i3 = i2, i4 = i3, i5 = i4, i6 = i5, i7 = i6, i8 = i7, i9 = i8;
}
// src: GUESS (confidence: low)
__forceinline void UseManyNumbers_00546350(int i)
{
    UseNumbers_00546350(i);
    UseNumbers_00546350(i);
    UseNumbers_00546350(i);
    UseNumbers_00546350(i);
    UseNumbers_00546350(i);
    UseNumbers_00546350(i);
    UseNumbers_00546350(i);
    UseNumbers_00546350(i);
    UseNumbers_00546350(i);
}
struct Shapes_0053e0c0;
struct Faces_0053e0c0;

// src: SDK [0x0045e060]
void FStringFree(void* pBlock);
// src: SDK [0x0045e0a0]
void* FireMalloc_00545f90(unsigned int uiBytes, const char* szFile, int iLine, int iPool, int iTag);
// src: SDK
class TempHeap
{
public:
    // src: SDK [0x00476ab0]
    unsigned char* Allocate(const unsigned int uiBytes);
};
// src: SDK [0x004769c0]
extern "C" TempHeap* GetTempHeap();
// src: GUESS (confidence: medium)
struct MemoryRange_00829ca0
{
    // src: GUESS (confidence: low)
    int Contains(unsigned int addr) const;
};
// src: GUESS (confidence: low)
struct LockState_00829c50
{
    // src: GUESS (confidence: low)
    void Release(int iAddr);
};
// src: SDK [0x00a1a2f8]
extern const char g_szFile_00a1a2f8[];
// Gives a block back to the temp heap if it came from there.
// src: GUESS (confidence: low)
__forceinline void FreeTemp_00545f90(void*& rpBlock)
{
    TempHeap* pHeap = GetTempHeap();
    if (reinterpret_cast<MemoryRange_00829ca0*>(pHeap)->Contains((unsigned int)rpBlock))
        reinterpret_cast<LockState_00829c50*>(pHeap)->Release((int)rpBlock);
    else
        FStringFree(rpBlock);
}
// An array in the temp heap.
// src: GUESS (confidence: low)
template <class T, int iTag>
struct TempArray_00545f90
{
    // src: GUESS (confidence: low)
    __forceinline explicit TempArray_00545f90(unsigned int uiCount)
    {
        TempHeap* pHeap = GetTempHeap();
        m_pData = (T*)pHeap->Allocate(uiCount * sizeof(T));
        if (!m_pData)
            m_pData = (T*)FireMalloc_00545f90(uiCount * sizeof(T), g_szFile_00a1a2f8, 178, 44, iTag);
    }
    // src: GUESS (confidence: low)
    __forceinline ~TempArray_00545f90() { FreeTemp_00545f90((void*&)m_pData); }
    T* m_pData;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(__int64* piCount);
// src: GUESS (confidence: low) [0x0047eda0]
double ReadTimer_00790a20(__int64 iStart);
// src: GUESS (confidence: low)
class Timer_00545f90
{
public:
    // src: GUESS (confidence: low)
    __forceinline Timer_00545f90()
    {
        QueryPerformanceCounter(&m_iStart);
        m_fSeconds = 0.0f;
    }
    // src: GUESS (confidence: low)
    __forceinline void Stop() { m_fSeconds = (float)ReadTimer_00790a20(m_iStart); }
    __int64 m_iStart;  // src: GUESS (confidence: low)
    float m_fSeconds;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Vec2_00545f90
{
    // src: GUESS (confidence: low)
    Vec2_00545f90() {}
    // src: GUESS (confidence: low)
    Vec2_00545f90(const Vec2_00545f90& k) : x(k.x), y(k.y) {}
    // src: GUESS (confidence: low)
    Vec2_00545f90(float fX, float fY) : x(fX), y(fY) {}

    float x;  // src: GUESS (confidence: low)
    float y;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
inline Vec2_00545f90 operator-(const Vec2_00545f90& k)
{
    Vec2_00545f90 kNegative(k);
    kNegative.x = -kNegative.x;
    kNegative.y = -kNegative.y;
    return kNegative;
}
// src: GUESS (confidence: low)
inline Vec2_00545f90 operator+(const Vec2_00545f90& kA, const Vec2_00545f90& kB)
{
    return Vec2_00545f90(kA.x + kB.x, kA.y + kB.y);
}
// src: GUESS (confidence: low)
inline Vec2_00545f90 operator-(const Vec2_00545f90& kA, const Vec2_00545f90& kB)
{
    return kA + -kB;
}
// src: GUESS (confidence: low)
inline Vec2_00545f90 operator*(const Vec2_00545f90& k, float f)
{
    return Vec2_00545f90(k.x * f, k.y * f);
}
// The place a part of the way from one point to another.
// src: GUESS (confidence: low)
__forceinline Vec2_00545f90 Blend_00546350(const Vec2_00545f90& kA, const Vec2_00545f90& kB, float fPart)
{
    return (kB - kA) * fPart + kA;
}
// src: GUESS (confidence: low)
struct Point_00545f90
{
    Vec2_00545f90 m_kPlace;      // src: GUESS (confidence: low)
    bool m_bOpen;                // src: GUESS (confidence: low)
    float m_fCut;                // src: GUESS (confidence: low)
    void* m_pEdges;              // src: GUESS (confidence: low)
    unsigned int m_uiCount;      // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Edge_00545f90
{
    unsigned int m_uiFrom;  // src: GUESS (confidence: low)
    unsigned int m_uiTo;    // src: GUESS (confidence: low)
    bool m_bOpen;           // src: GUESS (confidence: low)
    float m_fFrom;          // src: GUESS (confidence: low)
    float m_fTo;            // src: GUESS (confidence: low)
    int m_ai14[4];          // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Graph_00545f90
{
    Point_00545f90* m_akPoints;  // src: GUESS (confidence: low)
    Edge_00545f90* m_akEdges;    // src: GUESS (confidence: low)
    int m_i08;                   // src: GUESS (confidence: low)
    unsigned int m_uiPoints;     // src: GUESS (confidence: low)
    unsigned int m_uiEdges;      // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Link_00546350
{
    unsigned int m_uiFrom;  // src: GUESS (confidence: low)
    unsigned int m_uiTo;    // src: GUESS (confidence: low)
    bool m_bOpen;           // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Node_00546350
{
    Vec2_00545f90 m_kPlace;    // src: GUESS (confidence: low)
    Link_00546350** m_apkLinks;  // src: GUESS (confidence: low)
    bool* m_pbVisited;         // src: GUESS (confidence: low)
    unsigned int m_uiCount;    // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class CrackGraph_00545660
{
public:
    // src: GUESS (confidence: low) [0x00545660]
    void Allocate();

    Node_00546350* m_akNodes;     // src: GUESS (confidence: low)
    Link_00546350* m_akLinks;     // src: GUESS (confidence: low)
    Link_00546350** m_apkQueue;   // src: GUESS (confidence: low)
    bool* m_pbVisited;            // src: GUESS (confidence: low)
    unsigned int m_uiNodes;       // src: GUESS (confidence: low)
    unsigned int m_uiLinks;       // src: GUESS (confidence: low)
};
// Orders the links of a point by their direction.
// src: GUESS (confidence: low) [0x00545770]
void SortLinks_00545770(CrackGraph_00545660* pkGraph, Node_00546350* pkNode, unsigned int uiNode);

// Gives every point the list of its links.
// src: GUESS (confidence: low) [0x005456e0]
static __declspec(noinline) void BuildLinks_005456e0(Node_00546350* akNodes, unsigned int uiNodes,
                                                     Link_00546350* akLinks,
                                                     unsigned int uiLinks, Link_00546350** apkQueue)
{
    for (unsigned int i = 0; i < uiLinks; ++i)
    {
        ++akNodes[akLinks[i].m_uiFrom].m_uiCount;
        ++akNodes[akLinks[i].m_uiTo].m_uiCount;
    }
    unsigned int uiEnd = 0;
    for (unsigned int i = 0; i < uiNodes; ++i)
    {
        uiEnd += akNodes[i].m_uiCount;
        akNodes[i].m_apkLinks = apkQueue + uiEnd;
    }
    for (unsigned int i = 0; i < uiLinks; ++i)
    {
        Link_00546350& kLink = akLinks[i];
        Node_00546350& kFrom = akNodes[kLink.m_uiFrom];
        Node_00546350& kTo = akNodes[kLink.m_uiTo];
        --kFrom.m_apkLinks;
        --kTo.m_apkLinks;
        *kFrom.m_apkLinks = &kLink;
        *kTo.m_apkLinks = &kLink;
    }
}

// src: GUESS (confidence: low) [0x00546350]
void MakeFaces_00546350(Shapes_0053e0c0* pkShapes, Faces_0053e0c0* pkFaces)
{
    Graph_00545f90* pkFrom = reinterpret_cast<Graph_00545f90*>(pkShapes);
    CrackGraph_00545660* pkGraph = reinterpret_cast<CrackGraph_00545660*>(pkFaces);
    UseManyNumbers_00546350(0);
    UseManyNumbers_00546350(0);
    UseManyNumbers_00546350(0);
    UseManyNumbers_00546350(0);
    Timer_00545f90 kTimer;
    pkGraph->m_uiNodes = 0;
    pkGraph->m_uiLinks = 0;
    TempArray_00545f90<unsigned int, 7> kMap(pkFrom->m_uiPoints);
    unsigned int uiOpen = 0;
    for (unsigned int i = 0; i < pkFrom->m_uiPoints; ++i)
    {
        if (pkFrom->m_akPoints[i].m_bOpen)
            kMap.m_pData[i] = uiOpen++;
    }
    unsigned int uiNew = 0;
    for (unsigned int i = 0; i < pkFrom->m_uiEdges; ++i)
    {
        if (pkFrom->m_akEdges[i].m_fFrom + pkFrom->m_akEdges[i].m_fTo < 1.0f)
        {
            if (pkFrom->m_akEdges[i].m_fFrom > 0.0f)
            {
                ++uiNew;
                ++pkGraph->m_uiLinks;
            }
            if (pkFrom->m_akEdges[i].m_fTo > 0.0f)
            {
                ++uiNew;
                ++pkGraph->m_uiLinks;
            }
        }
        else
            ++pkGraph->m_uiLinks;
    }
    pkGraph->m_uiNodes = uiOpen + uiNew;
    pkGraph->Allocate();
    for (unsigned int i = 0; i < pkFrom->m_uiPoints; ++i)
    {
        if (pkFrom->m_akPoints[i].m_bOpen)
        {
            Node_00546350& kNode = pkGraph->m_akNodes[kMap.m_pData[i]];
            kNode.m_kPlace = pkFrom->m_akPoints[i].m_kPlace;
            kNode.m_uiCount = 0;
        }
    }
    Link_00546350* pkLink = pkGraph->m_akLinks;
    Node_00546350* pkNode = pkGraph->m_akNodes + uiOpen;
    for (unsigned int i = 0; i < pkFrom->m_uiEdges; ++i)
    {
        if (pkFrom->m_akEdges[i].m_fFrom + pkFrom->m_akEdges[i].m_fTo >= 1.0f)
        {
            pkLink->m_uiFrom = kMap.m_pData[pkFrom->m_akEdges[i].m_uiFrom];
            pkLink->m_uiTo = kMap.m_pData[pkFrom->m_akEdges[i].m_uiTo];
            pkLink->m_bOpen = pkFrom->m_akEdges[i].m_bOpen;
            ++pkLink;
        }
        else
        {
            if (pkFrom->m_akEdges[i].m_fFrom > 0.0f)
            {
                const unsigned int uiFrom = pkFrom->m_akEdges[i].m_uiFrom;
                const unsigned int uiTo = pkFrom->m_akEdges[i].m_uiTo;
                pkLink->m_uiFrom = kMap.m_pData[uiFrom];
                pkLink->m_uiTo = pkNode - pkGraph->m_akNodes;
                pkLink->m_bOpen = pkFrom->m_akEdges[i].m_bOpen;
                pkNode->m_uiCount = 0;
                pkNode->m_kPlace = Blend_00546350(pkFrom->m_akPoints[uiFrom].m_kPlace,
                    pkFrom->m_akPoints[uiTo].m_kPlace, pkFrom->m_akEdges[i].m_fFrom);
                ++pkNode;
                ++pkLink;
            }
            if (pkFrom->m_akEdges[i].m_fTo > 0.0f)
            {
                const unsigned int uiTo = pkFrom->m_akEdges[i].m_uiTo;
                const unsigned int uiFrom = pkFrom->m_akEdges[i].m_uiFrom;
                pkLink->m_uiFrom = kMap.m_pData[uiTo];
                pkLink->m_uiTo = pkNode - pkGraph->m_akNodes;
                pkLink->m_bOpen = pkFrom->m_akEdges[i].m_bOpen;
                pkNode->m_uiCount = 0;
                pkNode->m_kPlace = Blend_00546350(pkFrom->m_akPoints[uiTo].m_kPlace,
                    pkFrom->m_akPoints[uiFrom].m_kPlace, pkFrom->m_akEdges[i].m_fTo);
                ++pkNode;
                ++pkLink;
            }
        }
    }
    BuildLinks_005456e0(pkGraph->m_akNodes, pkGraph->m_uiNodes, pkGraph->m_akLinks, pkGraph->m_uiLinks,
        pkGraph->m_apkQueue);
    memset(pkGraph->m_pbVisited, 0, pkGraph->m_uiLinks * 2);
    bool* pbVisited = pkGraph->m_pbVisited;
    for (unsigned int i = 0; i < pkGraph->m_uiNodes; ++i)
    {
        Node_00546350& kNode = pkGraph->m_akNodes[i];
        kNode.m_pbVisited = pbVisited;
        pbVisited += kNode.m_uiCount;
        SortLinks_00545770(pkGraph, &kNode, i);
    }
    kTimer.Stop();
}
