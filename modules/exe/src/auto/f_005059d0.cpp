// c5d-cflags: -/EHsc -/GL -/arch:SSE2 +/arch:SSE
// Hands the work for all units of a frame to the job threads: one job for each unit that stands in one of the views.

// src: GUESS (confidence: low)
struct Vec3_005059d0
{
    float x;  // src: GUESS (confidence: low)
    float y;  // src: GUESS (confidence: low)
    float z;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Flags_005059d0
{
    // src: GUESS (confidence: low)
    __forceinline Flags_005059d0& Clear(unsigned int ui) { m_ui &= ~ui; return *this; }
    unsigned int m_ui;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Unit_005059d0
{
    int m_iNext;               // src: GUESS (confidence: low)
    int m_i04;                 // src: GUESS (confidence: low)
    Flags_005059d0 m_kFlags;   // +0x08, src: GUESS (confidence: low)
    int m_i0c;                 // src: GUESS (confidence: low)
    unsigned int m_uiMembers;  // +0x10, src: GUESS (confidence: low)
    int m_ai14[2];             // src: GUESS (confidence: low)
    Vec3_005059d0 m_kPosition; // +0x1c, src: GUESS (confidence: low)
    char m_ac28[0x358];        // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Block_005059d0
{
    int m_ai00[2];             // src: GUESS (confidence: low)
    Unit_005059d0* m_pkUnits;  // +0x08, src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Index_005059d0
{
    // src: GUESS (confidence: low)
    __forceinline Index_005059d0() {}
    // src: GUESS (confidence: low)
    __forceinline Index_005059d0(int iIndex) : m_iIndex(iIndex), m_iVersion(0) {}
    int m_iIndex;    // src: GUESS (confidence: low)
    int m_iVersion;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Pool_005059d0;
// Goes through the units that are in use.
// src: GUESS (confidence: low)
struct Iterator_005059d0
{
    // src: GUESS (confidence: low)
    __forceinline Iterator_005059d0() {}
    // src: GUESS (confidence: low)
    __forceinline Iterator_005059d0(Pool_005059d0* pkPool, int iUnit) : m_pkPool(pkPool), m_kUnit(iUnit) {}
    // src: GUESS (confidence: low)
    __forceinline bool IsValid() const { return m_kUnit.m_iIndex != 0x0fffffff; }
    // src: GUESS (confidence: low)
    __forceinline Unit_005059d0& operator*() const;
    // src: GUESS (confidence: low)
    __forceinline Unit_005059d0* operator->() const;
    // src: GUESS (confidence: low)
    __forceinline void operator++();
    Pool_005059d0* m_pkPool;  // src: GUESS (confidence: low)
    Index_005059d0 m_kUnit;   // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Pool_005059d0
{
    // src: GUESS (confidence: low)
    __forceinline Iterator_005059d0 First() { return Iterator_005059d0(this, m_iFirst); }
    Block_005059d0* m_pkBlock;  // src: GUESS (confidence: low)
    unsigned int m_uiUnits;     // src: GUESS (confidence: low)
    int m_iFirst;               // +0x08, src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
__forceinline Unit_005059d0& Iterator_005059d0::operator*() const { return m_pkPool->m_pkBlock->m_pkUnits[m_kUnit.m_iIndex]; }
// src: GUESS (confidence: low)
__forceinline Unit_005059d0* Iterator_005059d0::operator->() const { return &m_pkPool->m_pkBlock->m_pkUnits[m_kUnit.m_iIndex]; }
// src: GUESS (confidence: low)
__forceinline void Iterator_005059d0::operator++()
{
    if (m_kUnit.m_iIndex == 0x0fffffff)
        m_kUnit.m_iIndex = m_pkPool->m_iFirst;
    else
        m_kUnit.m_iIndex = m_pkPool->m_pkBlock->m_pkUnits[m_kUnit.m_iIndex].m_iNext;
}
// src: GUESS (confidence: low)
struct Vec2_005059d0
{
    // src: GUESS (confidence: low)
    __forceinline Vec2_005059d0() {}
    // src: GUESS (confidence: low)
    __forceinline Vec2_005059d0(float a, float b) : x(a), y(b) {}
    float x;  // src: GUESS (confidence: low)
    float y;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Rect_005059d0
{
    Vec2_005059d0 m_kMin;  // src: GUESS (confidence: low)
    Vec2_005059d0 m_kMax;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class FJobSetImpl
{
public:
    // src: GUESS (confidence: low) [0x00468fa0]
    void AddJob(void* pJob, void* pContext, int iFlags);
    int m_i00;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Job_005059d0
{
    int m_ai00[4];             // src: GUESS (confidence: low)
    Unit_005059d0* m_pkUnit;   // +0x10, src: GUESS (confidence: low)
    unsigned int m_uiView;     // +0x14, src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class ModelJobs_00502d00
{
public:
    // src: GUESS (confidence: low) [0x00502d00]
    void SubmitJob();
    char m_ac0000[0x6e10];         // src: GUESS (confidence: low)
    FJobSetImpl m_kJobs;           // +0x6e10, src: GUESS (confidence: low)
    Job_005059d0* m_pkNextJob;     // +0x6e14, src: GUESS (confidence: low)
    Job_005059d0 m_akJobs[0x800];  // +0x6e18, src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Scene_00505d00
{
public:
    // src: GUESS (confidence: low) [0x00505520]
    void BeginFrame(const char* szName, float fFrom, float fTo, float fBlend);
};
// src: GUESS (confidence: low)
struct Node_005059d0
{
    int m_iNext;   // src: GUESS (confidence: low)
    int m_iPrev;   // src: GUESS (confidence: low)
    void* m_pJob;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct PooledList_007af800
{
    // src: GUESS (confidence: low) [0x007af800]
    void Erase(unsigned int uiFirst, unsigned int uiLast);
    int m_ai00[2];             // src: GUESS (confidence: low)
    Node_005059d0* m_pkNodes;  // +0x08, src: GUESS (confidence: low)
    int m_ai0c[3];             // src: GUESS (confidence: low)
    int m_iFirst;              // +0x18, src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct ListIterator_005059d0
{
    // src: GUESS (confidence: low)
    __forceinline ListIterator_005059d0(PooledList_007af800* pkList, int iNode) : m_pkList(pkList), m_iNode(iNode) {}
    // src: GUESS (confidence: low)
    __forceinline void operator++()
    {
        if (m_iNode == 0x0fffffff)
            m_iNode = m_pkList->m_iFirst;
        else
            m_iNode = m_pkList->m_pkNodes[m_iNode].m_iNext;
    }
    PooledList_007af800* m_pkList;  // src: GUESS (confidence: low)
    int m_iNode;                    // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Overlay_005028a0
{
public:
    // src: GUESS (confidence: low) [0x005028a0]
    void UpdateCounts();
};
// src: GUESS (confidence: low)
struct View_00506f90
{
    void UpdateFull();  // src: GUESS (confidence: low) [0x005059d0]

    char m_ac00000[0xa50];            // src: GUESS (confidence: low)
    Vec3_005059d0 m_akMin[4];         // +0xa50, src: GUESS (confidence: low)
    Vec3_005059d0 m_akMax[4];         // +0xa80, src: GUESS (confidence: low)
    char m_ac00ab0[0x80];             // src: GUESS (confidence: low)
    unsigned int m_uiViews;           // +0xb30, src: GUESS (confidence: low)
    char m_ac00b34[0xd0];             // src: GUESS (confidence: low)
    Pool_005059d0* m_pkUnits;         // +0xc04, src: GUESS (confidence: low)
    char m_ac00c08[0x98];             // src: GUESS (confidence: low)
    ModelJobs_00502d00 m_kJobs;       // +0xca0, src: GUESS (confidence: low)
    float m_fFrom;                    // +0x13ab8, src: GUESS (confidence: low)
    float m_fTo;                      // +0x13abc, src: GUESS (confidence: low)
    unsigned int m_uiBlend;           // +0x13ac0, src: GUESS (confidence: low)
    char m_ac13ac4[0x8d0];            // src: GUESS (confidence: low)
    unsigned int m_uiShownUnits;      // +0x14394, src: GUESS (confidence: low)
    unsigned int m_uiShownMembers;    // +0x14398, src: GUESS (confidence: low)
    int m_i1439c;                     // src: GUESS (confidence: low)
    PooledList_007af800 m_kCommands;  // +0x143a0, src: GUESS (confidence: low)
};
// The first of the views that the place is in, or -1.
// src: GUESS (confidence: low)
static __forceinline int FindView_005059d0(const Rect_005059d0* pkViews, const Vec3_005059d0& kPlace)
{
    const Vec2_005059d0 kPoint(kPlace.x, kPlace.y);
    const float x = kPoint.x, y = kPoint.y;
    for (unsigned int i = 0; i < 2; ++i)
    {
        if (x > pkViews[i].m_kMin.x && y > pkViews[i].m_kMin.y && pkViews[i].m_kMax.x > x && pkViews[i].m_kMax.y > y)
            return i;
    }
    return -1;
}

void View_00506f90::UpdateFull()
{
    m_uiShownUnits = 0;
    m_uiShownMembers = 0;
    ((Scene_00505d00*)&m_kJobs)->BeginFrame("UnitRender", m_fFrom, m_fTo, m_uiBlend * 0.01f);
    Rect_005059d0 akViews[2];
    for (unsigned int i = 0; i < 2; ++i)
    {
        Rect_005059d0& kView = akViews[i];
        kView.m_kMin.x = m_akMin[i].x - 64.0f;
        kView.m_kMin.y = m_akMin[i].y - 64.0f;
        kView.m_kMax.x = m_akMax[i].x + 64.0f;
        kView.m_kMax.y = m_akMax[i].y + 64.0f;
    }
    unsigned int uiViews = m_uiViews;
    if (uiViews >= 2)
        uiViews = 2;
    Iterator_005059d0 kUnit;
    for (kUnit = m_pkUnits->First(); kUnit.IsValid(); ++kUnit)
    {
        Unit_005059d0& k = *kUnit;
        unsigned int uiFlags = kUnit->m_kFlags.m_ui & 0x1e;
        if (uiFlags == 0)
            continue;
        unsigned int uiView = FindView_005059d0(akViews, k.m_kPosition);
        if (uiView < uiViews && (uiFlags & 0xe))
        {
            m_kJobs.m_pkNextJob->m_pkUnit = &k;
            m_kJobs.m_pkNextJob->m_uiView = uiView;
            m_kJobs.SubmitJob();
            ++m_uiShownUnits;
            m_uiShownMembers += kUnit->m_uiMembers;
        }
        else if (uiFlags & 0x10)
        {
            m_kJobs.m_pkNextJob->m_pkUnit = &k;
            m_kJobs.m_pkNextJob->m_uiView = 2;
            m_kJobs.SubmitJob();
            kUnit->m_kFlags.Clear(0x10);
        }
    }
    PooledList_007af800& kList = m_kCommands;
    for (ListIterator_005059d0 kNode(&kList, kList.m_iFirst); kNode.m_iNode != 0x0fffffff; ++kNode)
        m_kJobs.m_kJobs.AddJob(kNode.m_pkList->m_pkNodes[kNode.m_iNode].m_pJob, 0, 0);
    kList.Erase(kList.m_iFirst, 0x0fffffff);
    ((Overlay_005028a0*)this)->UpdateCounts();
}
