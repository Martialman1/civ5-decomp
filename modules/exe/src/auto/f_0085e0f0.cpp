// c5d-cflags: -/EHsc -/GL
// Makes an effect of a kind the owner knows, with its emitters, puts it in the scene and returns its handle.

// src: GUESS (confidence: low)
struct Group_0085e0f0;
// src: GUESS (confidence: low)
void* Allocate_0085e0f0(void** ppGroup, const void* pData, int iKind, int iFlags, void* pOwner);
// src: GUESS (confidence: low)
void AddEmitterGroup_0085e0f0(Group_0085e0f0* pGroup, void* pOwner);
// src: GUESS (confidence: low)
void Start_0085e0f0(Group_0085e0f0* pGroup);
// src: GUESS (confidence: low)
void* GetEmitter_0085e0f0(Group_0085e0f0* pGroup);
// src: GUESS (confidence: low)
void Advance_0085e0f0(Group_0085e0f0* pGroup);
// src: GUESS (confidence: low)
void SetField_00896b90(void** ppEmitter, void* pValue);
// src: GUESS (confidence: low)
void PlaceSceneNode_0085e0f0(Group_0085e0f0* pGroup, const struct Order_005a6150* pkOrder, float fScale);
// src: GUESS (confidence: low)
void SetHandlers_0085cf50(void* pGroup);
// src: GUESS (confidence: low)
void DestroyItems_0085e0f0(Group_0085e0f0* pGroup);
// src: GUESS (confidence: low)
void SetAllFloats_0085e0f0(Group_0085e0f0* pGroup, float fValue);
// src: GUESS (confidence: low)
void ApplyOffsets_0085e0f0(Group_0085e0f0* pGroup);

