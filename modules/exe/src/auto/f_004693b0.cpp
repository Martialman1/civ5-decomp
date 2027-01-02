// c5d-cflags: -/EHsc -/GL
// c5d-review: volatile stands for TBB's atomic pointer.
// Empties a tbb::concurrent_vector for good: destroys what it holds, gives the segments back and then the table of
// segments, if that isn't the small one inside the vector.
#include <stdlib.h>

// src: GUESS (confidence: medium) [0x00429920]
void NoOp_007c3940();
// src: GUESS (confidence: medium) [0x00b42424]
extern void (*g_pfnFree_00401990)(void*);

// The allocator keeps the block's own start in front of it; an odd one came from malloc.
// src: LIB (TBB NFS_Free)
__forceinline void NfsFree_004693b0(void* p)
{
    if (p)
    {
        unsigned int uiBase = ((unsigned int*)p)[-1];
        if (uiBase & 1)
            free((void*)(uiBase - 1));
        else
            g_pfnFree_00401990((void*)uiBase);
    }
}

// src: LIB (TBB concurrent_vector_base_v3)
class VectorBase_004093b0
{
public:
    // Destroys the elements; the number of segments that were in use.
    // src: LIB [0x00402410]
    unsigned int internal_clear(void (*pfnDestroy)());
    // src: LIB
    __forceinline void FreeTable()
    {
        void** s = my_segment;
        if (s != my_storage)
        {
            for (unsigned int i = 0; i < 3; i++)
                my_storage[i] = 0;
            my_segment = my_storage;
            NfsFree_004693b0(s);
        }
    }

    void* vector_allocator_ptr;   // src: LIB
    unsigned int my_first_block;  // src: LIB
    unsigned int my_early_size;   // src: LIB
    void** volatile my_segment;   // src: LIB
    void* my_storage[3];          // src: LIB
};
// src: GUESS (confidence: low)
class BlockTable_004698c0
{
public:
    // src: GUESS (confidence: low) [0x004698c0]
    void Release(void** ppTable, unsigned int uiSegments, unsigned int uiFirstBlock);
};
// src: GUESS (confidence: low)
class First_00469270 : public BlockTable_004698c0
{
public:
    // src: GUESS (confidence: low) [0x004693b0]
    void Clear();

private:
    int m_i0;                     // src: GUESS (confidence: low)
    VectorBase_004093b0 m_kBase;  // +0x04, src: LIB
};

void First_00469270::Clear()
{
    void** table = m_kBase.my_segment;
    Release(table, m_kBase.internal_clear(NoOp_007c3940), m_kBase.my_first_block);
    m_kBase.FreeTable();
}
