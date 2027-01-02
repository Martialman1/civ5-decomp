// c5d-cflags: -/EHsc -/GL -/arch:SSE2 +/arch:SSE
// Closes all the units, loads the looks of the units once more, and makes the units again.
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
struct Handle_00507c20
{
    // src: GUESS (confidence: low)
    __forceinline Handle_00507c20(Screen_005066b0* pkHost, int iEntry) : m_pkHost(pkHost), m_iEntry(iEntry) {}
    Screen_005066b0* m_pkHost;  // src: GUESS (confidence: low)
    int m_iEntry;               // src: GUESS (confidence: low)
};
// Where a unit stands, how it is turned and how big it is.
// src: GUESS (confidence: low)
struct Placement_00507c20
{
    float m_afPosition[4];  // src: GUESS (confidence: low)
    float m_fA;             // +0x10, src: GUESS (confidence: low)
    float m_fC;             // +0x14, src: GUESS (confidence: low)
    float m_fB;             // +0x18, src: GUESS (confidence: low)
    int m_iBone;            // +0x1c, src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Bone_00507c20
{
    char m_ac00[0xb0];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Effect_00507c20
{
    // src: GUESS (confidence: low)
    __forceinline Matrix_00502910* GetBone(int iBone) const { return (Matrix_00502910*)&m_pkBones[iBone].m_ac00[0xc0]; }
    char m_ac00[0x18];  // src: GUESS (confidence: low)
    Bone_00507c20* m_pkBones;  // +0x18, src: GUESS (confidence: low)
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
    Placement_00507c20 m_kPlacement;  // +0x1c, src: GUESS (confidence: low)
    int m_ai3c[4];  // src: GUESS (confidence: low)
    Effect_00507c20* m_pkEffect;      // +0x4c, src: GUESS (confidence: low)
    char m_ac50[0x330];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Block_00507c20
{
    int m_ai00[2];  // src: GUESS (confidence: low)
    UnitVis_00502410* m_pkUnits;  // +0x08, src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Pool_00507c20
{
    Block_00507c20* m_pkBlock;  // src: GUESS (confidence: low)
    unsigned int m_uiUnits;    // src: GUESS (confidence: low)
    int m_iFirst;              // +0x08, src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Index_00507c20
{
    // src: GUESS (confidence: low)
    __forceinline Index_00507c20() {}
    // src: GUESS (confidence: low)
    __forceinline Index_00507c20(int iIndex) : m_iIndex(iIndex), m_iVersion(0) {}

    int m_iIndex;    // src: GUESS (confidence: low)
    int m_iVersion;  // src: GUESS (confidence: low)
};
// Goes through the units that are in use.
// src: GUESS (confidence: low)
struct Iterator_00507c20
{
    // src: GUESS (confidence: low)
    __forceinline Iterator_00507c20() : m_pkPool(0), m_kUnit(0x0fffffff) {}
    // src: GUESS (confidence: low)
    __forceinline Iterator_00507c20(Pool_00507c20* pkPool, int iUnit) : m_pkPool(pkPool), m_kUnit(iUnit) {}

    // src: GUESS (confidence: low)
    __forceinline bool IsValid() const { return m_kUnit.m_iIndex != 0x0fffffff; }
    // src: GUESS (confidence: low)
    __forceinline UnitVis_00502410* operator->() const { return &m_pkPool->m_pkBlock->m_pkUnits[m_kUnit.m_iIndex]; }
    // src: GUESS (confidence: low)
    __forceinline UnitVis_00502410& operator*() const { return m_pkPool->m_pkBlock->m_pkUnits[m_kUnit.m_iIndex]; }
    // src: GUESS (confidence: low)
    __forceinline void operator++()
    {
        if (m_kUnit.m_iIndex == 0x0fffffff)
            m_kUnit.m_iIndex = m_pkPool->m_iFirst;
        else
            m_kUnit.m_iIndex = m_pkPool->m_pkBlock->m_pkUnits[m_kUnit.m_iIndex].m_iNext;
    }
    Pool_00507c20* m_pkPool;  // src: GUESS (confidence: low)
    Index_00507c20 m_kUnit;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
static __forceinline Iterator_00507c20 First_00507c20(Pool_00507c20* pkPool)
{
    Iterator_00507c20 k;
    k.m_pkPool = pkPool;
    k.m_kUnit = pkPool->m_iFirst;
    return k;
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
static __forceinline void Place_00507c20(UnitVis_00502410* pkUnit, const Placement_00507c20& kPlacement)
{
    Effect_00507c20* pkEffect = pkUnit->m_pkEffect;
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
static __forceinline void Rebuild_00507c20(System_00507420* pkSystem, UnitVis_00502410* pkUnit, int iUnit)
{
    pkUnit->ResetEffect();
    Handle_00507c20 kHandle(&g_kObject_00b877b0, iUnit);
    pkSystem->Prepare(pkUnit, (Handle_00507580*)&kHandle);
    Place_00507c20(pkUnit, pkUnit->m_kPlacement);
    unsigned int uiMembers = pkUnit->m_uiMembers;
    for (unsigned int i = 0; i < uiMembers; ++i)
        ((ItemTableHolder_00501ec0*)pkUnit)->SetValue_00501f10(i, 4, 1000.0f);
}
// src: GUESS (confidence: low)
class View_00502150
{
public:
    // src: GUESS (confidence: low) [0x00502150]
    void Close();
};
// src: GUESS (confidence: low)
class Object_004ff110
{
public:
    // src: GUESS (confidence: low) [0x004ff0c0]
    void Clear();
    int m_i00;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Handles_00508180
{
    int m_iFirst;   // src: GUESS (confidence: low)
    int m_iNone;    // src: GUESS (confidence: low)
    int m_iSecond;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x00a2a3e0]
extern Handles_00508180 g_kHandles_00a2a3e0;
// src: GUESS (confidence: low)
class HandlerSet_00507ee0
{
public:
    // src: GUESS (confidence: low) [0x00507b50]
    void LoadUnits();
    // src: GUESS (confidence: low) [0x00507c20]
    void OnEvent_00507c20(int iArg);
    char m_ac000[0x114];  // src: GUESS (confidence: low)
    int m_iSeed;               // +0x114, src: GUESS (confidence: low)
    char m_ac118[0xaec];  // src: GUESS (confidence: low)
    Pool_00507c20* m_pkUnits;  // +0xc04, src: GUESS (confidence: low)
    int m_aic08[6];  // src: GUESS (confidence: low)
    Object_004ff110 m_kLooks;  // +0xc20, src: GUESS (confidence: low)
};
void HandlerSet_00507ee0::OnEvent_00507c20(int iArg)
{
    Iterator_00507c20 kUnit;
    for (kUnit = First_00507c20(m_pkUnits); kUnit.IsValid(); ++kUnit)
        ((View_00502150&)*kUnit).Close();
    m_kLooks.Clear();
    LoadUnits();
    const int iSeed = m_iSeed;
    g_kHandles_00a2a3e0.m_iNone = 0;
    g_kHandles_00a2a3e0.m_iFirst = iSeed != -1 ? (g_kHandles_00a2a3e0.m_iSecond = iSeed)
        : g_kHandles_00a2a3e0.m_iSecond;
    for (kUnit = First_00507c20(m_pkUnits); kUnit.IsValid(); ++kUnit)
        Rebuild_00507c20((System_00507420*)this, &*kUnit, kUnit.m_kUnit.m_iIndex);
}
