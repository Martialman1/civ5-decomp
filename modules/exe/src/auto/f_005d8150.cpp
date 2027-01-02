// Adds the two markers of a connection between two places of the map, at 36% and 64% of the way. When the places
// are at the two edges of a map that wraps around, the line goes over the edge: the place at column 0 counts as
// one past the last column, and the marker that is over the edge is moved back by the width of the map.

// FFastVector.h: the members and the out-of-line push_back.
// src: SDK
template <class T, bool bPODType> class BaseVector
{
public:
    struct FDefaultFastVectorAllocator;

    T* m_pData;
    unsigned int m_uiCurrSize;
    unsigned int m_uiCurrMaxSize;
};
// src: SDK
template <class T, bool bPODType, unsigned int AllocPool, unsigned int nSubID,
          class FAST_VEC_ALLOC = typename BaseVector<T, bPODType>::FDefaultFastVectorAllocator>
class FFastVector : public BaseVector<T, bPODType>
{
public:
    // src: SDK [0x005d7f50]
    unsigned int push_back(const T& element);
};
// A column and row.
// src: GUESS (confidence: low)
struct F0044d9e0In
{
    unsigned int x;
    unsigned int y;
};
// A point of the map's picture.
// src: GUESS (confidence: low)
struct F0044d9e0Out
{
    __forceinline F0044d9e0Out() {}
    __forceinline F0044d9e0Out(float fX, float fY) : x(fX), y(fY) {}
    __forceinline F0044d9e0Out& operator+=(const F0044d9e0Out& o)
    {
        x += o.x;
        y += o.y;
        return *this;
    }
    __forceinline F0044d9e0Out(const F0044d9e0Out& o) : x(o.x), y(o.y) {}
    __forceinline F0044d9e0Out& operator*=(float f)
    {
        x *= f;
        y *= f;
        return *this;
    }
    __forceinline F0044d9e0Out operator-() const { return F0044d9e0Out(-x, -y); }
    __forceinline F0044d9e0Out operator+(F0044d9e0Out o) const { return F0044d9e0Out(x + o.x, y + o.y); }

    float x;
    float y;
};
// A marker.
// src: GUESS (confidence: low)
struct Elem_005d7630
{
    int m_i00;
    F0044d9e0Out m_kPos;
    float m_f0c;
    float m_f10;
    char m_c14;
};
// src: GUESS (confidence: low)
class Host_00803ae0
{
public:
    // src: GUESS (confidence: low) [0x0044d290]
    float GetScaled() const;
};
// The point at the part f of the way from a to b.
// src: GUESS (confidence: low)
__forceinline F0044d9e0Out Lerp_005d8150(const F0044d9e0Out& a, const F0044d9e0Out& b, float f)
{
    F0044d9e0Out r = -a;
    r += b;
    r *= f;
    return a + r;
}
// The point at the part f of the way from a to b. The same on copies of the points.
// src: GUESS (confidence: low)
__forceinline F0044d9e0Out LerpCopy_005d8150(F0044d9e0Out a, F0044d9e0Out b, float f)
{
    F0044d9e0Out r = -a;
    r += b;
    r *= f;
    return a + r;
}
// The grid of the map.
// src: GUESS (confidence: low)
struct F0044d9e0
{
    // src: GUESS (confidence: low) [0x0044d9e0]
    void f_0044d9e0(const F0044d9e0In* in, F0044d9e0Out* out);
    __forceinline void Add(int i00, F0044d9e0Out kPos, float fSize, char cFlag)
    {
        Elem_005d7630 kEntry;
        kEntry.m_i00 = i00;
        kEntry.m_f0c = fSize;
        kEntry.m_f10 = fSize;
        kEntry.m_kPos = kPos;
        kEntry.m_c14 = cFlag;
        m_kEntries.push_back(kEntry);
    }
    __forceinline float GetWidth() const { return reinterpret_cast<const Host_00803ae0*>(this)->GetScaled(); }

