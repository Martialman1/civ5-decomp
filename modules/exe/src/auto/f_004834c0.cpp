// c5d-cflags: -/EHsc
// c5d-review: the exported callers only stand in for the real ones; their aligned locals give the functions the padding for
// an 8-byte aligned stack that the original has.
// Opens a text file, by a narrow or a wide name, and finds out (or writes) how its characters are stored.

// src: GUESS (confidence: low)
class IFileSystem_00479980
{
public:
    virtual void Slot00(); // src: GUESS (confidence: low)
    virtual void Slot01(); // src: GUESS (confidence: low)
    virtual void Slot02(); // src: GUESS (confidence: low)
    virtual void Slot03(); // src: GUESS (confidence: low)
    virtual void Slot04(); // src: GUESS (confidence: low)
    virtual void Slot05(); // src: GUESS (confidence: low)
    virtual void Slot06(); // src: GUESS (confidence: low)
    virtual void Slot07(); // src: GUESS (confidence: low)
    virtual bool ExistsWide(const wchar_t* wszName); // +0x20, src: GUESS (confidence: low)
    virtual bool Exists(const char* szName); // +0x24, src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x00486930]
IFileSystem_00479980* GetFileSystem_00486930();

// src: GUESS (confidence: low)
class File_0045a220
{
public:
    // src: GUESS (confidence: low) [0x00461c10]
    int Open(const char* szName, int iMode, int iFlags, int iShare);
    // src: GUESS (confidence: low) [0x00461dd0]
    int Open(const wchar_t* wszName, int iMode, int iFlags, int iShare);
};
// src: GUESS (confidence: low)
class TextFile_00483610
{
public:
    // src: GUESS (confidence: medium) [0x00483610]
    void Start(bool bWrite, int iEncoding);
};

// src: GUESS (confidence: low)
class TextOpener_004834c0 : public TextFile_00483610
{
public:
    // src: GUESS (confidence: low) [0x004834c0]
    int Open(const char* szName, int iMode, unsigned int uiFlags, int iShare);
    // src: GUESS (confidence: low) [0x00483540]
    int OpenWide(const wchar_t* wszName, int iMode, unsigned int uiFlags, int iShare);
};

int TextOpener_004834c0::Open(const char* szName, int iMode, unsigned int uiFlags, int iShare)
{
    const bool bWrite = iMode == 2 || (iMode == 3 && !GetFileSystem_00486930()->Exists(szName));
    const int iError = ((File_0045a220*)this)->Open(szName, iMode, uiFlags, iMode != 1 ? iShare : 0);
    if (iError == 0)
        Start(bWrite, (uiFlags >> 5) & 1);
    return iError;
}

int TextOpener_004834c0::OpenWide(const wchar_t* wszName, int iMode, unsigned int uiFlags, int iShare)
{
    const bool bWrite = iMode == 2 || (iMode == 3 && !GetFileSystem_00486930()->ExistsWide(wszName));
    const int iError = ((File_0045a220*)this)->Open(wszName, iMode, uiFlags, iMode != 1 ? iShare : 0);
    if (iError == 0)
        Start(bWrite, (uiFlags >> 5) & 1);
    return iError;
}
#pragma comment(linker, "/include:?Open@TextOpener_004834c0@@QAEHPBDHIH@Z")
#pragma comment(linker, "/include:?OpenWide@TextOpener_004834c0@@QAEHPB_WHIH@Z")

// src: GUESS (confidence: low)
__declspec(dllexport) int OpenCaller_004834c0(TextOpener_004834c0* pkFile, const char* szName, const wchar_t* wszName)
{
    __declspec(align(8)) int iUnused = 0;
    return pkFile->Open(szName, 1, 0, 0) + pkFile->OpenWide(wszName, 1, 0, 0);
}
