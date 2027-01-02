// c5d-cflags: -/EHsc -/GL
// Removes the current item's node from the object's list, if it's in it.
#include <iterator>
#define ANCHOR_NODE_INDEX 0x0fffffff
// src: GUESS (confidence: low)
template <class T, bool bPODType = false> class FFastAllocator
{
public:
    // src: GUESS (confidence: low)
    __forceinline T& operator[](unsigned int ui) { return m_pkData[ui]; }
    unsigned int m_uiFirstEmpty;  // src: GUESS (confidence: low)
    unsigned int m_uiSize;  // src: GUESS (confidence: low)
    T* m_pkData;  // src: GUESS (confidence: low)
    unsigned int m_uiCurrSize;  // src: GUESS (confidence: low)
    unsigned int m_uiCurrMaxSize;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
template <class T> struct MultiListNodePolicy
{
    // src: GUESS (confidence: low)
    __forceinline unsigned int LIST_GetNext() const { return m_uiNext; }
    unsigned int m_uiNext;  // src: GUESS (confidence: low)
    unsigned int m_uiPrevious : 31;  // src: GUESS (confidence: low)
    unsigned int m_bValid : 1;  // src: GUESS (confidence: low)
    T data;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Item_00780570
{
    int m_i00;  // src: GUESS (confidence: low)
    int m_iItem;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class PooledList_0077d5c0
{
public:
    // src: GUESS (confidence: low) [0x0077d5c0]
    void Erase(unsigned int uiFirst, unsigned int uiLast);
};
// src: GUESS (confidence: low)
template <class T_ALLOCATOR> class FCustomList_Tail_Member
{
public:
    // src: GUESS (confidence: low)
    __forceinline T_ALLOCATOR& get_allocator() { return m_kAllocator; }
protected:
    T_ALLOCATOR m_kAllocator;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
template <class LIST> class ListIteratorTail
{
public:
    // src: GUESS (confidence: low)
    __forceinline ListIteratorTail(LIST* pkList) : m_pkList(pkList) {}
    LIST* m_pkList;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
template <class LIST, class T> class ListIterator
    : public std::iterator<std::bidirectional_iterator_tag, T>, public ListIteratorTail<LIST>
{
public:
    // src: GUESS (confidence: low)
    __forceinline ListIterator(unsigned int uiAt, LIST* pkList) : m_uiAt(uiAt), ListIteratorTail<LIST>(pkList) {}
    // src: GUESS (confidence: low)
    __forceinline ListIterator() : m_uiAt(ANCHOR_NODE_INDEX), ListIteratorTail<LIST>(0) {}
    // src: GUESS (confidence: low)
    __forceinline ~ListIterator() {}
    // src: GUESS (confidence: low)
    __forceinline T& operator*() const { return this->m_pkList->get_allocator()[m_uiAt]; }
    // src: GUESS (confidence: low)
    __forceinline ListIterator& operator++()
    {
        m_uiAt = this->m_pkList->GetNext(m_uiAt);
        return *this;
    }
    // src: GUESS (confidence: low)
    bool operator!=(const ListIterator& k) const { return m_uiAt != k.m_uiAt; }
    unsigned int m_uiAt;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
template <class T, class T_ALLOCATOR, class TAIL> class FCustomList_Core : public TAIL
{
public:
    typedef ListIterator<FCustomList_Core, T> base_iterator;
    // src: GUESS (confidence: low)
    class iterator : public base_iterator
    {
    public:
        // src: GUESS (confidence: low)
        __forceinline iterator(unsigned int uiAt, FCustomList_Core* pkList) : base_iterator(uiAt, pkList) {}
        // src: GUESS (confidence: low)
        __forceinline iterator() {}
        // src: GUESS (confidence: low)
        __forceinline ~iterator() {}
        // src: GUESS (confidence: low)
        __forceinline T& operator*() const { return base_iterator::operator*(); }
    };
    // src: GUESS (confidence: low)
    __forceinline void erase(unsigned int ui) { ((PooledList_0077d5c0*)this)->Erase(ui,
            this->m_kAllocator[ui].m_uiNext); }
    // src: GUESS (confidence: low)
    __forceinline iterator begin() { return iterator(m_uiFirst, this); }
    // src: GUESS (confidence: low)
    __forceinline iterator end() { return iterator(ANCHOR_NODE_INDEX, this); }
    // src: GUESS (confidence: low)
    __forceinline unsigned int GetFirst() const { return m_uiFirst; }
    // src: GUESS (confidence: low)
    __forceinline unsigned int GetNext(const unsigned int& ui)
    {
        return ui == ANCHOR_NODE_INDEX ? m_uiFirst : this->m_kAllocator[ui].m_uiNext;
    }
    // src: GUESS (confidence: low)
    __forceinline void clear() { UnLink(m_uiFirst, ANCHOR_NODE_INDEX); }
protected:
    // src: GUESS (confidence: low)
    void UnLink(unsigned int uiFrom, unsigned int uiTo);
    unsigned int m_uiSize;  // src: GUESS (confidence: low)
    unsigned int m_uiFirst;  // src: GUESS (confidence: low)
    unsigned int m_uiLast;  // src: GUESS (confidence: low)
};
typedef FFastAllocator<MultiListNodePolicy<Item_00780570>, false> Pool_00780570;
typedef FCustomList_Core<MultiListNodePolicy<Item_00780570>, Pool_00780570,
    FCustomList_Tail_Member<Pool_00780570> > List_00780570;
// src: GUESS (confidence: low)
class Connection_00781fa0
{
public:
    // src: GUESS (confidence: low)
    void StopTracker_00780570(const char* szName);

private:
    char m_ac00[0xac];  // src: GUESS (confidence: low)
    List_00780570 m_kList;  // src: GUESS (confidence: low), +0xac
    int m_iCC;  // src: GUESS (confidence: low)
    int m_iCurrent;  // src: GUESS (confidence: low), +0xd0
};

void Connection_00781fa0::StopTracker_00780570(const char* szName)
{
    const int iCurrent = m_iCurrent;
    List_00780570& kList = m_kList;
    for (List_00780570::iterator it = kList.begin(); it != kList.end(); ++it)
    {
        if ((*it).data.m_iItem == iCurrent)
        {
            kList.erase(it.m_uiAt);
            return;
        }
    }
}