    unsigned char m_pad00[0x58];
    FFastVector<Elem_005d7630, true, 0x15, 0> m_kEntries;  // +0x58
    unsigned char m_pad64[0x70 - 0x64];
    unsigned int m_uiColumns;  // +0x70
    unsigned int m_uiRows;     // +0x74
};
// The point moved back by the width of the map.
// src: GUESS (confidence: low)
__forceinline F0044d9e0Out MoveBack_005d8150(const F0044d9e0Out& a, const F0044d9e0& g)
{
    F0044d9e0Out r = a;
    r.x = a.x - g.GetWidth();
    return r;
}
// src: GUESS (confidence: low)
class Map_005d7490
{
public:
    // src: GUESS (confidence: low) [0x005d8150]
    void AddConnection(int iKind, const F0044d9e0In& kFrom, const F0044d9e0In& kTo);

    unsigned char m_pad0000[0x11d8];
    F0044d9e0 m_kGrid;  // +0x11d8
};

void Map_005d7490::AddConnection(int iKind, const F0044d9e0In& kFrom, const F0044d9e0In& kTo)
{
    const unsigned int uiColumns = m_kGrid.m_uiColumns;
    if (kFrom.x == uiColumns - 1 && kTo.x == 0)
    {
        F0044d9e0Out kStart;
        F0044d9e0Out kEnd;
        F0044d9e0In kStartPlace;
        kStartPlace.x = kFrom.x;
        kStartPlace.y = kFrom.y;
        m_kGrid.f_0044d9e0(&kStartPlace, &kStart);
        F0044d9e0In kEndPlace;
        kEndPlace.x = uiColumns;
        kEndPlace.y = kTo.y;
        m_kGrid.f_0044d9e0(&kEndPlace, &kEnd);
        m_kGrid.Add(iKind, Lerp_005d8150(kStart, kEnd, 0.36f), 0.17999999f, 0);
        m_kGrid.Add(iKind, MoveBack_005d8150(Lerp_005d8150(kStart, kEnd, 0.64f), m_kGrid), 0.17999999f, 0);
    }
    else if (kFrom.x == 0 && kTo.x == uiColumns - 1)
    {
        F0044d9e0Out kEnd;
        F0044d9e0Out kStart;
        F0044d9e0In kStartPlace;
        kStartPlace.x = uiColumns;
        kStartPlace.y = kFrom.y;
        m_kGrid.f_0044d9e0(&kStartPlace, &kStart);
        F0044d9e0In kEndPlace;
        kEndPlace.x = kTo.x;
        kEndPlace.y = kTo.y;
        m_kGrid.f_0044d9e0(&kEndPlace, &kEnd);
        m_kGrid.Add(iKind, MoveBack_005d8150(LerpCopy_005d8150(kStart, kEnd, 0.36f), m_kGrid), 0.17999999f, 0);
        m_kGrid.Add(iKind, LerpCopy_005d8150(kStart, kEnd, 0.64f), 0.17999999f, 0);
    }
    else
    {
        F0044d9e0Out kEnd;
        F0044d9e0Out kStart;
        F0044d9e0In kStartPlace;
        kStartPlace.x = kFrom.x;
        kStartPlace.y = kFrom.y;
        m_kGrid.f_0044d9e0(&kStartPlace, &kStart);
        F0044d9e0In kEndPlace;
        kEndPlace.x = kTo.x;
        kEndPlace.y = kTo.y;
        m_kGrid.f_0044d9e0(&kEndPlace, &kEnd);
        const F0044d9e0Out kFirst = LerpCopy_005d8150(kStart, kEnd, 0.36f);
        m_kGrid.Add(iKind, kFirst, 0.17999999f, 0);
        m_kGrid.Add(iKind, LerpCopy_005d8150(kStart, kEnd, 0.64f), 0.17999999f, 0);
    }
}
