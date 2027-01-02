// c5d-cflags: -/EHsc -/arch:SSE2 +/arch:SSE +/GS-
// Gives every line of a river its end: where the river runs on into another edge the points of that edge, else four
// more points that go straight on.
#include <new>

// src: GUESS (confidence: low)
struct Hex_0062e060
{
    __forceinline Hex_0062e060() : x(0), y(0), z(0) {}  // src: GUESS (confidence: low)
    __forceinline Hex_0062e060(const Hex_0062e060& k) : x(k.x), y(k.y), z(k.z) {}  // src: GUESS (confidence: low)

    int x, y, z;  // src: GUESS (confidence: low)
};
// An edge of a hex.
// src: GUESS (confidence: low)
struct Edge_0062e060
{
    __forceinline Edge_0062e060() {}  // src: GUESS (confidence: low)

    Hex_0062e060 m_kHex;  // src: GUESS (confidence: low)
    int m_iSide;          // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Map_0062e060
{
public:
    int m_i00;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Walker_0062e060
{
public:
    // src: GUESS (confidence: low)
    __forceinline Walker_0062e060(Map_0062e060* pkMap) : m_pkMap(pkMap) {}

    Map_0062e060* m_pkMap;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x0062d8f0]
bool GetNextEdge_0062d8f0(Edge_0062e060 kEdge, Edge_0062e060* pkResult, Walker_0062e060* pkWalker);

// src: GUESS (confidence: medium) [0x0045e080]
void FireFreeAligned(void* pBlock);
// src: GUESS (confidence: low)
struct Vec2_0062e060
{
    __forceinline Vec2_0062e060() {}  // src: GUESS (confidence: low)
    // src: GUESS (confidence: low)
    __forceinline Vec2_0062e060(float fX, float fY)
    {
        x = fX;
        y = fY;
    }
    // src: GUESS (confidence: low)
    __forceinline Vec2_0062e060 operator-(const Vec2_0062e060& k) const { return Vec2_0062e060(x - k.x, y - k.y); }
    // src: GUESS (confidence: low)
    __forceinline Vec2_0062e060& operator*=(float f)
    {
        x *= f;
        y *= f;
        return *this;
    }

    float x, y;  // src: GUESS (confidence: low)
};
// src: LIB [0x0080e7d8]
extern "C" Vec2_0062e060* __stdcall D3DXVec2Normalize(Vec2_0062e060* pOut, const Vec2_0062e060* pV);

// src: GUESS (confidence: low)
struct Elem_0062c160
{
    // src: GUESS (confidence: low)
    __forceinline Elem_0062c160() : m_f00(0.0f), m_f04(0.0f), m_f08(0.0f) {}
    // src: GUESS (confidence: low)
    Elem_0062c160(const Elem_0062c160& kOther) : m_f00(kOther.m_f00), m_f04(kOther.m_f04), m_f08(kOther.m_f08) {}

    float m_f00;  // src: GUESS (confidence: low)
    float m_f04;  // src: GUESS (confidence: low)
    float m_f08;  // src: GUESS (confidence: low)
};

// FireWorks container pieces (FFastVector.h), only what this needs.
// src: SDK
template <class T, bool bPODType> class BaseVector
{
public:
    // src: SDK
    struct FDefaultFastVectorAllocator
    {
    };
    // src: SDK
    __forceinline T& operator[](unsigned int ui) { return m_pData[ui]; }
    // src: SDK
    __forceinline const T& operator[](unsigned int ui) const { return m_pData[ui]; }
    // src: SDK
    __forceinline unsigned int size() const { return m_uiCurrSize; }

    // src: SDK
    T* m_pData;
    // src: SDK
    unsigned int m_uiCurrSize;
    // src: SDK
    unsigned int m_uiCurrMaxSize;
};
// src: SDK
template <class T, bool bPODType, unsigned int AllocPool, unsigned int nSubID,
          class FAST_VEC_ALLOC = typename BaseVector<T, bPODType>::FDefaultFastVectorAllocator>
class FFastVector : public BaseVector<T, bPODType>
{
public:
    // src: SDK
    unsigned int push_back(const T& element);
    // The same, always in line.
    // src: GUESS (confidence: low)
    __forceinline unsigned int Append(const T& element)
    {
        if (this->m_uiCurrSize == this->m_uiCurrMaxSize)
            GrowSize(this->m_uiCurrMaxSize);
        new ((void*)(this->m_pData + this->m_uiCurrSize)) T(element);
        return this->m_uiCurrSize++;
    }
    // src: SDK
    void GrowSize(unsigned int uiFit);
};
// The points of one edge, four of them in place.
// src: GUESS (confidence: low)
class Points_0062e060 : public BaseVector<Elem_0062c160, true>
{
public:
    // src: GUESS (confidence: low)
    __forceinline Points_0062e060()
    {
        m_uiCurrMaxSize = 4;
        m_bIsResized = false;
        m_uiCurrSize = 0;
        m_pData = (Elem_0062c160*)m_acData;
    }
    // src: GUESS (confidence: low)
    __forceinline ~Points_0062e060()
    {
        if (m_pData != (Elem_0062c160*)m_acData)
            FireFreeAligned(m_pData);
    }

    char m_acData[0x34];  // src: GUESS (confidence: low)
    bool m_bIsResized;    // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Table_00635200
{
public:
    // src: GUESS (confidence: low) [0x00635200]
    void Add(const Edge_0062e060& kEdge, Points_0062e060* pkPoints);
    // src: GUESS (confidence: low) [0x00635090]
    void Insert(const Edge_0062e060& kEdge, Points_0062e060* pkPoints);
};
// src: GUESS (confidence: low) [0x00a34b88]
extern Table_00635200 g_kTable_00a34b88;

// src: GUESS (confidence: low)
struct Line_0062e060 : public FFastVector<Elem_0062c160, true, 0x32, 0>
{
    int m_i0c;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
typedef BaseVector<BaseVector<Edge_0062e060, true>, false> EdgeLists_0062e060;
// src: GUESS (confidence: low)
class RiverLines_0062e060
{
public:
    // src: GUESS (confidence: low) [0x0062e060]
    void AddEnds(const EdgeLists_0062e060& kEdges);

    int m_i00;                                // src: GUESS (confidence: low)
    BaseVector<Line_0062e060, false> m_kLines;  // src: GUESS (confidence: low)
    char m_ac10[0x20];                        // src: GUESS (confidence: low)
    Map_0062e060 m_kMap;                      // src: GUESS (confidence: low)
};

void RiverLines_0062e060::AddEnds(const EdgeLists_0062e060& kEdges)
{
    Walker_0062e060 kWalker(&m_kMap);
    const unsigned int uiLines = m_kLines.size();
    for (unsigned int ui = 0; ui < uiLines; ++ui)
    {
        const unsigned int uiEdges = kEdges[ui].size();
        if (uiEdges)
        {
            Points_0062e060 kPoints;
            const Edge_0062e060 kLast = kEdges[ui][uiEdges - 1];
            Edge_0062e060 kNext;
            if (GetNextEdge_0062d8f0(kLast, &kNext, &kWalker))
            {
                g_kTable_00a34b88.Add(kNext, &kPoints);
                const unsigned int uiPoints = kPoints.size();
                for (unsigned int uiPoint = 0; uiPoint < uiPoints; ++uiPoint)
                    m_kLines[ui].Append(kPoints[uiPoint]);
            }
            else
            {
                g_kTable_00a34b88.Insert(kLast, &kPoints);
                if (kPoints.size() < 2)
                    continue;
                const unsigned int uiHave = m_kLines[ui].size();
                Elem_0062c160 akMore[4];
                if (uiHave < 2)
                    continue;
                Vec2_0062e060 kTwo(kPoints[1].m_f00, kPoints[1].m_f04);
                Vec2_0062e060 kOne(kPoints[0].m_f00, kPoints[0].m_f04);
                Vec2_0062e060 kAt;
                kAt.x = m_kLines[ui][uiHave - 1].m_f00;
                kAt.y = m_kLines[ui][uiHave - 1].m_f04;
                Vec2_0062e060 kStep = kTwo - kOne;
                D3DXVec2Normalize(&kStep, &kStep);
                kStep *= 16.0f;
                akMore[0].m_f00 = kAt.x + kStep.x;
                akMore[0].m_f04 = kAt.y + kStep.y;
                akMore[1].m_f00 = akMore[0].m_f00 + kStep.x;
                akMore[1].m_f04 = akMore[0].m_f04 + kStep.y;
                akMore[2].m_f00 = akMore[1].m_f00 + kStep.x;
                akMore[2].m_f04 = akMore[1].m_f04 + kStep.y;
                akMore[3].m_f00 = akMore[2].m_f00 + kStep.x;
                akMore[3].m_f04 = akMore[2].m_f04 + kStep.y;
                m_kLines[ui].push_back(akMore[0]);
                m_kLines[ui].push_back(akMore[1]);
                m_kLines[ui].push_back(akMore[2]);
                m_kLines[ui].push_back(akMore[3]);
            }
        }
    }
}
