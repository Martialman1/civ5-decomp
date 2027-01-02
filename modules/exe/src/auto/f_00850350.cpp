// c5d-cflags: -/EHsc -/GL
// Frees the blends of a model's animation part that have run out and forgets their records.
#include <vector>
// src: SDK [0x0045ddf0]
void* FireMallocAligned(unsigned int nSize, unsigned int nAlignment, const char* szFile, int nLine,
                        int nPoolType, int nPoolTag);
// src: SDK [0x0045e080]
void FireFreeAligned(void* pBlock);

// FSTLBlockAllocatorMT.h's own name, passed by the allocator for tracking.
// src: EXE [0x00a16e20]
extern const char g_szFile_00a16e20[];

// FireWorks' tagged STL allocator (FSTLBlockAllocatorMT.h): every allocation goes to the
// aligned allocator with its pool tag. Only what std::vector needs.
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
struct Rec_00850120
{
    // src: GUESS (confidence: low)
    Rec_00850120& operator=(const Rec_00850120& kOther);
    // src: GUESS (confidence: low)
    ~Rec_00850120();
    int m_ai00[10];  // src: GUESS (confidence: low)
};
typedef FSTL_Tagged_Allocator<Rec_00850120, 0, 0> Alloc_00850120;

// src: GUESS (confidence: low)
template <>
// src: GUESS (confidence: low) [0x0084f330]
Rec_00850120* std::_Copy_opt<Rec_00850120*, Rec_00850120*, std::random_access_iterator_tag>(
    Rec_00850120*, Rec_00850120*, Rec_00850120*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag,
    std::_Range_checked_iterator_tag);
// src: GUESS (confidence: low)
template <>
// src: GUESS (confidence: low) [0x0084f990]
void std::_Destroy_range<Alloc_00850120>(
    Rec_00850120*, Rec_00850120*, Alloc_00850120&, std::_Nonscalar_ptr_iterator_tag);
// src: GUESS (confidence: low)
struct Unk_009bc170;
// src: GUESS (confidence: low) [0x0091f550]
bool ReachedThreshold_0091f550(const Unk_009bc170* pkBlend);
// src: GUESS (confidence: low) [0x0091fb60]
void FreeBlend_0091fb60(int iBlend);
typedef std::vector<Rec_00850120, Alloc_00850120> Records_00850350;
// src: GUESS (confidence: low)
class Renderer_0084e240
{
public:
    // src: GUESS (confidence: low) [0x00850350]
    void RemoveFinished_00850350();
    char m_ac00[0x60];             // src: GUESS (confidence: low)
    Records_00850350 m_kRecords;   // +0x60, src: GUESS (confidence: low)
};
void Renderer_0084e240::RemoveFinished_00850350()
{
    Records_00850350::iterator it = m_kRecords.begin();
    while (it != m_kRecords.end())
    {
        const int iBlend = it->m_ai00[0];
        if (iBlend != 0 && ReachedThreshold_0091f550((const Unk_009bc170*)iBlend))
        {
            FreeBlend_0091fb60(iBlend);
            it = m_kRecords.erase(it);
        }
        else
        {
            ++it;
        }
    }
}
