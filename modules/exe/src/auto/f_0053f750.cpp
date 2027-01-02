// c5d-cflags: -/EHsc -/GL +/GS- -/arch:SSE2 +/arch:SSE
// c5d-review: __declspec(noinline) on the two helpers at 0x0053e9b0 and 0x0053eaa0, because the original calls them.
// Joins points of an outline mesh that lie almost on top of each other, and drops the edges between them and the doubled ones.
#include <math.h>
#include <string.h>
#include <algorithm>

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
__forceinline void FreeTemp_0053fe40(void*& rpBlock)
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
struct TempArray_0053fe40
{
    // src: GUESS (confidence: low)
    __forceinline explicit TempArray_0053fe40(unsigned int uiCount)
    {
        TempHeap* pHeap = GetTempHeap();
        m_pData = (T*)pHeap->Allocate(uiCount * sizeof(T));
        if (!m_pData)
            m_pData = (T*)FireMalloc_00545f90(uiCount * sizeof(T), g_szFile_00a1a2f8, 178, 44, iTag);
    }
    // src: GUESS (confidence: low)
    __forceinline ~TempArray_0053fe40() { FreeTemp_0053fe40((void*&)m_pData); }
    T* m_pData;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Assignment_0053f440
{
    unsigned int m_uiFrom;  // src: GUESS (confidence: low)
    unsigned int m_uiTo;    // src: GUESS (confidence: low)
    bool m_bBorder;         // src: GUESS (confidence: low)
    int m_ai0c[6];          // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
typedef Assignment_0053f440 Edge_0053fe40;
// src: GUESS (confidence: low)
struct Point_0053fe40
{
    // Is one of the point's edges on the border?
    // src: GUESS (confidence: low)
    __forceinline bool HasBorder() const
    {
        bool bBorder = false;
        for (unsigned int i = 0; i < m_uiCount && !bBorder; ++i)
            bBorder = m_apkEdges[i]->m_bBorder;
        return bBorder;
    }
    // Forgets one of the point's edges.
    // src: GUESS (confidence: low)
    __forceinline void Remove(unsigned int i)
    {
        --m_uiCount;
        std::swap(m_apkEdges[i], m_apkEdges[m_uiCount]);
    }
    // The point at the other end of an edge.
    // src: GUESS (confidence: low)
    __forceinline unsigned int GetOther(unsigned int uiEdge, unsigned int uiMe) const
    {
        return m_apkEdges[uiEdge]->m_uiFrom == uiMe ? m_apkEdges[uiEdge]->m_uiTo : m_apkEdges[uiEdge]->m_uiFrom;
    }

    float x;                     // src: GUESS (confidence: low)
    float y;                     // src: GUESS (confidence: low)
    bool m_bWhole;               // src: GUESS (confidence: low)
    float m_fCut;                // src: GUESS (confidence: low)
    Edge_0053fe40** m_apkEdges;  // src: GUESS (confidence: low)
    unsigned int m_uiCount;      // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
__forceinline bool AreClose_0053fe40(const Point_0053fe40& kA, const Point_0053fe40& kB)
{
    return fabsf(kB.x - kA.x) <= 0.05f && fabsf(kB.y - kA.y) <= 0.05f;
}

// From f_0053f440.cpp.
// src: GUESS (confidence: low)
struct NotBothEqual_0053f440
{
    // src: GUESS (confidence: low)
    explicit NotBothEqual_0053f440(int iValue) : m_iValue(iValue) {}
    // src: GUESS (confidence: low)
    bool operator()(const Edge_0053fe40& kEdge) const
    {
        return !(kEdge.m_uiFrom == (unsigned int)m_iValue && kEdge.m_uiTo == (unsigned int)m_iValue);
    }

    int m_iValue;  // src: GUESS (confidence: low)
};
// Moves the entries to keep to the front of the array, and returns how many there are.
// src: GUESS (confidence: low)
template <class T, class Pred>
__forceinline unsigned int Keep_0053fe40(T* akEntries, unsigned int uiEntries, Pred kPred)
{
    T* pkEnd = akEntries + uiEntries;
    return std::partition(akEntries, pkEnd, kPred) - akEntries;
}

// Removes the points that no edge uses, and numbers the edges' ends anew.
// src: GUESS (confidence: low) [0x0053e9b0]
static __declspec(noinline) unsigned int PackPoints_0053e9b0(Point_0053fe40* akPoints, unsigned int uiPoints,
                                                             Edge_0053fe40* akEdges, unsigned int uiEdges,
                                                             unsigned int* auiNew)
{
    memset(auiNew, 0, uiPoints * sizeof(unsigned int));
    for (Edge_0053fe40* pkEdge = akEdges; pkEdge != akEdges + uiEdges; ++pkEdge)
    {
        auiNew[pkEdge->m_uiFrom] = 1;
        auiNew[pkEdge->m_uiTo] = 1;
    }
    unsigned int uiUsed = 0;
    for (unsigned int i = 0; i < uiPoints; ++i)
    {
        unsigned int uiIsUsed = auiNew[i];
        auiNew[i] = uiUsed;
        uiUsed += uiIsUsed;
    }
    unsigned int uiFirst = 0;
    do
    {
        unsigned int uiNext = uiFirst + 1;
        while (uiNext < uiPoints && auiNew[uiNext] == auiNew[uiFirst])
            ++uiNext;
        akPoints[auiNew[uiNext - 1]] = akPoints[uiNext - 1];
        uiFirst = uiNext;
    } while (uiFirst < uiPoints && auiNew[uiFirst] < uiUsed);
    for (unsigned int i = 0; i < uiEdges; ++i)
    {
        akEdges[i].m_uiFrom = auiNew[akEdges[i].m_uiFrom];
        akEdges[i].m_uiTo = auiNew[akEdges[i].m_uiTo];
    }
    return uiUsed;
}

// Gives every point the list of its edges. The counts have to be 0.
// src: GUESS (confidence: low) [0x0053eaa0]
static __declspec(noinline) void ListEdges_0053eaa0(Point_0053fe40* akPoints, unsigned int uiPoints, Edge_0053fe40* akEdges,
                                                    unsigned int uiEdges, Edge_0053fe40** apkRoom)
{
    for (unsigned int i = 0; i < uiEdges; ++i)
    {
        ++akPoints[akEdges[i].m_uiFrom].m_uiCount;
        ++akPoints[akEdges[i].m_uiTo].m_uiCount;
    }
    unsigned int uiEnd = 0;
    for (unsigned int i = 0; i < uiPoints; ++i)
    {
        uiEnd += akPoints[i].m_uiCount;
        akPoints[i].m_apkEdges = apkRoom + uiEnd;
    }
    for (unsigned int i = 0; i < uiEdges; ++i)
    {
        Edge_0053fe40& kEdge = akEdges[i];
        Point_0053fe40& kFrom = akPoints[kEdge.m_uiFrom];
        Point_0053fe40& kTo = akPoints[kEdge.m_uiTo];
        --kFrom.m_apkEdges;
        --kTo.m_apkEdges;
        *kFrom.m_apkEdges = &kEdge;
        *kTo.m_apkEdges = &kEdge;
    }
}

// Renames the points as auiNew says, then drops the edges that became a point or double another one.
// src: GUESS (confidence: low) [0x0053f750]
void JoinPoints_0053f750(Point_0053fe40* akPoints, Edge_0053fe40* akEdges, unsigned int& uiPoints, unsigned int& uiEdges,
                         Edge_0053fe40** apkRoom, unsigned int* auiNew)
{
    for (unsigned int i = 0; i < uiEdges; ++i)
    {
        akEdges[i].m_uiFrom = auiNew[akEdges[i].m_uiFrom];
        akEdges[i].m_uiTo = auiNew[akEdges[i].m_uiTo];
        if (akEdges[i].m_uiFrom == akEdges[i].m_uiTo)
        {
            akEdges[i].m_uiFrom = uiPoints;
            akEdges[i].m_uiTo = uiPoints;
        }
    }
    for (unsigned int i = 0; i < uiPoints; ++i)
    {
        Point_0053fe40& kPoint = akPoints[i];
        if (auiNew[i] == i)
        {
            for (unsigned int j = 0; j < kPoint.m_uiCount;)
            {
                if (kPoint.m_apkEdges[j]->m_uiFrom == uiPoints && kPoint.m_apkEdges[j]->m_uiTo == uiPoints)
                    kPoint.Remove(j);
                else
                    ++j;
            }
            for (unsigned int j = 0; j < kPoint.m_uiCount; ++j)
            {
                const unsigned int uiOther = kPoint.GetOther(j, i);
                for (unsigned int k = 0; k < kPoint.m_uiCount;)
                {
                    if (k != j && kPoint.GetOther(k, i) == uiOther)
                    {
                        if (!kPoint.m_apkEdges[k]->m_bBorder)
                        {
                            kPoint.m_apkEdges[k]->m_uiFrom = uiPoints;
                            kPoint.m_apkEdges[k]->m_uiTo = uiPoints;
                            kPoint.Remove(k);
                        }
                        else if (kPoint.m_apkEdges[j]->m_bBorder)
                        {
                            kPoint.m_apkEdges[k]->m_uiFrom = uiPoints;
                            kPoint.m_apkEdges[k]->m_uiTo = uiPoints;
                            kPoint.Remove(k);
                        }
                        else
                            ++k;
                    }
                    else
                        ++k;
                }
            }
        }
        kPoint.m_uiCount = 0;
    }
    uiEdges = Keep_0053fe40(akEdges, uiEdges, NotBothEqual_0053f440(uiPoints));
    uiPoints = PackPoints_0053e9b0(akPoints, uiPoints, akEdges, uiEdges, auiNew);
    ListEdges_0053eaa0(akPoints, uiPoints, akEdges, uiEdges, apkRoom);
}
