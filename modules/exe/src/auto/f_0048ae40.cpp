// c5d-cflags: -/EHsc +/GS-
// c5d-review: #pragma comment keeps the deleting destructor, which only a function table uses; __declspec(noinline) says that the
// original calls the function that empties the list.
// Deleting destructor of a list that owns its objects.
#include <malloc.h>
#include <stdlib.h>
#include <vector>

// src: GUESS (confidence: medium) [0x0045dc20]
bool TryFreeSmallObject_0045dc20(void* pBlock);

// The game's allocator for the library's containers; it frees what _aligned_malloc gave.
// src: GUESS (confidence: low)
template <typename T>
class Allocator_0048ae40 : public std::allocator<T>
{
public:
    // src: LIB
    template <typename U> struct rebind { typedef Allocator_0048ae40<U> other; };
    // src: LIB
    Allocator_0048ae40() {}
    // src: LIB
    template <typename U> Allocator_0048ae40(const Allocator_0048ae40<U>&) {}
    // src: GUESS (confidence: low)
    __forceinline void deallocate(T* pkBlock, size_t)
    {
        if (!TryFreeSmallObject_0045dc20(pkBlock))
            _aligned_free(pkBlock);
    }
};

// src: GUESS (confidence: low)
class Item_0048ae40
{
public:
    // src: GUESS (confidence: low)
    virtual void Slot00();
    // src: GUESS (confidence: low)
    virtual void Slot01();
    // src: GUESS (confidence: low)
    virtual ~Item_0048ae40();
};

// A list of objects that the list deletes.
// src: GUESS (confidence: low)
class ItemList_0048ae40
{
public:
    // src: GUESS (confidence: low)
    virtual __forceinline ~ItemList_0048ae40() { DeleteAll(); }
    // src: GUESS (confidence: low) [0x0048b230]
    void DeleteAll();
    // src: GUESS (confidence: low)
    static void operator delete(void* pBlock)
    {
        if (!TryFreeSmallObject_0045dc20(pBlock))
            free(pBlock);
    }
    // src: GUESS (confidence: low) [0x0048ae40]
    void* DeletingDestructor(unsigned int uiFlags);

    typedef std::vector<Item_0048ae40*, Allocator_0048ae40<Item_0048ae40*> > Items;
    Items m_kItems; // src: GUESS (confidence: low)
};

__declspec(noinline) void ItemList_0048ae40::DeleteAll()
{
    for (Items::iterator it = m_kItems.begin(); it != m_kItems.end(); ++it)
        delete *it;
    m_kItems.clear();
}

void* ItemList_0048ae40::DeletingDestructor(unsigned int uiFlags)
{
    this->ItemList_0048ae40::~ItemList_0048ae40();
    if (uiFlags & 1)
        operator delete(this);
    return this;
}
#pragma comment(linker, "/include:?DeletingDestructor@ItemList_0048ae40@@QAEPAXI@Z")
