// c5d-cflags: -/EHsc -/GL
// Takes a message with a new brush and detail setting for the map, and paints the cells again that were painted.

// src: GUESS (confidence: low)
struct HexVector_004c0190
{
    // src: GUESS (confidence: low)
    HexVector_004c0190() {}
    // src: GUESS (confidence: low)
    HexVector_004c0190(int iX, int iY, int iZ) : x(iX), y(iY), z(iZ) {}

    int x;  // src: GUESS (confidence: low)
    int y;  // src: GUESS (confidence: low)
    int z;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Coord_004b68e0
{
    // src: GUESS (confidence: low)
    Coord_004b68e0(int iX, int iY) : m_x(iX), m_y(iY) {}

    int m_x;  // src: GUESS (confidence: low)
    int m_y;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct HexMatrix_0060c900
{
    // src: GUESS (confidence: low)
    HexVector_004c0190 Transform(const HexVector_004c0190& v) const
    {
        HexVector_004c0190 k;
        k.x = m[0][0] * v.x + m[1][0] * v.y + m[2][0] * v.z + m[3][0];
        k.y = m[0][1] * v.x + m[1][1] * v.y + m[2][1] * v.z + m[3][1];
        k.z = -(k.x + k.y);
        return k;
    }

    int m[4][4];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Cell_0060c900
{
    int m_ai00[12];               // src: GUESS (confidence: low)
    unsigned int m_uKind : 3;     // +0x30, src: GUESS (confidence: low)
    unsigned int m_bPainted : 1;  // src: GUESS (confidence: low)
    unsigned int m_uRest : 28;    // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class CellGrid_0060c900
{
public:
    // src: GUESS (confidence: low)
    bool IsInside(int x, int y) const
    {
        return (m_bWrapX || (x >= 0 && x < m_iWidth)) && y >= 0 && y < m_iHeight;
    }
    // src: GUESS (confidence: low)
    Coord_004b68e0 Wrap(Coord_004b68e0 k) const
    {
        if (m_bWrapX)
        {
            while (k.m_x < 0)
                k.m_x += m_iWidth;
            k.m_x %= m_iWidth;
        }
        return k;
    }
    // The cell at a position; the spare cell for a position outside.
    // src: GUESS (confidence: low)
    __forceinline Cell_0060c900& At(Coord_004b68e0 kPos)
    {
        if (IsInside(kPos.m_x, kPos.m_y))
        {
            kPos = Wrap(kPos);
            return m_akCells[kPos.m_y * 200 + kPos.m_x];
        }
        return m_kOutside;
    }
    // src: GUESS (confidence: low)
    __forceinline HexVector_004c0190 ToHex(const Coord_004b68e0& kPos) const
    {
        Coord_004b68e0 k = kPos;
        k.m_x -= k.m_y >> 1;
        return m_kToWorld.Transform(HexVector_004c0190(k.m_x, k.m_y, -(k.m_x + k.m_y)));
    }

    HexMatrix_0060c900 m_kToCell;         // +0x000, src: GUESS (confidence: low)
    HexMatrix_0060c900 m_kToWorld;        // +0x040, src: GUESS (confidence: low)
    int m_ai80[5];                        // src: GUESS (confidence: low)
    int m_iWidth;                         // +0x094, src: GUESS (confidence: low)
    int m_iHeight;                        // +0x098, src: GUESS (confidence: low)
    bool m_bWrapX;                        // +0x09c, src: GUESS (confidence: low)
    Cell_0060c900 m_akCells[200 * 200];   // +0x0a0, src: GUESS (confidence: low)
    Cell_0060c900 m_kOutside;             // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Message_0060c900
{
    int m_i00;                // src: GUESS (confidence: low)
    int m_iBrush;             // +0x04, src: GUESS (confidence: low)
    unsigned char m_ucDetail;  // +0x08, src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Map_004c0b50
{
public:
    // src: GUESS (confidence: low) [0x0060c900]
    void OnMessage_0060c900(Message_0060c900* pkMessage);
    // src: GUESS (confidence: low) [0x0060c230]
    void Paint_0060c230(const HexVector_004c0190& kHex);

private:
    int m_ai000000[3];                      // src: GUESS (confidence: low)
    int m_iBrush;                           // +0x00000c, src: GUESS (confidence: low)
    char m_ac000010[0x160 - 0x10];          // src: GUESS (confidence: low)
    int m_iWidth;                           // +0x000160, src: GUESS (confidence: low)
    int m_iHeight;                          // +0x000164, src: GUESS (confidence: low)
    CellGrid_0060c900 m_kCells;             // +0x000168, src: GUESS (confidence: low)
    char m_ac1fbf3c[0x1fbfec - 0x1fbf3c];   // src: GUESS (confidence: low)
    unsigned char m_ucDetail;               // +0x1fbfec, src: GUESS (confidence: low)
};

void Map_004c0b50::OnMessage_0060c900(Message_0060c900* pkMessage)
{
    if (pkMessage->m_iBrush == m_iBrush && m_ucDetail == pkMessage->m_ucDetail)
        return;
    if (pkMessage->m_ucDetail >= 2)
        pkMessage->m_ucDetail = 0;
    m_iBrush = pkMessage->m_iBrush;
    m_ucDetail = pkMessage->m_ucDetail;
    Coord_004b68e0 kPlace(0, 0);
    for (; kPlace.m_y < m_iHeight; ++kPlace.m_y)
        for (kPlace.m_x = 0; kPlace.m_x < m_iWidth; ++kPlace.m_x)
            if (m_kCells.At(kPlace).m_bPainted)
                Paint_0060c230(m_kCells.ToHex(kPlace));
}
