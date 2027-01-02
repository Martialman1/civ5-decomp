// c5d-cflags: -/EHsc -/GL -/arch:SSE2 +/arch:SSE
// c5d-review: __declspec(noalias) on the function that fills the description: without it reads of the description
// come in another order.
// Starts the effect of a trigger that hands a thing over: takes the particle trigger with its number, and writes the
// place, the effect and the way to go to the trace, then the effect of the particle trigger as f_0064d6d0.cpp does.
// src: GUESS (confidence: low)
struct Matrix_0064d1c0
{
    int m_ai00[16];  // src: GUESS (confidence: low)
};
// Where the bone of a trigger is, and when it goes off.
// src: GUESS (confidence: low)
struct Description_0064d1c0
{
    // src: GUESS (confidence: low)
    Description_0064d1c0() : m_bValid(false) {}
    Matrix_0064d1c0 m_kRest;  // src: GUESS (confidence: low)
    // src: GUESS (confidence: low)
    __forceinline const Matrix_0064d1c0& GetNow() const { return m_kNow; }
    Matrix_0064d1c0 m_kNow;  // src: GUESS (confidence: low)
    __int64 m_llTrigger;  // src: GUESS (confidence: low)
    float m_fScale;  // src: GUESS (confidence: low)
    unsigned __int64 m_ullTime;  // src: GUESS (confidence: low)
    bool m_bValid;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Event_0064d1c0;
// src: GUESS (confidence: low)
class Track_0064d3d0
{
public:
    // src: GUESS (confidence: low)
    virtual void V00();
    // src: GUESS (confidence: low)
    virtual void V01();
    // src: GUESS (confidence: low)
    virtual void V02();
    // src: GUESS (confidence: low)
    virtual void V03();
    // src: GUESS (confidence: low)
    virtual void V04();
    // src: GUESS (confidence: low)
    virtual void V05();
    // src: GUESS (confidence: low)
    virtual const char* GetBone();
    // src: GUESS (confidence: low) [0x0064d1c0]
    __declspec(noalias) Description_0064d1c0 Describe_0064d1c0(Event_0064d1c0* pkEvent, int iFrame);
    int m_ai04[3];  // src: GUESS (confidence: low)
    int m_iTrigger;  // src: GUESS (confidence: low)
    float m_afTo[3];  // src: GUESS (confidence: low)
    float m_fTime;  // src: GUESS (confidence: low)
    int m_ai24[20];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Names_004ddd40
{
public:
    // src: GUESS (confidence: low) [0x0084cd60]
    const char* GetName();
};
// src: GUESS (confidence: low)
class Named_0064e250
{
public:
    // src: GUESS (confidence: low)
    virtual void V00();
    // src: GUESS (confidence: low)
    virtual unsigned int GetId();
    int m_ai04[6];  // src: GUESS (confidence: low)
};
// A trigger that starts a particle effect.
// src: GUESS (confidence: low)
struct Particle_0064e250
{
    int m_i00;  // src: GUESS (confidence: low)
    Named_0064e250 m_kEffect;  // src: GUESS (confidence: low)
    Track_0064d3d0 m_kTrack;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct TypeHandle_0064d510;
// src: GUESS (confidence: low) [0x0064d510]
TypeHandle_0064d510& GetType_cvParticleEffectTrigger();
// src: GUESS (confidence: low)
class Item_0048bc80
{
public:
    // src: GUESS (confidence: low)
    virtual void V00();
    // src: GUESS (confidence: low)
    virtual void V01();
    // src: GUESS (confidence: low)
    virtual void V02();
    // src: GUESS (confidence: low)
    virtual void* QueryType(TypeHandle_0064d510& kType);
};
// src: GUESS (confidence: low)
struct ItemNode_0064e250
{
    int m_ai00[2];  // src: GUESS (confidence: low)
    int m_iKey;  // src: GUESS (confidence: low)
    Item_0048bc80* m_pkItem;  // src: GUESS (confidence: low)
};
// A place in a hash map from the library.
// src: GUESS (confidence: low)
struct ItemIterator_0064e250
{
    // src: GUESS (confidence: low)
    ItemIterator_0064e250(const ItemIterator_0064e250& k);
    ItemNode_0064e250* m_pkNode;  // src: GUESS (confidence: low)
    int m_i04;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class ItemMap_0064e250
{
public:
    // src: GUESS (confidence: low) [0x0048c130]
    ItemIterator_0064e250 Find(const int& iKey) const;
    // src: GUESS (confidence: low)
    __forceinline Item_0048bc80* FindItem(const int& iKey) const
    {
        const ItemIterator_0064e250 kItem = Find(iKey);
        {
            return kItem.m_pkNode == m_pkHead ? 0 : kItem.m_pkNode->m_pkItem;
        }
    }
    int m_ai00[2];  // src: GUESS (confidence: low)
    ItemNode_0064e250* m_pkHead;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Triggers_0064e250
{
public:
    // src: GUESS (confidence: low)
    virtual void V00();
    // src: GUESS (confidence: low)
    virtual void V01();
    // src: GUESS (confidence: low)
    virtual void V02();
    // src: GUESS (confidence: low)
    virtual void V03();
    // src: GUESS (confidence: low)
    virtual void V04();
    // src: GUESS (confidence: low)
    virtual void V05();
    // src: GUESS (confidence: low)
    virtual void V06();
    // src: GUESS (confidence: low)
    virtual const ItemMap_0064e250* GetItems();
};
// src: GUESS (confidence: low)
class Model_0064e250
{
public:
    // src: GUESS (confidence: low)
    virtual void V00();
    // src: GUESS (confidence: low)
    virtual void V01();
    // src: GUESS (confidence: low)
    virtual void V02();
    // src: GUESS (confidence: low)
    virtual void V03();
    // src: GUESS (confidence: low)
    virtual Triggers_0064e250* GetTriggers();
};
// src: GUESS (confidence: low)
class Source_0064e250
{
public:
    // src: GUESS (confidence: low)
    virtual void V00();
    // src: GUESS (confidence: low)
    virtual void V01();
    // src: GUESS (confidence: low)
    virtual void V02();
    // src: GUESS (confidence: low)
    virtual void V03();
    // src: GUESS (confidence: low)
    virtual void V04();
    // src: GUESS (confidence: low)
    virtual Model_0064e250* GetModel();
};
// src: GUESS (confidence: low)
struct Event_0064d1c0
{
    int m_ai00[3];  // src: GUESS (confidence: low)
    Source_0064e250 m_kSource;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x00481440]
int __cdecl StringCrc_00481440(const char* sz);
// src: GUESS (confidence: low)
struct Transfer_0064e250
{
    Matrix_0064d1c0 m_kMatrix;  // src: GUESS (confidence: low)
    __int64 m_llTrigger;  // src: GUESS (confidence: low)
    unsigned __int64 m_ullId;  // src: GUESS (confidence: low)
    int m_iEffect;  // src: GUESS (confidence: low)
    float m_fScale;  // src: GUESS (confidence: low)
    Matrix_0064d1c0 m_kRest;  // src: GUESS (confidence: low)
    int m_aiTo[3];  // src: GUESS (confidence: low)
    float m_fTime;  // src: GUESS (confidence: low)
    unsigned __int64 m_ullUnit;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x0064e230]
Transfer_0064e250* __cdecl AllocTransfer_0064e230();
// src: GUESS (confidence: low)
struct Trace_004c4110
{
    Matrix_0064d1c0 m_kMatrix;  // src: GUESS (confidence: low)
    __int64 m_llTrigger;  // src: GUESS (confidence: low)
    unsigned __int64 m_ullId;  // src: GUESS (confidence: low)
    int m_iEffect;  // src: GUESS (confidence: low)
    float m_fScale;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x004c4110]
void* AllocTrace_004c4110();
// src: GUESS (confidence: low)
class CmdListOwner_0064b400
{
public:
    // src: GUESS (confidence: low) [0x0064aa90]
    const char* GetName_0064aa90(int iEffect);
};
// src: GUESS (confidence: low) [0x00b1fb10]
extern CmdListOwner_0064b400 g_kObject_00b1fb10;
// src: GUESS (confidence: low)
class View_0064ab60
{
public:
    // src: GUESS (confidence: low) [0x0064ab60]
    bool Has(int iEffect);
};
// src: GUESS (confidence: low)
class Screen_0061d580;
// src: GUESS (confidence: low) [0x02bf4b78]
extern Screen_0061d580 g_kObject_02bf4b78;
// src: GUESS (confidence: low)
struct Reference_0064e250
{
    // src: GUESS (confidence: low)
    __forceinline Reference_0064e250(Screen_0061d580* pkScreen, unsigned int uiUnit) : m_pkScreen(pkScreen),
        m_uiUnit(uiUnit) {}
    // src: GUESS (confidence: low) [0x0061b520]
    bool IsValid() const;
    Screen_0061d580* m_pkScreen;  // src: GUESS (confidence: low)
    unsigned int m_uiUnit;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Paths_0064ab90
{
public:
    // src: GUESS (confidence: low) [0x00626410]
    int GetForUnit_00626410(const Reference_0064e250* pkUnit, const char* szEffect, int iEffect);
    // src: GUESS (confidence: low) [0x006262c0]
    int Load_006262c0(const char* szEffect, int iEffect);
};
// src: GUESS (confidence: low) [0x02bf5140]
extern Paths_0064ab90 g_kPaths_0064ab90;
// src: GUESS (confidence: low)
class cvTransferEffectTrigger_0064e490
{
public:
    // src: GUESS (confidence: low) [0x0064e250]
    void Run_0064e250(int iArg, Event_0064d1c0* pkEvent);

private:
    int m_ai00[8];  // src: GUESS (confidence: low)
    Track_0064d3d0 m_kTrack;  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
// src: GUESS (confidence: low)
__forceinline Item_0048bc80* FindItem_0064e250(Event_0064d1c0* pkEvent, int iTrigger)
{
    if (0 == iTrigger)
        return 0;
    return pkEvent->m_kSource.GetModel()->GetTriggers()->GetItems()->FindItem(iTrigger);
}
// A place, copied as three whole numbers.
// src: GUESS (confidence: low)
struct Place_0064e250
{
    int m_ai[3];  // src: GUESS (confidence: low)
};
void cvTransferEffectTrigger_0064e490::Run_0064e250(int, Event_0064d1c0* pkEvent)
{
    Item_0048bc80* pkItem = FindItem_0064e250(pkEvent, m_kTrack.m_iTrigger);
    if (0 == pkItem)
        return;
    Particle_0064e250* pkParticle = (Particle_0064e250*)pkItem->QueryType(GetType_cvParticleEffectTrigger());
    if (pkParticle == 0)
        return;
    int iEffect = StringCrc_00481440(((Names_004ddd40*)pkParticle)->GetName());
    const int iBone = StringCrc_00481440(pkParticle->m_kTrack.GetBone());
    const unsigned int uiId = pkParticle->m_kEffect.GetId();
    Description_0064d1c0 kWhere = m_kTrack.Describe_0064d1c0(pkEvent, iBone);
    const char* szEffect = g_kObject_00b1fb10.GetName_0064aa90(iEffect);
    if (szEffect != 0)
    {
        const unsigned __int64& ullUnit = kWhere.m_ullTime;
        Reference_0064e250 kUnit(&g_kObject_02bf4b78, (unsigned int)ullUnit);
        if (kUnit.IsValid())
            iEffect = g_kPaths_0064ab90.GetForUnit_00626410(&kUnit, szEffect, iEffect);
    }
    if (!((View_0064ab60&)g_kObject_00b1fb10).Has(iEffect))
        iEffect = g_kPaths_0064ab90.Load_006262c0(szEffect, iEffect);
    if (((View_0064ab60&)g_kObject_00b1fb10).Has(iEffect) && kWhere.m_bValid)
    {
        Transfer_0064e250* pkTransfer = AllocTransfer_0064e230();
        pkTransfer->m_kMatrix = kWhere.m_kNow;
        pkTransfer->m_llTrigger = kWhere.m_llTrigger;
        pkTransfer->m_iEffect = iEffect;
        pkTransfer->m_fScale = kWhere.m_fScale;
        pkTransfer->m_ullId = uiId;
        pkTransfer->m_kRest = kWhere.m_kRest;
        *(Place_0064e250*)pkTransfer->m_aiTo = *(const Place_0064e250*)m_kTrack.m_afTo;
        pkTransfer->m_fTime = m_kTrack.m_fTime;
        pkTransfer->m_ullUnit = kWhere.m_ullTime;
        Trace_004c4110* pkTrace = (Trace_004c4110*)AllocTrace_004c4110();
        pkTrace->m_kMatrix = kWhere.m_kNow;
        pkTrace->m_llTrigger = kWhere.m_llTrigger;
        pkTrace->m_ullId = uiId;
        pkTrace->m_fScale = kWhere.m_fScale;
        pkTrace->m_iEffect = iEffect;
    }
}
