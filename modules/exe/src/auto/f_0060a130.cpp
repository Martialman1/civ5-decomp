// c5d-cflags: -/EHsc -/GL
// Renews the overlay lines of the first place that waits for it; when none waits any more, there is nothing left to do.

// src: GUESS (confidence: low)
struct Entry_0060a130
{
    // src: GUESS (confidence: low)
    __forceinline bool IsFree() const { return m_bFree; }

    bool m_bFree;  // src: GUESS (confidence: low)
    char m_ac01[0x13];  // src: GUESS (confidence: low)
    unsigned char m_ucFlags;  // src: GUESS (confidence: low), +0x14
    int m_iSizes;             // src: GUESS (confidence: low), +0x18
    int m_iMesh;              // src: GUESS (confidence: low), +0x1c
};
// src: GUESS (confidence: low)
class Meshes_00663320
{
public:
    // src: GUESS (confidence: low) [0x00663b20]
    void Rebuild_00663b20(const int* piMesh, const int* piSizes);
};
// src: GUESS (confidence: low) [0x00b208c8]
extern Meshes_00663320 g_kObject_00b208c8;

// src: GUESS (confidence: low)
class Entries_0060a130
{
public:
    // src: GUESS (confidence: low)
    __forceinline unsigned int size() const { return m_uiSize; }
    // src: GUESS (confidence: low)
    __forceinline Entry_0060a130& operator[](unsigned int ui) { return m_pkData[ui]; }
    // src: GUESS (confidence: low)
    __forceinline const Entry_0060a130& operator[](unsigned int ui) const { return m_pkData[ui]; }
    // src: GUESS (confidence: low)
    __forceinline bool IsValid(unsigned int ui) const { return ui < m_uiSize && !m_pkData[ui].IsFree(); }

private:
    Entry_0060a130* m_pkData;  // src: GUESS (confidence: low)
    unsigned int m_uiSize;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Effects_0060a130
{
public:
    // src: GUESS (confidence: low) [0x0060a130]
    void Update_0060a130(float fTime);

private:
    // src: GUESS (confidence: low) [0x00609a20]
    void Load_00609a20(Entry_0060a130* pkEntry);

    int m_iWaiting;  // src: GUESS (confidence: low)
    int m_ai04[2];  // src: GUESS (confidence: low)
    Entries_0060a130 m_kEntries;  // src: GUESS (confidence: low), +0x0c
};

void Effects_0060a130::Update_0060a130(float fTime)
{
    if (m_iWaiting == 0)
        return;
    const unsigned int uiEntries = m_kEntries.size();
    for (unsigned int ui = 0; ui < uiEntries; ++ui)
    {
        if (m_kEntries.IsValid(ui))
        {
            Entry_0060a130& kEntry = m_kEntries[ui];
            if (kEntry.m_ucFlags & 4)
                Load_00609a20(&kEntry);
            if (kEntry.m_ucFlags & 2)
            {
                const int iSizes = kEntry.m_iSizes;
                g_kObject_00b208c8.Rebuild_00663b20(&kEntry.m_iMesh, &iSizes);
                kEntry.m_ucFlags = 1;
                return;
            }
        }
    }
    m_iWaiting = 0;
}
