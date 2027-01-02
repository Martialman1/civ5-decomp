// c5d-cflags: -/EHsc -/GL +/Oy-
// Deletes an installed mod from the mods database and the disk.

namespace Database { class Connection; }

// src: GUESS (confidence: low)
class ModPathFilter_00410030
{
public:
    // src: GUESS (confidence: low) [0x00410030]
    static bool __stdcall DeleteMod(ModPathFilter_00410030* pFilter, const Database::Connection* pDb,
                                    const char* szModID, int iVersion);
};

// src: GUESS (confidence: low)
struct ModsDatabase_004101a0
{
    char m_ac00[0x3c];      // src: GUESS (confidence: low)
    char m_acConnection[4]; // +0x3c, src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class InstalledMods_004101a0
{
public:
    // src: GUESS (confidence: low) [0x004101a0]
    bool DeleteMod(const char* szMod, int iVersion, bool bUserData);

    char m_ac00[0x4c];                      // src: GUESS (confidence: low)
    ModsDatabase_004101a0* m_pModsDatabase; // +0x4c, src: GUESS (confidence: low)
};

bool InstalledMods_004101a0::DeleteMod(const char* szMod, int iVersion, bool)
{
    ModsDatabase_004101a0* const pkDatabase = m_pModsDatabase;
    return ModPathFilter_00410030::DeleteMod((ModPathFilter_00410030*)this,
                                             (const Database::Connection*)pkDatabase->m_acConnection, szMod, iVersion);
}
