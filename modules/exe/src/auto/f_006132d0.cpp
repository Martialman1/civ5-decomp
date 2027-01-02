// c5d-cflags: -/EHsc -/GL
// Takes the planned edges that only stood in for the last plan out of the mesh again.
// src: GUESS (confidence: low)
struct MeshEdge_0060f020
{
    char m_ac00[0x10];            // src: GUESS (confidence: low)
    int m_iKind;                  // +0x10, src: GUESS (confidence: low)
    unsigned short m_usEnd;       // +0x14, src: GUESS (confidence: low)
    unsigned short m_usStart;     // +0x16, src: GUESS (confidence: low)
    char m_ac18[0x10];            // src: GUESS (confidence: low)
    unsigned int m_uiNext;        // +0x28, src: GUESS (confidence: low)
    unsigned int m_uiPrev : 31;   // src: GUESS (confidence: low)
    unsigned int m_bDeleted : 1;  // src: GUESS (confidence: low)
    int m_i30;                    // src: GUESS (confidence: low)
    unsigned short m_usCell;      // +0x34, src: GUESS (confidence: low)
    char m_cTemporary;            // +0x36, src: GUESS (confidence: low)
    char m_cHolders;              // +0x37, src: GUESS (confidence: low)
    // src: GUESS (confidence: low)
    __forceinline bool IsDeleted() const { return m_bDeleted != 0; }
};
// src: GUESS (confidence: low)
struct EdgePool_006132d0
{
    // src: GUESS (confidence: low)
    enum { NONE = 0xfffffff };
    // src: GUESS (confidence: low)
    __forceinline MeshEdge_0060f020& operator[](unsigned int ui) { return m_pkEdges[ui]; }
    // src: GUESS (confidence: low)
    __forceinline bool IsFree(unsigned int ui) { return m_pkEdges[ui].IsDeleted(); }
    // src: GUESS (confidence: low)
    __forceinline bool IsValid(unsigned int ui) { return ui != NONE && ui < m_uiMax && !IsFree(ui); }

    unsigned int m_uiFirstEmpty;   // src: GUESS (confidence: low)
    unsigned int m_uiSize;         // src: GUESS (confidence: low)
    MeshEdge_0060f020* m_pkEdges;  // src: GUESS (confidence: low)
    unsigned int m_uiMax;          // src: GUESS (confidence: low)
};
// The edges that meet at a corner.
// src: GUESS (confidence: low)
struct Corner_006132d0
{
    unsigned int m_auiEntries[4];  // src: GUESS (confidence: low)
    unsigned int m_uiCount : 31;   // +0x10, src: GUESS (confidence: low)
    unsigned int m_bFlag : 1;      // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class MeshEdgeTable_0060f020
{
public:
    // src: GUESS (confidence: low) [0x0051e7f0]
    void RemoveEdge(unsigned int uiEdge);

    char m_ac00[0x9c];          // src: GUESS (confidence: low)
    Corner_006132d0* m_pkCorners;   // +0x9c, src: GUESS (confidence: low)
    char m_acA0[0x1c];          // src: GUESS (confidence: low)
    EdgePool_006132d0 m_kEdges;     // +0xbc, src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Panel_00614630
{
private:
    // src: GUESS (confidence: low) [0x006132d0]
    void Prepare();

    int m_i00;                          // src: GUESS (confidence: low)
    MeshEdgeTable_0060f020 m_kMesh;     // +0x04, src: GUESS (confidence: low)
    char m_acD0[0xc4];                  // src: GUESS (confidence: low)
    unsigned int* m_puiPlanned;         // +0x194, src: GUESS (confidence: low)
    unsigned int m_uiPlanned;           // src: GUESS (confidence: low)
};
void Panel_00614630::Prepare()
{
    for (unsigned int i = 0; i < m_uiPlanned; ++i)
    {
        const unsigned int uiEdge = m_puiPlanned[i];
        if (m_kMesh.m_kEdges.IsValid(uiEdge))
        {
            MeshEdge_0060f020& kEdge = m_kMesh.m_kEdges[m_puiPlanned[i]];
            if (!kEdge.IsDeleted() && kEdge.m_cTemporary && !kEdge.m_cHolders)
            {
                m_kMesh.RemoveEdge(uiEdge);
                m_puiPlanned[i] = EdgePool_006132d0::NONE;
            }
        }
    }
}
