// c5d-cflags: -/EHsc -/GL
// Finds the pieces for a request, and adds the ones found to all that are in use. Returns how many were found.
// src: GUESS (confidence: low)
template <class T, bool bPODType> class BaseVector
{
public:
    struct FDefaultFastVectorAllocator;  // src: GUESS (confidence: low)

    // src: GUESS (confidence: low)
    T* m_pData;  // src: GUESS (confidence: low)
    // src: GUESS (confidence: low)
    unsigned int m_uiCurrSize;  // src: GUESS (confidence: low)
    unsigned int m_uiCurrMaxSize;  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
template <class T, bool bPODType, unsigned int AllocPool, unsigned int nSubID,
          class FAST_VEC_ALLOC = typename BaseVector<T, bPODType>::FDefaultFastVectorAllocator>
class FFastVector : public BaseVector<T, bPODType>
{
public:
    // src: GUESS (confidence: low)
    __forceinline T* begin() { return this->m_pData; }
    // src: GUESS (confidence: low)
    __forceinline T* end() { return this->m_pData + this->m_uiCurrSize; }
    // src: GUESS (confidence: low)
    void GrowSize(unsigned int uiFit);

    // src: GUESS (confidence: low)
    void push_back(const T& kItem)
    {
        if (this->m_uiCurrSize == this->m_uiCurrMaxSize)
            GrowSize(this->m_uiCurrMaxSize);
        T* pkNew = this->m_pData + this->m_uiCurrSize;
        if (pkNew != 0)
            *pkNew = kItem;
        ++this->m_uiCurrSize;
    }
};

// src: GUESS (confidence: low)
struct Elem_006125d0
{
    int m_ai[1];  // src: GUESS (confidence: low)
};
typedef FFastVector<Elem_006125d0, true, 0x2f, 0> Items_00615790;

// src: GUESS (confidence: low)
struct Pair_00615790
{
    int m_iFirst;  // src: GUESS (confidence: low)
    int m_iSecond;  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
struct Request_00615790
{
    char m_ac00[0x6d];  // src: GUESS (confidence: low)
    unsigned char m_ucKind;  // src: GUESS (confidence: low)
    char m_ac6e[6];  // src: GUESS (confidence: low)
    int m_iLast;  // src: GUESS (confidence: low)
    int m_ai78[5];  // src: GUESS (confidence: low)
    Pair_00615790* m_akPairs;  // src: GUESS (confidence: low)
    int m_iPairs;  // src: GUESS (confidence: low)

    // src: GUESS (confidence: low)
    Pair_00615790* End() const { return m_iLast == -1 ? m_akPairs : m_akPairs + m_iPairs; }
};

// src: GUESS (confidence: low)
struct Key_00615790
{
    // src: GUESS (confidence: low)
    Key_00615790(int iId, unsigned char ucKind) : m_ucKind(ucKind) { m_iId = iId; }

    int m_iId;  // src: GUESS (confidence: low)
    short m_s04;  // src: GUESS (confidence: low)
    unsigned char m_ucKind;  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Finder_00615790
{
public:
    // src: GUESS (confidence: low) [0x00614f60]
    void Find(Request_00615790* pkRequest, Items_00615790* pkAll, Items_00615790* pkFound, const Key_00615790* pkKey,
              int iUnknown,
              int iFlags, int iZero);
    // src: GUESS (confidence: low) [0x006148f0]
    void Use(Elem_006125d0 kItem);

    int m_ai000[0x64];  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Pieces_00615790
{
public:
    // src: GUESS (confidence: low) [0x00615790]
    unsigned int Find(Request_00615790* pkRequest, int iId, int iUnknown, int iFlags, bool bUse);
    // src: GUESS (confidence: low) [0x00614a80]
    void Prepare(Pair_00615790* pkFirst, Pair_00615790* pkLast, unsigned char ucKind);

private:
    int m_i000;  // src: GUESS (confidence: low)
    Finder_00615790 m_kFinder;  // src: GUESS (confidence: low)
    Items_00615790 m_kAll;  // src: GUESS (confidence: low)
    Items_00615790 m_kFound;  // src: GUESS (confidence: low)
};

unsigned int Pieces_00615790::Find(Request_00615790* pkRequest, int iId, int iUnknown, int iFlags, bool bUse)
{
    m_kFinder.Find(pkRequest, &m_kAll, &m_kFound, &Key_00615790(iId, pkRequest->m_ucKind), iUnknown, iFlags, 0);
    Pair_00615790* const& pkFrom = pkRequest->m_akPairs;
    Prepare(pkFrom, pkRequest->End(), pkRequest->m_ucKind);
    Elem_006125d0* const pkEnd = m_kFound.end();
    for (Elem_006125d0* pk = m_kFound.begin(); pk != pkEnd; ++pk)
    {
        Elem_006125d0 kItem = *pk;
        if (bUse)
            m_kFinder.Use(kItem);
        m_kAll.push_back(kItem);
    }
    return m_kFound.m_uiCurrSize;
}
