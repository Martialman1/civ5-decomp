// c5d-cflags: -/EHsc -/GL
// Takes a node out of the list of its cell and gives it back to the pool.
// src: GUESS (confidence: low)
struct Vector2_004ee350
{
    // src: GUESS (confidence: low)
    __forceinline Vector2_004ee350(const Vector2_004ee350& k) 
    {
        const float* pf = &k.m_fX;
        m_fX = pf[0];
        m_fY = pf[1];
    }
    float m_fX;  // src: GUESS (confidence: low)
    float m_fY;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Grid_004ee350
{
public:
    // src: GUESS (confidence: low) [0x004ee350]
    int GetCellAt(Vector2_004ee350 kAt) const;
};
// src: GUESS (confidence: low)
class SlotPool_004ee190
{
public:
    // src: GUESS (confidence: low) [0x004ee190]
    bool Release(unsigned int uiSlot);
};
// src: GUESS (confidence: low)
struct Node_004ee820
{


    // src: GUESS (confidence: low)
    unsigned int m_bFree : 1;   // src: GUESS (confidence: low)
    unsigned int m_uiNext : 31;  // src: GUESS (confidence: low)
    int m_uiPrevious;  // src: GUESS (confidence: low)
    Vector2_004ee350 m_kAt;     // src: GUESS (confidence: low)
    int m_ai10[17];             // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Pool_004ee820
{
    // src: GUESS (confidence: low)
    __forceinline Node_004ee820& operator[](unsigned int uiNode) { return m_pkNodes[uiNode]; }
    int m_ai00[2];              // src: GUESS (confidence: low)
    Node_004ee820* m_pkNodes;   // src: GUESS (confidence: low)
    unsigned int m_uiCount;     // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Grid_004ee820
{
private:
    // src: GUESS (confidence: low) [0x004ee790]
    void Remove(unsigned int uiNode);
    int m_ai00[6];              // src: GUESS (confidence: low)
    unsigned int* m_puiCells;   // src: GUESS (confidence: low)
    unsigned int m_uiWidth;     // src: GUESS (confidence: low)
    unsigned int m_uiHeight;    // src: GUESS (confidence: low)
    Pool_004ee820* m_pkPool;    // src: GUESS (confidence: low)
};

void Grid_004ee820::Remove(unsigned int uiNode)
{
    Node_004ee820& kNode = (*m_pkPool)[uiNode];
    const unsigned int uiPrevious = kNode.m_uiPrevious;
    const unsigned int uiNext = kNode.m_uiNext;
    if (uiNext != 0xfffffff)
        (*m_pkPool)[uiNext].m_uiPrevious = uiPrevious;
    if (uiPrevious != 0xfffffff)
    {
        Node_004ee820& kPrevious = (*m_pkPool)[uiPrevious];
        kPrevious.m_uiNext = uiNext;
    }
    else
        m_puiCells[((Grid_004ee350*)this)->GetCellAt(kNode.m_kAt)] = uiNext;
    {
        Node_004ee820& kFree = (*m_pkPool)[uiNode];
        kFree.m_bFree = 1;
    }
    ((SlotPool_004ee190*)m_pkPool)->Release(uiNode);
}
