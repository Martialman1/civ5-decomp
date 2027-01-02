// c5d-cflags: -/EHsc -/GL
// Takes over a unit's new flags, and starts showing or hiding it when it became visible or stopped being so.

// The number of a row, passed around as a struct of its own.
// src: GUESS (confidence: low)
struct RowId_00504410
{
    unsigned int m_uiRow;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Flags_00504410
{
    unsigned int m_uiState : 4;     // 1, 2 = shown, 4 = appearing, 8 = disappearing  src: GUESS (confidence: low)
    unsigned int m_b10 : 1;         // src: GUESS (confidence: low)
    unsigned int m_b20 : 1;         // src: GUESS (confidence: low)
    unsigned int m_bSelected : 1;   // src: GUESS (confidence: low)
    unsigned int m_uiRest : 25;     // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
union AllFlags_00504410
{
    // src: GUESS (confidence: low)
    unsigned int GetState() const { return m_kFlags.m_uiState; }
    // src: GUESS (confidence: low)
    void SetState(unsigned int uiState) { m_kFlags.m_uiState = uiState; }

    Flags_00504410 m_kFlags;  // src: GUESS (confidence: low)
    unsigned int m_uiAll;     // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class UnkTimeline_005022e0
{
public:
    // src: GUESS (confidence: low) [0x00502480]
    void SetTracks(float fFrom, float fTo, float fStart, float fLength, const int* piKind, unsigned char ucState,
                   int iTrack);
};
// src: GUESS (confidence: low)
class Unit_00502690
{
public:
    // src: GUESS (confidence: low) [0x00502690]
    void Tell(unsigned int uiPlace, int iWhat);
};
// src: GUESS (confidence: low)
struct Row_00504410
{
    // src: GUESS (confidence: low)
    void SetState(unsigned int uiState) { m_kFlags.SetState(uiState); }
    // src: GUESS (confidence: low)
    __forceinline void SetTracks(float fFrom, float fTo, float fStart, float fLength, const int* piKind,
        unsigned char ucState, int iTrack)
    {
        ((UnkTimeline_005022e0*)this)->SetTracks(fFrom, fTo, fStart, fLength, piKind, ucState, iTrack);
    }

    int m_ai00[2];                // src: GUESS (confidence: low)
    AllFlags_00504410 m_kFlags;   // src: GUESS (confidence: low)
    int m_ai0c[15];               // src: GUESS (confidence: low)
    float m_fLength;              // +0x48  src: GUESS (confidence: low)
    char m_ac4c[0x380 - 0x4c];    // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Rows_00504410
{
    int m_ai00[2];            // src: GUESS (confidence: low)
    Row_00504410* m_pkRows;   // src: GUESS (confidence: low)
    unsigned int m_uiSize;    // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Owner_00504410
{
public:
    // src: GUESS (confidence: low) [0x00504410]
    void SetFlags(int iUnused, RowId_00504410 kId, const AllFlags_00504410* pkFlags);

    char m_ac00000[0xc10];               // src: GUESS (confidence: low)
    Rows_00504410* m_pkRows;             // src: GUESS (confidence: low)
    char m_ac00c14[0x13ab8 - 0xc14];     // src: GUESS (confidence: low)
    float m_fTime;                       // src: GUESS (confidence: low)
    char m_ac13abc[0x13ad0 - 0x13abc];   // src: GUESS (confidence: low)
    int m_i13ad0;                        // src: GUESS (confidence: low)
    char m_ac13ad4[0x1439c - 0x13ad4];   // src: GUESS (confidence: low)
    RowId_00504410 m_kSelected;          // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low) [0x00504410]
void Owner_00504410::SetFlags(int, RowId_00504410 kId, const AllFlags_00504410* pkFlags)
{
    Row_00504410& kRow = m_pkRows->m_pkRows[kId.m_uiRow];
    const AllFlags_00504410 kOld = kRow.m_kFlags;
    const unsigned char ucOld = kOld.m_kFlags.m_uiState;
    kRow.m_kFlags.m_uiAll = (kOld.m_uiAll & 0x10) | pkFlags->m_uiAll;
    if (ucOld & 8)
    {
        if ((unsigned char)pkFlags->m_uiAll & 2)
        {
            const int iKind = 2;
            kRow.SetTracks(1.0f, 1.0f, m_fTime, 0.01f, &iKind, pkFlags->GetState(), -1);
        }
        else
            kRow.SetState(8);
    }
    else if (ucOld & 4)
    {
        if (!((unsigned char)pkFlags->m_uiAll & 2))
        {
            const int iKind = 2;
            kRow.SetTracks(0.0f, 0.0f, m_fTime, 0.01f, &iKind, pkFlags->m_kFlags.m_uiState, -1);
        }
        else
            kRow.SetState(4);
    }
    else if ((ucOld & 2) && !(pkFlags->GetState() & 2))
    {
        kRow.SetState(8);
        const int iKind = 2;
        const float& fLength = kRow.m_fLength;
        kRow.SetTracks(1.0f, 0.0f, m_fTime, fLength, &iKind, pkFlags->m_kFlags.m_uiState, -1);
    }
    else if (!(ucOld & 2) && (pkFlags->GetState() & 2))
    {
        kRow.SetState(4);
        const int iKind = 2;
        const float& fLength = kRow.m_fLength;
        kRow.SetTracks(0.0f, 1.0f, m_fTime, fLength, &iKind, pkFlags->m_kFlags.m_uiState, -1);
    }
    if ((unsigned char)pkFlags->m_kFlags.m_bSelected)
    {
        ((Unit_00502690*)&kRow)->Tell(0, m_i13ad0);
        m_kSelected = kId;
    }
}
