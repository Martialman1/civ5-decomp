// c5d-cflags: -/EHsc -/GL -/arch:SSE2 +/arch:SSE
// Copies the elements that another object keeps in a list.
#include <list>
#include <vector>

// src: GUESS (confidence: low)
struct Elem_006c6cb0
{
    // src: GUESS (confidence: low)
    Elem_006c6cb0() {}
    // src: GUESS (confidence: low)
    Elem_006c6cb0(const Elem_006c6cb0& kOther)
    {
        m_ai[0] = kOther.m_ai[0];
        m_ai[1] = kOther.m_ai[1];
        m_ai[2] = kOther.m_ai[2];
        m_ai[3] = kOther.m_ai[3];
    }

    int m_ai[4];
};

// src: GUESS (confidence: low) [0x0045e060]
void FStringFree(void* pBlock);

// The standard allocator, except that it frees through the game's own function.
// src: GUESS (confidence: low)
template <class T> class Allocator_006c6cb0 : public std::allocator<T>
{
public:
    // src: GUESS (confidence: low)
    template <class U> struct rebind
    {
        typedef Allocator_006c6cb0<U> other;
    };

    // src: GUESS (confidence: low)
    __forceinline Allocator_006c6cb0() {}
    // src: GUESS (confidence: low)
    template <class U> __forceinline Allocator_006c6cb0(const Allocator_006c6cb0<U>&) {}
    // src: GUESS (confidence: low)
    __forceinline void deallocate(T* pBlock, size_t) { FStringFree(pBlock); }
};

typedef std::list<Elem_006c6cb0, Allocator_006c6cb0<Elem_006c6cb0> > List_006c6e80;
typedef std::vector<Elem_006c6cb0, Allocator_006c6cb0<Elem_006c6cb0> > Vector_006c6e80;

// src: GUESS (confidence: low)
class RefObject_006c69b0
{
public:
    // src: GUESS (confidence: low) [0x006c6e80]
    RefObject_006c69b0(List_006c6e80& kElems);
    virtual void Unk00();
private:
    int m_iRefs;  // src: GUESS (confidence: low)
    Vector_006c6e80 m_kElems;  // src: GUESS (confidence: low)
    int m_i18;  // src: GUESS (confidence: low)
};

RefObject_006c69b0::RefObject_006c69b0(List_006c6e80& kElems) : m_iRefs(1), m_kElems(kElems.begin(), kElems.end()),
    m_i18(-1)
{
}
