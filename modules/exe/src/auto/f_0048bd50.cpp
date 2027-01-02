// c5d-cflags: -/EHsc +/GS-
// c5d-review: __declspec(noinline) says which steps of the table the original calls. The linker comments keep the
// functions that nothing here calls. Use_0048bd50 stands for the other callers of the same steps: it only decides which
// register they get the table in. noalias on _Hashval says what the original compiler knew, as it had its body.
// EraseRange is a second name for 0x0048c000 (see f_0048c000.cpp), so that the call keeps its ordinary arguments.
// A register of objects: takes one out by its number and deletes it.
#include <malloc.h>
#include <stdlib.h>
#include "FSmallObjectFree_0045dc20.h"
#include <hash_map>
#include <vector>
#include <algorithm>
#include <xtree>
#include <map>

// The small-block allocator's own entry points.
extern "C" void* FSBAAllocate(size_t uiSize);  // src: SDK [0x0045dbe0]
bool TryFreeSmallObject_0045dc20(void* pBlock);  // src: GUESS (confidence: medium) [0x0045dc20]

// src: GUESS (confidence: medium)
template <typename T>
__declspec(noinline) T* AllocateArray_0048bd50(size_t uiCount)
{
    const size_t uiSize = uiCount * sizeof(T);
    void* pBlock = FSBAAllocate((uiSize + __alignof(T) - 1) & ~(__alignof(T) - 1));
    if (pBlock == 0)
        pBlock = _aligned_malloc(uiSize, __alignof(T));
    return (T*)pBlock;
}
// The same with an early way out. src: GUESS (confidence: medium)
template <typename T>
inline T* AllocateBlock_0048bd50(size_t uiCount)
{
    const size_t uiSize = uiCount * sizeof(T);
    void* pBlock = FSBAAllocate((uiSize + __alignof(T) - 1) & ~(__alignof(T) - 1));
    if (pBlock)
        return (T*)pBlock;
    return (T*)_aligned_malloc(uiSize, __alignof(T));
}
// src: GUESS (confidence: medium)
inline void FreeBlock_0048bd50(void* pBlock)
{
    if (!TryFreeSmallObject_0045dc20(pBlock))
        _aligned_free(pBlock);
}

// src: GUESS (confidence: medium)
template <typename T>
class Alloc_0048bd50 : public std::allocator<T>
{
public:
    // src: LIB
    template <typename U> struct rebind
    {
        typedef Alloc_0048bd50<U> other;
    };
    Alloc_0048bd50() {}  // src: LIB
    template <typename U> Alloc_0048bd50(const Alloc_0048bd50<U>&) {}  // src: LIB
    T* allocate(size_t uiCount) { return AllocateBlock_0048bd50<T>(uiCount); }  // src: LIB
    void deallocate(T* pBlock, size_t) { FreeBlock_0048bd50(pBlock); }  // src: LIB
};

// The same for the arrays, never in line.
// src: GUESS (confidence: medium)
template <typename T>
__declspec(noinline) void FreeArray_0048bd50(T* pBlock)
{
    if (!TryFreeSmallObject_0045dc20(pBlock))
        _aligned_free(pBlock);
}

// src: GUESS (confidence: low)
class Id_0048bd50
{
public:
    virtual void v00();          // src: GUESS (confidence: low)
    virtual int Get();           // src: GUESS (confidence: low)
    virtual void Set(int iId);   // src: GUESS (confidence: low)
};
// Something that can be registered.
// src: GUESS (confidence: low)
class Item_0048bd50
{
public:
    virtual void v00();        // src: GUESS (confidence: low)
    virtual void v01();        // src: GUESS (confidence: low)
    virtual void* Delete(unsigned int uiFlags);  // src: GUESS (confidence: low)
    virtual void v03();        // src: GUESS (confidence: low)
    virtual float GetOrder();  // src: GUESS (confidence: low)

    Id_0048bd50 m_kId;  // src: GUESS (confidence: low)
};
// The objects by their numbers.
// src: GUESS (confidence: low)
typedef stdext::hash_map<int, Item_0048bd50*, stdext::hash_compare<int, std::less<int> >,
    Alloc_0048bd50<std::pair<const int, Item_0048bd50*> > >
    ItemMap_0048bd50;
