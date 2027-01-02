// c5d-cflags: -/EHsc
// The path of one of the game's folders.

// src: GUESS (confidence: low)
class Folders_004964f0
{
public:
    // src: GUESS (confidence: low) [0x00477420]
    const wchar_t* GetFolder(int iFolder);
};

// src: GUESS (confidence: low)
struct EngineOwner_0076c1c0
{
    char m_pad00[0x30]; // src: GUESS (confidence: low)
    Folders_004964f0 m_kFolders; // +0x30, src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x00b49338]
extern EngineOwner_0076c1c0* g_pEngineOwner_0076c1c0;

// src: GUESS (confidence: low) [0x00496270]
const wchar_t* GetFolder_00496270(int iFolder)
{
    Folders_004964f0* pkFolders = &g_pEngineOwner_0076c1c0->m_kFolders;
    return pkFolders->GetFolder(iFolder);
}
