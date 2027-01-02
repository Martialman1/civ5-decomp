// c5d-cflags: -/EHsc +/Oy- +/GS-   (this area of the exe keeps frame pointers and has no exception or buffer checks)
// c5d-review: #pragma comment keeps the deleting destructor, which only a function table uses.
// Deleting destructor of the reader of packed files; the reader itself is in f_0041b340.cpp.
#include <stdlib.h>

// src: GUESS (confidence: medium) [0x0045dc20]
bool TryFreeSmallObject_0045dc20(void* pBlock);

// src: GUESS (confidence: medium)
class ArchiveReader_0041aed0
{
public:
    // src: GUESS (confidence: medium) [0x0041afe0]
    bool Close();
};

// src: GUESS (confidence: medium)
class ArchiveReader_0041ae90
{
public:
    // src: GUESS (confidence: medium)
    virtual ~ArchiveReader_0041ae90() { ((ArchiveReader_0041aed0*)this)->Close(); }
    // src: GUESS (confidence: medium)
    static void operator delete(void* pBlock)
    {
        if (!TryFreeSmallObject_0045dc20(pBlock))
            free(pBlock);
    }
    // src: GUESS (confidence: medium) [0x0041ae90]
    void* DeletingDestructor(unsigned int uiFlags);
};

void* ArchiveReader_0041ae90::DeletingDestructor(unsigned int uiFlags)
{
    this->ArchiveReader_0041ae90::~ArchiveReader_0041ae90();
    if (uiFlags & 1)
        operator delete(this);
    return this;
}
#pragma comment(linker, "/include:?DeletingDestructor@ArchiveReader_0041ae90@@QAEPAXI@Z")
