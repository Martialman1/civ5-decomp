// c5d-cflags: -/EHsc -/GL -/arch:SSE2 +/arch:SSE
// c5d-review: Fill_005d5920 is repeated here as a static function, because its arguments come in registers.
// Collects the units that are on their way between two plots, for the strategic map to draw.
#include <new>

// src: GUESS (confidence: low)
struct Source_005d5920
{
    int m_ai00[2];             // src: GUESS (confidence: low)
    float m_f08;               // src: GUESS (confidence: low)
    float m_f0c;               // src: GUESS (confidence: low)
    int m_i10;                 // src: GUESS (confidence: low)
    unsigned char m_uc14;      // src: GUESS (confidence: low)
    unsigned char m_uc15;      // src: GUESS (confidence: low)
    unsigned char m_uc16;      // src: GUESS (confidence: low)
    unsigned char m_uc17;      // src: GUESS (confidence: low)
    unsigned char m_bUnk0 : 1;   // +0x18, src: GUESS (confidence: low)
    unsigned char m_bFlag1 : 1;  // src: GUESS (confidence: low)
    unsigned char m_ucUnk2 : 2;   // src: GUESS (confidence: low)
    unsigned char m_bFlag4 : 1;   // src: GUESS (confidence: low)
    unsigned char m_bKind1 : 1;  // src: GUESS (confidence: low)
    unsigned char m_bKind4 : 1;  // src: GUESS (confidence: low)
    unsigned char m_bKind2 : 1;  // src: GUESS (confidence: low)
    unsigned char m_bUnk8 : 1;   // +0x19, src: GUESS (confidence: low)
    unsigned char m_bKind3 : 1;  // src: GUESS (confidence: low)
    unsigned char m_bFlag10 : 1; // src: GUESS (confidence: low)
    unsigned char m_bFlag11 : 1; // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Record_005d5920
{
    float m_f00;                 // src: GUESS (confidence: low)
    float m_f04;                 // src: GUESS (confidence: low)
    unsigned char m_uc08;        // src: GUESS (confidence: low)
    unsigned char m_uc09;        // src: GUESS (confidence: low)
    unsigned char m_ucKind;      // src: GUESS (confidence: low)
    unsigned char m_uc0b;        // src: GUESS (confidence: low)
    unsigned char m_uc0c;        // src: GUESS (confidence: low)
    unsigned char m_bFlag0 : 1;  // +0x0d, src: GUESS (confidence: low)
    unsigned char m_bFlag1 : 1;  // src: GUESS (confidence: low)
    unsigned char m_bFlag2 : 1;  // src: GUESS (confidence: low)
    unsigned char m_bFlag3 : 1;  // src: GUESS (confidence: low)
    unsigned char m_ucLevel : 2; // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low) [0x005d5920]
static __declspec(noinline) void Fill_005d5920(Record_005d5920* pkTo, const Source_005d5920* pkFrom)
{
    if (pkFrom->m_bKind2)
        pkTo->m_ucKind = 2;
    else if (pkFrom->m_bKind3)
        pkTo->m_ucKind = 3;
    else if (pkFrom->m_bKind1)
        pkTo->m_ucKind = 1;
    else
        pkTo->m_ucKind = pkFrom->m_bKind4 ? 4 : 0;
    pkTo->m_uc09 = pkFrom->m_uc14;
    pkTo->m_uc08 = pkFrom->m_uc15;
    pkTo->m_uc0b = pkFrom->m_uc16;
    pkTo->m_uc0c = pkFrom->m_uc17;
    pkTo->m_f00 = pkFrom->m_f08;
    pkTo->m_f04 = pkFrom->m_f0c;
    pkTo->m_bFlag1 = pkFrom->m_bFlag10;
    pkTo->m_bFlag0 = pkFrom->m_bFlag11;
    pkTo->m_bFlag3 = 0;
    pkTo->m_bFlag2 = pkFrom->m_bFlag1;
    pkTo->m_ucLevel = pkFrom->m_bKind1;
}


// src: GUESS (confidence: low)
struct Coord_004b68e0
{
    // src: GUESS (confidence: low)
    __forceinline Coord_004b68e0()
    {
        m_y = 0;
        m_x = 0;
    }
    // src: GUESS (confidence: low)
    __forceinline Coord_004b68e0(int iX, int iY) : m_x(iX), m_y(iY) {}
    int m_x;  // src: GUESS (confidence: low)
    int m_y;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class UnitMove_005cc5c0
{
public:
    // src: GUESS (confidence: low) [0x005cc5c0]
    void GetPosition(Coord_004b68e0& kFrom, Coord_004b68e0& kTo, float& fBetween) const;
    int m_iId;  // src: GUESS (confidence: low)
    char m_ac004[0x448];  // src: GUESS (confidence: low)
};
// What the strategic map draws for one unit.
// src: GUESS (confidence: low)
struct Elem_005d7590
{
    // src: GUESS (confidence: low)
    __forceinline Elem_005d7590() : m_kFrom(0, 0), m_kTo(0, 0) {}
    Record_005d5920 m_kRecord;  // src: GUESS (confidence: low)
    Coord_004b68e0 m_kFrom;  // src: GUESS (confidence: low)
    Coord_004b68e0 m_kTo;  // src: GUESS (confidence: low)
    float m_fBetween;  // src: GUESS (confidence: low)
};
// src: SDK
template <class T, bool bPODType> class BaseVector
{
public:
    // src: SDK
    struct FDefaultFastVectorAllocator;
    // src: SDK
    T* m_pData;
    // src: SDK
    unsigned int m_uiCurrSize;
    // src: SDK
    unsigned int m_uiCurrMaxSize;
};
// src: SDK
template <class T, bool bPODType, unsigned int AllocPool, unsigned int nSubID,
          class FAST_VEC_ALLOC = typename BaseVector<T, bPODType>::FDefaultFastVectorAllocator>
class FFastVector : public BaseVector<T, bPODType>
{
public:
    // src: SDK
    void GrowSize(unsigned int uiFit);
    // src: SDK
    __forceinline void clear() { this->m_uiCurrSize = 0; }
    // src: SDK
    __forceinline void push_back(const T& element)
    {
        if (this->m_uiCurrSize == this->m_uiCurrMaxSize)
            GrowSize(this->m_uiCurrMaxSize);
        new ((void*)&this->m_pData[this->m_uiCurrSize]) T(element);
        ++this->m_uiCurrSize;
    }
};
// src: GUESS (confidence: low)
struct MoveNode_005da390
{
    unsigned int m_uiNext;  // src: GUESS (confidence: low)
    unsigned int m_uiPrev;  // src: GUESS (confidence: low)
    UnitMove_005cc5c0 m_kValue;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class MoveList_005da390
{
public:
    // src: GUESS (confidence: low)
    class Iterator
    {
    public:
        // src: GUESS (confidence: low)
        __forceinline Iterator(const MoveList_005da390* pList, unsigned int uiAt) : m_pList(pList), m_uiAt(uiAt) {}
        // src: GUESS (confidence: low)
        __forceinline const UnitMove_005cc5c0* operator->() const { return &m_pList->m_pNodes[m_uiAt].m_kValue; }
        // src: GUESS (confidence: low)
        __forceinline bool operator!=(const Iterator& kOther) const { return m_uiAt != kOther.m_uiAt; }
        // src: GUESS (confidence: low)
        __forceinline Iterator& operator++()
        {
            m_uiAt = m_uiAt == 0xfffffff ? m_pList->m_uiFirst : m_pList->m_pNodes[m_uiAt].m_uiNext;
            return *this;
        }
        const MoveList_005da390* m_pList;  // src: GUESS (confidence: low)
        unsigned int m_uiAt;  // src: GUESS (confidence: low)
    };
    // src: GUESS (confidence: low)
    __forceinline Iterator begin() const { return Iterator(this, m_uiFirst); }
    // src: GUESS (confidence: low)
    __forceinline Iterator end() const { return Iterator(this, 0xfffffff); }
    int m_ai00[2];  // src: GUESS (confidence: low)
    MoveNode_005da390* m_pNodes;  // src: GUESS (confidence: low)
    int m_ai0c[3];  // src: GUESS (confidence: low)
    unsigned int m_uiFirst;  // src: GUESS (confidence: low)
    unsigned int m_uiLast;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Cell_005da390
{
    int m_iSeen;  // src: GUESS (confidence: low)
    int m_ai004[0x61];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Value_005d3270
{
    int m_ai00[7];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Map_005d3270
{
public:
    // src: GUESS (confidence: low) [0x005d3270]
    Value_005d3270& operator[](const int& key);
    int m_ai00[0x16];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Table_005da390
{
public:
    // src: GUESS (confidence: low)
    __forceinline const Cell_005da390& GetCell(const Coord_004b68e0& k) const
    {
        if ((unsigned int)k.m_x < m_uiWidth && (unsigned int)k.m_y < m_uiHeight)
            return m_akCells[k.m_y * m_uiWidth + k.m_x];
        return m_kNone;
    }
    int m_i00;  // src: GUESS (confidence: low)
    MoveList_005da390 m_kMoves;  // src: GUESS (confidence: low)
    int m_ai24[8];  // src: GUESS (confidence: low)
    unsigned int m_uiWidth;  // src: GUESS (confidence: low)
    unsigned int m_uiHeight;  // src: GUESS (confidence: low)
    Cell_005da390 m_akCells[0x8000];  // src: GUESS (confidence: low)
    Map_005d3270 m_kEntries;  // src: GUESS (confidence: low)
    int m_aic400a4[0x71];  // src: GUESS (confidence: low)
    Cell_005da390 m_kNone;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x00c4fed0]
extern Table_005da390 g_kTable_00c4fed0;
// src: GUESS (confidence: low)
class Map_005d7490
{
public:
    // src: GUESS (confidence: low) [0x005da390]
    void Prepare_005da390();
    // src: GUESS (confidence: low)
    __forceinline bool IsShowAll() const { return (m_uiFlags11d8 >> 12) & 1; }
    char m_ac0000[0x11d8];  // src: GUESS (confidence: low)
    unsigned int m_uiFlags11d8;  // src: GUESS (confidence: low)
    char m_ac11dc[0x30];  // src: GUESS (confidence: low)
    FFastVector<Elem_005d7590, true, 0x15, 0> m_kMoving;  // src: GUESS (confidence: low)
};
void Map_005d7490::Prepare_005da390()
{
    m_kMoving.clear();
    for (MoveList_005da390::Iterator it = g_kTable_00c4fed0.m_kMoves.begin(); it != g_kTable_00c4fed0.m_kMoves.end(); ++it)
    {
        const int iId = it->m_iId;
        const Source_005d5920& kSource = (const Source_005d5920&)g_kTable_00c4fed0.m_kEntries[iId];
        Elem_005d7590 kElem;
        Fill_005d5920(&kElem.m_kRecord, &kSource);
        if (kSource.m_bUnk8 && !kSource.m_bFlag4 && IsShowAll())
            kElem.m_kRecord.m_f04 = 1.0f;
        Coord_004b68e0 kFrom;
        Coord_004b68e0 kTo;
        it->GetPosition(kFrom, kTo, kElem.m_fBetween);
        kElem.m_kFrom = kFrom;
        kElem.m_kTo = kTo;
        const Cell_005da390& kCellA = g_kTable_00c4fed0.GetCell(kFrom);
        const Cell_005da390& kCellB = g_kTable_00c4fed0.GetCell(kTo);
        if (kCellA.m_iSeen != 2)
        {
            if (kCellB.m_iSeen != 2)
                continue;
            kElem.m_kRecord.m_f04 *= kElem.m_fBetween;
        }
        else if (kCellB.m_iSeen != 2)
            kElem.m_kRecord.m_f04 *= 1.0f - kElem.m_fBetween;
        if (kElem.m_kRecord.m_f04 > 0.00001f)
            m_kMoving.push_back(kElem);
    }
}
