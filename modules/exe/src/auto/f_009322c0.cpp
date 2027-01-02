// c5d-cflags: -/EHsc
// Start-up code of a static object: makes the head node of its list and registers the function that frees it at exit.
// src: LIB
extern "C" int __cdecl atexit(void(__cdecl* pfnFunction)());
#include <new>

// A list node (std::list).
// src: GUESS (confidence: low)
struct ListNode_009322c0
{
    ListNode_009322c0* _Next;  // src: LIB
    ListNode_009322c0* _Prev;  // src: LIB
    int m_aiValue[4];     // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x009380a0]
void __cdecl Destroy_009380a0();
// src: GUESS (confidence: low)
struct StaticList_009322c0
{
    // src: GUESS (confidence: low)
    __forceinline StaticList_009322c0()
    {
        ListNode_009322c0* pkNode = (ListNode_009322c0*)operator new(sizeof(ListNode_009322c0));
        new (&pkNode->_Next) ListNode_009322c0*(pkNode);
        new (&pkNode->_Prev) ListNode_009322c0*(pkNode);
        m_pkHead = pkNode;
        m_ui4 = 0;
        atexit(Destroy_009380a0);
    }
    ListNode_009322c0* m_pkHead;  // src: GUESS (confidence: low)
    unsigned int m_ui4;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
StaticList_009322c0 g_kList_02c635c0;
