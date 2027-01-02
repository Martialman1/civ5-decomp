// c5d-cflags: -/EHsc
// Start-up code of a static object: a placement grid and its table.
// src: LIB
extern "C" int __cdecl atexit(void(__cdecl* pfnFunction)());
// src: GUESS (confidence: low) [0x009377f0]
void __cdecl Destroy_009377f0();
// src: GUESS (confidence: low)
struct HexPlacement_006642d0;
// src: GUESS (confidence: low)
struct Size_004c18a0
{
    // src: GUESS (confidence: low)
    __forceinline Size_004c18a0(int iWidth, int iHeight) : m_iWidth(iWidth), m_iHeight(iHeight) {}
    int m_iWidth;   // src: GUESS (confidence: low)
    int m_iHeight;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x02c573a8]
extern const HexPlacement_006642d0 g_kStartPlacement_02c573a8;
// src: GUESS (confidence: low)
class Placed_004c18a0
{
public:
    // src: GUESS (confidence: low) [0x004c18a0]
    Placed_004c18a0(Size_004c18a0 kSize, const HexPlacement_006642d0& kPlacement);
    char m_acData[0x9c];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct StaticGrid_0092a670
{
    // src: GUESS (confidence: low)
    __forceinline StaticGrid_0092a670() : m_kGrid(Size_004c18a0(200, 200), g_kStartPlacement_02c573a8)
    {
        for (int i = 0; i < 0x75300; i++)
            m_asTable[i] = -1;
        atexit(Destroy_009377f0);
    }
    Placed_004c18a0 m_kGrid;     // src: GUESS (confidence: low)
    short m_asTable[0x75300];    // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
StaticGrid_0092a670 g_kGrid_00a34b9c;
