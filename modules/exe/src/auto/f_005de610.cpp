// c5d-cflags: -/EHsc -/GL -/arch:SSE2 +/arch:SSE +/GS-
// c5d-review: some fields of a new square are reached through the array again instead of the reference: with one way for all
// of them the compiler puts two instructions before the colour copy in another order.
// Draws the small map's marks: collects the pictures that lie in one of its views, and puts a square for each one into as
// many buffers as they need, with a record for every run that has the same kind and texture.
#include <new>
#include <algorithm>
#include <string.h>

// The place that the temporary heap's header gives when it asks for memory.
extern const char g_szFile_00a1a2f8[];  // src: GUESS (confidence: medium) [0x00a1a2f8]
void* operator new(unsigned int uiSize, const char* szFile, int iLine, int iPool, int iTag);  // src: SDK [0x0045e0a0]
void FStringFree(void* pBlock);  // src: SDK [0x0045e060]
// src: GUESS (confidence: low)
class TempHeap
{
public:
    unsigned char* Allocate(const unsigned int uiBytes);  // src: SDK [0x00476ab0]
};
extern "C" TempHeap* GetTempHeap();  // src: SDK [0x004769c0]
// src: GUESS (confidence: low)
struct MemoryRange_00829ca0
{
    int Contains(unsigned int uiAddress) const;  // src: GUESS (confidence: medium) [0x00476b80]
};
// src: GUESS (confidence: low)
struct LockState_00829c50
{
    void Release(int iAddress);  // src: GUESS (confidence: medium) [0x00476b30]
};
// An array in the temporary heap.
// src: GUESS (confidence: low)
template <class T, int iTag> class TempArray_005de610
{
public:
    // src: GUESS (confidence: low)
    __forceinline TempArray_005de610(unsigned int uiCount)
    {
        TempHeap* pkHeap = GetTempHeap();
        const unsigned int uiBytes = uiCount * sizeof(T);
        m_pData = (T*)pkHeap->Allocate(uiBytes);
        if (!m_pData)
            m_pData = (T*)operator new(uiBytes, g_szFile_00a1a2f8, 178, 0x3f, iTag);
    }
    // src: GUESS (confidence: low)
    __forceinline ~TempArray_005de610()
    {
        TempHeap* pkHeap = GetTempHeap();
        if (((MemoryRange_00829ca0*)pkHeap)->Contains((unsigned int)m_pData))
            ((LockState_00829c50*)pkHeap)->Release((int)m_pData);
        else
            FStringFree(m_pData);
    }
    // src: GUESS (confidence: low)
    __forceinline T& operator[](unsigned int ui) { return m_pData[ui]; }
    T* m_pData;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct UnkRecord80_0313de88
{
    int m_i00;  // src: GUESS (confidence: low)
    int m_iIndices;  // src: GUESS (confidence: low)
    int m_iVertices;  // src: GUESS (confidence: low)
    int m_iTriangles;  // src: GUESS (confidence: low)
    int m_iFirstIndex;  // src: GUESS (confidence: low)
    int m_i14;  // src: GUESS (confidence: low)
    int m_i18;  // src: GUESS (confidence: low)
    unsigned short m_ausTextures[26];  // src: GUESS (confidence: low)
    unsigned short m_ausSamplers[22];  // src: GUESS (confidence: low)
    unsigned char m_ucTextures;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class HandleUser_0082a0e0
{
public:
    // src: GUESS (confidence: low) [0x0082ca50]
    void AcquireRecord(UnkRecord80_0313de88** ppRecord, unsigned int* puiHandle, short sType);
    // src: GUESS (confidence: low) [0x0082a0e0]
    int ReleaseHandle(unsigned int uiHandle);
};
// src: GUESS (confidence: low)
class Textures_0044d0f0
{
public:
    int CreateIndexBuffer(int iFormat, int iCount, int i2, int i3);    // src: GUESS (confidence: low) [0x0082c320]
    int CreateVertexBuffer(int iFormat, int iCount, int i2, int i3);   // src: GUESS (confidence: low) [0x0082c180]
    void* LockVertexBuffer(int iBuffer, int iFlags);                   // src: GUESS (confidence: low) [0x00824d80]
    void UnlockVertexBuffer(int iBuffer, int iOffset, int iBytes);     // src: GUESS (confidence: low) [0x00824dc0]
    void* LockIndexBuffer(int iBuffer, int iFlags);                    // src: GUESS (confidence: low) [0x00824f20]
    void UnlockIndexBuffer(int iBuffer, int iOffset, int iBytes);      // src: GUESS (confidence: low) [0x00824f60]
};
// src: GUESS (confidence: low) [0x02ea1430]
extern Textures_0044d0f0* g_pkTextures_0044d0f0;

// src: GUESS (confidence: low)
template <class T, bool bPODType> class BaseVector
{
public:
    struct FDefaultFastVectorAllocator;  // src: GUESS (confidence: low)
    T* m_pData;  // src: GUESS (confidence: low)
    unsigned int m_uiCurrSize;  // src: GUESS (confidence: low)
    unsigned int m_uiCurrMaxSize;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
template <class T, bool bPODType, unsigned int AllocPool, unsigned int nSubID,
          class FAST_VEC_ALLOC = typename BaseVector<T, bPODType>::FDefaultFastVectorAllocator>
class FFastVector : public BaseVector<T, bPODType>
{
public:
    // src: GUESS (confidence: low)
    void GrowSize(unsigned int uiFit);
    // src: GUESS (confidence: low)
    void SetSize(unsigned int uiSize);
    // src: GUESS (confidence: low)
    __forceinline void reserve(unsigned int uiSize)
    {
        if (uiSize > this->m_uiCurrMaxSize)
            SetSize(uiSize);
    }
    // src: GUESS (confidence: low)
    __forceinline unsigned int size() const { return this->m_uiCurrSize; }
    // src: GUESS (confidence: low)
    __forceinline T& operator[](unsigned int ui) { return this->m_pData[ui]; }
    // src: GUESS (confidence: low)
    __forceinline const T& operator[](unsigned int ui) const { return this->m_pData[ui]; }
    // src: GUESS (confidence: low)
    __forceinline T& back() { return this->m_pData[this->m_uiCurrSize - 1]; }
    // src: GUESS (confidence: low)
    __forceinline void Resize(unsigned int ui)
    {
        if (ui > this->m_uiCurrMaxSize)
            SetSize(ui);
        for (unsigned int i = this->m_uiCurrSize; i < ui; ++i)
            new ((void*)&this->m_pData[i]) T();
        this->m_uiCurrSize = ui;
    }
    // src: GUESS (confidence: low)
    __forceinline void push_back(const T& element)
    {
        if (this->m_uiCurrSize == this->m_uiCurrMaxSize)
            GrowSize(this->m_uiCurrMaxSize);
        T* const pk = &this->m_pData[this->m_uiCurrSize];
        new ((void*)pk) T(element);
        ++this->m_uiCurrSize;
    }
};
// src: GUESS (confidence: low)
struct Elem_005dc590 { int m_i; __forceinline Elem_005dc590(int i)
    : m_i(i) {} __forceinline operator int() const { return m_i; } };
// src: GUESS (confidence: low)
struct Elem_005dc620 { int m_i; __forceinline Elem_005dc620(int i)
   
       
           
               
                   
                       
                           
                               
                                   
                                       
                                           
                                               
                                                   
                                                       
                                                           
                                                               
                                                                   
                                                                       
                                                                           
                                                                               
                                                                                   
                                                                                       
                                                                                           
                                                                                               
                                                                                                   
                                                                                                       
                                                                                                           
                                                                                                               
                                                                                                                   
                                                                                                                        : m_i(i) {} __forceinline operator int() const { return m_i; } __forceinline Elem_005dc620(const Elem_005dc620& k) : m_i(k.m_i) {} };
// src: GUESS (confidence: low)
struct Elem_005ddd20;
// src: GUESS (confidence: low)
struct Elem_005dddc0;
typedef FFastVector<Elem_005ddd20, true, 0x3f, 4> VertexGrow_005de610;
typedef FFastVector<Elem_005dddc0, true, 0x3f, 5> IndexGrow_005de610;
// src: GUESS (confidence: low)
struct Elem_005ddfb0
{
    int m_iKind;  // src: GUESS (confidence: low)
    unsigned int m_uiRecord;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
template <class T, class G, unsigned int nSubID> class Buffers_005de610 : public FFastVector<T, true, 0x3f, nSubID>
{
public:
    // src: GUESS (confidence: low)
    __forceinline void Add(const T& element)
    {
        if (this->m_uiCurrSize == this->m_uiCurrMaxSize)
            ((G*)this)->GrowSize(this->m_uiCurrMaxSize);
        new ((void*)&this->m_pData[this->m_uiCurrSize]) T(element);
        ++this->m_uiCurrSize;
    }
};
// src: GUESS (confidence: low)
struct Vec2_005de610
{
    // src: GUESS (confidence: low)
    __forceinline Vec2_005de610() {}
    // src: GUESS (confidence: low)
    __forceinline Vec2_005de610(float fX, float fY) : x(fX), y(fY) {}
    // src: GUESS (confidence: low)
    __forceinline Vec2_005de610(const Vec2_005de610& k) : x(k.x), y(k.y) {}
    float x;  // src: GUESS (confidence: low)
    float y;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
__forceinline Vec2_005de610 operator+(const Vec2_005de610& a,
                                      const Vec2_005de610& b) { Vec2_005de610 r; r.x = a.x + b.x; r.y = a.y + b.y; return r; }
// src: GUESS (confidence: low)
struct Sprite_005de610
{
    Vec2_005de610 m_kPlace;  // src: GUESS (confidence: low)
    float m_fSize;  // src: GUESS (confidence: low)
    int m_iKind;  // src: GUESS (confidence: low)
    int m_iTexture;  // src: GUESS (confidence: low)
    unsigned char m_aucColour[4];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct City_005de610
{
    Vec2_005de610 m_kPlace;  // src: GUESS (confidence: low)
    int m_i08;  // src: GUESS (confidence: low)
    unsigned char m_aucColour[4];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Elem_005e14a0
{
    int m_iNumber;  // src: GUESS (confidence: low)
    unsigned char m_aucColour[4];  // src: GUESS (confidence: low)
    Vec2_005de610 m_kPlace;  // src: GUESS (confidence: low)
    float m_fSize;  // src: GUESS (confidence: low)
    float m_fSpeed;  // src: GUESS (confidence: low)
    float m_fStart;  // src: GUESS (confidence: low)
    float m_fEnd;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Vertex_005de610
{
    Vec2_005de610 m_kPlace;  // src: GUESS (confidence: low)
    short m_sU;  // src: GUESS (confidence: low)
    short m_sV;  // src: GUESS (confidence: low)
    unsigned char m_aucColour[4];  // src: GUESS (confidence: low)
};
typedef FFastVector<Elem_005e14a0, true, 0x3f, 7> Marks_005de610;
// src: GUESS (confidence: low)
struct Entries_005e4040
{
    // src: GUESS (confidence: low)
    __forceinline const Marks_005de610* GetMarks() const { return &m_kMarks; }
    char m_ac00000[0x400a4];  // src: GUESS (confidence: low)
    Marks_005de610 m_kMarks;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Lists_005e4040
{
public:
    // src: GUESS (confidence: low) [0x005e2ad0]
    Entries_005e4040* Get(int iQuality);
};
// src: GUESS (confidence: low)
struct Game_005de610
{
    int m_iQuality;  // src: GUESS (confidence: low)
    char m_ac004[0x20c];  // src: GUESS (confidence: low)
    FFastVector<Vec2_005de610, true, 0x3f, 0> m_kPlaces;  // src: GUESS (confidence: low)
    FFastVector<City_005de610, true, 0x3f, 1> m_kCities;  // src: GUESS (confidence: low)
    int m_i228;  // src: GUESS (confidence: low)
    float m_fSize;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class SmallMap_005de610
{
public:
    // src: GUESS (confidence: low) [0x005de610]
    void BuildMarks();
    // src: GUESS (confidence: low)
    __forceinline bool IsShown(Vec2_005de610 k) const
    {
        const Vec2_005de610 kAt(k);
        const Vec2_005de610 kMin = m_kHexMin + kAt;
        const Vec2_005de610 kMax = m_kHexMax + kAt;
        const unsigned int uiViews = m_uiViews;
        for (unsigned int i = 0; i < uiViews; ++i)
        {
            if (kMax.x >= m_akMin[i].x && kMin.x <= m_akMax[i].x && kMax.y >= m_akMin[i].y && kMin.y <= m_akMax[i].y)
                return true;
        }
        return false;
    }
    // src: GUESS (confidence: low)
    __forceinline Game_005de610* GetGame() const { return m_pkGame; }
    // src: GUESS (confidence: low)
    __forceinline void AddRecord(const int& iKind, int iTexture, unsigned int uiBuffer, const Sprite_005de610* pkFirst,
                                 const Sprite_005de610* pkStart, const Sprite_005de610* const& pkEnd)
    {
        m_kRecords.push_back(Elem_005ddfb0());
        Elem_005ddfb0& kRecord = m_kRecords.back();
        kRecord.m_iKind = iKind;
        UnkRecord80_0313de88* pkRecord;
        ((HandleUser_0082a0e0*)g_pkTextures_0044d0f0)->AcquireRecord(&pkRecord, &kRecord.m_uiRecord, 0x42);
        pkRecord->m_iVertices = m_kVertexBuffers[uiBuffer].m_i;
        pkRecord->m_iIndices = m_kIndexBuffers[uiBuffer].m_i;
        pkRecord->m_ucTextures = 8;
        pkRecord->m_ausTextures[5] = (unsigned short)iTexture;
        pkRecord->m_ausSamplers[5] = 2;
        pkRecord->m_iTriangles = 2 * (pkEnd - pkStart);
        pkRecord->m_iFirstIndex = 6 * (pkStart - pkFirst);
    }

    char m_ac000[0x50];  // src: GUESS (confidence: low)
    int m_iTexture;  // src: GUESS (confidence: low)
    char m_ac054[0x7c];  // src: GUESS (confidence: low)
    Buffers_005de610<Elem_005dc590, VertexGrow_005de610, 4> m_kVertexBuffers;  // src: GUESS (confidence: low)
    Buffers_005de610<Elem_005dc620, IndexGrow_005de610, 5> m_kIndexBuffers;  // src: GUESS (confidence: low)
    FFastVector<Elem_005ddfb0, true, 0x3f, 9> m_kRecords;  // src: GUESS (confidence: low)
    char m_ac0f4[0x38];  // src: GUESS (confidence: low)
    Vec2_005de610 m_akMin[3];  // src: GUESS (confidence: low)
    Vec2_005de610 m_akMax[3];  // src: GUESS (confidence: low)
    unsigned int m_uiViews;  // src: GUESS (confidence: low)
    char m_ac160[0x164];  // src: GUESS (confidence: low)
    Game_005de610* m_pkGame;  // src: GUESS (confidence: low)
    Vec2_005de610 m_akCorners[6];  // src: GUESS (confidence: low)
    Vec2_005de610 m_kHexMin;  // src: GUESS (confidence: low)
    Vec2_005de610 m_kHexMax;  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low) [0x005de610]
void SmallMap_005de610::BuildMarks()
{
    for (unsigned int i = 0; i < m_kRecords.size(); ++i)
        ((HandleUser_0082a0e0*)g_pkTextures_0044d0f0)->ReleaseHandle(m_kRecords[i].m_uiRecord);
    m_kRecords.Resize(0);
    const Marks_005de610* const pkMarks = ((Lists_005e4040*)m_pkGame)->Get(m_pkGame->m_iQuality)->GetMarks();
    const Game_005de610* pkGame = m_pkGame;
    const Game_005de610* pkGame2 = m_pkGame;
    const unsigned int uiMost = pkMarks->size() + pkGame->m_kPlaces.size() + pkGame->m_kCities.size();
    if (uiMost == 0)
        return;
    const float fSize = GetGame()->m_fSize;
    TempArray_005de610<Sprite_005de610, 0xa> akSprites(uiMost);
    unsigned int uiCount = 0;
    for (unsigned int i = 0; i < pkGame->m_kCities.size(); ++i)
    {
        const City_005de610& kCity = pkGame->m_kCities[i];
        if (IsShown(kCity.m_kPlace))
        {
            Sprite_005de610& kSprite = akSprites[uiCount];
            Sprite_005de610* const pkSprite = &akSprites[uiCount];
            pkSprite->m_kPlace = kCity.m_kPlace;
            akSprites.m_pData[uiCount].m_fSize = fSize;
            pkSprite->m_iKind = 5;
            kSprite.m_iTexture = 0;
            std::copy(&kCity.m_aucColour[0], &kCity.m_aucColour[4], &kSprite.m_aucColour[0]);
            ++uiCount;
        }
    }
    for (unsigned int i = 0; i < pkMarks->size(); ++i)
    {
        const Elem_005e14a0& kMark = (*pkMarks)[i];
        if (IsShown(kMark.m_kPlace))
        {
            Sprite_005de610& kSprite = akSprites[uiCount];
            kSprite.m_kPlace = kMark.m_kPlace;
            kSprite.m_fSize = kMark.m_fSize;
            akSprites[uiCount].m_iKind = 5;
            kSprite.m_iTexture = 0;
            std::copy(kMark.m_aucColour, kMark.m_aucColour + 4, akSprites[uiCount].m_aucColour);
            ++uiCount;
        }
    }
    for (unsigned int i = 0; i < pkGame2->m_kPlaces.size(); ++i)
    {
        const Vec2_005de610& kPlace = pkGame->m_kPlaces[i];
        if (IsShown(kPlace))
        {
            Sprite_005de610& kSprite = akSprites[uiCount];
            kSprite.m_kPlace = kPlace;
            kSprite.m_fSize = fSize;
            kSprite.m_iKind = 6;
            kSprite.m_iTexture = m_iTexture;
            memset(kSprite.m_aucColour, 0xff, 4);
            ++uiCount;
        }
    }
    if (uiCount == 0)
        return;
    unsigned int uiBuffers = uiCount / 4096;
    if (uiCount % 4096)
        ++uiBuffers;
    m_kVertexBuffers.reserve(uiBuffers);
    m_kIndexBuffers.reserve(uiBuffers);
    for (unsigned int i = m_kVertexBuffers.size(); i < uiBuffers; ++i)
        m_kVertexBuffers.Add(g_pkTextures_0044d0f0->CreateVertexBuffer(0x17, 0x4000, 0, 1));
    for (unsigned int i = m_kIndexBuffers.size(); i < uiBuffers; ++i)
        m_kIndexBuffers.Add(g_pkTextures_0044d0f0->CreateIndexBuffer(0, 0x6000, 0, 1));
    const Sprite_005de610* const pkEnd = &akSprites[uiCount];
    const Sprite_005de610* pkAt = &akSprites[0];
    for (unsigned int i = 0; i < uiBuffers; ++i)
    {
        Vertex_005de610* pkVertex = (Vertex_005de610*)g_pkTextures_0044d0f0->LockVertexBuffer(m_kVertexBuffers[i].m_i,
                0);
        const Vertex_005de610* const pkFirstVertex = pkVertex;
        const Sprite_005de610* const pkFirst = pkAt;
        const Sprite_005de610* pkStart = pkAt;
        const Sprite_005de610* pkStop = pkAt + 4096;
        if (pkEnd - pkAt < 4096)
            pkStop = pkEnd;
        int iKind = pkAt->m_iKind;
        int iTexture = pkAt->m_iTexture;
        Vertex_005de610 kVertex;
        for (; pkAt != pkStop; ++pkAt)
        {
            if (pkAt->m_iKind != iKind || pkAt->m_iTexture != iTexture)
            {
                AddRecord(iKind, iTexture, i, pkFirst, pkStart, pkAt);
                iTexture = pkAt->m_iTexture;
                iKind = pkAt->m_iKind;
                pkStart = pkAt;
            }
            kVertex.m_aucColour[0] = pkAt->m_aucColour[0];
            kVertex.m_aucColour[1] = pkAt->m_aucColour[1];
            kVertex.m_aucColour[2] = pkAt->m_aucColour[2];
            kVertex.m_aucColour[3] = pkAt->m_aucColour[3];
            kVertex.m_sU = 0;
            kVertex.m_sV = 0;
            kVertex.m_kPlace.x = pkAt->m_kPlace.x - pkAt->m_fSize;
            kVertex.m_kPlace.y = pkAt->m_kPlace.y + pkAt->m_fSize;
            pkVertex[0] = kVertex;
            kVertex.m_sU = 0x7fff;
            kVertex.m_sV = 0;
            kVertex.m_kPlace.x = pkAt->m_kPlace.x + pkAt->m_fSize;
            kVertex.m_kPlace.y = pkAt->m_kPlace.y + pkAt->m_fSize;
            pkVertex[1] = kVertex;
            kVertex.m_sU = 0x7fff;
            kVertex.m_sV = 0x7fff;
            kVertex.m_kPlace.x = pkAt->m_kPlace.x + pkAt->m_fSize;
            kVertex.m_kPlace.y = pkAt->m_kPlace.y - pkAt->m_fSize;
            pkVertex[2] = kVertex;
            kVertex.m_sU = 0;
            kVertex.m_sV = 0x7fff;
            kVertex.m_kPlace.x = pkAt->m_kPlace.x - pkAt->m_fSize;
            kVertex.m_kPlace.y = pkAt->m_kPlace.y - pkAt->m_fSize;
            pkVertex[3] = kVertex;
            pkVertex += 4;
        }
        g_pkTextures_0044d0f0->UnlockVertexBuffer(m_kVertexBuffers[i], 0, pkVertex - pkFirstVertex);
        AddRecord(iKind, iTexture, i, pkFirst, pkStart, pkAt);
        unsigned short* pusIndex = (unsigned short*)g_pkTextures_0044d0f0->LockIndexBuffer(m_kIndexBuffers.m_pData[i].m_i, 0);
        const int iSprites = pkAt - pkFirst;
        const int iIndices = iSprites * 6;
        const unsigned short* const pusEnd = pusIndex + iIndices;
        for (unsigned short iVertex = 0; pusIndex != pusEnd; iVertex += 4)
        {
            pusIndex[0] = (unsigned short)(iVertex);
            pusIndex[1] = (unsigned short)(iVertex + 1);
            pusIndex[2] = (unsigned short)(iVertex + 2);
            pusIndex[3] = (unsigned short)(iVertex);
            pusIndex[4] = (unsigned short)(iVertex + 2);
            pusIndex[5] = (unsigned short)(iVertex + 3);
            pusIndex += 6;
        }
        const Elem_005dc620 kBuffer = m_kIndexBuffers[i];
        g_pkTextures_0044d0f0->UnlockIndexBuffer(kBuffer, 0, iIndices);
    }
}
