// c5d-cflags: -/EHsc +/GS-
// c5d-review: __declspec(noinline) says which steps of the table the original calls; the linker comment keeps the constructor.
// c5d-review: an exported function stands in for the other callers of _Init.
// Constructor of a register of objects (see f_0048bc80.cpp, which has its other functions).
#include <malloc.h>
#include <stdlib.h>
#include <new>
#include <stdexcept>
#include <stdlib.h>
#include <string.h>
#include <string>
#include "FSmallObjectFree_0045dc20.h"

namespace std
{
// The library's length_error and out_of_range, with their constructors and destructors left as calls, like the game has
// them here.
// src: GUESS (confidence: low)
class LengthError_0048bc80
{
public:
    // src: GUESS (confidence: low) [0x00401bf0]
    LengthError_0048bc80(const string& kMessage);
    // src: GUESS (confidence: low) [0x00401c10]
    virtual ~LengthError_0048bc80();
    // src: GUESS (confidence: low)
    virtual const char* what() const;
    // src: GUESS (confidence: low)
    virtual void _Doraise() const;
    // src: GUESS (confidence: low)
    void _Raise() const
    {
        if (_Raise_handler)
            (*_Raise_handler)((const exception&)*this);
        _Doraise();
        _Throw((const exception&)*this);
    }
    int m_ai04[8];  // src: GUESS (confidence: low)
};
}  // namespace std
#include <functional>
#include <memory>
#define length_error LengthError_0048bc80
#include <hash_map>
#include <vector>
#include <algorithm>
#include <xtree>
#undef length_error
#include <map>

// The small-block allocator's own entry points.
extern "C" void* FSBAAllocate(size_t uiSize);  // src: SDK [0x0045dbe0]
bool TryFreeSmallObject_0045dc20(void* pBlock);  // src: GUESS (confidence: medium) [0x0045dc20]

// src: GUESS (confidence: medium)
template <typename T>
__declspec(noinline) T* AllocateArray_0048bc80(size_t uiCount)
{
    const size_t uiSize = uiCount * sizeof(T);
    void* pBlock = FSBAAllocate((uiSize + __alignof(T) - 1) & ~(__alignof(T) - 1));
    if (pBlock == 0)
        pBlock = _aligned_malloc(uiSize, __alignof(T));
    return (T*)pBlock;
}
// The same with an early way out. src: GUESS (confidence: medium)
template <typename T>
inline T* AllocateBlock_0048bc80(size_t uiCount)
{
    const size_t uiSize = uiCount * sizeof(T);
    void* pBlock = FSBAAllocate((uiSize + __alignof(T) - 1) & ~(__alignof(T) - 1));
    if (pBlock)
        return (T*)pBlock;
    return (T*)_aligned_malloc(uiSize, __alignof(T));
}
// src: GUESS (confidence: medium)
inline void FreeBlock_0048bc80(void* pBlock)
{
    if (!TryFreeSmallObject_0045dc20(pBlock))
        _aligned_free(pBlock);
}

// src: GUESS (confidence: medium)
template <typename T>
class Alloc_0048bc80 : public std::allocator<T>
{
public:
    template <typename U> struct rebind { typedef Alloc_0048bc80<U> other; };  // src: LIB
    Alloc_0048bc80() {}  // src: LIB
    template <typename U> Alloc_0048bc80(const Alloc_0048bc80<U>&) {}  // src: LIB
    T* allocate(size_t uiCount) { return AllocateBlock_0048bc80<T>(uiCount); }  // src: LIB
    void deallocate(T* pBlock, size_t) { FreeBlock_0048bc80(pBlock); }  // src: LIB
};

// The same for the arrays, never in line.
// src: GUESS (confidence: medium)
template <typename T>
__declspec(noinline) void FreeArray_0048bc80(T* pBlock)
{
    if (!TryFreeSmallObject_0045dc20(pBlock))
        _aligned_free(pBlock);
}

// src: GUESS (confidence: low)
class Id_0048bc80
{
public:
    virtual void v00();          // src: GUESS (confidence: low)
    virtual int Get();           // src: GUESS (confidence: low)
    virtual void Set(int iId);   // src: GUESS (confidence: low)
};
// Something that can be registered.
// src: GUESS (confidence: low)
class Item_0048bc80
{
public:
    virtual void v00();        // src: GUESS (confidence: low)
    virtual void v01();        // src: GUESS (confidence: low)
    virtual void* Delete(unsigned int uiFlags);  // src: GUESS (confidence: low)
    virtual void v03();        // src: GUESS (confidence: low)
    virtual float GetOrder();  // src: GUESS (confidence: low)

