// c5d-cflags: -/EHsc -/GL +/GS- -/arch:SSE2 +/arch:SSE
// Sets the map of a scene of pieces up: gives the map's fields its heights and kinds, makes the ground and the masks of
// its textures, and tells the other side that the map is there.
#include <windows.h>
#include "FCriticalSection.h"

// src: GUESS (confidence: low)
struct Grid_0050d230;
// Blocks along the two sides of a map.
// src: GUESS (confidence: low)
struct Size_004c18a0
{
    // src: GUESS (confidence: low)
    __forceinline Size_004c18a0(int iWidth, int iHeight) : m_iWidth(iWidth), m_iHeight(iHeight) {}
    int m_iWidth;  // src: GUESS (confidence: low)
    int m_iHeight;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Size_00652100
{
    int m_iWidth;  // src: GUESS (confidence: low)
    int m_iHeight;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct SizePair_00511060
{
    int m_iWidth;  // src: GUESS (confidence: low)
    int m_iHeight;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Vec2_00511060
{
    // src: GUESS (confidence: low)
    __forceinline Vec2_00511060(float fX, float fY) : x(fX), y(fY) {}
    // src: GUESS (confidence: low)
    __forceinline Vec2_00511060(const Vec2_00511060& k) : x(k.x), y(k.y) {}
    float x;  // src: GUESS (confidence: low)
    float y;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Vec3_00511060
{
    // src: GUESS (confidence: low)
    __forceinline Vec3_00511060(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    // src: GUESS (confidence: low)
    __forceinline Vec3_00511060(const Vec3_00511060& k) : x(k.x), y(k.y), z(k.z) {}
    float x;  // src: GUESS (confidence: low)
    float y;  // src: GUESS (confidence: low)
    float z;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x00a2b694]
extern const Vec3_00511060 g_kScale_00a2b694;
// src: GUESS (confidence: low)
struct Coord_00548980
{
    int m_iX;  // src: GUESS (confidence: low)
    int m_iY;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class MapGrid_00548980
{
public:
    // src: GUESS (confidence: low) [0x0050cf00]
    Coord_00548980 WrapCoord(int x, int y) const;
};
// src: GUESS (confidence: low)
struct CellPos_00509c40;
// src: GUESS (confidence: low)
struct Size_00510aa0;
// src: GUESS (confidence: low)
struct Elem_00509100;
// src: GUESS (confidence: low)
class TileGrid_00509c40
{
public:
    // src: GUESS (confidence: low) [0x00509c40]
    void SetValue(const unsigned short* pusValue, const CellPos_00509c40& kPos);
    int m_i00;  // src: GUESS (confidence: low)
    int m_i04;  // src: GUESS (confidence: low)
    int m_ai08[14];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
template <class T, class E, unsigned int L, unsigned int uiPool, unsigned int uiTag> class FDataField
{
public:
    // src: GUESS (confidence: low) [0x00509d00]
    void SetValue(const char& cValue, const Size_00510aa0& kAt);
    int m_i00;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Map_007ae230
{
    // src: GUESS (confidence: low) [0x00510d00]
    void MakeNormals_00510d00(bool bFlat, float fScale);
};
// src: GUESS (confidence: low)
class FieldOwner_00510a20
{
public:
    // src: GUESS (confidence: low) [0x00511060]
    void Init(const Grid_0050d230* pkGrid, SizePair_00511060 kSize, Vec2_00511060 kTile, Vec3_00511060 kMin,
              Vec3_00511060 kMax, bool bFlat, float fScale);
    // src: GUESS (confidence: low)
    __forceinline void SetHeight(int iX, int iY, unsigned short usHeight)
    {
        m_kHeights.SetValue(&usHeight, (const CellPos_00509c40&)((MapGrid_00548980*)this)->WrapCoord(iX, iY));
    }
    // src: GUESS (confidence: low)
    __forceinline void SetKind(int iX, int iY, char cKind)
    {
        m_kKinds.SetValue(cKind, (const Size_00510aa0&)((MapGrid_00548980*)this)->WrapCoord(iX, iY));
    }
    // src: GUESS (confidence: low)
    __forceinline void MakeNormals() { ((Map_007ae230*)this)->MakeNormals_00510d00(m_bFlat, m_fScale); }
    float m_fScale;  // src: GUESS (confidence: low)
    float m_fHeight;  // src: GUESS (confidence: low)
    bool m_bFlat;  // src: GUESS (confidence: low)
    TileGrid_00509c40 m_kHeights;  // src: GUESS (confidence: low), +0x0c
    FDataField<char, Elem_00509100, 16, 43, 266> m_kKinds;  // src: GUESS (confidence: low), +0x4c
};
// src: GUESS (confidence: low) [0x00c16820]
extern FieldOwner_00510a20 g_kObject_00c16820;

// src: GUESS (confidence: low) [0x00652100]
int CreateMask_00652100(const unsigned char* pucPixels, const Size_00652100& kSize);
// src: GUESS (confidence: low) [0x0047eda0]
double ReadTimer_00790a20(__int64 llStart);

// src: GUESS (confidence: low)
class Pieces_007a8d70
{
public:
    // src: GUESS (confidence: low) [0x00653350]
    void MakeGround_00653350(int iMap);
};
// src: GUESS (confidence: low)
class Scene_00653560
{
public:
    // src: GUESS (confidence: low) [0x005142b0]
    void MakeTiles_005142b0();
};
// src: GUESS (confidence: low) [0x00651e50]
class World_00651e50
{
public:
    // src: GUESS (confidence: low) [0x00651e50]
    void Clear();
};
// src: GUESS (confidence: low)
struct Textures_00653560;
// src: GUESS (confidence: low)
class Ground_005352c0;
// What the world of the pieces is made from.
// src: GUESS (confidence: low)
struct Sources_00653560
{
    Ground_005352c0* m_pkGround;  // src: GUESS (confidence: low), +0x50c
    FieldOwner_00510a20* m_pkFields;  // src: GUESS (confidence: low)
    Textures_00653560* m_pkTextures;  // src: GUESS (confidence: low)
    int m_i0c;  // src: GUESS (confidence: low)
    int m_i10;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
__forceinline double GetSeconds_00653560(__int64 ll) { return ReadTimer_00790a20(ll); }
// src: GUESS (confidence: low)
struct Clock_00653560
{
    // src: GUESS (confidence: low)
    __forceinline void Start()
    {
        QueryPerformanceCounter((LARGE_INTEGER*)&m_llStart);
        m_fElapsed = 0.0f;
    }
    __int64 m_llStart;  // src: GUESS (confidence: low)
    float m_fElapsed;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct MessageData_004ca190
{
    int m_i00;  // src: GUESS (confidence: low)
    int m_i04;  // src: GUESS (confidence: low)
    unsigned char m_ucKind;  // src: GUESS (confidence: low)
    bool m_bOn;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class MessageQueue_005d9d50
{
public:
    // src: GUESS (confidence: low) [0x004ca190]
    MessageData_004ca190* PushMessage_004ca190();
    char m_ac00[0x34];  // src: GUESS (confidence: low)
    FCriticalSection m_kLock;  // src: GUESS (confidence: low), +0x34
};
// src: GUESS (confidence: low) [0x02896388]
extern MessageQueue_005d9d50 g_akQueues_004aed70[];
// src: GUESS (confidence: low)
struct MessageHandlers_02895780
{
    int m_iQueue;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x02895780]
extern MessageHandlers_02895780 g_kMessageHandlers_02895780;

// src: GUESS (confidence: low)
class PieceScene_007a5870
{
public:
    // src: GUESS (confidence: low) [0x00653560]
    void Create_00653560(const Grid_0050d230* pkGrid, Size_004c18a0 kSize, const void* pHeights, const void* pKinds,
                         const void* pMaskA, const void* pMaskB);

    char m_ac00000[0x50c];  // src: GUESS (confidence: low)
    Sources_00653560 m_kSources;       // src: GUESS (confidence: low), +0x50c
    char m_ac00520[0xb50 - 0x520];  // src: GUESS (confidence: low)
    float m_fStartTime;                // src: GUESS (confidence: low), +0xb50
    char m_ac00b54[0x138d8 - 0xb54];  // src: GUESS (confidence: low)
    Textures_00653560* m_pkTextures;   // src: GUESS (confidence: low), +0x138d8
    char m_ac138dc[0x13910 - 0x138dc];  // src: GUESS (confidence: low)
    int m_iReady;                      // src: GUESS (confidence: low), +0x13910
    Ground_005352c0* m_pkGround;       // src: GUESS (confidence: low), +0x13914
    char m_ac13918[0x13934 - 0x13918];  // src: GUESS (confidence: low)
    Size_004c18a0 m_kSize;             // src: GUESS (confidence: low), +0x13934
    const unsigned short* m_pusHeights;  // src: GUESS (confidence: low), +0x1393c
    const char* m_pcKinds;             // src: GUESS (confidence: low), +0x13940
    const unsigned char* m_pucMaskA;   // src: GUESS (confidence: low), +0x13944
    const unsigned char* m_pucMaskB;   // src: GUESS (confidence: low), +0x13948
    int m_iMaskA;                      // src: GUESS (confidence: low), +0x1394c
    int m_iMaskB;                      // src: GUESS (confidence: low), +0x13950
    char m_ac13954[0x14d80 - 0x13954];  // src: GUESS (confidence: low)
    Clock_00653560 m_kClock;           // src: GUESS (confidence: low), +0x14d80
};

// src: GUESS (confidence: low) [0x00653560]
void PieceScene_007a5870::Create_00653560(const Grid_0050d230* pkGrid, Size_004c18a0 kSize, const void* pHeights,
                                          const void* pKinds, const void* pMaskA, const void* pMaskB)
{
    kSize.m_iWidth *= 64;
    kSize.m_iHeight *= 64;
    m_kSize = kSize;
    m_pusHeights = (const unsigned short*)pHeights;
    m_pcKinds = (const char*)pKinds;
    m_pucMaskA = (const unsigned char*)pMaskA;
    m_pucMaskB = (const unsigned char*)pMaskB;
    m_iMaskA = CreateMask_00652100(m_pucMaskA, (const Size_00652100&)kSize);
    m_iMaskB = CreateMask_00652100(m_pucMaskB, (const Size_00652100&)kSize);
    m_kClock.Start();
    ((Scene_00653560*)this)->MakeTiles_005142b0();
    {
        const Vec3_00511060 kCenter(kSize.m_iWidth / 2 * g_kScale_00a2b694.x,
                                    kSize.m_iHeight / 2 * g_kScale_00a2b694.y, 0.0f);
        const Vec2_00511060 kTile(kSize.m_iWidth * g_kScale_00a2b694.x, kSize.m_iHeight * g_kScale_00a2b694.y);
        g_kObject_00c16820.Init(pkGrid, (const SizePair_00511060&)kSize, kTile, kCenter, g_kScale_00a2b694, true, 1.0f);
    }
    for (int iY = 0; iY < kSize.m_iHeight; ++iY)
    {
        for (int iX = 0; iX < kSize.m_iWidth; ++iX)
        {
            g_kObject_00c16820.SetHeight(iX, iY, ((const unsigned short*)pHeights)[iY * kSize.m_iWidth + iX]);
            g_kObject_00c16820.SetKind(iX, iY, ((const char*)pKinds)[iY * kSize.m_iWidth + iX]);
        }
    }
    g_kObject_00c16820.MakeNormals();
    ((Pieces_007a8d70*)this)->MakeGround_00653350((int)pkGrid);
    m_iReady = 1;
    m_fStartTime = (float)GetSeconds_00653560(m_kClock.m_llStart);
    m_kClock.m_fElapsed = (float)GetSeconds_00653560(m_kClock.m_llStart);
    Sources_00653560& kSources = m_kSources;
    Textures_00653560* const pkTextures = m_pkTextures;
    kSources.m_pkFields = &g_kObject_00c16820;
    kSources.m_pkTextures = pkTextures;
    kSources.m_i0c = g_kObject_00c16820.m_kHeights.m_i00;
    kSources.m_i10 = g_kObject_00c16820.m_kHeights.m_i04;
    kSources.m_pkGround = m_pkGround;
    ((World_00651e50*)m_ac00520)->Clear();
    MessageData_004ca190* const pkMessage = g_akQueues_004aed70[g_kMessageHandlers_02895780.m_iQueue].PushMessage_004ca190();
    pkMessage->m_bOn = true;
    pkMessage->m_ucKind = 3;
    g_akQueues_004aed70[g_kMessageHandlers_02895780.m_iQueue].m_kLock.Leave();
}
