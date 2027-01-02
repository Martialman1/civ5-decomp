// c5d-cflags: -/EHsc -/GL -/arch:SSE2 +/arch:SSE
// Puts a model on a cell of the map, in place of what the cell had, and notes its number. While events are held back the message waits.
// c5d-review: __restrict on the message pointer and noalias on the record's constructor and on Alloc; they decide the
// registers and which values are read again, the original source may have got there another way.
#include <stdlib.h>

// src: GUESS (confidence: low)
struct Place_00659600
{
    short m_sX;  // src: GUESS (confidence: low)
    short m_sY;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct HexVector_004c0190
{
    // src: GUESS (confidence: low)
    HexVector_004c0190() {}
    // src: GUESS (confidence: low)
    HexVector_004c0190(int iX, int iY, int iZ) : x(iX), y(iY), z(iZ) {}
    // src: GUESS (confidence: low)
    HexVector_004c0190(const HexVector_004c0190& o) : x(o.x), y(o.y), z(o.z) {}

    int x;  // src: GUESS (confidence: low)
    int y;  // src: GUESS (confidence: low)
    int z;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct HexMatrix_004c0190
{
    // src: GUESS (confidence: medium) [0x004c0190]
    HexVector_004c0190 Transform(const HexVector_004c0190& v) const;

    int m[4][4];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x00c16774]
extern int g_iMapWidth_00c16774;
// src: GUESS (confidence: low) [0x00c16778]
extern int g_iMapHeight_00c16778;

// src: GUESS (confidence: low)
struct Message_00659600
{
    int m_i00;  // src: GUESS (confidence: low)
    int m_iOwner;  // src: GUESS (confidence: low)
    int m_iSet;  // src: GUESS (confidence: low)
    unsigned char m_uc0c;  // src: GUESS (confidence: low)
    // src: GUESS (confidence: low)
    int m_iState;
    int m_iKind;  // src: GUESS (confidence: low)
    Place_00659600 m_kPlace;  // src: GUESS (confidence: low)
    int m_i1c;  // src: GUESS (confidence: low)
    unsigned char m_ucModel;  // src: GUESS (confidence: low)
    char m_ac21[3];  // src: GUESS (confidence: low)
    unsigned char m_uc24;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class __single_inheritance HandlerSet_0065a120;
// src: GUESS (confidence: low)
struct Change_00655040;
// src: GUESS (confidence: low)
struct Delegate_00655040;
// src: GUESS (confidence: low)
struct Delegate_00659600
{
    HandlerSet_0065a120* m_pObject;  // src: GUESS (confidence: low)
    // src: GUESS (confidence: low)
    void (HandlerSet_0065a120::*m_pfnMethod)(int);
};
// src: GUESS (confidence: low)
class CallQueue_00655040
{
public:
    // src: GUESS (confidence: low) [0x00654e30]
    void Add(const Change_00655040* pkChange, const Delegate_00655040& kDelegate, int iKind);

    int m_ai00[4];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct UnitRecord_00655e40
{
    // src: GUESS (confidence: low) [0x00655de0]
    __declspec(noalias) UnitRecord_00655e40();

    int m_id;  // src: GUESS (confidence: low)
    unsigned char m_b4;  // src: GUESS (confidence: low)
    unsigned char m_b5;  // src: GUESS (confidence: low)
    unsigned char m_b6;  // src: GUESS (confidence: low)
    unsigned char m_b7;  // src: GUESS (confidence: low)
    unsigned char m_b8;  // src: GUESS (confidence: low)
    unsigned int m_kind : 4;  // src: GUESS (confidence: low)
    unsigned int m_state : 4;  // src: GUESS (confidence: low)
    unsigned int m_flagA : 1;  // src: GUESS (confidence: low)
    unsigned int m_flagB : 1;  // src: GUESS (confidence: low)
    unsigned int m_flagC : 1;  // src: GUESS (confidence: low)
    unsigned int m_level : 5;  // src: GUESS (confidence: low)
    unsigned int m_rest : 16;  // src: GUESS (confidence: low)
    Place_00659600 m_kPlace;  // src: GUESS (confidence: low)
    int m_ai14[31];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Elem_006563c0;
// src: GUESS (confidence: low)
struct Elem_00656310
{
    // src: GUESS (confidence: low)
    Elem_00656310(unsigned int ui) : m_ui(ui) {}
    unsigned int m_ui;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Records_00659600
{
public:
    // src: SDK [0x00656f30]
    __declspec(noalias) unsigned int Alloc(const Elem_006563c0& k);

    int m_ai00[5];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Numbers_00659600
{
public:
    // src: SDK [0x00656910]
    unsigned int push_back(const Elem_00656310& k);

    int m_ai00[0x14];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class HandlerSet_0065a120
{
public:
    // src: GUESS (confidence: low) [0x00659600]
    void OnEvent_00659600(int iMessage);

private:
    // src: GUESS (confidence: low) [0x006589a0]
    void Rebuild_006589a0(HexVector_004c0190 kHex);
    // src: GUESS (confidence: low) [0x00655db0]
    int FindModel(int* piModels, int iModel, int iOther);
    // src: GUESS (confidence: low)
    bool IsInside(int x, int y) const { return x >= 0 && x < g_iMapWidth_00c16774 && y >= 0 && y < g_iMapHeight_00c16778; }

    char m_ac0000[0x458];  // src: GUESS (confidence: low)
    Numbers_00659600 m_kNumbers;  // src: GUESS (confidence: low)
    int m_iOwner;  // src: GUESS (confidence: low)
    int m_iSet;  // src: GUESS (confidence: low)
    int m_aaiModels[3][5];  // src: GUESS (confidence: low)
    unsigned int m_auiModels[5];  // src: GUESS (confidence: low)
    char m_ac0500[0x200];  // src: GUESS (confidence: low)
    HexMatrix_004c0190 m_kMatrix;  // src: GUESS (confidence: low)
    char m_ac0740[0x5c];  // src: GUESS (confidence: low)
    unsigned short m_ausCells[256][256];  // src: GUESS (confidence: low)
    Records_00659600 m_kRecords;  // src: GUESS (confidence: low)
    CallQueue_00655040 m_kQueue;  // src: GUESS (confidence: low)
    unsigned int m_bDeferred : 1;  // src: GUESS (confidence: low)
};

void HandlerSet_0065a120::OnEvent_00659600(int iMessage)
{
    const Message_00659600* __restrict pMessage = (const Message_00659600*)iMessage;
    int iY = pMessage->m_kPlace.m_sY;
    int iZ = -(iY + pMessage->m_kPlace.m_sX);
    HexVector_004c0190 kCell = m_kMatrix.Transform(HexVector_004c0190(pMessage->m_kPlace.m_sX, iY, iZ));
    int x = kCell.x + (kCell.y >> 1);
    if (!IsInside(x, kCell.y))
        return;
    unsigned short& usCell = m_ausCells[kCell.y][x];
    if (usCell == 0xffff && pMessage->m_iSet != m_iSet)
        return;
    if (m_bDeferred)
    {
        Delegate_00659600 kCall;
        kCall.m_pfnMethod = &HandlerSet_0065a120::OnEvent_00659600;
        kCall.m_pObject = this;
        m_kQueue.Add((const Change_00655040*)pMessage, (const Delegate_00655040&)kCall, 0);
        return;
    }
    if (usCell != 0xffff)
    {
        Rebuild_006589a0(HexVector_004c0190(pMessage->m_kPlace.m_sX, iY, iZ));
        if (pMessage->m_iSet != m_iSet)
            return;
    }
    UnitRecord_00655e40 kRecord;
    kRecord.m_kPlace = pMessage->m_kPlace;
    const unsigned char ucOther = pMessage->m_uc24;
    kRecord.m_b4 = ucOther;
    kRecord.m_kind = pMessage->m_iKind;
    kRecord.m_state = pMessage->m_iState;
    kRecord.m_b7 = pMessage->m_ucModel;
    kRecord.m_b8 = pMessage->m_uc0c;
    kRecord.m_flagA = 0;
    kRecord.m_flagB = pMessage->m_iOwner == m_iOwner;
    kRecord.m_level = 0;
    if (m_auiModels[kRecord.m_b7] != 0)
        kRecord.m_level = rand() % m_auiModels[kRecord.m_b7];
    kRecord.m_id = FindModel(m_aaiModels[kRecord.m_level], kRecord.m_b7, ucOther);
    unsigned short usNumber = (unsigned short)m_kRecords.Alloc((const Elem_006563c0&)kRecord);
    usCell = usNumber;
    m_kNumbers.push_back(Elem_00656310(usNumber));
}