    Id_0048bc80 m_kId;  // src: GUESS (confidence: low)
};
// The objects by their numbers.
// src: GUESS (confidence: low)
typedef stdext::hash_map<int, Item_0048bc80*, stdext::hash_compare<int, std::less<int> >,
    Alloc_0048bc80<std::pair<const int, Item_0048bc80*> > >
    ItemMap_0048bc80;
// src: LIB
typedef std::vector<Item_0048bc80*, Alloc_0048bc80<Item_0048bc80*> > ItemVector_0048bc80;
// src: LIB
typedef stdext::_Hash<stdext::_Hmap_traits<int, Item_0048bc80*, stdext::hash_compare<int, std::less<int> >,
    Alloc_0048bc80<std::pair<const int, Item_0048bc80*> >, false> >
    ItemHash_0048bc80;
// src: LIB
typedef std::list<std::pair<const int, Item_0048bc80*>, Alloc_0048bc80<std::pair<const int,
    Item_0048bc80*> > >::iterator
    Place_0048bc80;
// src: LIB
template <>
inline Place_0048bc80* Alloc_0048bc80<Place_0048bc80>::allocate(size_t uiCount)
{
    return AllocateArray_0048bc80<Place_0048bc80>(uiCount);
}
// src: LIB
template <>
inline void Alloc_0048bc80<Place_0048bc80>::deallocate(Place_0048bc80* pkBlock, size_t)
{
    FreeArray_0048bc80(pkBlock);
}
// src: LIB [0x00475740]
template <>
void ItemVector_0048bc80::_Xlen();
// Fills raw room, never in line.
// src: LIB
template <>
__declspec(noinline) Item_0048bc80** ItemVector_0048bc80::_Ufill(Item_0048bc80** ppkRoom, size_type uiCount,
    Item_0048bc80* const& pkValue)
{
    stdext::unchecked_uninitialized_fill_n(ppkRoom, uiCount, pkValue, this->_Alval);
    return ppkRoom + uiCount;
}
// src: LIB
template <>
inline Item_0048bc80** Alloc_0048bc80<Item_0048bc80*>::allocate(size_t uiCount)
{
    return AllocateArray_0048bc80<Item_0048bc80*>(uiCount);
}
// src: LIB
template <>
inline void Alloc_0048bc80<Item_0048bc80*>::deallocate(Item_0048bc80** ppkBlock, size_t)
{
    FreeArray_0048bc80(ppkBlock);
}
// Makes the empty buckets, never in line.
// src: LIB [0x0046f7f0]
template <>
__declspec(noinline) void ItemHash_0048bc80::_Init(size_type uiBuckets)
{
    _Vec.assign(uiBuckets + 1, _List.end());
    _Mask = uiBuckets - 1;
    _Maxidx = uiBuckets;
}
// src: LIB [0x0048c050]
template <>
__declspec(noinline) ItemHash_0048bc80::_Hash(const key_compare& kTraits, const allocator_type& kAllocator)
    : _Hmap_traits<int, Item_0048bc80*, hash_compare<int, std::less<int> >,
          Alloc_0048bc80<std::pair<const int, Item_0048bc80*> >, false>(kTraits), _List(kAllocator),
      _Vec(kAllocator)
{
    _Max_bucket_size = 4.0f;
    _Init();
}

// The characters of the empty string.
// src: EXE [0x060274c8]
extern char g_empty_00435a30;

// A name; empty at first.
// src: GUESS (confidence: low)
struct Name_0048bb80
{
    // src: GUESS (confidence: low)
    Name_0048bb80() : m_pszText(&g_empty_00435a30) {}

    char* m_pszText; // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Base_0048bb80
{
public:
    // src: GUESS (confidence: low) [0x0048bb80]
    Base_0048bb80();
    // src: GUESS (confidence: low)
    virtual void Slot00();

    ItemMap_0048bc80 m_kItems; // +0x04, src: GUESS (confidence: low)
    ItemVector_0048bc80 m_kSorted; // +0x30, src: GUESS (confidence: low)
    Name_0048bb80 m_kName; // +0x40, src: GUESS (confidence: low)
    int m_iNextId; // +0x44, src: GUESS (confidence: low)
};

Base_0048bb80::Base_0048bb80() : m_iNextId(0)
{
}
#pragma comment(linker, "/include:??0Base_0048bb80@@QAE@XZ")

// Makes the empty buckets with another number; this stands in for the other callers of the function, which keep it from
// being made for one number only.
// src: GUESS (confidence: low)
struct Starter_0048bb80 : public ItemHash_0048bc80
{
    // src: GUESS (confidence: low)
    void Start(size_type uiBuckets) { _Init(uiBuckets); }
};
// src: GUESS (confidence: low)
__declspec(dllexport) void StartCaller_0048bb80(Starter_0048bb80* pkTable, unsigned int uiBuckets)
{
    pkTable->Start(uiBuckets);
}