// src: LIB
typedef std::vector<Item_0048bd50*, Alloc_0048bd50<Item_0048bd50*> > ItemVector_0048bd50;
// src: LIB
typedef stdext::_Hash<stdext::_Hmap_traits<int, Item_0048bd50*, stdext::hash_compare<int, std::less<int> >,
    Alloc_0048bd50<std::pair<const int, Item_0048bd50*> >, false> >
    ItemHash_0048bd50;
// src: LIB
typedef std::list<std::pair<const int, Item_0048bd50*>, Alloc_0048bd50<std::pair<const int,
    Item_0048bd50*> > >::iterator
    Place_0048bd50;
// src: LIB
template <>
inline Place_0048bd50* Alloc_0048bd50<Place_0048bd50>::allocate(size_t uiCount)
{
    return AllocateArray_0048bd50<Place_0048bd50>(uiCount);
}
// src: LIB
template <>
inline void Alloc_0048bd50<Place_0048bd50>::deallocate(Place_0048bd50* pkBlock, size_t)
{
    FreeArray_0048bd50(pkBlock);
}
// src: LIB
template <>
inline Item_0048bd50** Alloc_0048bd50<Item_0048bd50*>::allocate(size_t uiCount)
{
    return AllocateArray_0048bd50<Item_0048bd50*>(uiCount);
}
// src: LIB
template <>
inline void Alloc_0048bd50<Item_0048bd50*>::deallocate(Item_0048bd50** ppkBlock, size_t)
{
    FreeArray_0048bd50(ppkBlock);
}
// The bucket of a number. Built elsewhere in the game, so this is only declared here.
// src: LIB [0x0048c1b0]
template <> __declspec(noalias) ItemHash_0048bd50::size_type ItemHash_0048bd50::_Hashval(const int& iKey) const;

// src: GUESS (confidence: low)
class Object_0048bd50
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
    virtual Item_0048bd50* Find(int iId) const;
    // Takes an object out and deletes it.
    // src: GUESS (confidence: low) [0x0048bd50]
    void Unregister(int iId);

    ItemMap_0048bd50 m_kItems;      // +0x04, src: GUESS (confidence: low)
    ItemVector_0048bd50 m_kSorted;  // +0x30, src: GUESS (confidence: low)
    char* m_pszName;                // +0x40, src: GUESS (confidence: low)
    int m_iNextId;                  // +0x44, src: GUESS (confidence: low)
};
// Erases a part of a vector of pointers (see f_0048c000.cpp).
// src: GUESS (confidence: low)
struct Where_0048bd50
{
    // src: GUESS (confidence: low)
    Where_0048bd50(int* pWhere) : m_pWhere(pWhere) {}

    int* m_pWhere;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Pointers_0048bd50
{
    // src: LIB [0x0048c000]
    Where_0048bd50 __stdcall EraseRange(int* pFirst, int* pLast);
};

void Object_0048bd50::Unregister(int iId)
{
    ItemMap_0048bd50::iterator itItem = m_kItems.find(iId);
    if (itItem != m_kItems.end())
    {
        ItemVector_0048bd50::iterator itLast = std::remove(m_kSorted.begin(), m_kSorted.end(), itItem->second);
        ItemVector_0048bd50::iterator itEnd = m_kSorted.end();
        if (itLast != itEnd)
            ((Pointers_0048bd50*)&m_kSorted)->EraseRange((int*&)itLast, (int*&)itEnd);
        if (itItem->second)
            itItem->second->Delete(1);
        m_kItems.erase(itItem);
    }
}

// Finds an object and takes one out, as other users of the table do.
// src: GUESS (confidence: low)
void Use_0048bd50(ItemMap_0048bd50* pkItems, int iId)
{
    ItemMap_0048bd50::iterator itItem = pkItems->find(iId);
    if (itItem != pkItems->end())
        pkItems->erase(itItem);
}
#pragma comment(linker, "/include:?Use_0048bd50@@YAXPAV?$hash_map@HPAVItem_0048bd50@@V?$hash_compare@HU?$less@H@std@@@stdext@@V?$Alloc_0048bd50@U?$pair@$$CBHPAVItem_0048bd50@@@std@@@@@stdext@@H@Z")
#pragma comment(linker, "/include:?Unregister@Object_0048bd50@@QAEXH@Z")
