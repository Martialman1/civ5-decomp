// c5d-cflags: -/EHsc
// Start-up code of a static object: makes the head node of its list and registers the function that frees it at exit.
// src: LIB
extern "C" int __cdecl atexit(void(__cdecl* pfnFunction)());
#include <new>

// A list node (std::list).
// src: GUESS (confidence: low)
struct ListNode_00927fe0
{
    ListNode_00927fe0* _Next;  // src: LIB
    ListNode_00927fe0* _Prev;  // src: LIB
    int m_aiValue[3];     // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x00936a50]
void __cdecl Finish_00936a50();
// src: GUESS (confidence: low)
struct StaticList_00927fe0
{
    // src: GUESS (confidence: low)
    __forceinline StaticList_00927fe0()
    {
        ListNode_00927fe0* pkNode = (ListNode_00927fe0*)operator new(sizeof(ListNode_00927fe0));
        new (&pkNode->_Next) ListNode_00927fe0*(pkNode);
        new (&pkNode->_Prev) ListNode_00927fe0*(pkNode);
        m_pkHead = pkNode;
        m_ui4 = 0;
        m_ui8 = 0;
        m_uic = 0;
        atexit(Finish_00936a50);
    }
    ListNode_00927fe0* m_pkHead;  // src: GUESS (confidence: low)
    unsigned int m_ui4;  // src: GUESS (confidence: low)
    unsigned int m_ui8;  // src: GUESS (confidence: low)
    unsigned int m_uic;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
StaticList_00927fe0 g_kList_06027840;
