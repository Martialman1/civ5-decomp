// c5d-cflags: -/EHsc -/GL -/arch:SSE2 +/arch:SSE
// c5d-review: the label 2000 is a guess: the switch's comparisons show that one more label above 1600 had a body of its own,
// equal to the default one; the number itself left no trace.
// Starts the move that an item of a group is to make next, once its present one lets it: picks the move that follows, turns
// the item a little at random for one of them, and falls back to standing when the item's kind doesn't have the move.

// src: GUESS (confidence: low)
class FlagSet_0056c3d0
{
public:
    // src: GUESS (confidence: low) [0x004fc6e0]
    bool HasFlag(int iFlag) const;
};
// What the items of one kind have in common.
// src: GUESS (confidence: low)
struct Kind_0063ae40 : public FlagSet_0056c3d0
{
    char m_ac00[0x68];  // src: GUESS (confidence: low)
    float m_fTurn;      // +0x68, src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Random_0048ca00
{
public:
    // src: GUESS (confidence: low) [0x0048ca00]
    float Range(float fMin, float fMax);
};
// src: GUESS (confidence: low) [0x00636800]
float WrapAngle_00636800(float fAngle);

// An item of a group; only the fields used here are known.
// src: GUESS (confidence: low)
struct Item_00648510
{
    // src: GUESS (confidence: low)
    __forceinline bool HasMove(int iMove) const { return m_pkKind->HasFlag(iMove); }
    // src: GUESS (confidence: low)
    __forceinline const Kind_0063ae40* GetKind() const { return m_pkKind; }
    // src: GUESS (confidence: low)
    __forceinline bool HasBit(int i) const { return ((m_uiFlags >> i) & 1) != 0; }

    char m_ac000[0x4c];           // src: GUESS (confidence: low)
    float m_fAngle;               // +0x4c, src: GUESS (confidence: low)
    char m_ac050[0xc];            // src: GUESS (confidence: low)
    const Kind_0063ae40* m_pkKind;  // +0x5c, src: GUESS (confidence: low)
    char m_ac060[0x10];           // src: GUESS (confidence: low)
    int m_iNext;                  // +0x70, src: GUESS (confidence: low)
    int m_iLast;                  // +0x74, src: GUESS (confidence: low)
    int m_iState;                 // +0x78, src: GUESS (confidence: low)
    int m_i7c;                    // src: GUESS (confidence: low)
    int m_iAfter;                 // +0x80, src: GUESS (confidence: low)
    char m_ac084[0x14];           // src: GUESS (confidence: low)
    unsigned int m_uiFlags;       // +0x98, src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Move_0063ac70;
// src: GUESS (confidence: low)
class Battle_0063ac70
{
public:
    // src: GUESS (confidence: low) [0x0063ac70]
    void StartMove(Move_0063ac70* pkMove, int iMove, int iAfter, int iMode);
};
// src: GUESS (confidence: low)
class Owner_006363c0
{
public:
    // src: GUESS (confidence: low) [0x0063ae40]
    void UpdateItem(Item_00648510* pItem);
    // src: GUESS (confidence: low)
    __forceinline bool HasMove(const Item_00648510* pItem, int iMove) const { return pItem->m_pkKind->HasFlag(iMove); }
    // src: GUESS (confidence: low)
    __forceinline void StartMove(Item_00648510* pItem, int iMove, int iAfter, int iMode)
    {
        ((Battle_0063ac70*)this)->StartMove((Move_0063ac70*)pItem, iMove, iAfter, iMode);
    }

    int m_ai00[2];              // src: GUESS (confidence: low)
    Random_0048ca00 m_kRandom;  // +0x08, src: GUESS (confidence: low)
};

void Owner_006363c0::UpdateItem(Item_00648510* pItem)
{
    if (pItem->m_iNext <= 0)
        return;
    if (pItem->m_iState <= 0 || (pItem->m_iState >= 10000 && pItem->m_iState < 10999))
        return;
    if (pItem->m_iAfter != 0 && pItem->m_i7c == 0)
        return;
    int iMode = 1;
    switch (pItem->m_iNext)
    {
    case 1100:
    case 1130:
    case 1140:
    case 1160:
    case 1180:
        if (!pItem->m_pkKind->HasFlag(pItem->m_iNext))
            pItem->m_iNext = 1100;
        pItem->m_iAfter = 1100;
        iMode = 2;
        break;
    case 1200:
    {
        pItem->m_iAfter = 1200;
        const float fTurn = pItem->m_pkKind->m_fTurn;
        if (fTurn > 0.0f)
            pItem->m_fAngle = WrapAngle_00636800(m_kRandom.Range(0.0f, fTurn * 2.0f) - fTurn + pItem->m_fAngle);
        break;
    }
    case 1120:
    case 1400:
    case 1450:
        if (!pItem->GetKind()->HasFlag(pItem->m_iNext))
            pItem->m_iNext = 1400;
        pItem->m_iAfter = 1400;
        if (pItem->m_iNext == pItem->m_iLast)
        {
            pItem->m_iNext = 0;
            return;
        }
        break;
    case 1280:
        pItem->m_iAfter = 1280;
        break;
    case 2000:  // src: GUESS (confidence: low)
        pItem->m_iAfter = 1000;
        break;
    default:
        pItem->m_iAfter = 1000;
        break;
    case 1000:
    case 1500:
    case 1600:
        if (pItem->HasBit(24) && !pItem->HasBit(15) && !pItem->HasBit(13) && pItem->m_iState != 1600 && pItem->m_iState != 1000 &&
            pItem->m_iState != 1500)
        {
            if ((pItem->m_iLast == 1400 || pItem->m_iLast == 1120) && pItem->m_pkKind->HasFlag(1450))
            {
                pItem->m_iAfter = 1400;
                pItem->m_iLast = 1450;
                StartMove(pItem, 1450, 1400, 1);
            }
            return;
        }
        pItem->m_iAfter = pItem->m_iNext;
        break;
    }
    if (!pItem->m_pkKind->HasFlag(pItem->m_iNext))
    {
        pItem->m_iNext = 1000;
        pItem->m_iAfter = 1000;
    }
    StartMove(pItem, pItem->m_iNext, pItem->m_iAfter, iMode);
    pItem->m_iLast = pItem->m_iNext;
    pItem->m_iNext = 0;
}
