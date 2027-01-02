// c5d-cflags: -/EHsc -/GL
// std::_Tree::insert with a position hint: when the value belongs right before or after the hint (or the tree
// is empty, or the hint is at an end), it is linked in there; otherwise the plain insert of one value does it.
#include <set>

// src: GUESS (confidence: low)
struct Value_00788990
{
    // src: GUESS (confidence: low)
    bool operator<(const Value_00788990& kOther) const { return (unsigned int)m_ai[0] < (unsigned int)kOther.m_ai[0]; }
    int m_ai[66];
};

// The set's traits, under a short name.
// src: GUESS (confidence: low)
struct Traits_0078a7b0 : public std::_Tset_traits<Value_00788990, std::less<Value_00788990>,
    std::allocator<Value_00788990>, false>
{
    // src: LIB
    Traits_0078a7b0(key_compare kLess, allocator_type kAllocator)
        : std::_Tset_traits<Value_00788990, std::less<Value_00788990>, std::allocator<Value_00788990>, false>(kLess,
              kAllocator) {}
};
// src: LIB
typedef std::_Tree<Traits_0078a7b0> Tree_0078a7b0;

// Compiled in another file.
// src: LIB [0x00788990]
template <> Tree_0078a7b0::iterator Tree_0078a7b0::_Insert(bool, _Nodeptr, const value_type&);

// Built in its own file as well.
// src: LIB [0x0078a440]
template <> std::pair<Tree_0078a7b0::iterator, bool> Tree_0078a7b0::insert(const value_type&);

// src: LIB [0x0078a7b0]
template Tree_0078a7b0::iterator Tree_0078a7b0::insert(const_iterator, const value_type&);