// src: GUESS (confidence: low)
struct Order_005a6150
{
    float m_af00[16];  // src: GUESS (confidence: low)
    float m_fScale;  // src: GUESS (confidence: low)
    unsigned int m_uiKind;  // src: GUESS (confidence: low)
    bool m_b48;  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Effect_0085e0f0
{
public:
    // src: GUESS (confidence: low)
    Effect_0085e0f0();
    // src: GUESS (confidence: low)
    ~Effect_0085e0f0();
    // src: GUESS (confidence: low)
    bool Init(Group_0085e0f0* pGroup, int iSize, unsigned int uiKind, int iOwner, bool bFlag);
    int m_ai00[4];  // src: GUESS (confidence: low)
    bool m_b10;  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Emitter_0085e0f0
{
public:
    // src: GUESS (confidence: low)
    Emitter_0085e0f0();
    // src: GUESS (confidence: low)
    ~Emitter_0085e0f0();
    // src: GUESS (confidence: low)
    bool Set(void* pOwner, int iEffect, unsigned char ucFlags);
    int m_ai00[3];  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
struct Links_0085e0f0
{
    // src: GUESS (confidence: low)
    __forceinline Links_0085e0f0() {}
    unsigned int m_uiPrevious;  // src: GUESS (confidence: low)
    unsigned int m_uiNext;  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
struct EffectNode_0085e0f0 : Links_0085e0f0
{
    Effect_0085e0f0 m_kValue;  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
struct EmitterNode_0085e0f0 : Links_0085e0f0
{
    Emitter_0085e0f0 m_kValue;  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class EffectList_0085e0f0
{
public:
    // src: GUESS (confidence: low)
    int PushBack(const EffectNode_0085e0f0& kNode);
    // src: GUESS (confidence: low)
    __forceinline Effect_0085e0f0& GetLast() { return m_pNodes[m_uiLast].m_kValue; }
    int m_ai00[2];  // src: GUESS (confidence: low)
    EffectNode_0085e0f0* m_pNodes;  // src: GUESS (confidence: low)
    int m_ai0c[2];  // src: GUESS (confidence: low)
    int m_iCount;  // src: GUESS (confidence: low)
    int m_i18;  // src: GUESS (confidence: low)
    unsigned int m_uiLast;  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class EmitterList_0085e0f0
{
public:
    // src: GUESS (confidence: low)
    unsigned int Alloc(const EmitterNode_0085e0f0& kNode);
    // src: GUESS (confidence: low)
    void InsertAfter(unsigned int uiNode, unsigned int uiAfter);
    // src: GUESS (confidence: low)
    __forceinline void PushBack(const EmitterNode_0085e0f0& kNode)
    {
        const unsigned int uiNode = Alloc(kNode);
        const unsigned int uiAfter = m_uiLast;
        ++m_iCount;
        m_uiLast = uiNode;
        if (m_uiFirst == 0xfffffff)
            m_uiFirst = uiNode;
        InsertAfter(uiNode, uiAfter);
    }
    // src: GUESS (confidence: low)
    __forceinline Emitter_0085e0f0& GetLast() { return m_pNodes[m_uiLast].m_kValue; }
    int m_ai00[2];  // src: GUESS (confidence: low)
    EmitterNode_0085e0f0* m_pNodes;  // src: GUESS (confidence: low)
    int m_ai0c[2];  // src: GUESS (confidence: low)
    int m_iCount;  // src: GUESS (confidence: low)
    unsigned int m_uiFirst;  // src: GUESS (confidence: low)
    unsigned int m_uiLast;  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
struct Kind_0085e0f0
{
    // src: GUESS (confidence: low)
    __forceinline const void* GetData() const { return &m_iData; }
    int m_i00;  // src: GUESS (confidence: low)
    int m_iFlags;  // src: GUESS (confidence: low)
    int m_iSize;  // src: GUESS (confidence: low)
    int m_iData;  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
struct KindIterator_0085e0f0
{
    // src: GUESS (confidence: low)
    __forceinline KindIterator_0085e0f0() {}
    // src: GUESS (confidence: low)
    __forceinline bool operator==(const KindIterator_0085e0f0& k) const { return m_pNode == k.m_pNode; }
    void* m_pNode;  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class KindMap_0085e0f0
{
public:
    // src: GUESS (confidence: low)
    __forceinline KindIterator_0085e0f0 FindValue(const unsigned int ui) { return Find(ui); }
    // src: GUESS (confidence: low)
    __forceinline KindIterator_0085e0f0 End() { KindIterator_0085e0f0 it; it.m_pNode = m_pHead; return it; }
    // src: GUESS (confidence: low)
    KindIterator_0085e0f0 Find(const unsigned int& uiKind);
    // src: GUESS (confidence: low)
    Kind_0085e0f0& Get(const unsigned int& uiKind);
    int m_ai00[2];  // src: GUESS (confidence: low)
    void* m_pHead;  // src: GUESS (confidence: low)
    char m_ac0c[0x34];  // src: GUESS (confidence: low)
};

// Makes the group.
// src: GUESS (confidence: low)
__forceinline bool MakeGroup_0085e0f0(Group_0085e0f0** ppGroup, const void* pData, int iFlags, void* pAllocator)
{
    return Allocate_0085e0f0((void**)ppGroup, pData, iFlags, 0, pAllocator) == 0;
}

// src: GUESS (confidence: low)
class Library_005a6150
{
public:
    // src: GUESS (confidence: low)
    void Create_0085e0f0(int* piEffect, const Order_005a6150* pkOrder);
    char m_ac000[0x10];  // src: GUESS (confidence: low)
    void* m_pEmitterOwner;  // src: GUESS (confidence: low)
    int m_ai014[2];  // src: GUESS (confidence: low)
    void* m_pAllocator;  // src: GUESS (confidence: low)
    int m_ai020[2];  // src: GUESS (confidence: low)
    int m_iMaxEffects;  // src: GUESS (confidence: low)
    unsigned int m_uiMaxSize;  // src: GUESS (confidence: low)
    char m_ac030[0x10c];  // src: GUESS (confidence: low)
    EmitterList_0085e0f0 m_kEmitters;  // src: GUESS (confidence: low)
    EffectList_0085e0f0 m_kEffects;  // src: GUESS (confidence: low)
    char m_ac17c[0x4c];  // src: GUESS (confidence: low)
    KindMap_0085e0f0 m_kKinds;  // src: GUESS (confidence: low)
    int m_i208;  // src: GUESS (confidence: low)
};
void Library_005a6150::Create_0085e0f0(int* piEffect, const Order_005a6150* pkOrder)
{
    *piEffect = -1;
    if (m_kKinds.FindValue(pkOrder->m_uiKind) == m_kKinds.End())
        return;
    if (m_kEffects.m_iCount == m_iMaxEffects)
        return;
    Kind_0085e0f0& kKind = m_kKinds.Get(pkOrder->m_uiKind);
    if (m_kEmitters.m_iCount + kKind.m_iSize > m_uiMaxSize)
        return;
    Group_0085e0f0* pGroup = 0;
    if (!MakeGroup_0085e0f0(&pGroup, kKind.GetData(), kKind.m_iFlags, m_pAllocator))
        return;
    AddEmitterGroup_0085e0f0(pGroup, m_pEmitterOwner);
    *piEffect = m_kEffects.PushBack(EffectNode_0085e0f0());
    Effect_0085e0f0& kEffect = m_kEffects.GetLast();
    kEffect.Init(pGroup, kKind.m_iSize, pkOrder->m_uiKind, m_i208, pkOrder->m_b48);
    Start_0085e0f0(pGroup);
    for (void* pEmitter = GetEmitter_0085e0f0(pGroup); pEmitter != 0; pEmitter = GetEmitter_0085e0f0(pGroup))
    {
        m_kEmitters.PushBack(EmitterNode_0085e0f0());
        Emitter_0085e0f0& kEmitter = m_kEmitters.GetLast();
        kEmitter.Set(this, *piEffect, 0);
        SetField_00896b90((void**)pEmitter, &kEmitter);
        Advance_0085e0f0(pGroup);
    }
    PlaceSceneNode_0085e0f0(pGroup, pkOrder, pkOrder->m_fScale);
    SetHandlers_0085cf50(pGroup);
    DestroyItems_0085e0f0(pGroup);
    if (!kEffect.m_b10)
        SetAllFloats_0085e0f0(pGroup, 0.0f);
    else
        ApplyOffsets_0085e0f0(pGroup);
}
