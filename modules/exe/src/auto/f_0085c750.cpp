// c5d-cflags: -/EHsc -/GL
// Changes the detail level of an effect: the emitters of the old level are taken out and those of the new one put in.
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
struct EmitterGroup_00800290;
// src: GUESS (confidence: low)
struct EmitterOwner_007fa630;
// src: GUESS (confidence: low)
struct ListOwner_0080ad70;
// src: GUESS (confidence: low) [0x00800290]
void AddEmitterGroup_00800290(EmitterGroup_00800290* pkGroup, EmitterOwner_007fa630* pkOwner);
// src: GUESS (confidence: low) [0x00800350]
void RemoveEmitterGroup_00800350(EmitterGroup_00800290* pkGroup, ListOwner_0080ad70** ppkOwner);
// src: GUESS (confidence: low)
struct Emitter_0085c750
{
    EmitterGroup_00800290* m_pkGroup;  // src: GUESS (confidence: low)
    int m_i04;  // src: GUESS (confidence: low)
    int m_i08;  // src: GUESS (confidence: low)
    unsigned int m_uiLevel;  // src: GUESS (confidence: low)
    int m_i10;  // src: GUESS (confidence: low)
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
    __forceinline iterator begin() { return iterator(m_uiFirst, this); }
    // src: GUESS (confidence: low)
    __forceinline iterator end() { return iterator(ANCHOR_NODE_INDEX, this); }
    // src: GUESS (confidence: low)
    __forceinline unsigned int GetFirst() const { return m_uiFirst; }
    // src: GUESS (confidence: low)
    __forceinline unsigned int GetNext(unsigned int ui)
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
typedef FFastAllocator<MultiListNodePolicy<Emitter_0085c750>, false> Pool_0085c750;
typedef FCustomList_Core<MultiListNodePolicy<Emitter_0085c750>, Pool_0085c750,
    FCustomList_Tail_Member<Pool_0085c750> > List_0085c750;
// src: GUESS (confidence: low)
class Owner_0085c400
{
public:
    // src: GUESS (confidence: low) [0x0085c400]
    void RemoveEmpty();
    // src: GUESS (confidence: low) [0x0085c750]
    void SetLevel(unsigned int uiLevel);

private:
    // src: GUESS (confidence: low)
    __forceinline void SetNow(unsigned int ui) { m_uiLevel = ui; }
    char m_ac00[0x10];  // src: GUESS (confidence: low)
    EmitterOwner_007fa630* m_pkOwner;  // src: GUESS (confidence: low), +0x10
    char m_ac14[0x148];  // src: GUESS (confidence: low)
    List_0085c750 m_kEmitters;  // src: GUESS (confidence: low), +0x15c
    // src: GUESS (confidence: low)
    char m_ac17c[0x208 - 0x15c - sizeof(List_0085c750)];
    unsigned int m_uiLevel;   // src: GUESS (confidence: low), +0x208
    unsigned int m_uiLevels;  // src: GUESS (confidence: low), +0x20c
};

void Owner_0085c400::SetLevel(unsigned int uiLevel)
{
    if (m_uiLevel != uiLevel && uiLevel < m_uiLevels)
    {
        List_0085c750::iterator it;
        for (it = m_kEmitters.begin(); it != m_kEmitters.end(); ++it)
        {
            Emitter_0085c750& kEmitter = (*it).data;
            if (kEmitter.m_uiLevel == m_uiLevel)
                RemoveEmitterGroup_00800350(kEmitter.m_pkGroup, (ListOwner_0080ad70**)m_pkOwner);
            else if (kEmitter.m_uiLevel == uiLevel)
                AddEmitterGroup_00800290(kEmitter.m_pkGroup, m_pkOwner);
        }
        RemoveEmpty();
        m_uiLevel = uiLevel;
    }
}
