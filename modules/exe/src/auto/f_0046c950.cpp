// c5d-cflags: -/EHsc
// c5d-review: the exported caller only stands in for a real one: it has an 8-byte aligned frame (from a local that is
// never read), and the linker pads this function for it. #pragma comment keeps the function's ordinary convention.
// Deletes a file's job that reads and writes through a buffer: waits until it is done and frees the buffer.
#include <stdlib.h>

// src: GUESS (confidence: low) [0x0045dc20]
bool TryFreeSmallObject_0045dc20(void* p);

// The FireWorks free, inlined: small-object blocks go back to their allocator, the rest to free().
// src: GUESS (confidence: low)
__forceinline void FireFree_0046c950(void* p)
{
    if (!TryFreeSmallObject_0045dc20(p))
        free(p);
}

// src: GUESS (confidence: low)
struct File_0046c950
{
    char m_ac000[0x228]; // src: GUESS (confidence: low)
    int m_iMode;         // +0x228, src: GUESS (confidence: low)
};

// src: GUESS (confidence: low) [0x00a1a708]
class JobBase_0046c950
{
public:
    virtual void Delete() = 0;              // src: GUESS (confidence: low)
    virtual void Reset() = 0;               // src: GUESS (confidence: low)
    // src: GUESS (confidence: low)
    virtual ~JobBase_0046c950() {}
    virtual int Finish() = 0;               // src: GUESS (confidence: low)
    virtual int Read(void*, unsigned int) = 0;        // src: GUESS (confidence: low)
    virtual int Write(const void*, unsigned int) = 0; // src: GUESS (confidence: low)
    virtual unsigned int WriteOut() = 0;    // +0x18, src: GUESS (confidence: low)

    int m_ai04[4];           // src: GUESS (confidence: low)
    unsigned int m_uiLeft;   // +0x14, src: GUESS (confidence: low)
    File_0046c950* m_pkFile; // +0x18, src: GUESS (confidence: low)
};

// src: GUESS (confidence: low) [0x00a1a748]
class Job_0046c950 : public JobBase_0046c950
{
public:
    // src: GUESS (confidence: low) [0x0046c950]
    void* DeletingDestructor(unsigned int uiFlags);
    // src: GUESS (confidence: low)
    __forceinline ~Job_0046c950()
    {
        WriteRest();
        FireFree_0046c950(m_pBuffer);
        m_pBuffer = 0;
    }
    virtual void Delete();               // src: GUESS (confidence: low)
    virtual void Reset();                // src: GUESS (confidence: low)
    virtual int Finish();                // src: GUESS (confidence: low)
    virtual int Read(void*, unsigned int);        // src: GUESS (confidence: low)
    virtual int Write(const void*, unsigned int); // src: GUESS (confidence: low)
    virtual unsigned int WriteOut();     // src: GUESS (confidence: low)
    // The body of Finish: writes what is left in the buffer, or reads on.
    // src: GUESS (confidence: low)
    __forceinline int WriteRest()
    {
        if (m_pkFile->m_iMode == 2)
        {
            const unsigned int uiLeft = m_uiLeft;
            if (WriteOut() != uiLeft)
                return 9;
        }
        else
            WriteOut();
        return 0;
    }

    char* m_pBuffer; // +0x1c, src: GUESS (confidence: low)
};

void* Job_0046c950::DeletingDestructor(unsigned int uiFlags)
{
    this->Job_0046c950::~Job_0046c950();
    if (uiFlags & 1)
        FireFree_0046c950(this);
    return this;
}
#pragma comment(linker, "/include:?DeletingDestructor@Job_0046c950@@QAEPAXI@Z")

// src: GUESS (confidence: low)
__declspec(dllexport) void* DeleteCaller_0046c950(Job_0046c950* pkJob, unsigned int uiFlags)
{
    __declspec(align(8)) int iUnused = 0;
    return pkJob->DeletingDestructor(uiFlags);
}
