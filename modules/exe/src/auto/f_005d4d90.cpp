// c5d-cflags: -/EHsc -/GL -/arch:SSE2 +/arch:SSE
// c5d-review: __declspec(noalias) on SetPlot lets the plot position be read early, as in the original.
// Takes the message that a unit is to be shown on a plot: finds its picture and its player, ends what was still running
// for it and puts its entry on the plot.
#include <map>

// src: GUESS (confidence: low)
struct HexVector_004c0190
{
    // src: GUESS (confidence: low)
    HexVector_004c0190() {}
    // src: GUESS (confidence: low)
    HexVector_004c0190(const HexVector_004c0190& o) : x(o.x), y(o.y), z(o.z) {}
    int x;  // src: GUESS (confidence: low)
    int y;  // src: GUESS (confidence: low)
    int z;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct HexMatrix_004c0190
{
    // src: GUESS (confidence: low) [0x004c0190]
    HexVector_004c0190 Transform(const HexVector_004c0190& v) const;
    int m[4][4];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x00c166e0]
extern HexMatrix_004c0190 g_kHexMatrix_00c166e0;
// src: GUESS (confidence: low) [0x00c16774]
extern int g_iMapWidth_00c16774;
// src: GUESS (confidence: low) [0x00c16778]
extern int g_iMapHeight_00c16778;

// src: GUESS (confidence: low)
struct PlotPoint_005d3890
{
    // src: GUESS (confidence: low)
    __forceinline PlotPoint_005d3890(int iX, int iY) : x(iX), y(iY) {}
    int x;  // src: GUESS (confidence: low)
    int y;  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
struct Fade_005d3a60
{
    int m_iId;  // src: GUESS (confidence: low)
    float m_fDone;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct FadeNode_005d3a60
{
    unsigned int m_uiNext;  // src: GUESS (confidence: low)
    unsigned int m_uiPrev;  // src: GUESS (confidence: low)
    Fade_005d3a60 m_kValue;            // src: GUESS (confidence: low), +0x08
};
// src: GUESS (confidence: low)
class FadeList_005d3a60
{
public:
    // src: GUESS (confidence: low)
    class Iterator
    {
    public:
        // src: GUESS (confidence: low)
        __forceinline Iterator(FadeList_005d3a60* pList, unsigned int uiAt) : m_pList(pList), m_uiAt(uiAt) {}
        // src: GUESS (confidence: low)
        __forceinline Fade_005d3a60* operator->() const { return &m_pList->m_pNodes[m_uiAt].m_kValue; }
        // src: GUESS (confidence: low)
        __forceinline bool operator!=(const Iterator& kOther) const { return m_uiAt != kOther.m_uiAt; }
        // src: GUESS (confidence: low)
        __forceinline Iterator& operator++()
        {
            m_uiAt = m_uiAt == 0xfffffff ? m_pList->m_uiFirst : m_pList->m_pNodes[m_uiAt].m_uiNext;
            return *this;
        }
        FadeList_005d3a60* m_pList;  // src: GUESS (confidence: low)
        unsigned int m_uiAt;  // src: GUESS (confidence: low)
    };
    // src: GUESS (confidence: low)
    __forceinline Iterator begin() { return Iterator(this, m_uiFirst); }
    // src: GUESS (confidence: low)
    __forceinline Iterator end() { return Iterator(this, 0xfffffff); }
    // src: GUESS (confidence: low)
    __forceinline Iterator Erase(const Iterator& itAt)
    {
        unsigned int uiNext = m_pNodes[itAt.m_uiAt].m_uiNext;
        EraseRange(itAt.m_uiAt, uiNext);
        return Iterator(this, uiNext);
    }
    // src: GUESS (confidence: low) [0x0077d5c0]
    void EraseRange(unsigned int uiFirst, unsigned int uiLast);
    int m_ai00[2];  // src: GUESS (confidence: low)
    FadeNode_005d3a60* m_pNodes;  // src: GUESS (confidence: low)
    int m_ai0c[3];  // src: GUESS (confidence: low)
    unsigned int m_uiFirst;      // src: GUESS (confidence: low), +0x18
    unsigned int m_uiLast;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Loose_005d3a60
{
    int m_iId;  // src: GUESS (confidence: low)
    char m_ac004[0x448];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct LooseNode_005d3a60
{
    unsigned int m_uiNext;  // src: GUESS (confidence: low)
    unsigned int m_uiPrev;  // src: GUESS (confidence: low)
    Loose_005d3a60 m_kValue;           // src: GUESS (confidence: low), +0x08
};
// src: GUESS (confidence: low)
class LooseList_005d3a60
{
public:
    // src: GUESS (confidence: low)
    class Iterator
    {
    public:
        // src: GUESS (confidence: low)
        __forceinline Iterator(LooseList_005d3a60* pList, unsigned int uiAt) : m_pList(pList), m_uiAt(uiAt) {}
        // src: GUESS (confidence: low)
        __forceinline Loose_005d3a60* operator->() const { return &m_pList->m_pNodes[m_uiAt].m_kValue; }
        // src: GUESS (confidence: low)
        __forceinline bool operator!=(const Iterator& kOther) const { return m_uiAt != kOther.m_uiAt; }
        // src: GUESS (confidence: low)
        __forceinline Iterator& operator++()
        {
            m_uiAt = m_uiAt == 0xfffffff ? m_pList->m_uiFirst : m_pList->m_pNodes[m_uiAt].m_uiNext;
            return *this;
        }
        LooseList_005d3a60* m_pList;  // src: GUESS (confidence: low)
        unsigned int m_uiAt;  // src: GUESS (confidence: low)
    };
    // src: GUESS (confidence: low)
    __forceinline Iterator begin() { return Iterator(this, m_uiFirst); }
    // src: GUESS (confidence: low)
    __forceinline Iterator end() { return Iterator(this, 0xfffffff); }
    // src: GUESS (confidence: low)
    __forceinline Iterator Erase(const Iterator& itAt)
    {
        unsigned int uiNext = m_pNodes[itAt.m_uiAt].m_uiNext;
        EraseRange(itAt.m_uiAt, uiNext);
        return Iterator(this, uiNext);
    }
    // src: GUESS (confidence: low) [0x005cce00]
    void EraseRange(unsigned int uiFirst, unsigned int uiLast);
    int m_ai00[2];  // src: GUESS (confidence: low)
    LooseNode_005d3a60* m_pNodes;  // src: GUESS (confidence: low)
    int m_ai0c[3];  // src: GUESS (confidence: low)
    unsigned int m_uiFirst;      // src: GUESS (confidence: low), +0x18
    unsigned int m_uiLast;  // src: GUESS (confidence: low)
};
// The values of a unit's entry.
// src: GUESS (confidence: low)
struct Entry_005d4d90
{
    PlotPoint_005d3890 m_kPlot;  // src: GUESS (confidence: low)
    float m_fShown;  // src: GUESS (confidence: low)
    float m_fWanted;  // src: GUESS (confidence: low)
    int m_iNext;  // src: GUESS (confidence: low)
    unsigned char m_ucPicture;  // src: GUESS (confidence: low)
    unsigned char m_ucPlayer;  // src: GUESS (confidence: low)
    unsigned char m_ucKind;  // src: GUESS (confidence: low)
    unsigned char m_ucColour;  // src: GUESS (confidence: low)
    unsigned char m_bUsed : 1;  // src: GUESS (confidence: low)
    unsigned char m_bHidden : 1;  // src: GUESS (confidence: low)
    unsigned char m_bAtOnce : 1;  // src: GUESS (confidence: low)
    unsigned char m_bFading : 1;  // src: GUESS (confidence: low)
    unsigned char m_bNew : 1;  // src: GUESS (confidence: low)
    unsigned char m_bFirst : 1;  // src: GUESS (confidence: low)
    unsigned char m_bMarked : 1;  // src: GUESS (confidence: low)
    unsigned char m_bBit7 : 1;  // src: GUESS (confidence: low)
    unsigned char m_ucState : 4;  // src: GUESS (confidence: low)
    unsigned char m_ucRest : 4;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Key_005d3a60
{
    // src: GUESS (confidence: low)
    __forceinline Key_005d3a60(int iId) : m_iId(iId) {}
    int m_iId;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Entries_005d4d90
{
public:
    // src: GUESS (confidence: low) [0x005d3270]
    Entry_005d4d90& Get(const Key_005d3a60& kKey);
    char m_ac00[0x58];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class UnitInfo_005d4d90
{
public:
    // src: GUESS (confidence: low)
    virtual void __stdcall Handle0() = 0;
    // src: GUESS (confidence: low)
    virtual void __stdcall Release() = 0;
    // src: GUESS (confidence: low)
    virtual void __stdcall Handle2() = 0;
    // src: GUESS (confidence: low)
    virtual void __stdcall Handle3() = 0;
    // src: GUESS (confidence: low)
    virtual void __stdcall Handle4() = 0;
    // src: GUESS (confidence: low)
    virtual void __stdcall Handle5() = 0;
    // src: GUESS (confidence: low)
    virtual void __stdcall Handle6() = 0;
    // src: GUESS (confidence: low)
    virtual const char* __stdcall GetType() = 0;
};
// src: GUESS (confidence: low)
class Unit_005d4d90
{
public:
    // src: GUESS (confidence: low)
    virtual void __stdcall Handle0() = 0;
    // src: GUESS (confidence: low)
    virtual void __stdcall Release() = 0;
    // src: GUESS (confidence: low)
    virtual void __stdcall Handle2() = 0;
    // src: GUESS (confidence: low)
    virtual void __stdcall Handle3() = 0;
    // src: GUESS (confidence: low)
    virtual void __stdcall Handle4() = 0;
    // src: GUESS (confidence: low)
    virtual void __stdcall Handle5() = 0;
    // src: GUESS (confidence: low)
    virtual void __stdcall Handle6() = 0;
    // src: GUESS (confidence: low)
    virtual void __stdcall Handle7() = 0;
    // src: GUESS (confidence: low)
    virtual void __stdcall Handle8() = 0;
    // src: GUESS (confidence: low)
    virtual void __stdcall Handle9() = 0;
    // src: GUESS (confidence: low)
    virtual int __stdcall GetKind() = 0;
    // src: GUESS (confidence: low)
    virtual void __stdcall Handle11() = 0;
    // src: GUESS (confidence: low)
    virtual void __stdcall Handle12() = 0;
    // src: GUESS (confidence: low)
    virtual void __stdcall Handle13() = 0;
    // src: GUESS (confidence: low)
    virtual void __stdcall Handle14() = 0;
    // src: GUESS (confidence: low)
    virtual void __stdcall Handle15() = 0;
    // src: GUESS (confidence: low)
    virtual void __stdcall Handle16() = 0;
    // src: GUESS (confidence: low)
    virtual void __stdcall Handle17() = 0;
    // src: GUESS (confidence: low)
    virtual UnitInfo_005d4d90* __stdcall GetInfo() = 0;
    // src: GUESS (confidence: low)
    virtual void __stdcall Handle19() = 0;
    // src: GUESS (confidence: low)
    virtual void __stdcall Handle20() = 0;
    // src: GUESS (confidence: low)
    virtual void __stdcall Handle21() = 0;
    // src: GUESS (confidence: low)
    virtual int __stdcall GetColour() = 0;
};
// src: GUESS (confidence: low)
class PlayerObject_0040c140
{
public:
    // src: GUESS (confidence: low)
    virtual void __stdcall Handle0() = 0;
    // src: GUESS (confidence: low)
    virtual void __stdcall Release() = 0;
    // src: GUESS (confidence: low)
    virtual void __stdcall Handle2() = 0;
    // src: GUESS (confidence: low)
    virtual void __stdcall Handle3() = 0;
    // src: GUESS (confidence: low)
    virtual void __stdcall Handle4() = 0;
    // src: GUESS (confidence: low)
    virtual void __stdcall Handle5() = 0;
    // src: GUESS (confidence: low)
    virtual void __stdcall Handle6() = 0;
    // src: GUESS (confidence: low)
    virtual void __stdcall Handle7() = 0;
    // src: GUESS (confidence: low)
    virtual void __stdcall Handle8() = 0;
    // src: GUESS (confidence: low)
    virtual void __stdcall Handle9() = 0;
    // src: GUESS (confidence: low)
    virtual void __stdcall Handle10() = 0;
    // src: GUESS (confidence: low)
    virtual void __stdcall Handle11() = 0;
    // src: GUESS (confidence: low)
    virtual void __stdcall Handle12() = 0;
    // src: GUESS (confidence: low)
    virtual void __stdcall Handle13() = 0;
    // src: GUESS (confidence: low)
    virtual void __stdcall Handle14() = 0;
    // src: GUESS (confidence: low)
    virtual void __stdcall Handle15() = 0;
    // src: GUESS (confidence: low)
    virtual void __stdcall Handle16() = 0;
    // src: GUESS (confidence: low)
    virtual void __stdcall Handle17() = 0;
    // src: GUESS (confidence: low)
    virtual void __stdcall Handle18() = 0;
    // src: GUESS (confidence: low)
    virtual void __stdcall Handle19() = 0;
    // src: GUESS (confidence: low)
    virtual void __stdcall Handle20() = 0;
    // src: GUESS (confidence: low)
    virtual void __stdcall Handle21() = 0;
    // src: GUESS (confidence: low)
    virtual void __stdcall Handle22() = 0;
    // src: GUESS (confidence: low)
    virtual void __stdcall Handle23() = 0;
    // src: GUESS (confidence: low)
    virtual void __stdcall Handle24() = 0;
    // src: GUESS (confidence: low)
    virtual void __stdcall Handle25() = 0;
    // src: GUESS (confidence: low)
    virtual void __stdcall Handle26() = 0;
    // src: GUESS (confidence: low)
    virtual void __stdcall Handle27() = 0;
    // src: GUESS (confidence: low)
    virtual void __stdcall Handle28() = 0;
    // src: GUESS (confidence: low)
    virtual void __stdcall Handle29() = 0;
    // src: GUESS (confidence: low)
    virtual void __stdcall Handle30() = 0;
    // src: GUESS (confidence: low)
    virtual void __stdcall Handle31() = 0;
    // src: GUESS (confidence: low)
    virtual void __stdcall Handle32() = 0;
    // src: GUESS (confidence: low)
    virtual void __stdcall Handle33() = 0;
    // src: GUESS (confidence: low)
    virtual void __stdcall Handle34() = 0;
    // src: GUESS (confidence: low)
    virtual void __stdcall Handle35() = 0;
    // src: GUESS (confidence: low)
    virtual void __stdcall Handle36() = 0;
    // src: GUESS (confidence: low)
    virtual void __stdcall Handle37() = 0;
    // src: GUESS (confidence: low)
    virtual void __stdcall Handle38() = 0;
    // src: GUESS (confidence: low)
    virtual Unit_005d4d90* __stdcall GetUnit(int iUnit) = 0;
};
// src: GUESS (confidence: low)
struct Handle_0040c140
{
    // src: GUESS (confidence: low)
    Handle_0040c140(const Handle_0040c140& other);
    // src: GUESS (confidence: low)
    __forceinline ~Handle_0040c140()
    {
        if (m_object)
            m_object->Release();
    }
    // src: GUESS (confidence: low)
    __forceinline PlayerObject_0040c140* Detach()
    {
        PlayerObject_0040c140* p = m_object;
        m_object = 0;
        return p;
    }
    PlayerObject_0040c140* m_object;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x006c7fd0]
Handle_0040c140 CreateHandle_0040c140(int key);
// src: GUESS (confidence: low)
class StringPool_004c61e0
{
public:
    // src: GUESS (confidence: low) [0x004c61e0]
    int Find(const char* szName);
};
// src: GUESS (confidence: low) [0x00a3443c]
extern StringPool_004c61e0 g_kUnitNames_00a3443c;
// src: GUESS (confidence: low)
struct MapValue_005cdb20
{
    int m_data[1];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Owner_005cdca0
{
public:
    // src: GUESS (confidence: low) [0x005cdca0]
    bool TryGetValue(int iKey, int* piValue);
    // src: GUESS (confidence: low)
    __forceinline bool Get(int iKey, int* piValue)
    {
        std::map<int, MapValue_005cdb20>::iterator it;
        it = m_kValues.find(iKey);
        if (it != m_kValues.end())
        {
            *piValue = it->second.m_data[0];
            return true;
        }
        return false;
    }
    std::map<int, MapValue_005cdb20> m_kValues;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x00c4fcc0]
extern Owner_005cdca0 g_kUnitIcons_00c4fcc0;
// src: GUESS (confidence: low)
struct ShowUnit_005d4d90
{
    int m_i00;  // src: GUESS (confidence: low)
    int m_iUnit;  // src: GUESS (confidence: low)
    int m_iPlayer;  // src: GUESS (confidence: low)
    char m_ac0c[0x2c];  // src: GUESS (confidence: low)
    HexVector_004c0190 m_kPlace;  // src: GUESS (confidence: low)
    int m_iPicture;  // src: GUESS (confidence: low)
    char m_ac48[0x11];  // src: GUESS (confidence: low)
    bool m_bHidden;  // src: GUESS (confidence: low)
    bool m_bFirst;  // src: GUESS (confidence: low)
    bool m_bMarked;  // src: GUESS (confidence: low)
    bool m_bAtOnce;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class View_005d3a60
{
public:
    // src: GUESS (confidence: low) [0x005d3650]
    void RemoveFromPlot(const struct State_005d3a60* pPlace, int iId);
};
// src: GUESS (confidence: low)
__forceinline bool IsOnMap_005d4d90(const PlotPoint_005d3890& kPlot)
{
    return kPlot.x >= 0 && kPlot.x < g_iMapWidth_00c16774 && kPlot.y >= 0 && kPlot.y < g_iMapHeight_00c16778;
}
// src: GUESS (confidence: low)
__forceinline PlotPoint_005d3890 ToPlot_005d4d90(HexVector_004c0190 kPlace)
{
    const HexVector_004c0190 k = g_kHexMatrix_00c166e0.Transform(kPlace);
    return PlotPoint_005d3890(k.x + (k.y >> 1), k.y);
}
// src: GUESS (confidence: low)
__forceinline int GetPicture_005d4d90(const char* szType)
{
    const int iType = g_kUnitNames_00a3443c.Find(szType);
    int iPicture = -1;
    g_kUnitIcons_00c4fcc0.TryGetValue(iType, &iPicture);
    return iPicture;
}
// src: GUESS (confidence: low)
__forceinline int MakeKey_005d4d90(int iPlayer, int iUnit)
{
    if (iUnit == -1)
        iUnit = 0xffffff;
    return (iUnit & 0xffffff) | (iPlayer << 24);
}
// src: GUESS (confidence: low)
class PlotTable_005d3890
{
public:
    // src: GUESS (confidence: low) [0x005d4780]
    __declspec(noalias) void SetPlot(const PlotPoint_005d3890& kPlot, unsigned int uiKey);
    // src: GUESS (confidence: low) [0x005d4d90]
    void OnShowUnit_005d4d90(const ShowUnit_005d4d90* pkMessage);

    int m_i00;  // src: GUESS (confidence: low)
    LooseList_005d3a60 m_kLoose;  // src: GUESS (confidence: low)
    char m_ac000024[0xc4004c - 0x24];  // src: GUESS (confidence: low)
    Entries_005d4d90 m_kEntries;  // src: GUESS (confidence: low)
    FadeList_005d3a60 m_kFades;  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
void PlotTable_005d3890::OnShowUnit_005d4d90(const ShowUnit_005d4d90* pkMessage)
{
    const PlotPoint_005d3890 kPlot = ToPlot_005d4d90(pkMessage->m_kPlace);
    if (!IsOnMap_005d4d90(kPlot))
        return;
    const int iPlayer = pkMessage->m_iPlayer;
    int iPicture = -1;
    g_kUnitIcons_00c4fcc0.Get(pkMessage->m_iPicture, &iPicture);
    int iKind = 2;
    int iColour = -1;
    if ((unsigned int)iPlayer <= 63)
    {
        PlayerObject_0040c140* const pkPlayer = CreateHandle_0040c140(iPlayer).Detach();
        const int iUnit = pkMessage->m_iUnit;
        Unit_005d4d90* const pkUnit = pkPlayer->GetUnit(iUnit);
        if (pkUnit)
        {
            iKind = pkUnit->GetKind();
            iColour = pkUnit->GetColour();
            if (iPicture == -1)
            {
                UnitInfo_005d4d90* const pkInfo = pkUnit->GetInfo();
                const char* const szType = pkInfo->GetType();
                if (szType && *szType)
                    iPicture = GetPicture_005d4d90(szType);
                pkInfo->Release();
            }
            pkUnit->Release();
        }
        pkPlayer->Release();
    }
    const int iKey = MakeKey_005d4d90(iPlayer, pkMessage->m_iUnit);
    for (FadeList_005d3a60::Iterator it = m_kFades.begin(); it != m_kFades.end(); ++it)
    {
        if (it->m_iId == iKey)
            it = m_kFades.Erase(it);
    }
    for (LooseList_005d3a60::Iterator it = m_kLoose.begin(); it != m_kLoose.end(); ++it)
    {
        if (it->m_iId == iKey)
            it = m_kLoose.Erase(it);
    }
    Entry_005d4d90& kEntry = m_kEntries.Get(Key_005d3a60(iKey));
    if (-1 != kEntry.m_kPlot.x && kEntry.m_kPlot.y != -1)
        ((View_005d3a60*)this)->RemoveFromPlot((const State_005d3a60*)&kEntry, iKey);
    kEntry.m_ucPlayer = (unsigned char)iPlayer;
    kEntry.m_ucPicture = (unsigned char)iPicture;
    kEntry.m_ucKind = (unsigned char)iKind;
    kEntry.m_ucColour = (unsigned char)iColour;
    kEntry.m_bHidden = pkMessage->m_bHidden;
    kEntry.m_bAtOnce = pkMessage->m_bAtOnce;
    kEntry.m_bNew = !pkMessage->m_bAtOnce;
    kEntry.m_bFading = false;
    kEntry.m_bFirst = pkMessage->m_bFirst;
    kEntry.m_bMarked = pkMessage->m_bMarked;
    kEntry.m_bBit7 = false;
    kEntry.m_ucState = 0;
    kEntry.m_bUsed = true;
    kEntry.m_kPlot = kPlot;
    kEntry.m_fShown = 1.0f;
    kEntry.m_fWanted = pkMessage->m_bAtOnce ? 1.0f : 0.0f;
    kEntry.m_iNext = -1;
    SetPlot(kPlot, iKey);
}
