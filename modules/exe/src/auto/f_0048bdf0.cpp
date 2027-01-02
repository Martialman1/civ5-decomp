// c5d-cflags: -/EHsc +/GS-
// c5d-review: __declspec(noinline) and __forceinline say which steps of the table the original calls and which it has
// in line. The linker comment keeps Clear, which nothing here calls.
// c5d-review: StartTables_0048bdf0 is an exported stand-in for the other callers of the table's _Init.
// A register of objects that are found by a number: deletes all of them.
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
class LengthError_0048bdf0
{
public:
    // src: GUESS (confidence: low) [0x00401bf0]
    LengthError_0048bdf0(const string& kMessage);
    // src: GUESS (confidence: low) [0x00401c10]
    virtual ~LengthError_0048bdf0();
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
#define length_error LengthError_0048bdf0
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
__declspec(noinline) T* AllocateArray_0048bdf0(size_t uiCount)
{
    const size_t uiSize = uiCount * sizeof(T);
    void* pBlock = FSBAAllocate((uiSize + __alignof(T) - 1) & ~(__alignof(T) - 1));
    if (pBlock == 0)
        pBlock = _aligned_malloc(uiSize, __alignof(T));
    return (T*)pBlock;
}
// The same with an early way out. src: GUESS (confidence: medium)
template <typename T>
inline T* AllocateBlock_0048bdf0(size_t uiCount)
{
    const size_t uiSize = uiCount * sizeof(T);
    void* pBlock = FSBAAllocate((uiSize + __alignof(T) - 1) & ~(__alignof(T) - 1));
    if (pBlock)
        return (T*)pBlock;
    return (T*)_aligned_malloc(uiSize, __alignof(T));
}
// src: GUESS (confidence: medium)
inline void FreeBlock_0048bdf0(void* pBlock)
{
    if (!TryFreeSmallObject_0045dc20(pBlock))
        _aligned_free(pBlock);
}

// src: GUESS (confidence: medium)
template <typename T>
class Alloc_0048bdf0 : public std::allocator<T>
{
public:
    template <typename U> struct rebind { typedef Alloc_0048bdf0<U> other; };  // src: LIB
    Alloc_0048bdf0() {}  // src: LIB
    template <typename U> Alloc_0048bdf0(const Alloc_0048bdf0<U>&) {}  // src: LIB
    T* allocate(size_t uiCount) { return AllocateBlock_0048bdf0<T>(uiCount); }  // src: LIB
    void deallocate(T* pBlock, size_t) { FreeBlock_0048bdf0(pBlock); }  // src: LIB
};

// The same for the arrays, never in line.
// src: GUESS (confidence: medium)
template <typename T>
__declspec(noinline) void FreeArray_0048bdf0(T* pBlock)
{
    if (!TryFreeSmallObject_0045dc20(pBlock))
        _aligned_free(pBlock);
}

// src: GUESS (confidence: low)
class Id_0048bdf0
{
public:
    virtual void v00();          // src: GUESS (confidence: low)
    virtual int Get();           // src: GUESS (confidence: low)
    virtual void Set(int iId);   // src: GUESS (confidence: low)
};
// Something that can be registered.
// src: GUESS (confidence: low)
class Item_0048bdf0
{
public:
    virtual void v00();        // src: GUESS (confidence: low)
    virtual void v01();        // src: GUESS (confidence: low)
    virtual void* Delete(unsigned int uiFlags);  // src: GUESS (confidence: low)
    virtual void v03();        // src: GUESS (confidence: low)
    virtual float GetOrder();  // src: GUESS (confidence: low)

