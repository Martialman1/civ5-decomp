// c5d-cflags: -/EHsc
// Start-up code of a static object with a hash_map and a heap.
#include <hash_map>

// src: SDK [0x0045ddf0]
void* FireMallocAligned(unsigned int nSize, unsigned int nAlignment, const char* szFile, int nLine,
                        int nPoolType, int nPoolTag);
// src: SDK [0x0045e080]
void FireFreeAligned(void* pBlock);

// FSTLBlockAllocatorMT.h's own name, passed by the allocator for tracking.
// src: EXE [0x00a16e20]
extern const char g_szFile_00a16e20[];

// FireWorks' tagged STL allocator (FSTLBlockAllocatorMT.h): every allocation goes to the
// aligned allocator with its pool tag. Only what std::set needs.
// src: SDK
template <typename T, unsigned int uBlockCountT, unsigned int pool_type, unsigned int uAlignment = __alignof(T)>
class FSTL_Tagged_Allocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;

    // src: SDK
    template <typename U> struct rebind
    {
        typedef FSTL_Tagged_Allocator<U, uBlockCountT, pool_type, uAlignment> other;
    };

    // src: SDK
    FSTL_Tagged_Allocator() {}
    // src: SDK
    FSTL_Tagged_Allocator(const FSTL_Tagged_Allocator&) {}
    // src: SDK
    template <typename U, unsigned int uBlockCountU, unsigned int pool_typeU, unsigned int uAlignmentU>
    FSTL_Tagged_Allocator(const FSTL_Tagged_Allocator<U, uBlockCountU, pool_typeU, uAlignmentU>&) {}

    // src: SDK
    pointer allocate(size_type nCount)
    {
        // Every block comes from the aligned allocator, tagged with this allocator's pool.
        const unsigned int uAlign = uAlignment ? uAlignment : __alignof(T);
        return (pointer)FireMallocAligned(sizeof(T) * nCount, uAlign, g_szFile_00a16e20, 411, pool_type, 0);
    }
    // src: SDK
    void deallocate(pointer pMemory, size_type) { FireFreeAligned(pMemory); }
    // src: SDK
    void construct(pointer pMemory, const T& rValue) { ::new (pMemory) T(rValue); }
    // src: SDK
    void destroy(pointer pObject) { pObject->~T(); }
    // src: SDK
    size_type max_size() const
    {
        const size_type nMost = (size_type)-1 / sizeof(T);
        return nMost != 0 ? nMost : 1;
    }
};

// src: SDK
template <typename T, unsigned int uBlockCountT, unsigned int pool_typeT, unsigned int uAlignmentT,
          typename U, unsigned int uBlockCountU, unsigned int pool_typeU, unsigned int uAlignmentU>
inline bool operator==(const FSTL_Tagged_Allocator<T, uBlockCountT, pool_typeT, uAlignmentT>&,
                       const FSTL_Tagged_Allocator<U, uBlockCountU, pool_typeU, uAlignmentU>&)
{
    return true;
}

// src: GUESS (confidence: low)
struct Value_0064c320
{
    // src: GUESS (confidence: low)
    int m_ai[11];
};

// src: GUESS (confidence: low)
typedef stdext::hash_map<int, Value_0064c320, stdext::hash_compare<int, std::less<int> >,
    FSTL_Tagged_Allocator<std::pair<const int, Value_0064c320>, 0, 52> > Map_0092a6f0;
// src: GUESS (confidence: low)
class Object_00481510
{
public:
    // src: GUESS (confidence: low) [0x00481510]
    Object_00481510(int iSize);
    int m_ai[8];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Owner_0064b420
{
public:
    // src: GUESS (confidence: low)
    __forceinline Owner_0064b420() : m_kHeap(0x4000) {}
    // src: GUESS (confidence: low) [0x0064b420]
    ~Owner_0064b420();
    int m_ai00[40];           // src: GUESS (confidence: low)
    Map_0092a6f0 m_kMap;      // +0xa0, src: GUESS (confidence: low)
    int m_icc;                // src: GUESS (confidence: low)
    Object_00481510 m_kHeap;  // +0xd0, src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
Owner_0064b420 g_kOwner_00b1fb10;
