// c5d-cflags: -/EHsc +/GS- +/Oy-
// c5d-review: the exported caller only stands in for the real one (0x00414c10), so the linker picks the calling convention.
// Opens the mods database that a job names, and has its messages written to the log.
#include <windows.h>
#include <string>
#include "Database/Connection.h"

// Memory for a logger, from the game's own allocator.
// src: GUESS (confidence: low) [0x00414ae0]
void* AllocateLogger_00414ae0();

// Takes the messages of the mods database.
// src: GUESS (confidence: medium) [0x00a15fa0]
class DatabaseLogger_00409270 : public Database::IDatabaseLogger
{
public:
    // src: GUESS (confidence: low)
    __forceinline DatabaseLogger_00409270() {}
    // src: GUESS (confidence: low) [0x0040a700]
    virtual ~DatabaseLogger_00409270();
    // src: GUESS (confidence: low) [0x00414a80]
    virtual void LogMessage(const char* szMessage, int iLevel);
    // src: GUESS (confidence: low)
    static __forceinline void* operator new(size_t) { return AllocateLogger_00414ae0(); }
};

// What a job of the mod system works with.
// src: GUESS (confidence: low)
struct Job_00409270
{
    int m_i00;                 // src: GUESS (confidence: low)
    std::wstring m_kDatabase;  // +0x04, src: GUESS (confidence: medium)
};

// src: GUESS (confidence: low) [0x00409270]
bool OpenDatabase_00409270(Database::Connection& kDatabase, const Job_00409270* pkJob)
{
    char szPath[0x410] = { 0 };
    WideCharToMultiByte(CP_UTF8, 0, pkJob->m_kDatabase.c_str(), -1, szPath, sizeof(szPath), 0, 0);
    if (kDatabase.Open(szPath, 0x10002))
    {
        kDatabase.SetLogger(new DatabaseLogger_00409270);
        return true;
    }
    return false;
}

// src: GUESS (confidence: low)
__declspec(dllexport) int OpenCaller_00409270(const Job_00409270* const* ppkJobs)
{
    Database::Connection kDatabase;
    const Job_00409270* const pkJob = ppkJobs[1];
    return OpenDatabase_00409270(kDatabase, pkJob) ? 1 : 2;
}