    Id_0048bdf0 m_kId;  // src: GUESS (confidence: low)
};
// The order of the objects.
// src: GUESS (confidence: low)
struct IsBefore_0048bdf0
{
    // src: GUESS (confidence: low)
    bool operator()(Item_0048bdf0* pkItem, float fOrder) const { return pkItem->GetOrder() < fOrder; }
};
// The objects by their numbers.
// src: GUESS (confidence: low)
typedef stdext::hash_map<int, Item_0048bdf0*, stdext::hash_compare<int, std::less<int> >,
    Alloc_0048bdf0<std::pair<const int, Item_0048bdf0*> > >
    ItemMap_0048bdf0;
// src: LIB
typedef std::vector<Item_0048bdf0*, Alloc_0048bdf0<Item_0048bdf0*> > ItemVector_0048bdf0;
// src: LIB
typedef stdext::_Hash<stdext::_Hmap_traits<int, Item_0048bdf0*, stdext::hash_compare<int, std::less<int> >,
    Alloc_0048bdf0<std::pair<const int, Item_0048bdf0*> >, false> >
    ItemHash_0048bdf0;
// src: LIB
typedef std::list<std::pair<const int, Item_0048bdf0*>, Alloc_0048bdf0<std::pair<const int,
    Item_0048bdf0*> > >::iterator
    Place_0048bdf0;
// src: LIB
template <>
inline Place_0048bdf0* Alloc_0048bdf0<Place_0048bdf0>::allocate(size_t uiCount)
{
    return AllocateArray_0048bdf0<Place_0048bdf0>(uiCount);
}
// src: LIB
template <>
inline void Alloc_0048bdf0<Place_0048bdf0>::deallocate(Place_0048bdf0* pkBlock, size_t)
{
    FreeArray_0048bdf0(pkBlock);
}
// Lets go of all elements of a list (see f_0048c3f0.cpp).
// src: GUESS (confidence: low)
class List_0048c3f0
{
public:
    static void __stdcall Clear(List_0048c3f0* pkThis);  // src: GUESS (confidence: low) [0x0048c3f0]
};
// src: LIB
typedef std::list<std::pair<const int, Item_0048bdf0*>, Alloc_0048bdf0<std::pair<const int, Item_0048bdf0*> > >
    ItemList_0048bdf0;
// src: LIB
template <>
inline void ItemList_0048bdf0::clear()
{
    List_0048c3f0::Clear((List_0048c3f0*)this);
}
// src: LIB [0x0046f7f0]
template <>
__declspec(noinline) void ItemHash_0048bdf0::_Init(size_type uiBuckets)
{
    _Vec.assign(uiBuckets + 1, _List.end());
    _Mask = uiBuckets - 1;
    _Maxidx = uiBuckets;
}

// src: GUESS (confidence: low)
class Object_0048bbe0
{
public:
    virtual void v00();  // src: GUESS (confidence: low)
    virtual void v01();  // src: GUESS (confidence: low)
    virtual void v02();  // src: GUESS (confidence: low)
    virtual void v03();  // src: GUESS (confidence: low)
    virtual void v04();  // src: GUESS (confidence: low)
    virtual void v05();  // src: GUESS (confidence: low)
    virtual void v06();  // src: GUESS (confidence: low)
    virtual void v07();  // src: GUESS (confidence: low)
    // src: GUESS (confidence: low) [0x0048be90]
    virtual Item_0048bdf0* Find(int iId) const;
    // Deletes all objects and starts again with the numbers.
    // src: GUESS (confidence: low) [0x0048bdf0]
    void Clear();

    ItemMap_0048bdf0 m_kItems;      // +0x04, src: GUESS (confidence: low)
    ItemVector_0048bdf0 m_kSorted;  // +0x30, src: GUESS (confidence: low)
    char* m_pszName;                // +0x40, src: GUESS (confidence: low)
    int m_iNextId;                  // +0x44, src: GUESS (confidence: low)
};
void Object_0048bbe0::Clear()
{
    const ItemMap_0048bdf0::iterator itEnd = m_kItems.end();
    for (ItemMap_0048bdf0::iterator itItem = m_kItems.begin(); itItem != itEnd; ++itItem)
    {
        if (itItem->second)
            itItem->second->Delete(1);
    }
    m_kItems.clear();
    m_kSorted.clear();
    m_iNextId = 0;
}
// Stands in for the table's other users, which ask for other numbers of buckets.
// src: GUESS (confidence: low)
struct Maker_0048bdf0 : public ItemHash_0048bdf0
{
    // src: GUESS (confidence: low)
    void Start(unsigned int uiBuckets) { _Init(uiBuckets); }
};
// src: GUESS (confidence: low)
__declspec(dllexport) void StartTables_0048bdf0(Maker_0048bdf0** ppkTables, unsigned int uiBuckets)
{
    while (*ppkTables)
    {
        (*ppkTables)->Start(uiBuckets);
        ++ppkTables;
    }
}
#pragma comment(linker, "/include:?Clear@Object_0048bbe0@@QAEXXZ")
