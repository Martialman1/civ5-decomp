// c5d-cflags: -/EHsc -/GL -/GS +/GS- -/arch:SSE2 +/arch:SSE
// Tells the network what it has to know about a unit whose mission takes it to a faraway place: after a paradrop everything
// about the unit, its looks, its place and its numbers; after a rebase only that it is gone from where it was.
// c5d-review: noalias on ToHex, on one Post and on one constructor says that they keep no pointer to the records, as
// the compiler knew from their code.

#include <new>

// A hex of the map.
// src: GUESS (confidence: low)
struct HexVector_004c0190
{
    int m_iA;  // src: GUESS (confidence: low)
    int m_iB;  // src: GUESS (confidence: low)
    int m_iC;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct MapGrid_004b68e0
{
    // src: GUESS (confidence: low) [0x004c03f0]
    __declspec(noalias) HexVector_004c0190 ToHex(int iX, int iY) const;
};
// src: GUESS (confidence: low) [0x00c166e0]
extern MapGrid_004b68e0 g_kHexGrid_00c166e0;
// src: GUESS (confidence: low)
float GetHexDirectionAngle(int eDirection);

// Red, green, blue and opacity.
// src: GUESS (confidence: low)
struct Color_006d6150
{
    // src: GUESS (confidence: low)
    __forceinline Color_006d6150() : m_fR(0.0f), m_fG(0.0f), m_fB(0.0f), m_fA(0.0f) {}
    float m_fR;  // src: GUESS (confidence: low)
    float m_fG;  // src: GUESS (confidence: low)
    float m_fB;  // src: GUESS (confidence: low)
    float m_fA;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct CopyStruct_00490310;
// What a message is about.
// src: GUESS (confidence: low)
struct Record_00493090
{
    // src: GUESS (confidence: low) [0x00493090]
    Record_00493090();
    // src: GUESS (confidence: low)
    __forceinline void Set(int iOwner, int iId)
    {
        m_iOwner = iOwner;
        m_iId = iId;
    }

    int m_i00;       // src: GUESS (confidence: low)
    int m_iPlot;     // src: GUESS (confidence: low)
    int m_iOwner;    // src: GUESS (confidence: low)
    int m_iId;       // src: GUESS (confidence: low)
    int m_ai10[8];   // src: GUESS (confidence: low)
    int m_iFlags;    // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct MessageRecord_006ce1d0
{
    // src: GUESS (confidence: low)
    long Post(const CopyStruct_00490310* pkBody);
};
// src: GUESS (confidence: low)
struct MessageRecord_006ce2a0
{
    // src: GUESS (confidence: low)
    long Post(const CopyStruct_00490310* pkBody);
};
// src: GUESS (confidence: low)
struct MessageRecord_006ceb90
{
    // src: GUESS (confidence: low)
    long Post(const CopyStruct_00490310* pkBody);
};
// src: GUESS (confidence: low)
struct MessageRecord_006cee00
{
    // src: GUESS (confidence: low)
    long Post(const CopyStruct_00490310* pkBody);
};
// src: GUESS (confidence: low)
struct MessageRecord_006ceed0
{
    // src: GUESS (confidence: low)
    long Post(const CopyStruct_00490310* pkBody);
};
// src: GUESS (confidence: low)
struct MessageRecord_0066f780
{
    // src: GUESS (confidence: low)
    __declspec(noalias) long Post(const CopyStruct_00490310* pkBody);
};
// The message about how a unit looks.
// src: GUESS (confidence: low)
class Unk_004c0930
{
public:
    // src: GUESS (confidence: low) [0x004c0930]
    Unk_004c0930();

