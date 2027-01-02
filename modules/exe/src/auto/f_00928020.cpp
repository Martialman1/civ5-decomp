// c5d-cflags: -/EHsc
// Start-up code of a static object: makes the head node of its list and registers the function that frees it at exit.
// src: LIB
extern "C" int __cdecl atexit(void(__cdecl* pfnFunction)());
#include <new>

// A list node (std::list).
// src: GUESS (confidence: low)
struct ListNode_00928020
{
    ListNode_00928020* _Next;  // src: LIB
    ListNode_00928020* _Prev;  // src: LIB
    int m_aiValue[3];     // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x00936a60]
void __cdecl Finish_00936a60();
// src: GUESS (confidence: low)
struct StaticList_00928020
{
    // src: GUESS (confidence: low)
    __forceinline StaticList_00928020()
    {
        ListNode_00928020* pkNode = (ListNode_00928020*)operator new(sizeof(ListNode_00928020));
        new (&pkNode->_Next) ListNode_00928020*(pkNode);
        new (&pkNode->_Prev) ListNode_00928020*(pkNode);
        m_pkHead = pkNode;
        m_ui4 = 0;
        m_ui8 = 0;
        atexit(Finish_00936a60);
    }
    ListNode_00928020* m_pkHead;  // src: GUESS (confidence: low)
    unsigned int m_ui4;  // src: GUESS (confidence: low)
    unsigned int m_ui8;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
StaticList_00928020 g_kList_06027854;
