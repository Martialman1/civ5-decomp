// c5d-cflags: -/EHsc -/GL +/GS-
// Binds every animation of a model file to every skeleton in it: makes one block of memory for the lists, has Granny put
// its bindings there, and gives each skeleton the table that finds an animation by its number.
#include <hash_map>
#include <map>
#include <new>
#include <string.h>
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


// The path of the source file, passed on for tracking.
// src: EXE [0x009cb4d4]
extern const char g_szFile_009cb4d4[];

// Granny's own functions for a binding that lives in memory of ours.
// src: GUESS (confidence: low) [0x0091f370]
int GetConstant_009bbf90();
// src: GUESS (confidence: low) [0x00920160]
void* NewBinding_00920160(void* pAnimation, void* pSkeleton, void* pMemory);

// The library's hash_map from a number to a place in the list.
// src: LIB
typedef stdext::hash_map<int, unsigned int, stdext::hash_compare<int, std::less<int> >,
    FSTL_Tagged_Allocator<std::pair<const int, unsigned int>, 0, 21> > Numbers_00858ec0;

// src: GUESS (confidence: low)
struct Binding_00858ec0
{
    void* m_pAnimation;  // src: GUESS (confidence: low)
    void* m_pBinding;  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
struct Skeleton_00858ec0
{
    void* m_pSkeleton;  // src: GUESS (confidence: low)
    Binding_00858ec0* m_pkBindings;  // src: GUESS (confidence: low)
    Numbers_00858ec0 m_kNumbers;     // +0x08, src: GUESS (confidence: low)
    unsigned int m_uiBindings;       // +0x34, src: GUESS (confidence: low)
    int m_i38;  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
struct Animation_00858ec0
{
    void* m_pAnimation;  // src: GUESS (confidence: low)
    char m_ac004[0x104];  // src: GUESS (confidence: low)
};

typedef std::map<unsigned short, void*, std::less<unsigned short>,
    FSTL_Tagged_Allocator<std::pair<const unsigned short, void*>, 0, 0> > Places_00858ec0;

// src: GUESS (confidence: low)
class Model_00858ec0
{
public:
    // src: GUESS (confidence: low) [0x00858ec0]
    bool BindAnimations();

    int m_ai00[2];  // src: GUESS (confidence: low)
    Skeleton_00858ec0* m_pkSkeletons;  // +0x08, src: GUESS (confidence: low)
    unsigned int m_uiSkeletons;        // +0x0c, src: GUESS (confidence: low)
    int m_ai10[12];  // src: GUESS (confidence: low)
    std::vector<void*, FSTL_Tagged_Allocator<void*, 0, 0> > m_kFound;  // +0x40, src: GUESS (confidence: low)
    // +0x50
    // src: GUESS (confidence: low)
    std::vector<Animation_00858ec0, FSTL_Tagged_Allocator<Animation_00858ec0, 0, 0> > m_kAnimations;
    int m_ai60[4];  // src: GUESS (confidence: low)
    Places_00858ec0 m_kNumbers;  // +0x70, src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
__forceinline unsigned int Align16_00858ec0(unsigned int uiBytes)
{
    return (uiBytes + 15) & ~15;
}

// src: GUESS (confidence: low) [0x00858ec0]
bool Model_00858ec0::BindAnimations()
{
    if (m_pkSkeletons)
        return false;

    const unsigned int uiSkeletons = m_kFound.size();
    const unsigned int uiAnimations = m_kAnimations.size();
    if (uiSkeletons == 0 || uiAnimations == 0)
        return false;

    const unsigned int uiSize = GetConstant_009bbf90();
    const unsigned int uiS = uiSkeletons * sizeof(Skeleton_00858ec0);
    const unsigned int uiB = uiAnimations * uiSkeletons * sizeof(Binding_00858ec0);
    const unsigned int uiBytes = uiSize * uiAnimations * uiSkeletons + Align16_00858ec0(uiS) + Align16_00858ec0(uiB);
    char* pcMemory = (char*)FireMallocAligned(uiBytes, 16, g_szFile_009cb4d4, 0x766, 21, 0);
    if (!pcMemory)
        return false;
    memset(pcMemory, 0, uiBytes);

    m_pkSkeletons = (Skeleton_00858ec0*)pcMemory;
    m_uiSkeletons = uiSkeletons;
    Binding_00858ec0* pkBindings = (Binding_00858ec0*)(pcMemory + Align16_00858ec0(uiS));
    char* pcRows = pcMemory + Align16_00858ec0(uiS) + Align16_00858ec0(uiB);
    for (unsigned int i = 0; i < uiSkeletons; ++i)
    {
        void* pSkeleton = m_kFound[i];
        Skeleton_00858ec0* pkSkeleton = new (&m_pkSkeletons[i]) Skeleton_00858ec0;
        pkSkeleton->m_pSkeleton = pSkeleton;
        pkSkeleton->m_pkBindings = pkBindings + i * uiAnimations;
        pkSkeleton->m_i38 = -1;
        pkSkeleton->m_uiBindings = uiAnimations;
        if (pSkeleton)
        {
            char* pcBinding = pcRows + i * uiSize * uiAnimations;
            for (unsigned int j = 0; j < uiAnimations; ++j)
            {
                void* pAnimation = m_kAnimations[j].m_pAnimation;
                pkSkeleton->m_pkBindings[j].m_pAnimation = pAnimation;
                if (pAnimation)
                    pkSkeleton->m_pkBindings[j].m_pBinding = NewBinding_00920160(pAnimation, pSkeleton, pcBinding);
                pcBinding += uiSize;
            }
        }
    }

    const Places_00858ec0::iterator itEnd = m_kNumbers.end();
    for (Places_00858ec0::iterator it = m_kNumbers.begin(); it != itEnd; ++it)
    {
        for (unsigned int j = 0; j < uiAnimations; ++j)
        {
            if (m_pkSkeletons->m_pkBindings[j].m_pAnimation == it->second)
            {
                m_pkSkeletons->m_kNumbers[it->first] = j;
                break;
            }
        }
    }

    for (unsigned int i = 1; i < uiSkeletons; ++i)
        m_pkSkeletons[i].m_kNumbers = m_pkSkeletons[0].m_kNumbers;
    return true;
}