    long m_lSerial;         // src: GUESS (confidence: low)
    int m_iId;              // src: GUESS (confidence: low)
    int m_iOwner;           // src: GUESS (confidence: low)
    int m_ai0c[3];          // src: GUESS (confidence: low)
    float m_af18[4];        // src: GUESS (confidence: low)
    float m_af28[4];        // src: GUESS (confidence: low)
    HexVector_004c0190 m_kHex;    // src: GUESS (confidence: low)
    int m_iArt;             // src: GUESS (confidence: low)
    int m_i48;              // src: GUESS (confidence: low)
    int m_i4c;              // src: GUESS (confidence: low)
    float m_f50;            // src: GUESS (confidence: low)
    int m_i54;              // src: GUESS (confidence: low)
    unsigned char m_ucMode; // src: GUESS (confidence: low)
    bool m_b59;             // src: GUESS (confidence: low)
    bool m_b5a;             // src: GUESS (confidence: low)
    bool m_b5b;             // src: GUESS (confidence: low)
    bool m_b5c;             // src: GUESS (confidence: low)
    bool m_b5d;             // src: GUESS (confidence: low)
};
// The message about which way a unit faces.
// src: GUESS (confidence: low)
struct Record_004c09c0
{
    // src: GUESS (confidence: low) [0x004c09c0]
    Record_004c09c0();

    long m_lSerial;       // src: GUESS (confidence: low)
    int m_iId;            // src: GUESS (confidence: low)
    int m_iOwner;         // src: GUESS (confidence: low)
    int m_ai0c[3];        // src: GUESS (confidence: low)
    HexVector_004c0190 m_kHex;  // src: GUESS (confidence: low)
    float m_fAngle;       // src: GUESS (confidence: low)
    int m_i28;            // src: GUESS (confidence: low)
};
// The message about where a unit stands and one of its flags.
// src: GUESS (confidence: low)
class Unk_0044baa0
{
public:
    // src: GUESS (confidence: low) [0x004c09f0]
    __declspec(noalias) Unk_0044baa0();

    long m_lSerial;       // src: GUESS (confidence: low)
    int m_iOwner;         // src: GUESS (confidence: low)
    int m_iId;            // src: GUESS (confidence: low)
    HexVector_004c0190 m_kHex;  // src: GUESS (confidence: low)
    bool m_b18;           // src: GUESS (confidence: low)
    bool m_b19;           // src: GUESS (confidence: low)
};
// The message that shows or hides a unit.
// src: GUESS (confidence: low)
struct Record_006a4790
{
    // src: GUESS (confidence: low) [0x006c92a0]
    Record_006a4790();

    long m_lSerial;   // src: GUESS (confidence: low)
    int m_iId;        // src: GUESS (confidence: low)
    int m_iOwner;     // src: GUESS (confidence: low)
    int m_ai0c[6];    // src: GUESS (confidence: low)
    bool m_bVisible;  // src: GUESS (confidence: low)
    bool m_b25;       // src: GUESS (confidence: low)
    float m_fScale;   // src: GUESS (confidence: low)
};
// Up to three numbers about a unit.
// src: GUESS (confidence: low)
struct Values_006d6150
{
    // src: GUESS (confidence: low)
    __forceinline Values_006d6150() : m_lSerial(0), m_i0c(0), m_i10(0), m_i14(0) {}
    long m_lSerial;  // src: GUESS (confidence: low)
    int m_iId;       // src: GUESS (confidence: low)
    int m_iOwner;    // src: GUESS (confidence: low)
    int m_i0c;       // src: GUESS (confidence: low)
    int m_i10;       // src: GUESS (confidence: low)
    int m_i14;       // src: GUESS (confidence: low)
    int m_iValue;    // src: GUESS (confidence: low)
    int m_i1c;       // src: GUESS (confidence: low)
    int m_i20;       // src: GUESS (confidence: low)
};
// What the functions that find an object give back: the caller lets it go, or takes it over.
// src: GUESS (confidence: low)
template <class T>
class Lent_006d6150
{
public:
    // src: GUESS (confidence: low)
    Lent_006d6150(const Lent_006d6150& k);
    // src: GUESS (confidence: low)
    __forceinline ~Lent_006d6150()
    {
        if (m_pk)
            m_pk->Release();
    }
    // src: GUESS (confidence: low)
    __forceinline T* Take()
    {
        T* pk = m_pk;
        m_pk = 0;
        return pk;
    }
    // src: GUESS (confidence: low)
    __forceinline T* operator->() const { return m_pk; }

