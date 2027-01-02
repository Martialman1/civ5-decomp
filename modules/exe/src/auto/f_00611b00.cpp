// c5d-cflags: -/EHsc -/GL
// Builds the outlines of everything that touches a rectangle of the map, for one hex.
// src: GUESS (confidence: low)
struct Hex_0060edb0
{
    // src: GUESS (confidence: low)
    Hex_0060edb0(const Hex_0060edb0& o) : y(o.y), x(o.x) { z = o.z; }

    int x;  // src: GUESS (confidence: low)
    int y;  // src: GUESS (confidence: low)
    int z;  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
struct Part_00611b00
{
    // src: GUESS (confidence: low)
    ~Part_00611b00() {}
    int m_i00;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Node_00611b00
{
    Part_00611b00 m_kPart;  // src: GUESS (confidence: low)
    unsigned int m_uiNext;  // src: GUESS (confidence: low)
};
// FireWorks' vector, only what this needs: the loop that ends the elements disappears, but keeps the stores in order.
// src: GUESS (confidence: low)
template <class T, bool bPODType> class BaseVector
{
public:
    // src: SDK
    __forceinline static void Destroy(T* pElements, unsigned int uiCount)
    {
        for (unsigned int i = 0; i < uiCount; ++i)
            pElements[i].~T();
    }
    // src: SDK
    __forceinline void clear()
    {
        Destroy(m_pData, m_uiCurrSize);
        m_uiCurrSize = 0;
    }
    // src: SDK
    T* m_pData;
    // src: SDK
    unsigned int m_uiCurrSize;
    // src: SDK
    unsigned int m_uiCurrMaxSize;
};
// src: GUESS (confidence: low)
struct Pool_00611a50
{
    // src: GUESS (confidence: low)
    __forceinline void Clear()
    {
        m_uiFirstFree = 0x0fffffff;
        m_kNodes.clear();
        m_uiCount = 0;
    }
    unsigned int m_uiFirstFree;  // src: GUESS (confidence: low)
    unsigned int m_uiCount;  // src: GUESS (confidence: low)
    BaseVector<Node_00611b00, false> m_kNodes;  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
struct Rect_00611b00
{
    float m_fMinX;  // src: GUESS (confidence: low)
    float m_fMinY;  // src: GUESS (confidence: low)
    float m_fMaxX;  // src: GUESS (confidence: low)
    float m_fMaxY;  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
struct Edge_00611b00
{
    // src: GUESS (confidence: low)
    bool IsHidden() const { return m_bHidden; }

    char m_ac00[0x18];  // src: GUESS (confidence: low)
    Rect_00611b00 m_kBounds;  // src: GUESS (confidence: low)
    int m_i28;  // src: GUESS (confidence: low)
    unsigned int m_uiOther : 31;  // src: GUESS (confidence: low)
    unsigned int m_bHidden : 1;  // src: GUESS (confidence: low)
    char m_ac30[8];  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
struct Edges_00611b00
{
    char m_ac00[8];  // src: GUESS (confidence: low)
    Edge_00611b00* m_pkEdges;  // src: GUESS (confidence: low)
    unsigned int m_uiEdges;  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
struct Mesh_00611b00
{
    char m_ac00[0xbc];  // src: GUESS (confidence: low)
    Edges_00611b00 m_kEdges;  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Outlines_00611a50
{
public:
    // src: GUESS (confidence: low) [0x00611b00]
    void BuildForRect(const Rect_00611b00& kRect, Hex_0060edb0 kHex);

private:
    // src: GUESS (confidence: low) [0x006105a0]
    void AddEdge(unsigned int uiEdge);
    // src: GUESS (confidence: low) [0x00610dd0]
    void MakeLoops(Pool_00611a50* pkLoops, Hex_0060edb0 kHex);
    // src: GUESS (confidence: low) [0x00611560]
    void EmitLoops(Pool_00611a50* pkLoops, Hex_0060edb0 kHex);

    Pool_00611a50 m_kPoints;  // src: GUESS (confidence: low)
    Pool_00611a50 m_kLoops;  // src: GUESS (confidence: low)
    char m_ac28[0x14];  // src: GUESS (confidence: low)
    Mesh_00611b00* m_pkMesh;  // src: GUESS (confidence: low)
};

void Outlines_00611a50::BuildForRect(const Rect_00611b00& kRect, Hex_0060edb0 kHex)
{
    m_kLoops.Clear();
    m_kPoints.Clear();
    Edges_00611b00& kEdges = m_pkMesh->m_kEdges;
    const unsigned int uiEdges = kEdges.m_uiEdges;
    for (unsigned int i = 0; i < uiEdges; ++i)
    {
        Edge_00611b00& kEdge = kEdges.m_pkEdges[i];
        {
            if (kEdge.IsHidden())
                continue;
        }
        if (kRect.m_fMaxX >= kEdge.m_kBounds.m_fMinX && kEdge.m_kBounds.m_fMaxX >= kRect.m_fMinX
            && kEdge.m_kBounds.m_fMinY <= kRect.m_fMaxY && kEdge.m_kBounds.m_fMaxY >= kRect.m_fMinY)
            AddEdge(i);
    }
    MakeLoops(&m_kLoops, kHex);
    EmitLoops(&m_kLoops, kHex);
    m_kLoops.Clear();
    m_kPoints.Clear();
}
