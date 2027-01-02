// c5d-cflags: -/EHsc -/GL -/arch:SSE2 +/arch:SSE
// Makes the units of one kind once more, after their looks changed, and tells the other threads.
#include <new>
#include <vector>
#include "MessageHandlers.h"
// Built in another file, so it is only declared here.
// src: LIB [0x0049a900]
template <> void std::vector<char>::_Insert_n(const_iterator itAt, size_type uiCount, const char& cValue);
// src: GUESS (confidence: low)
struct Vector_00502910;
// src: GUESS (confidence: low)
struct Matrix_00502910;
// src: GUESS (confidence: low) [0x00502910]
void BuildMatrix_00502910(Matrix_00502910* pkMatrix, float fA, float fB, float fC, const Vector_00502910& kPosition);
// src: GUESS (confidence: low)
class ItemTableHolder_00501ec0
{
public:
    // src: GUESS (confidence: low) [0x00501f10]
    void SetValue_00501f10(unsigned int uiItem, int iColumn, float fValue);
};
// src: GUESS (confidence: low)
class Screen_005066b0
{
public:
    int m_i00;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x00b877b0]
extern Screen_005066b0 g_kObject_00b877b0;
// src: GUESS (confidence: low)
struct Handle_00507580;
// src: GUESS (confidence: low)
struct Handle_005079d0
{
    // src: GUESS (confidence: low)
    __forceinline Handle_005079d0(Screen_005066b0* pkHost, int iEntry) : m_pkHost(pkHost), m_iEntry(iEntry) {}
    Screen_005066b0* m_pkHost;  // src: GUESS (confidence: low)
    int m_iEntry;               // src: GUESS (confidence: low)
};
// Where a unit stands, how it is turned and how big it is.
// src: GUESS (confidence: low)
struct Placement_005079d0
{
    float m_afPosition[4];  // src: GUESS (confidence: low)
    float m_fA;             // +0x10, src: GUESS (confidence: low)
    float m_fC;             // +0x14, src: GUESS (confidence: low)
    float m_fB;             // +0x18, src: GUESS (confidence: low)
    int m_iBone;            // +0x1c, src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Bone_005079d0
{
    char m_ac00[0xb0];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Effect_005079d0
{
    // src: GUESS (confidence: low)
    __forceinline Matrix_00502910* GetBone(int iBone) const { return (Matrix_00502910*)&m_pkBones[iBone].m_ac00[0xc0]; }
    char m_ac00[0x18];  // src: GUESS (confidence: low)
    Bone_005079d0* m_pkBones;  // +0x18, src: GUESS (confidence: low)
    char m_ac1c[0x40];  // src: GUESS (confidence: low)
    int m_iParts;            // +0x5c, src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class UnitVis_00502410
{
public:
    // src: GUESS (confidence: low) [0x00502410]
    bool ResetEffect();
    int m_iNext;                     // src: GUESS (confidence: low)
    int m_ai04[2];  // src: GUESS (confidence: low)
    unsigned int m_uiAssembly;       // +0x0c, src: GUESS (confidence: low)
    unsigned int m_uiMembers;        // +0x10, src: GUESS (confidence: low)
    int m_ai14[2];  // src: GUESS (confidence: low)
    Placement_005079d0 m_kPlacement;  // +0x1c, src: GUESS (confidence: low)
    int m_ai3c[4];  // src: GUESS (confidence: low)
    Effect_005079d0* m_pkEffect;      // +0x4c, src: GUESS (confidence: low)
    char m_ac50[0x330];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Block_005079d0
{
    int m_ai00[2];  // src: GUESS (confidence: low)
    UnitVis_00502410* m_pkUnits;  // +0x08, src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Pool_005079d0
{
    Block_005079d0* m_pkBlock;  // src: GUESS (confidence: low)
    unsigned int m_uiUnits;    // src: GUESS (confidence: low)
    int m_iFirst;              // +0x08, src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Index_005079d0
{
    // src: GUESS (confidence: low)
    __forceinline Index_005079d0(int iIndex) : m_iIndex(iIndex) {}
    int m_iIndex;    // src: GUESS (confidence: low)
};
// Goes through the units that are in use.
// src: GUESS (confidence: low)
// src: GUESS (confidence: low)
struct Iterator_005079d0
{
    // src: GUESS (confidence: low)
    __forceinline Iterator_005079d0() : m_pkPool(0), m_kUnit(0x0fffffff) {}

    // src: GUESS (confidence: low)
    __forceinline Iterator_005079d0(Pool_005079d0* pkPool, int iUnit) : m_pkPool(pkPool), m_kUnit(iUnit) {}
    // src: GUESS (confidence: low)
    __forceinline bool IsValid() const { return m_kUnit.m_iIndex != 0x0fffffff; }
    // src: GUESS (confidence: low)
    __forceinline UnitVis_00502410* operator->() const { return &m_pkPool->m_pkBlock->m_pkUnits[m_kUnit.m_iIndex]; }
    // src: GUESS (confidence: low)
    __forceinline UnitVis_00502410& operator*() const { return m_pkPool->m_pkBlock->m_pkUnits[m_kUnit.m_iIndex]; }
    // src: GUESS (confidence: low)
    __forceinline bool operator!=(const Iterator_005079d0& k) const { return m_kUnit.m_iIndex != k.m_kUnit.m_iIndex; }
    // src: GUESS (confidence: low)
    __forceinline void operator++()
    {
        if (m_kUnit.m_iIndex == 0x0fffffff)
            m_kUnit.m_iIndex = m_pkPool->m_iFirst;
        else
            m_kUnit.m_iIndex = m_pkPool->m_pkBlock->m_pkUnits[m_kUnit.m_iIndex].m_iNext;
    }
    Pool_005079d0* m_pkPool;  // src: GUESS (confidence: low)
    Index_005079d0 m_kUnit;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct LoopIterator_005079d0 : public Iterator_005079d0
{
    // src: GUESS (confidence: low)
    __forceinline LoopIterator_005079d0(Pool_005079d0* pkPool, int iUnit) : Iterator_005079d0(pkPool, iUnit) {}
    // src: GUESS (confidence: low)
    __forceinline LoopIterator_005079d0() {}
    // src: GUESS (confidence: low)
    __forceinline LoopIterator_005079d0(const Iterator_005079d0& k) : Iterator_005079d0(k) {}
    // src: GUESS (confidence: low)
    __forceinline LoopIterator_005079d0& operator=(const Iterator_005079d0& k) { Iterator_005079d0::operator=(k); return *this; }
    int m_x;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
static __forceinline Iterator_005079d0 First_005079d0(Pool_005079d0* pkPool)
{
    return Iterator_005079d0(pkPool, pkPool->m_iFirst);
}
// src: GUESS (confidence: low)
static __forceinline Iterator_005079d0 End_005079d0(Pool_005079d0* pkPool)
{
    return Iterator_005079d0(pkPool, 0x0fffffff);
}
// src: GUESS (confidence: low)
class System_00507420
{
public:
    // src: GUESS (confidence: low) [0x005075d0]
    void Prepare(UnitVis_00502410* pkUnit, Handle_00507580* pkHandle);
};
// Puts a unit at a place.
// src: GUESS (confidence: low)
static __forceinline void Place_005079d0(UnitVis_00502410* pkUnit, const Placement_005079d0& kPlacement)
{
    Effect_005079d0* pkEffect = pkUnit->m_pkEffect;
    int iBone = kPlacement.m_iBone;
    if (pkEffect->m_iParts)
    {
        if (iBone == -1)
            pkUnit->m_kPlacement = kPlacement;
        else
            BuildMatrix_00502910(pkUnit->m_pkEffect->GetBone(iBone), kPlacement.m_fA, kPlacement.m_fB,
                                 kPlacement.m_fC, (const Vector_00502910&)kPlacement);
    }
}
// Makes a unit once more.
// src: GUESS (confidence: low)
static __forceinline void Rebuild_005079d0(System_00507420* pkSystem, UnitVis_00502410* pkUnit, int iUnit)
{
    pkUnit->ResetEffect();
    Handle_005079d0 kHandle(&g_kObject_00b877b0, iUnit);
    pkSystem->Prepare(pkUnit, (Handle_00507580*)&kHandle);
    Place_005079d0(pkUnit, pkUnit->m_kPlacement);
    unsigned int uiMembers = pkUnit->m_uiMembers;
    for (unsigned int i = 0; i < uiMembers; ++i)
        ((ItemTableHolder_00501ec0*)pkUnit)->SetValue_00501f10(i, 4, 1000.0f);
}
// src: GUESS (confidence: low)
struct MessageHeader_005d9d50
{
    // src: GUESS (confidence: low)
    MessageHeader_005d9d50(int size, int type) : m_size(size), m_type(type), m_field08(0), m_field0C(0) {}
    int m_size;  // src: GUESS (confidence: low)
    int m_type;  // src: GUESS (confidence: low)
    int m_field08;  // src: GUESS (confidence: low)
    int m_field0C;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class MessageQueue_005d9d50
{
public:
    std::vector<char> m_buffers[2];  // src: GUESS (confidence: low)
    unsigned int m_current;  // src: GUESS (confidence: low)
    int m_i24;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x02895008]
extern MessageQueue_005d9d50 g_msgQueues_02895008[];

// src: GUESS (confidence: low)
class HandlerSet_00507ee0
{
public:
    // src: GUESS (confidence: low) [0x005079d0]
    void RebuildUnits_005079d0(unsigned int uiAssembly);
    char m_ac000[0xc04];  // src: GUESS (confidence: low)
    Pool_005079d0* m_pkUnits;  // +0xc04, src: GUESS (confidence: low)
};
void HandlerSet_00507ee0::RebuildUnits_005079d0(unsigned int uiAssembly)
{
    LoopIterator_005079d0 kUnit;
    for (kUnit = First_005079d0(m_pkUnits); kUnit.IsValid(); ++kUnit)
    {
        if (kUnit->m_uiAssembly == uiAssembly)
            Rebuild_005079d0((System_00507420*)this, &*kUnit, kUnit.m_kUnit.m_iIndex);
    }
    MessageQueue_005d9d50& kQueue = g_msgQueues_02895008[g_kMessageHandlers_02894a00.m_iCurrent];
    std::vector<char>& buffer = kQueue.m_buffers[kQueue.m_current & 1];
    size_t offset = buffer.size();
    buffer.insert(buffer.begin() + offset, 0x20, char(0));
    char* message = &buffer[0] + offset;
    new (message) MessageHeader_005d9d50(0x20, 0x15);
}