    T* m_pk;  // src: GUESS (confidence: low)
};
// Holds what it took over, and may be empty.
// src: GUESS (confidence: low)
template <class T>
class Keeper_006d6150
{
public:
    // src: GUESS (confidence: low)
    __forceinline explicit Keeper_006d6150(T* pk) : m_pk(pk) {}
    // src: GUESS (confidence: low)
    __forceinline ~Keeper_006d6150()
    {
        if (m_pk)
            m_pk->Release();
    }
    // src: GUESS (confidence: low)
    __forceinline T* operator->() const { return m_pk; }

    T* m_pk;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class ColorInfo_006d6150
{
public:
    // src: GUESS (confidence: low)
    virtual void __stdcall v00();
    // src: GUESS (confidence: low)
    virtual void __stdcall Release();  // +0x4
    // src: GUESS (confidence: low)
    virtual void __stdcall v02();
    // src: GUESS (confidence: low)
    virtual const Color_006d6150* __stdcall GetColor();  // +0xc
};
// src: GUESS (confidence: low)
class PlayerColorInfo_006d6150
{
public:
    // src: GUESS (confidence: low)
    virtual void __stdcall v00();
    // src: GUESS (confidence: low)
    virtual void __stdcall Release();  // +0x4
    // src: GUESS (confidence: low)
    virtual void __stdcall v02();
    // src: GUESS (confidence: low)
    virtual int __stdcall GetSecondary();  // +0xc
    // src: GUESS (confidence: low)
    virtual int __stdcall GetPrimary();  // +0x10
};
// src: GUESS (confidence: low)
class Infos_006d6150
{
public:
    // src: GUESS (confidence: low)
    virtual void __stdcall v00();
    // src: GUESS (confidence: low)
    virtual void __stdcall Release();  // +0x4
    // src: GUESS (confidence: low)
    virtual void __stdcall v02(); virtual void __stdcall v03(); virtual void __stdcall v04();
    // src: GUESS (confidence: low)
    virtual void __stdcall v05(); virtual void __stdcall v06(); virtual void __stdcall v07();
    // src: GUESS (confidence: low)
    virtual void __stdcall v08(); virtual void __stdcall v09(); virtual void __stdcall v0a();
    // src: GUESS (confidence: low)
    virtual void __stdcall v0b();
    // src: GUESS (confidence: low)
    virtual int __stdcall GetType(const char* szName, int iUnknown);  // +0x30
    // src: GUESS (confidence: low)
    virtual void __stdcall v0d(); virtual void __stdcall v0e(); virtual void __stdcall v0f();
    // src: GUESS (confidence: low)
    virtual void __stdcall v10(); virtual void __stdcall v11(); virtual void __stdcall v12();
    // src: GUESS (confidence: low)
    virtual void __stdcall v13(); virtual void __stdcall v14(); virtual void __stdcall v15();
    // src: GUESS (confidence: low)
    virtual void __stdcall v16(); virtual void __stdcall v17(); virtual void __stdcall v18();
    // src: GUESS (confidence: low)
    virtual void __stdcall v19(); virtual void __stdcall v1a(); virtual void __stdcall v1b();
    // src: GUESS (confidence: low)
    virtual void __stdcall v1c(); virtual void __stdcall v1d(); virtual void __stdcall v1e();
    // src: GUESS (confidence: low)
    virtual void __stdcall v1f(); virtual void __stdcall v20(); virtual void __stdcall v21();
    // src: GUESS (confidence: low)
    virtual void __stdcall v22(); virtual void __stdcall v23(); virtual void __stdcall v24();
    // src: GUESS (confidence: low)
    virtual void __stdcall v25(); virtual void __stdcall v26(); virtual void __stdcall v27();
    // src: GUESS (confidence: low)
    virtual void __stdcall v28(); virtual void __stdcall v29(); virtual void __stdcall v2a();
    // src: GUESS (confidence: low)
    virtual void __stdcall v2b(); virtual void __stdcall v2c();
    // src: GUESS (confidence: low)
    virtual ColorInfo_006d6150* __stdcall GetColorInfo(int iColor);  // +0xb4
    // src: GUESS (confidence: low)
    virtual void __stdcall v2e(); virtual void __stdcall v2f(); virtual void __stdcall v30();
    // src: GUESS (confidence: low)
    virtual void __stdcall v31(); virtual void __stdcall v32(); virtual void __stdcall v33();
    // src: GUESS (confidence: low)
    virtual void __stdcall v34(); virtual void __stdcall v35(); virtual void __stdcall v36();
    // src: GUESS (confidence: low)
    virtual void __stdcall v37();
    // src: GUESS (confidence: low)
    virtual PlayerColorInfo_006d6150* __stdcall GetPlayerColorInfo(int iColor);  // +0xe0
};
// src: GUESS (confidence: low)
class Player_006d6150
{
public:
    // src: GUESS (confidence: low)
    virtual void __stdcall v00();
    // src: GUESS (confidence: low)
    virtual void __stdcall Release();  // +0x4
    // src: GUESS (confidence: low)
    virtual void __stdcall v02(); virtual void __stdcall v03(); virtual void __stdcall v04();
    // src: GUESS (confidence: low)
    virtual void __stdcall v05(); virtual void __stdcall v06(); virtual void __stdcall v07();
    // src: GUESS (confidence: low)
    virtual void __stdcall v08(); virtual void __stdcall v09(); virtual void __stdcall v0a();
    // src: GUESS (confidence: low)
    virtual void __stdcall v0b(); virtual void __stdcall v0c(); virtual void __stdcall v0d();
    // src: GUESS (confidence: low)
    virtual void __stdcall v0e(); virtual void __stdcall v0f(); virtual void __stdcall v10();
    // src: GUESS (confidence: low)
    virtual void __stdcall v11(); virtual void __stdcall v12(); virtual void __stdcall v13();
    // src: GUESS (confidence: low)
    virtual void __stdcall v14(); virtual void __stdcall v15(); virtual void __stdcall v16();
    // src: GUESS (confidence: low)
    virtual void __stdcall v17(); virtual void __stdcall v18(); virtual void __stdcall v19();
    // src: GUESS (confidence: low)
    virtual void __stdcall v1a(); virtual void __stdcall v1b(); virtual void __stdcall v1c();
    // src: GUESS (confidence: low)
    virtual void __stdcall v1d(); virtual void __stdcall v1e();
    // src: GUESS (confidence: low)
    virtual int __stdcall GetPlayerColor();  // +0x7c
};
// src: GUESS (confidence: low)
class UnitInfo_006d6150
{
public:
    // src: GUESS (confidence: low)
    virtual void __stdcall v00();
    // src: GUESS (confidence: low)
    virtual void __stdcall Release();  // +0x4
    // src: GUESS (confidence: low)
    virtual void __stdcall v02(); virtual void __stdcall v03(); virtual void __stdcall v04();
    // src: GUESS (confidence: low)
    virtual void __stdcall v05(); virtual void __stdcall v06(); virtual void __stdcall v07();
    // src: GUESS (confidence: low)
    virtual void __stdcall v08(); virtual void __stdcall v09();
    // src: GUESS (confidence: low)
    virtual int __stdcall GetValue28();  // +0x28
};
// src: GUESS (confidence: low)
class Mission_006d6150
{
public:
    // src: GUESS (confidence: low)
    virtual void __stdcall v00();
    // src: GUESS (confidence: low)
    virtual void __stdcall Release();  // +0x4
    // src: GUESS (confidence: low)
    virtual void __stdcall v02(); virtual void __stdcall v03(); virtual void __stdcall v04();
    // src: GUESS (confidence: low)
    virtual void __stdcall v05();
    // src: GUESS (confidence: low)
    virtual int __stdcall GetType();  // +0x18
};
// src: GUESS (confidence: low)
class Plot_006d6150
{
public:
    // src: GUESS (confidence: low)
    virtual void __stdcall v00();
    // src: GUESS (confidence: low)
    virtual void __stdcall Release();  // +0x4
    // src: GUESS (confidence: low)
    virtual void __stdcall v02();
    // src: GUESS (confidence: low)
    virtual int __stdcall GetMode();  // +0xc
    // src: GUESS (confidence: low)
    virtual void __stdcall Update();  // +0x10
    // src: GUESS (confidence: low)
    virtual void __stdcall v05(); virtual void __stdcall v06(); virtual void __stdcall v07();
    // src: GUESS (confidence: low)
    virtual void __stdcall v08();
    // src: GUESS (confidence: low)
    virtual bool __stdcall IsVisible(int iTeam, int iUnknown);  // +0x24
};
// src: GUESS (confidence: low)
class Unit_006d6150
{
public:
    // src: GUESS (confidence: low)
    virtual void __stdcall v00();
    // src: GUESS (confidence: low)
    virtual void __stdcall Release();  // +0x4
    // src: GUESS (confidence: low)
    virtual int __stdcall GetId();  // +0x8
    // src: GUESS (confidence: low)
    virtual int __stdcall GetOwner();  // +0xc
    // src: GUESS (confidence: low)
    virtual int __stdcall GetValue10();  // +0x10
    // src: GUESS (confidence: low)
    virtual int __stdcall GetValue14();  // +0x14
    // src: GUESS (confidence: low)
    virtual bool __stdcall IsFlag18();  // +0x18
    // src: GUESS (confidence: low)
    virtual int __stdcall GetValue1c();  // +0x1c
    // src: GUESS (confidence: low)
    virtual int __stdcall GetValue20();  // +0x20
    // src: GUESS (confidence: low)
    virtual void __stdcall v09(); virtual void __stdcall v0a();
    // src: GUESS (confidence: low)
    virtual bool __stdcall IsFlag2c();  // +0x2c
    // src: GUESS (confidence: low)
    virtual void __stdcall v0c(); virtual void __stdcall v0d();
    // src: GUESS (confidence: low)
    virtual bool __stdcall IsVisible(int iTeam, int iAll);  // +0x38
    // src: GUESS (confidence: low)
    virtual void __stdcall v0f();
    // src: GUESS (confidence: low)
    virtual int __stdcall GetFacing(int i);  // +0x40
    // src: GUESS (confidence: low)
    virtual Plot_006d6150* __stdcall GetPlot();  // +0x44
    // src: GUESS (confidence: low)
    virtual UnitInfo_006d6150* __stdcall GetInfo();  // +0x48
    // src: GUESS (confidence: low)
    virtual void __stdcall v13(); virtual void __stdcall v14();
    // src: GUESS (confidence: low)
    virtual Mission_006d6150* __stdcall GetMission();  // +0x54
    // src: GUESS (confidence: low)
    virtual void __stdcall v16();
    // src: GUESS (confidence: low)
    virtual int __stdcall GetX();  // +0x5c
    // src: GUESS (confidence: low)
    virtual int __stdcall GetY();  // +0x60
    // src: GUESS (confidence: low)
    virtual void __stdcall GetPosition(int* piX, int* piY);  // +0x64
};
// src: GUESS (confidence: low)
class Map_006d6150
{
public:
    // src: GUESS (confidence: low)
    virtual void __stdcall v00();
    // src: GUESS (confidence: low)
    virtual void __stdcall Release();  // +0x4
    // src: GUESS (confidence: low)
    virtual void __stdcall v02(); virtual void __stdcall v03(); virtual void __stdcall v04();
    // src: GUESS (confidence: low)
    virtual void __stdcall v05(); virtual void __stdcall v06(); virtual void __stdcall v07();
    // src: GUESS (confidence: low)
    virtual void __stdcall v08();
    // src: GUESS (confidence: low)
    virtual int __stdcall GetIndex(int iX, int iY);  // +0x24
};
// src: GUESS (confidence: low)
class Game_006d6150
{
public:
    // src: GUESS (confidence: low)
    virtual void __stdcall v00();
    // src: GUESS (confidence: low)
    virtual void __stdcall Release();  // +0x4
    // src: GUESS (confidence: low)
    virtual void __stdcall v02(); virtual void __stdcall v03();
    // src: GUESS (confidence: low)
    virtual int __stdcall GetActiveTeam();  // +0x10
    // src: GUESS (confidence: low)
    virtual void __stdcall v05(); virtual void __stdcall v06(); virtual void __stdcall v07();
    // src: GUESS (confidence: low)
    virtual void __stdcall v08(); virtual void __stdcall v09(); virtual void __stdcall v0a();
    // src: GUESS (confidence: low)
    virtual void __stdcall v0b(); virtual void __stdcall v0c(); virtual void __stdcall v0d();
    // src: GUESS (confidence: low)
    virtual void __stdcall v0e(); virtual void __stdcall v0f(); virtual void __stdcall v10();
    // src: GUESS (confidence: low)
    virtual void __stdcall v11(); virtual void __stdcall v12(); virtual void __stdcall v13();
    // src: GUESS (confidence: low)
    virtual void __stdcall v14(); virtual void __stdcall v15(); virtual void __stdcall v16();
    // src: GUESS (confidence: low)
    virtual void __stdcall v17(); virtual void __stdcall v18(); virtual void __stdcall v19();
    // src: GUESS (confidence: low)
    virtual void __stdcall v1a(); virtual void __stdcall v1b(); virtual void __stdcall v1c();
    // src: GUESS (confidence: low)
    virtual void __stdcall v1d(); virtual void __stdcall v1e(); virtual void __stdcall v1f();
    // src: GUESS (confidence: low)
    virtual void __stdcall v20(); virtual void __stdcall v21(); virtual void __stdcall v22();
    // src: GUESS (confidence: low)
    virtual void __stdcall v23(); virtual void __stdcall v24(); virtual void __stdcall v25();
    // src: GUESS (confidence: low)
    virtual void __stdcall v26(); virtual void __stdcall v27(); virtual void __stdcall v28();
    // src: GUESS (confidence: low)
    virtual void __stdcall v29(); virtual void __stdcall v2a(); virtual void __stdcall v2b();
    // src: GUESS (confidence: low)
    virtual void __stdcall v2c();
    // src: GUESS (confidence: low)
    virtual bool __stdcall IsShown();  // +0xb4
};
// src: GUESS (confidence: low)
struct Handle_0042c640 : public Lent_006d6150<Game_006d6150>
{
    // src: GUESS (confidence: low)
    __forceinline ~Handle_0042c640() {}
};
// src: GUESS (confidence: low) [0x006c7f30]
Handle_0042c640 CreateHandle_0042c640();
// src: GUESS (confidence: low)
struct Handle_005d1de0 : public Lent_006d6150<Map_006d6150>
{
    // src: GUESS (confidence: low)
    __forceinline ~Handle_005d1de0() {}
};
// src: GUESS (confidence: low) [0x006c7f60]
Handle_005d1de0 CreateHandle_005d1de0();
// src: GUESS (confidence: low)
struct OwnedUnkHandle_0066a390 : public Lent_006d6150<Infos_006d6150>
{
    // src: GUESS (confidence: low)
    __forceinline ~OwnedUnkHandle_0066a390() {}
};
// src: GUESS (confidence: low) [0x006c7ea0]
OwnedUnkHandle_0066a390 MakeHandle_0066a390();
// src: GUESS (confidence: low)
struct Handle_0040c140 : public Lent_006d6150<Player_006d6150>
{
    // src: GUESS (confidence: low)
    __forceinline ~Handle_0040c140() {}
};
// src: GUESS (confidence: low) [0x006c7fd0]
Handle_0040c140 CreateHandle_0040c140(int iPlayer);

// Maps one enum's values to another's.
// src: GUESS (confidence: low)
static __forceinline unsigned char MapMode_006d6150(int iMode)
{
    switch (iMode)
    {
    case 0:
        return 2;
    case 1:
        return 0;
    case 2:
        return 1;
    default:
        return 0;
    }
}
// Where a unit stands on the map.
// src: GUESS (confidence: low)
struct Position_006d6150
{
    int m_iX;  // src: GUESS (confidence: low)
    int m_iY;  // src: GUESS (confidence: low)
};
// Room for a message's subject, which is made only after the message.
// src: GUESS (confidence: low)
struct Storage_006d6150
{
    int m_ai[13];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Reader_006cd020
{
public:
    // src: GUESS (confidence: low) [0x006cd020]
    int GetArt(Unit_006d6150* pkUnit);
    // src: GUESS (confidence: low) [0x006d6150]
    void SendMission(Unit_006d6150* pkUnit);
};

void Reader_006cd020::SendMission(Unit_006d6150* pkUnit)
{
    Keeper_006d6150<Game_006d6150> pkGame(CreateHandle_0042c640().Take());
    if (pkUnit && pkGame->IsShown())
    {
        const int iOwner = pkUnit->GetOwner();
        const int iId = pkUnit->GetId();
        Keeper_006d6150<Plot_006d6150> pkPlot(pkUnit->GetPlot());
        Keeper_006d6150<Mission_006d6150> pkMission(pkUnit->GetMission());
        const int iMission = pkMission->GetType();
        const int iParadrop = MakeHandle_0066a390()->GetType("MISSION_PARADROP", 0);
        const int iRebase = MakeHandle_0066a390()->GetType("MISSION_REBASE", 0);
        if (iMission == iParadrop)
        {
            if (pkPlot->IsVisible(pkGame->GetActiveTeam(), 0))
            {
                Position_006d6150 kPosition;
                kPosition.m_iY = 0;
                kPosition.m_iX = 0;
                pkUnit->GetPosition(&kPosition.m_iX, &kPosition.m_iY);
                const HexVector_004c0190 kHex = g_kHexGrid_00c166e0.ToHex(kPosition.m_iX, kPosition.m_iY);
                {
                    Unk_004c0930 kRecord;
                    kRecord.m_iArt = GetArt(pkUnit);
                    kRecord.m_iId = iId;
                    kRecord.m_iOwner = iOwner;
                    kRecord.m_kHex = kHex;
                    kRecord.m_i54 = 0;
                    Record_00493090 kBody;
                    kBody.m_iFlags |= 1;
                    kBody.Set(pkUnit->GetOwner(), pkUnit->GetId());
                    Keeper_006d6150<Map_006d6150> pkMap(CreateHandle_005d1de0().Take());
                    kBody.m_iPlot = pkMap->GetIndex(pkUnit->GetX(), pkUnit->GetY());
                    Keeper_006d6150<Player_006d6150> pkPlayer(CreateHandle_0040c140(iOwner).Take());
                    const int iColor = pkPlayer->GetPlayerColor();
                    Color_006d6150 kPrimary;
                    Color_006d6150 kSecondary;
                    Keeper_006d6150<Infos_006d6150> pkInfos(MakeHandle_0066a390().Take());
                    Keeper_006d6150<PlayerColorInfo_006d6150> pkColors(pkInfos->GetPlayerColorInfo(iColor));
                    if (pkColors.m_pk)
                    {
                        Keeper_006d6150<ColorInfo_006d6150> pkPrimary(pkInfos->GetColorInfo(pkColors->GetPrimary()));
                        Keeper_006d6150<ColorInfo_006d6150> pkSecondary(pkInfos->GetColorInfo(pkColors->GetSecondary()));
                        kPrimary = *pkPrimary->GetColor();
                        kSecondary = *pkSecondary->GetColor();
                    }
                    kRecord.m_af18[0] = kPrimary.m_fR;
                    kRecord.m_af18[1] = kPrimary.m_fG;
                    kRecord.m_af18[2] = kPrimary.m_fB;
                    kRecord.m_af18[3] = kPrimary.m_fA;
                    kRecord.m_af28[0] = kSecondary.m_fR;
                    kRecord.m_af28[1] = kSecondary.m_fG;
                    kRecord.m_af28[2] = kSecondary.m_fB;
                    kRecord.m_af28[3] = kSecondary.m_fA;
                    kRecord.m_i4c = pkUnit->GetValue20();
                    Keeper_006d6150<UnitInfo_006d6150> pkInfo(pkUnit->GetInfo());
                    kRecord.m_i48 = pkInfo->GetValue28();
                    kRecord.m_b5a = pkUnit->IsFlag2c();
                    kRecord.m_ucMode = MapMode_006d6150(pkPlot->GetMode());
                    kRecord.m_b5c = !pkUnit->IsVisible(pkGame->GetActiveTeam(), 0);
                    ((MessageRecord_006ce1d0&)kRecord).Post((const CopyStruct_00490310*)&kBody);
                    new (&kBody) Record_00493090;
                    kBody.m_iFlags |= 1;
                    kBody.Set(pkUnit->GetOwner(), pkUnit->GetId());
                    {
                        Record_004c09c0 kFacing;
                        kFacing.m_iOwner = iOwner;
                        kFacing.m_iId = pkUnit->GetId();
                        const int iFacing = pkUnit->GetFacing(0);
                        kFacing.m_fAngle = GetHexDirectionAngle(iFacing == -1 ? 2 : iFacing);
                        kFacing.m_kHex = kHex;
                        ((MessageRecord_006ce2a0&)kFacing).Post((const CopyStruct_00490310*)&kBody);
                    }
                    {
                        Values_006d6150 kValues;
                        kValues.m_iOwner = iOwner;
                        kValues.m_iId = iId;
                        kValues.m_iValue = pkUnit->GetValue10();
                        kValues.m_i1c = 0;
                        kValues.m_i20 = pkUnit->GetValue1c();
                        ((MessageRecord_006ceb90&)kValues).Post((const CopyStruct_00490310*)&kBody);
                    }
                    {
                        Values_006d6150 kMoves;
                        kMoves.m_iOwner = iOwner;
                        kMoves.m_iId = iId;
                        kMoves.m_iValue = pkUnit->GetValue14() <= 0;
                        ((MessageRecord_006cee00&)kMoves).Post((const CopyStruct_00490310*)&kBody);
                    }
                    if (pkUnit->IsFlag18())
                    {
                        Unk_0044baa0 kFlag;
                        kFlag.m_iId = iId;
                        kFlag.m_iOwner = iOwner;
                        kFlag.m_b18 = pkUnit->IsFlag18();
                        kFlag.m_kHex = g_kHexGrid_00c166e0.ToHex(kPosition.m_iX, kPosition.m_iY);
                        ((MessageRecord_0066f780&)kFlag).Post((const CopyStruct_00490310*)&kBody);
                    }
                }
            }
        }
        else if (iMission == iRebase)
        {
            Storage_006d6150 kStorage;
            Record_00493090& kBody = (Record_00493090&)kStorage;
            {
                Record_006a4790 kHidden;
                kHidden.m_iOwner = iOwner;
                kHidden.m_iId = iId;
                kHidden.m_bVisible = false;
                new (&kBody) Record_00493090;
                kBody.m_iOwner = iOwner;
                kBody.m_iId = iId;
                ((MessageRecord_006ceed0&)kHidden).Post((const CopyStruct_00490310*)&kBody);
            }
            {
                Values_006d6150 kMoves;
                kMoves.m_iOwner = iOwner;
                kMoves.m_iId = iId;
                kMoves.m_iValue = pkUnit->GetValue14() <= 0;
                ((MessageRecord_006cee00&)kMoves).Post((const CopyStruct_00490310*)&kBody);
            }
        }
        if (pkPlot.m_pk && pkPlot->IsVisible(pkGame->GetActiveTeam(), 0))
            pkPlot->Update();
    }
}
