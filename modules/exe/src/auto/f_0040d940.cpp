// c5d-cflags: -/EHsc +/Oy- +/GS-
// c5d-review: AlignCallers stands for the block allocator's free function, which wants an 8-byte aligned stack; the linker drops the
// call but lines up the callers' frames as in the original. StandIn is only a caller with an aligned stack. The #pragma comment lines
// keep the three library functions with their ordinary arguments; deallocate is __declspec(noinline) because the original calls it.
// std::vector::_Insert_n (insert a count of copies of one value) for a vector of strings.
// The copy, move and fill helpers are shared with other element types and built in their own files.
#include <stdlib.h>
#include <string>
#include <vector>

// src: GUESS (confidence: medium) [0x0045dc20]
bool TryFreeSmallObject_0045dc20(void* pBlock);

// src: GUESS (confidence: low)
inline void AlignFrame_0040d940()
{
    __declspec(align(8)) int iUnused = 0;
}
// src: GUESS (confidence: low)
static __declspec(noinline) void AlignCallers_0040d940(void*)
{
    AlignFrame_0040d940();
}

// src: GUESS (confidence: low)
struct Elem_0040d940
{
    std::string m_sText;  // src: GUESS (confidence: low)
};

// The elements are moved by swapping, as the library does for std::string.
// src: LIB
template <> struct std::_Move_operation_category<Elem_0040d940> { typedef std::_Swap_move_tag _Move_cat; };
// src: LIB
template <> __declspec(noinline) void std::allocator<Elem_0040d940>::deallocate(Elem_0040d940* pBlock, size_type)
{
    AlignCallers_0040d940(pBlock);
    if (!TryFreeSmallObject_0045dc20(pBlock))
        free(pBlock);
}

// Built in other files, so these are only declared here.
// src: LIB [0x0040e540]
template <> Elem_0040d940* std::_Allocate<Elem_0040d940>(size_t, Elem_0040d940*);
// src: LIB [0x00415aa0]
template <> void std::vector<Elem_0040d940>::_Xlen();
// src: LIB [0x0040d910]
template <> void std::vector<Elem_0040d940>::_Destroy(Elem_0040d940*, Elem_0040d940*);
// src: LIB [0x0040d600]
template <> Elem_0040d940* std::vector<Elem_0040d940>::_Ufill(Elem_0040d940*, size_type, const Elem_0040d940&);
// src: LIB [0x0040ec90]
template <> Elem_0040d940* std::_Uninit_move<Elem_0040d940*, Elem_0040d940*,
    std::allocator<Elem_0040d940> >(Elem_0040d940*, Elem_0040d940*, Elem_0040d940*, std::allocator<Elem_0040d940>&,
                                    std::_Swap_move_tag, std::_Range_checked_iterator_tag);
// src: LIB [0x0040e5f0]
template <> void std::fill<Elem_0040d940*, Elem_0040d940>(Elem_0040d940*, Elem_0040d940*, const Elem_0040d940&);
// src: LIB [0x0040e620]
template <> Elem_0040d940* stdext::_Unchecked_move_backward<Elem_0040d940*, Elem_0040d940*>(Elem_0040d940*,
        Elem_0040d940*, Elem_0040d940*);

typedef std::vector<Elem_0040d940> Strings_0040d940;
// src: GUESS (confidence: low)
void StandIn_0040d940(Strings_0040d940* pk, Elem_0040d940* pkValue)
{
    __declspec(align(8)) int iUnused = 0;
    pk->insert(pk->begin(), *pkValue);
}
#pragma comment(linker, "/include:?StandIn_0040d940@@YAXPAV?$vector@UElem_0040d940@@V?$allocator@UElem_0040d940@@@std@@@std@@PAUElem_0040d940@@@Z")
#pragma comment(linker, "/include:?_Insert_n@?$vector@UElem_0040d940@@V?$allocator@UElem_0040d940@@@std@@@std@@IAEXV?$_Vector_const_iterator@UElem_0040d940@@V?$allocator@UElem_0040d940@@@std@@@2@IABUElem_0040d940@@@Z")
#pragma comment(linker, "/include:?deallocate@?$allocator@UElem_0040d940@@@std@@QAEXPAUElem_0040d940@@I@Z")
#pragma comment(linker, "/include:??$_Umove@PAUElem_0040d940@@@?$vector@UElem_0040d940@@V?$allocator@UElem_0040d940@@@std@@@std@@IAEPAUElem_0040d940@@PAU2@00@Z")
