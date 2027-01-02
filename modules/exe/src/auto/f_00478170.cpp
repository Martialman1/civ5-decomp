// c5d-cflags: -/EHsc +/GS-
// c5d-review: the exported caller only stands in for the real one (0x00477590): like it it has an 8-byte aligned frame
// (from a local that is never read), and the linker pads this function for it.
// c5d-review: __forceinline marks the library's step that the original has in line.
// Destructor of the console's list of earlier lines: a vector of wide strings with the game's own allocator.
// The step that destroys the strings is matched elsewhere, so it is only declared here.
#include <malloc.h>
#include <stdlib.h>
#include <vector>

// src: GUESS (confidence: medium) [0x0045dc20]
bool TryFreeSmallObject_0045dc20(void* pBlock);

// src: GUESS (confidence: medium)
class LocalStringW_00461750
{
public:
    wchar_t* m_pszString; // src: SDK (FString.h)
};
// An allocator for the standard containers with blocks that are aligned like their items.
// src: GUESS (confidence: low)
template <class T>
class AlignedAllocator_00464f00
{
public:
    typedef T value_type;               // src: LIB
    typedef T* pointer;                 // src: LIB
    typedef const T* const_pointer;     // src: LIB
    typedef T& reference;               // src: LIB
    typedef const T& const_reference;   // src: LIB
    typedef size_t size_type;           // src: LIB
    typedef ptrdiff_t difference_type;  // src: LIB
    // src: LIB
    template <class U>
    struct rebind
    {
        typedef AlignedAllocator_00464f00<U> other;  // src: LIB
    };
    // src: GUESS (confidence: low)
    AlignedAllocator_00464f00() {}
    // src: GUESS (confidence: low)
    template <class U>
    AlignedAllocator_00464f00(const AlignedAllocator_00464f00<U>&) {}
    // src: GUESS (confidence: low)
    __forceinline void FreeInline(pointer pkBlock)
    {
        if (!TryFreeSmallObject_0045dc20(pkBlock))
            _aligned_free(pkBlock);
    }
    // src: LIB
    void deallocate(pointer pkBlock, size_type) { FreeInline(pkBlock); }
    // src: LIB
    size_type max_size() const { return (size_type)(-1) / sizeof(T); }
};
typedef std::vector<LocalStringW_00461750, AlignedAllocator_00464f00<LocalStringW_00461750> > Texts_00464f00;

// src: LIB [0x004659a0]
template <>
void std::_Destroy_range(LocalStringW_00461750* pkFirst, LocalStringW_00461750* pkLast,
                         AlignedAllocator_00464f00<LocalStringW_00461750>& kAllocator, std::_Nonscalar_ptr_iterator_tag);

// src: LIB (<vector>)
template <>
__forceinline void Texts_00464f00::_Tidy()
{
    if (_Myfirst != 0)
    {
        _Destroy(_Myfirst, _Mylast);
        _Alval.FreeInline(_Myfirst);
    }
    _Myfirst = 0, _Mylast = 0, _Myend = 0;
}

// src: LIB (<vector>)
template <>
__forceinline Texts_00464f00::~vector()
{
    _Tidy();
}

// src: GUESS (confidence: low)
class Part_00478170
{
public:
    // src: GUESS (confidence: low) [0x00478170]
    ~Part_00478170();

    Texts_00464f00 m_kTexts; // src: GUESS (confidence: low)
};

Part_00478170::~Part_00478170()
{
}

// src: GUESS (confidence: low)
__declspec(dllexport) void DestroyCaller_00478170(Part_00478170* pkPart)
{
    __declspec(align(8)) int iUnused = 0;
    pkPart->~Part_00478170();
}
