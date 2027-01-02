// c5d-cflags: -/EHsc -/GL -/arch:SSE2 +/arch:SSE
// Updates the world's entries: takes the first hex that waits off the queue and renews the parts of its entry that the
// flags ask for.

// src: GUESS (confidence: low)
struct HexVector_004c0190
{
    // src: GUESS (confidence: low)
    __forceinline HexVector_004c0190() {}
    // src: GUESS (confidence: low)
    __forceinline HexVector_004c0190(int iX, int iY) : x(iX), y(iY), z(-(iX + iY)) {}
    // src: GUESS (confidence: low)
    __forceinline HexVector_004c0190(const HexVector_004c0190& o) : x(o.x), y(o.y), z(o.z) {}
    int x;  // src: GUESS (confidence: low)
    int y;  // src: GUESS (confidence: low)
    int z;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Coord_00601540
{
    // src: GUESS (confidence: low)
    __forceinline Coord_00601540() {}
    // src: GUESS (confidence: low)
    __forceinline Coord_00601540(int iX, int iY) : x(iX), y(iY) {}
    int x;  // src: GUESS (confidence: low)
    int y;  // src: GUESS (confidence: low)
};
// A hex whose entry has to be renewed, and the parts.
// src: GUESS (confidence: low)
struct Waiting_00601540
{
    HexVector_004c0190 m_kHex;  // src: GUESS (confidence: low)
    unsigned char m_ucParts;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Queue_00601540
{
public:
    // src: GUESS (confidence: low)
    __forceinline unsigned int size() const { return m_uiSize; }
    // src: GUESS (confidence: low)
    __forceinline const Waiting_00601540& operator[](unsigned int ui) const { return m_pkData[ui]; }
    // src: GUESS (confidence: low)
    __forceinline void RemoveAt(unsigned int uiAt)
    {
        for (unsigned int ui = uiAt + 1; ui < m_uiSize; ++ui)
            m_pkData[ui - 1] = m_pkData[ui];
        --m_uiSize;
    }
    Waiting_00601540* m_pkData;  // src: GUESS (confidence: low)
    unsigned int m_uiSize;  // src: GUESS (confidence: low)
    unsigned int m_uiMax;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Index_005fd7c0
{
    // src: GUESS (confidence: low)
    __forceinline bool IsValid() const { return m_us != 0x7fff; }
    unsigned short m_us;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct HexGrid_00601540
{
public:
    // src: GUESS (confidence: low)
    __forceinline HexVector_004c0190 Transform(HexVector_004c0190 v) const
    {
        int ai[3];
        for (int i = 0; i < 3; ++i)
            ai[i] = v.x * m[0][i] + v.y * m[1][i] + v.z * m[2][i] + m[3][i];
        return HexVector_004c0190(ai[0], ai[1]);
    }
    // src: GUESS (confidence: low)
    __forceinline Coord_00601540 CellAt(HexVector_004c0190 v) const
    {
        HexVector_004c0190 k = Transform(v);
        return Coord_00601540(k.x + (k.y >> 1), k.y);
    }
    // src: GUESS (confidence: low)
    __forceinline Coord_00601540 Wrap(Coord_00601540 k) const
    {
        if (m_bWrap)
        {
            while (k.x < 0)
                k.x += m_iWidth;
            k.x %= m_iWidth;
        }
        return k;
    }
    int m[4][4];  // src: GUESS (confidence: low)
    int m_ai40[21];  // src: GUESS (confidence: low)
    int m_iWidth;  // src: GUESS (confidence: low)
    int m_iHeight;  // src: GUESS (confidence: low)
    bool m_bWrap;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class IndexGrid_00601540 : public HexGrid_00601540
{
public:
    // src: GUESS (confidence: low)
    __forceinline Index_005fd7c0& At(Coord_00601540 k)
    {
        k = Wrap(k);
        return m_akIndices[k.y * 255 + k.x];
    }
    // src: GUESS (confidence: low)
    __forceinline Index_005fd7c0& AtHex(const HexVector_004c0190& kHex) { return At(CellAt(kHex)); }
    Index_005fd7c0 m_akIndices[255 * 255];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Params_004dc450
{
    int x;  // src: GUESS (confidence: low)
    int y;  // src: GUESS (confidence: low)
    int z;  // src: GUESS (confidence: low)
    bool m_bFlag;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Host_004dc450
{
public:
    // src: GUESS (confidence: low) [0x004dc450]
    void SetParams(const unsigned int& uiNode, const Params_004dc450& kParams);
};
// src: GUESS (confidence: low)
class Owner_004dee60
{
public:
    // src: GUESS (confidence: low) [0x004deec0]
    void Rebuild(const unsigned int& uiNode, int iUnused);
};
// src: GUESS (confidence: low) [0x00b562f8]
extern Owner_004dee60 g_kOwner_00b562f8;
// src: GUESS (confidence: low)
class CmdList_0062c580
{
public:
    // src: GUESS (confidence: low) [0x004c73f0]
    void Clear();
    int m_ai00[4];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Unk_005fa450
{
public:
    // src: GUESS (confidence: low) [0x005fa450]
    void ClearGrid_005fa450();
};
// src: GUESS (confidence: low)
class Grids_005fc010
{
public:
    // src: GUESS (confidence: low) [0x005fd500]
    void PlaceGridModels(int iEntry);
    // src: GUESS (confidence: low) [0x005fd300]
    void PlaceModels(int iEntry);
    // src: GUESS (confidence: low) [0x005fe7a0]
    void CutTreesOf(int iEntry);
};
// src: GUESS (confidence: low)
class World_005fe770
{
public:
    // src: GUESS (confidence: low) [0x005fe810]
    void UpdateMarkers(int iEntry);
};
// src: GUESS (confidence: low)
class Effects_0060a130
{
public:
    // src: GUESS (confidence: low) [0x0060a130]
    void Update_0060a130(float fTime);
};
// src: GUESS (confidence: low)
struct Entry_00601540
{
    char m_ac000[0x1c];  // src: GUESS (confidence: low)
    int m_iY;  // src: GUESS (confidence: low)
    int m_iX;  // src: GUESS (confidence: low)
    int m_iZ;  // src: GUESS (confidence: low)
    int m_i28;  // src: GUESS (confidence: low)
    short m_sX;  // src: GUESS (confidence: low)
    short m_sY;  // src: GUESS (confidence: low)
    bool m_b30;  // src: GUESS (confidence: low)
    char m_ac031[0x6f0 - 0x31];  // src: GUESS (confidence: low)
    unsigned int m_uiModel;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
__forceinline bool TakeFirst_00601540(Queue_00601540& kQueue, Waiting_00601540& kTo)
{
    if (kQueue.size() == 0)
        return false;
    kTo.m_kHex = kQueue[0].m_kHex;
    kTo.m_ucParts = kQueue[0].m_ucParts;
    kQueue.RemoveAt(0);
    return true;
}
// src: GUESS (confidence: low)
class World_00604400
{
public:
    // src: GUESS (confidence: low) [0x00601540]
    void Update_00601540(float fTime);
    // src: GUESS (confidence: low) [0x00601210]
    void MakeBorders_00601210(int iEntry);
    // src: GUESS (confidence: low) [0x00600970]
    void DrawGrid_00600970(int iEntry);
    // src: GUESS (confidence: low) [0x005fea30]
    void PlaceTrees_005fea30(int iEntry);

private:
    char m_ac00000[0x23c];  // src: GUESS (confidence: low)
    Entry_00601540* m_pkEntries;  // src: GUESS (confidence: low), +0x0023c
    char m_ac00240[0x454 - 0x240];  // src: GUESS (confidence: low)
    Effects_0060a130 m_kEffects;  // src: GUESS (confidence: low), +0x00454
    char m_ac00455[0x7f6a0 - 0x455];  // src: GUESS (confidence: low)
    Unk_005fa450 m_kGrid;  // src: GUESS (confidence: low), +0x7f6a0
    char m_ac7f6a1[0x83f38 - 0x7f6a1];  // src: GUESS (confidence: low)
    IndexGrid_00601540 m_kIndices;  // src: GUESS (confidence: low), +0x83f38
    // src: GUESS (confidence: low)
    char m_acPad[0x1624b4 - 0x83f38 - sizeof(IndexGrid_00601540)];
    CmdList_0062c580 m_kCommands;  // src: GUESS (confidence: low), +0x1624b4
    unsigned char m_ucFlags;       // src: GUESS (confidence: low), +0x1624c4
    Queue_00601540 m_kWaiting;     // src: GUESS (confidence: low), +0x1624c8
};

void World_00604400::Update_00601540(float fTime)
{
    m_kEffects.Update_0060a130(fTime);
    m_kCommands.Clear();
    Waiting_00601540 kFirst;
    if (!TakeFirst_00601540(m_kWaiting, kFirst))
        return;
    const Index_005fd7c0& kIndex = m_kIndices.At(m_kIndices.CellAt(kFirst.m_kHex));
    if (!kIndex.IsValid())
        return;
    const unsigned char ucParts = kFirst.m_ucParts;
    Entry_00601540& kEntry = m_pkEntries[kIndex.m_us];
    if (ucParts & 0xd)
        m_kGrid.ClearGrid_005fa450();
    if ((ucParts & 0x3d) || (ucParts & 5))
    {
        bool bUnused;
        g_kOwner_00b562f8.Rebuild(kEntry.m_uiModel, (int)&bUnused);
        Params_004dc450 kParams;
        kParams.z = kEntry.m_iZ;
        kParams.y = kEntry.m_iY;
        kParams.x = kEntry.m_iX;
        kParams.m_bFlag = kEntry.m_b30;
        ((Host_004dc450&)g_kOwner_00b562f8).SetParams(kEntry.m_uiModel, kParams);
    }
    if (ucParts & 0x7d)
        ((Grids_005fc010*)this)->PlaceGridModels(kIndex.m_us);
    if (ucParts & 0x3d)
        MakeBorders_00601210(kIndex.m_us);
    if (ucParts & 0x1d)
        ((Grids_005fc010*)this)->PlaceModels(kIndex.m_us);
    if (ucParts & 0xd)
        DrawGrid_00600970(kIndex.m_us);
    if (ucParts & 5)
        PlaceTrees_005fea30(kIndex.m_us);
    if (ucParts * 2)
        ((World_005fe770*)this)->UpdateMarkers(kIndex.m_us);
    if (ucParts)
        ((Grids_005fc010*)this)->CutTreesOf(kIndex.m_us);
}
