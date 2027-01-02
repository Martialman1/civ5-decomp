// c5d-cflags: -/EHsc -/GL -/arch:SSE2 +/arch:SSE
// Draws the river along one piece of a coast: starts at the piece's own edge and follows the edges that come after it. Each
// edge is drawn once, and a map that wraps moves the points back to where the drawing began.

// src: GUESS (confidence: low)
struct Vec2_0052d980
{
    // src: GUESS (confidence: low)
    __forceinline Vec2_0052d980() {}
    // src: GUESS (confidence: low)
    __forceinline Vec2_0052d980(float fX, float fY) : x(fX), y(fY) {}
    float x;  // src: GUESS (confidence: low)
    float y;  // src: GUESS (confidence: low)
};
// A hex in cube coordinates (x + y + z == 0).
// src: GUESS (confidence: low)
struct HexVector_004c0190
{
    // src: GUESS (confidence: low)
    __forceinline HexVector_004c0190() : x(0), y(0), z(0) {}
    // src: GUESS (confidence: low)
    __forceinline HexVector_004c0190(int iX, int iY) : x(iX), y(iY), z(-(iX + iY)) {}
    // src: GUESS (confidence: low)
    __forceinline HexVector_004c0190(int iX, int iY, int iZ) : x(iX), y(iY), z(iZ) {}
    // src: GUESS (confidence: low)
    HexVector_004c0190(const HexVector_004c0190& o) : x(o.x), y(o.y), z(o.z) {}
    int x;  // src: GUESS (confidence: low)
    int y;  // src: GUESS (confidence: low)
    int z;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct HexMatrix_0052d980
{
    // src: GUESS (confidence: low)
    __forceinline HexVector_004c0190 Transform(const HexVector_004c0190& v) const
    {
        HexVector_004c0190 k;
        for (int i = 0; i < 3; ++i)
            (&k.x)[i] = v.x * m[0][i] + v.y * m[1][i] + v.z * m[2][i] + m[3][i];
        return k;
    }
    int m[4][4];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Coord_004b68e0
{
    // src: GUESS (confidence: low)
    __forceinline Coord_004b68e0() {}
    // src: GUESS (confidence: low)
    __forceinline Coord_004b68e0(int x, int y) : m_x(x), m_y(y) {}
    int m_x;  // src: GUESS (confidence: low)
    int m_y;  // src: GUESS (confidence: low)
};
// An edge of a cell in the line of edges, and which one comes after it.
// src: GUESS (confidence: low)
struct Part_0052d980
{
    // src: GUESS (confidence: low)
    __forceinline Part_0052d980() {}
    // src: GUESS (confidence: low)
    __forceinline Part_0052d980(const Part_0052d980& k) : m_bUsed(k.m_bUsed), m_ucNext(k.m_ucNext),
        m_kNext(k.m_kNext) {}
    bool m_bUsed;            // src: GUESS (confidence: low)
    unsigned char m_ucNext;  // src: GUESS (confidence: low)
    Coord_004b68e0 m_kNext;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Cell_00526770
{
    Part_0052d980 m_akParts[11];      // src: GUESS (confidence: low)
    char m_c84;                       // src: GUESS (confidence: low)
    unsigned char m_aucDirection[3];  // +0x85, src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct MapGrid_004b68e0
{
    // src: GUESS (confidence: low) [0x004c03f0]
    HexVector_004c0190 ToHex(int x, int y) const;
    HexMatrix_0052d980 m_kToGrid;    // src: GUESS (confidence: low)
    HexMatrix_0052d980 m_kFromGrid;  // +0x40, src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class CellGrid_00526770 : public MapGrid_004b68e0
{
public:
    // src: GUESS (confidence: low) [0x00526770]
    Cell_00526770& At(Coord_004b68e0 kPos);
    // src: GUESS (confidence: low)
    __forceinline HexVector_004c0190 GetHex(Coord_004b68e0 kPos) const
    {
        kPos.m_x -= kPos.m_y >> 1;
        HexVector_004c0190 kCell(kPos.m_x, kPos.m_y);
        HexVector_004c0190 kHex = m_kFromGrid.Transform(kCell);
        return HexVector_004c0190(kHex.x, kHex.y);
    }
};
// src: GUESS (confidence: low)
struct Edge_006348e0
{
    // src: GUESS (confidence: low)
    __forceinline Edge_006348e0() {}
    HexVector_004c0190 m_kHex;  // src: GUESS (confidence: low)
    int m_iDirection;           // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Rivers_006356c0
{
public:
    // src: GUESS (confidence: low) [0x006356c0]
    void DrawEdge(const Edge_006348e0* pkEdge, int iFirst, int iSecond);
};
// src: GUESS (confidence: low)
class Table_005dc3b0;
extern Table_005dc3b0 g_kObject_00a34b88;  // src: GUESS (confidence: low) [0x00a34b88]
// src: GUESS (confidence: low) [0x004d0cf0]
void WrapHex_004d0cf0(HexVector_004c0190* pkHex);
// src: GUESS (confidence: low)
struct Context_0052e5a0;
// src: GUESS (confidence: low)
struct Segment_0052d980
{
    Vec2_0052d980 m_kStart;  // src: GUESS (confidence: low)
    Vec2_0052d980 m_k08;     // src: GUESS (confidence: low)
    Vec2_0052d980 m_kEnd;    // src: GUESS (confidence: low)
    Vec2_0052d980 m_k18;     // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Item_0052e5a0
{
    Segment_0052d980* m_pkSegments;  // src: GUESS (confidence: low)
    int m_ai04[2];                   // src: GUESS (confidence: low)
    Part_0052d980 m_kFirst;          // +0x0c, src: GUESS (confidence: low)
    int m_ai18[3];                   // src: GUESS (confidence: low)
    int m_i24;                       // src: GUESS (confidence: low)
    int m_i28;                       // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Owner_0052e5a0
{
private:
    // src: GUESS (confidence: low) [0x0052d980]
    void UpdateItem(Item_0052e5a0* pkItem, Context_0052e5a0* pkContext);
    // How many times a place goes around the map.
    // src: GUESS (confidence: low)
    __forceinline int GetTurns(int iX) const
    {
        int iTurns = 0;
        while (iX < 0)
        {
            iX += m_iWidth;
            --iTurns;
        }
        if (iX >= m_iWidth)
            iTurns = iX / m_iWidth;
        return iTurns;
    }

    int m_i00;         // src: GUESS (confidence: low)
    int m_iWidth;      // src: GUESS (confidence: low)
    int m_i08;         // src: GUESS (confidence: low)
    float m_fWidth;    // src: GUESS (confidence: low)
};

void Owner_0052e5a0::UpdateItem(Item_0052e5a0* pkItem, Context_0052e5a0* pkContext)
{
    if (pkItem->m_i24)
        return;
    CellGrid_00526770* const pkGrid = (CellGrid_00526770*)pkContext;
    const Part_0052d980 kFirst = pkItem->m_kFirst;
    Vec2_0052d980 kShift(0.0f, 0.0f);
    Cell_00526770& kFirstCell = pkGrid->At(Coord_004b68e0(kFirst.m_kNext.m_x, kFirst.m_kNext.m_y));
    Part_0052d980* pkPart = &kFirstCell.m_akParts[pkItem->m_kFirst.m_ucNext];
    Edge_006348e0 kEdge;
    kEdge.m_iDirection = kFirstCell.m_aucDirection[pkItem->m_kFirst.m_ucNext];
    Vec2_0052d980 akPoints[2];
    const Segment_0052d980& kStart = pkItem->m_pkSegments[0];
    akPoints[1] = Vec2_0052d980(kStart.m_kStart.x, kStart.m_kStart.y - kShift.y);
    akPoints[0] = Vec2_0052d980(kStart.m_kEnd.x, kStart.m_kEnd.y - kShift.y);
    kEdge.m_kHex = pkGrid->ToHex(kFirst.m_kNext.m_x, kFirst.m_kNext.m_y);
    ((Rivers_006356c0*)&g_kObject_00a34b88)->DrawEdge(&kEdge, (int)akPoints, 2);
    for (int i = 1; pkPart->m_ucNext != -1; ++i)
    {
        if (pkPart->m_bUsed)
            break;
        const Coord_004b68e0 kPlace(pkPart->m_kNext.m_x, pkPart->m_kNext.m_y);
        Cell_00526770& kCell = pkGrid->At(kPlace);
        kShift.x += GetTurns(kPlace.m_x) * m_fWidth;
        const unsigned char ucNext = pkPart->m_ucNext;
        kEdge.m_iDirection = kCell.m_aucDirection[ucNext];
        akPoints[1] = Vec2_0052d980(pkItem->m_pkSegments[i].m_kStart.x - kShift.x,
            pkItem->m_pkSegments[i].m_kStart.y - kShift.y);
        akPoints[0] = Vec2_0052d980(pkItem->m_pkSegments[i].m_kEnd.x - kShift.x,
            pkItem->m_pkSegments[i].m_kEnd.y - kShift.y);
        kEdge.m_kHex = pkGrid->GetHex(kPlace);
        WrapHex_004d0cf0(&kEdge.m_kHex);
        ((Rivers_006356c0*)&g_kObject_00a34b88)->DrawEdge(&kEdge, (int)akPoints, 2);
        pkPart->m_bUsed = true;
        pkPart = &kCell.m_akParts[ucNext];
    }
}
