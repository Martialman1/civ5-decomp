// c5d-cflags: -/EHsc -/GL -/arch:SSE2 +/arch:SSE
// A change of what is shown on the map: clears every mark of the fluid's grid, turns it off, or marks one place.

// src: GUESS (confidence: low)
struct Place_005ab6d0
{
    int m_iX;  // src: GUESS (confidence: low)
    int m_iY;  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
struct Change_005ab6d0
{
    int m_iKind;  // src: GUESS (confidence: low)
    Place_005ab6d0 m_kAt;  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Grid_005ab6d0
{
public:
    // src: GUESS (confidence: low)
    __forceinline bool Contains(const Place_005ab6d0& kAt) const
    {
        return kAt.m_iX >= 0 && kAt.m_iX < m_iColumns && kAt.m_iY >= 0 && kAt.m_iY < m_iRows;
    }
    // src: GUESS (confidence: low)
    __forceinline void Set(Place_005ab6d0 kAt, int iValue) { m_piMarks[m_iRows * kAt.m_iX + kAt.m_iY] = iValue; }

    int m_iColumns;  // src: GUESS (confidence: low)
    int m_iRows;  // src: GUESS (confidence: low)
    int* m_piMarks;  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Fluid_005ab6d0
{
public:
    // src: GUESS (confidence: low) [0x005ab6d0]
    void OnChange_005ab6d0(const Change_005ab6d0* pkChange);

    char m_ac0000[0x1304];  // src: GUESS (confidence: low)
    int m_iOn;  // src: GUESS (confidence: low)
    char m_ac1308[0xdc];  // src: GUESS (confidence: low)
    int m_iWidth;  // src: GUESS (confidence: low)
    int m_iHeight;  // src: GUESS (confidence: low)
    char m_ac13ec[0xa0];  // src: GUESS (confidence: low)
    Grid_005ab6d0 m_kGrid;  // src: GUESS (confidence: low)
};

void Fluid_005ab6d0::OnChange_005ab6d0(const Change_005ab6d0* pkChange)
{
    const int iKind = pkChange->m_iKind;
    if (iKind == 0)
    {
        const int iWidth = m_iWidth;
        const int iHeight = m_iHeight;
        for (int iX = 0; iX < iWidth; ++iX)
            for (int iY = 0; iY < iHeight; ++iY)
                m_kGrid.m_piMarks[m_kGrid.m_iRows * iX + iY] = 0;
        m_iOn = 1;
    }
    else if (iKind == 2)
    {
        m_iOn = 0;
    }
    else if (m_kGrid.Contains(pkChange->m_kAt))
    {
        m_kGrid.Set(pkChange->m_kAt, 1);
    }
}
