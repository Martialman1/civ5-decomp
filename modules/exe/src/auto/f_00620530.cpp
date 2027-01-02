// c5d-cflags: -/EHsc -/GL -/arch:SSE2 +/arch:SSE
// c5d-review: noalias on Length, Project and ProjectInt: they only read the vector they are given, and the original keeps the unit's place in registers over these calls.
// Makes a path for the unit a message names: from where its last command ends, or from where it stands, over the hexes of the
// message. The heights are looked up, and a step over the border of a wrapped map goes the short way. While events are held
// back, puts this off.
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <math.h>

// src: GUESS (confidence: low)
struct Entry_00620290
{
    char m_ac00[0x2c];  // src: GUESS (confidence: low)
    LONG m_lUsers;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class EntryTable_00620290
{
public:
    // src: GUESS (confidence: low) [0x00617980]
    Entry_00620290* Find(int iEntry);
    char m_ac[0x4c];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x02896388]
extern EntryTable_00620290 g_akTables_00620290[];
// src: GUESS (confidence: low) [0x02895780]
extern int g_iTable_00620290;
// src: GUESS (confidence: low) [0x00968734]
extern const float g_fShortest_00968734;

// src: GUESS (confidence: low)
struct Vec2_0050cf50
{
    // src: GUESS (confidence: low)
    __forceinline Vec2_0050cf50() {}
    // src: GUESS (confidence: low)
    __forceinline Vec2_0050cf50(const Vec2_0050cf50& k) : x(k.x), y(k.y) {}
    float x;  // src: GUESS (confidence: low)
    float y;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Vec3_0050cf50;
// src: GUESS (confidence: low)
struct IntVec3_00555000
{
    int x;  // src: GUESS (confidence: low)
    int y;  // src: GUESS (confidence: low)
    int z;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Projector_0050cf50
{
public:
    // src: GUESS (confidence: low) [0x0050cf50]
    __declspec(noalias) Vec2_0050cf50* Project(Vec2_0050cf50* pkOut, const Vec3_0050cf50* pkPlace);
    // src: GUESS (confidence: low) [0x00555000]
    __declspec(noalias) Vec2_0050cf50* ProjectInt(Vec2_0050cf50* pkOut, const IntVec3_00555000* pkPlace);
    char m_ac00[0xc0];  // src: GUESS (confidence: low)
    Vec2_0050cf50 m_kSize;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Vector3_00552c90
{
public:
    // src: GUESS (confidence: low) [0x00552c90]
    __declspec(noalias) float Length() const;
};
// src: GUESS (confidence: low)
struct Vec3_00620530
{
    // src: GUESS (confidence: low)
    __forceinline Vec3_00620530() : x(0.0f), y(0.0f), z(0.0f) {}
    // src: GUESS (confidence: low)
    __forceinline Vec3_00620530(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    // src: GUESS (confidence: low)
    __forceinline Vec3_00620530(const Vec3_00620530& k) : x(k.x), y(k.y), z(k.z) {}
    // src: GUESS (confidence: low)
    __forceinline float Length() const { return ((const Vector3_00552c90*)this)->Length(); }
    float x;  // src: GUESS (confidence: low)
    float y;  // src: GUESS (confidence: low)
    float z;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Vec4_00620530
{
    // src: GUESS (confidence: low)
    __forceinline Vec4_00620530(const Vec3_00620530& k) : x(k.x), y(k.y), z(k.z), w(1.0f) {}
    float x;  // src: GUESS (confidence: low)
    float y;  // src: GUESS (confidence: low)
    float z;  // src: GUESS (confidence: low)
    float w;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Class_00627a00;
// src: GUESS (confidence: low)
struct Item12_00627a00;
// src: GUESS (confidence: low)
class FieldHolder_0076e5c0
{
public:
    // src: GUESS (confidence: low) [0x007bb070]
    int GetValue() const;
};
// src: GUESS (confidence: low)
class Class_00627a00
{
public:
    // src: GUESS (confidence: low) [0x00626e10]
    Item12_00627a00* GetItem(int iItem);
};
// src: GUESS (confidence: low)
struct Line_00620530
{
    // src: GUESS (confidence: low)
    __forceinline unsigned int GetPoints() const { return ((const FieldHolder_0076e5c0*)this)->GetValue(); }
    // src: GUESS (confidence: low)
    __forceinline const Vec3_00620530& GetPoint(int i) { return *(const Vec3_00620530*)((Class_00627a00*)this)->GetItem(i); }
};
// src: GUESS (confidence: low)
struct Commands_00620530
{
    Line_00620530* m_pkLine;  // src: GUESS (confidence: low)
    char m_ac0004[0x34c8];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct CommandsNode_00620530
{
    unsigned int m_uiNext;  // src: GUESS (confidence: low)
    unsigned int m_uiPrev;  // src: GUESS (confidence: low)
    Commands_00620530 m_kCommands;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct CommandsList_00620530
{
    unsigned int m_uiFirstFree;  // src: GUESS (confidence: low)
    int m_iNumAllocated;  // src: GUESS (confidence: low)
    CommandsNode_00620530* m_pNodes;  // src: GUESS (confidence: low)
    char m_ac0c[0x14];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct NumberNode_00620530
{
    unsigned int m_uiNext;  // src: GUESS (confidence: low)
    unsigned int m_uiPrev;  // src: GUESS (confidence: low)
    int m_iData;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Numbers_00620530
{
    // src: GUESS (confidence: low)
    __forceinline int Back() const { return m_pNodes[m_uiTail].m_iData; }
    unsigned int m_uiFirstFree;  // src: GUESS (confidence: low)
    int m_iNumAllocated;  // src: GUESS (confidence: low)
    NumberNode_00620530* m_pNodes;  // src: GUESS (confidence: low)
    int m_i0C;  // src: GUESS (confidence: low)
    int m_i10;  // src: GUESS (confidence: low)
    unsigned int m_uiCount;  // src: GUESS (confidence: low)
    unsigned int m_uiHead;  // src: GUESS (confidence: low)
    unsigned int m_uiTail;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct UnitState_00617d20
{
    char m_ac000[0x2d8];  // src: GUESS (confidence: low)
    Vec3_00620530 m_kPos;  // src: GUESS (confidence: low)
    float m_fAngle;  // src: GUESS (confidence: low)
    char m_ac2e8[0x34];  // src: GUESS (confidence: low)
    Numbers_00620530 m_kNumbers;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Entry_00620530
{
    // src: GUESS (confidence: low)
    bool IsFree() const { return !m_bInUse; }
    int m_iNext;  // src: GUESS (confidence: low)
    unsigned int m_uiOther : 31;  // src: GUESS (confidence: low)
    unsigned int m_bInUse : 1;  // src: GUESS (confidence: low)
    UnitState_00617d20 m_kState;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct EntryArray_00620530
{
    // src: GUESS (confidence: low)
    bool IsUsed(unsigned int ui) const
    {
        const unsigned int uiCount = m_uiCount;
        return ui < uiCount && !m_pkEntries[ui].IsFree();
    }
    // src: GUESS (confidence: low)
    UnitState_00617d20& Get(unsigned int ui) const { return m_pkEntries[ui].m_kState; }

    char m_ac00[8];  // src: GUESS (confidence: low)
    Entry_00620530* m_pkEntries;  // src: GUESS (confidence: low)
    unsigned int m_uiCount;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct IterEntry_00619a80
{
    int m_iMajor;  // src: GUESS (confidence: low)
    int m_iMinor;  // src: GUESS (confidence: low)
    unsigned int m_uiValue;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Iter_00619a80
{
    // src: GUESS (confidence: low)
    explicit Iter_00619a80(IterEntry_00619a80* p);
    IterEntry_00619a80* m_p;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Path_00617da0
{
public:
    // src: GUESS (confidence: low) [0x00617da0]
    Path_00617da0();
    int m_iMinor;  // src: GUESS (confidence: low)
    int m_iMajor;  // src: GUESS (confidence: low)
    int m_ai08[3];  // src: GUESS (confidence: low)
    Vec3_00620530 m_akPoints[65];  // src: GUESS (confidence: low)
    unsigned int m_uiPoints;  // src: GUESS (confidence: low)
    float m_f324;  // src: GUESS (confidence: low)
    float m_f328;  // src: GUESS (confidence: low)
    float m_f32c;  // src: GUESS (confidence: low)
    float m_f330;  // src: GUESS (confidence: low)
    float m_f334;  // src: GUESS (confidence: low)
    float m_f338;  // src: GUESS (confidence: low)
    float m_f33c;  // src: GUESS (confidence: low)
    int m_i340;  // src: GUESS (confidence: low)
    int m_i344;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct PathMessage_00620530
{
    int m_iId;  // src: GUESS (confidence: low)
    Path_00617da0 m_kPath;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Message_00620530
{
    // src: GUESS (confidence: low)
    __forceinline void AddUser() const
    {
        if (m_iId != 0)
        {
            Entry_00620290* pEntry = g_akTables_00620290[g_iTable_00620290].Find(m_iId);
            if (pEntry != 0)
                InterlockedIncrement(&pEntry->m_lUsers);
        }
    }
    // src: GUESS (confidence: low)
    __forceinline void RemoveUser() const
    {
        if (m_iId != 0)
        {
            Entry_00620290* pEntry = g_akTables_00620290[g_iTable_00620290].Find(m_iId);
            if (pEntry != 0)
                InterlockedDecrement(&pEntry->m_lUsers);
        }
    }
    int m_iId;  // src: GUESS (confidence: low)
    int m_iMinor;  // src: GUESS (confidence: low)
    int m_iMajor;  // src: GUESS (confidence: low)
    int m_ai0c[3];  // src: GUESS (confidence: low)
    IntVec3_00555000 m_akHexes[64];  // src: GUESS (confidence: low)
    int m_aiHeights[64];  // src: GUESS (confidence: low)
    unsigned int m_uiHexes;  // src: GUESS (confidence: low)
    float m_f41c;  // src: GUESS (confidence: low)
    float m_f420;  // src: GUESS (confidence: low)
    float m_f424;  // src: GUESS (confidence: low)
    float m_f428;  // src: GUESS (confidence: low)
    float m_f42c;  // src: GUESS (confidence: low)
    float m_f430;  // src: GUESS (confidence: low)
    int m_i434;  // src: GUESS (confidence: low)
    int m_i438;  // src: GUESS (confidence: low)
    unsigned int m_bFlag : 1;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Block_0061dc10;
// src: GUESS (confidence: low)
struct Vector4_0061dc10;
// src: GUESS (confidence: low)
class CommandBuffer_0061dc10
{
public:
    // src: GUESS (confidence: low) [0x0061dc10]
    void Add(const Block_0061dc10& kBlock, const Vector4_0061dc10& kVector, int iKind);
    int m_ai00[4];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class __single_inheritance HandlerSet_00620b60;
// src: GUESS (confidence: low)
struct Call_00620530
{
    HandlerSet_00620b60* m_pObject;  // src: GUESS (confidence: low)
    // src: GUESS (confidence: low)
    void (HandlerSet_00620b60::*m_pfnMethod)(int);
};
// src: GUESS (confidence: low)
struct Event_0061f6f0;
// src: GUESS (confidence: low)
struct Handle_00620530
{
    // src: GUESS (confidence: low)
    Handle_00620530(HandlerSet_00620b60* pkOwner, unsigned int uiEntry) : m_pkOwner(pkOwner), m_uiEntry(uiEntry) {}
    // src: GUESS (confidence: low)
    Handle_00620530(const Handle_00620530& k) : m_pkOwner(k.m_pkOwner), m_uiEntry(k.m_uiEntry) {}
    HandlerSet_00620b60* m_pkOwner;  // src: GUESS (confidence: low)
    unsigned int m_uiEntry;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class HandlerSet_00620b60
{
public:
    // src: GUESS (confidence: low) [0x00620530]
    void OnEvent_00620530(int iMessage);
    // src: GUESS (confidence: low) [0x006203c0]
    void OnEvent_006203c0(int iMessage);
    // src: GUESS (confidence: low) [0x0061f6f0]
    void PassOn(const Event_0061f6f0* pkEvent);
    // src: GUESS (confidence: low) [0x00617b90]
    float GetHeight(int iKind);
    // src: GUESS (confidence: low) [0x0061b120]
    void UpdateLevel(UnitState_00617d20* pkState);
    // src: GUESS (confidence: low) [0x0061b270]
    void TracePosition(UnitState_00617d20* pkState);
    // src: GUESS (confidence: low) [0x0061b300]
    void TraceSelected(UnitState_00617d20* pkState, bool bNow);
    // src: GUESS (confidence: low) [0x00619a80]
    Iter_00619a80 FindEntry(int iMajor, int iMinor);
    // src: GUESS (confidence: low)
    __forceinline Handle_00620530 GetHandle(int iMajor, int iMinor)
    {
        Iter_00619a80 it = FindEntry(iMajor, iMinor);
        if (it.m_p != m_pkEnd)
            return Handle_00620530(m_pkOwner, it.m_p->m_uiValue);
        return Handle_00620530(m_pkOwner, 0xffffffff);
    }
    char m_ac000[0xc8];  // src: GUESS (confidence: low)
    EntryArray_00620530 m_kEntries;  // src: GUESS (confidence: low)
    char m_ac0d8[0x18];  // src: GUESS (confidence: low)
    IterEntry_00619a80* m_pkEnd;  // src: GUESS (confidence: low)
    int m_i0f4;  // src: GUESS (confidence: low)
    CommandsList_00620530 m_kCommands;  // src: GUESS (confidence: low)
    CommandBuffer_0061dc10 m_kQueue;  // src: GUESS (confidence: low)
    unsigned char m_ucFlags;  // src: GUESS (confidence: low)
    char m_ac129[3];  // src: GUESS (confidence: low)
    Projector_0050cf50* m_pkProjector;  // src: GUESS (confidence: low)
    char m_ac130[0x1d0];  // src: GUESS (confidence: low)
    HandlerSet_00620b60* m_pkOwner;  // src: GUESS (confidence: low)
};

void HandlerSet_00620b60::OnEvent_00620530(int iMessage)
{
    const Message_00620530* pkMessage = (const Message_00620530*)iMessage;
    if (m_ucFlags & 1)
        pkMessage->AddUser();
    if (m_ucFlags & 1)
    {
        Call_00620530 kCall;
        kCall.m_pfnMethod = &HandlerSet_00620b60::OnEvent_00620530;
        kCall.m_pObject = this;
        m_kQueue.Add(*(const Block_0061dc10*)iMessage, (const Vector4_0061dc10&)kCall, 0);
        return;
    }
    pkMessage->RemoveUser();
    Projector_0050cf50* pkProjector = m_pkProjector;
    const Vec2_0050cf50 kSize = pkProjector->m_kSize;
    Vec3_00620530 kAt;
    unsigned int uiFirst = 0;
    const Handle_00620530& kHandle = GetHandle(pkMessage->m_iMajor, pkMessage->m_iMinor);
    if (!kHandle.m_pkOwner->m_kEntries.IsUsed(kHandle.m_uiEntry))
        return;
    UnitState_00617d20& kState = m_kEntries.Get(kHandle.m_uiEntry);
    if (kState.m_kNumbers.m_uiCount > 0)
    {
        Commands_00620530& kCommands = m_kCommands.m_pNodes[kState.m_kNumbers.Back()].m_kCommands;
        const unsigned int uiPoints = kCommands.m_pkLine->GetPoints();
        if (uiPoints > 0)
        {
            const Vec3_00620530 kLast = kCommands.m_pkLine->GetPoint(uiPoints - 1);
            Vec2_0050cf50 kFlat;
            const Vec2_0050cf50 kStart = *m_pkProjector->ProjectInt(&kFlat, &pkMessage->m_akHexes[0]);
            kAt.x = kLast.x - kStart.x;
            kAt.y = kLast.y - kStart.y;
            kAt.z = 0.0f;
            if (kAt.Length() < 1.0f)
                uiFirst = 1;
            kAt = kLast;
        }
    }
    else
    {
        const IntVec3_00555000& kHex = pkMessage->m_akHexes[0];
        Vec2_0050cf50 kFlat;
        const Vec4_00620530 kFrom(Vec3_00620530((float)kHex.x, (float)kHex.y, (float)kHex.z));
        pkProjector->Project(&kFlat, (const Vec3_0050cf50*)&kFrom);
        kAt = Vec3_00620530(kFlat.x, kFlat.y, 0.0f);
        kAt.x -= kState.m_kPos.x;
        kAt.y -= kState.m_kPos.y;
        if (pkMessage->m_uiHexes == 1 && kAt.x <= g_fShortest_00968734 && kAt.x >= -0.005f && kAt.y <= g_fShortest_00968734 && kAt.y >= -0.005f)
        {
            PassOn((const Event_0061f6f0*)&kState);
            UpdateLevel(&kState);
            TracePosition(&kState);
            TraceSelected(&kState, true);
            return;
        }
        if (sqrtf(kAt.x * kAt.x + kAt.y * kAt.y) < 1.0f)
            uiFirst = 1;
        kAt = kState.m_kPos;
    }
    PathMessage_00620530 kPath;
    kPath.m_iId = pkMessage->m_iId;
    kPath.m_kPath.m_iMinor = pkMessage->m_iMinor;
    kPath.m_kPath.m_iMajor = pkMessage->m_iMajor;
    kPath.m_kPath.m_ai08[0] = pkMessage->m_ai0c[0];
    kPath.m_kPath.m_ai08[1] = pkMessage->m_ai0c[1];
    kPath.m_kPath.m_ai08[2] = pkMessage->m_ai0c[2];
    unsigned int uiPoints = pkMessage->m_uiHexes - uiFirst + 1;
    if (uiPoints > 65)
        uiPoints = 65;
    const float fStep = pkMessage->m_f41c / (float)(uiPoints - 1);
    kPath.m_kPath.m_f324 = pkMessage->m_f41c;
    kPath.m_kPath.m_f328 = pkMessage->m_f420;
    kPath.m_kPath.m_f32c = pkMessage->m_f424;
    kPath.m_kPath.m_f330 = pkMessage->m_f428;
    kPath.m_kPath.m_f334 = pkMessage->m_f42c;
    kPath.m_kPath.m_f338 = pkMessage->m_f430;
    kPath.m_kPath.m_i340 = pkMessage->m_bFlag;
    kPath.m_kPath.m_i344 = pkMessage->m_i434;
    Vec3_00620530 kBefore = kAt;
    kPath.m_kPath.m_akPoints[0] = kAt;
    kPath.m_kPath.m_uiPoints = 1;
    for (unsigned int i = 1; i < uiPoints; ++i)
    {
        const IntVec3_00555000& kHex = pkMessage->m_akHexes[uiFirst + i - 1];
        Vec2_0050cf50 kFlat;
        const Vec4_00620530 kFrom(Vec3_00620530((float)kHex.x, (float)kHex.y, (float)kHex.z));
        m_pkProjector->Project(&kFlat, (const Vec3_0050cf50*)&kFrom);
        kAt = Vec3_00620530(kFlat.x, kFlat.y, 0.0f);
        kAt.z = GetHeight(pkMessage->m_aiHeights[uiFirst + i - 1]);
        const float fX = kAt.x - kBefore.x;
        if (fX > kSize.x * 0.5f || fX < kSize.x * -0.5f)
        {
            if (fX < 0.0f)
            {
                const float fOffset = kSize.x + fX;
                kAt.x = kBefore.x + fOffset;
            }
            else
            {
                const float fOffset = kSize.x - fX;
                kAt.x = kBefore.x - fOffset;
            }
        }
        kPath.m_kPath.m_akPoints[i] = kAt;
        ++kPath.m_kPath.m_uiPoints;
        kBefore = kAt;
    }
    kPath.m_kPath.m_f334 = pkMessage->m_f42c;
    kPath.m_kPath.m_f324 = (float)(kPath.m_kPath.m_uiPoints - 1) * fStep;
    OnEvent_006203c0((int)&kPath);
}
