// c5d-cflags: -/EHsc -/GL -/arch:SSE2 +/arch:SSE
// Works out the slopes of one piece of the terrain and packs them into two bytes for each point.

// src: GUESS (confidence: low)
struct Place_0050dcf0
{
    int x;  // src: GUESS (confidence: low)
    int y;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Size_0050dcf0
{
    int x;  // src: GUESS (confidence: low)
    int y;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Point_0050d0e0
{
    float x;  // src: GUESS (confidence: low)
    float y;  // src: GUESS (confidence: low)
    float z;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Points_0050d0e0
{
public:
    Point_0050d0e0 m_akPoints[65 * 65];  // src: GUESS (confidence: low)
};
extern Points_0050d0e0* g_pkPoints_00b9bb84;  // src: GUESS (confidence: low) [0x00b9bb84]
// src: GUESS (confidence: low)
class Terrain_0050dcf0
{
public:
    // src: GUESS (confidence: low) [0x0050dcf0]
    void GetPoints(const Place_0050dcf0& kPlace, Size_0050dcf0 kSize, Points_0050d0e0* pkPoints);
};
// src: GUESS (confidence: low)
struct Slope_00510870
{
    unsigned char x;  // src: GUESS (confidence: low)
    unsigned char y;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class __declspec(novtable) JobBase_0050cf40
{
public:
    // src: GUESS (confidence: low)
    virtual void Run(int iThread) = 0;
    int m_i04;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Job_0050cf40 : public JobBase_0050cf40
{
public:
    // src: GUESS (confidence: low) [0x00510870]
    virtual void Run(int iThread);

    int m_ai08[2];                  // src: GUESS (confidence: low)
    int m_iX;                       // +0x10, src: GUESS (confidence: low)
    int m_iY;                       // +0x14, src: GUESS (confidence: low)
    Slope_00510870* m_pkSlopes;     // +0x18, src: GUESS (confidence: low)
    Terrain_0050dcf0* m_pkTerrain;  // +0x1c, src: GUESS (confidence: low)
};
// Macros, so the value is written out (and compared) more than once.
#define MIN_00510870(a, b) ((a) > (b) ? (b) : (a))
#define MAX_00510870(a, b) ((a) > (b) ? (a) : (b))

void Job_0050cf40::Run(int iThread)
{
    Size_0050dcf0 kSize = { 65, 65 };
    Place_0050dcf0 kPlace;
    kPlace.x = m_iX * 64;
    kPlace.y = m_iY * 64;
    m_pkTerrain->GetPoints(kPlace, kSize, &g_pkPoints_00b9bb84[iThread]);
    for (unsigned int iY = 0; iY < 64; ++iY)
    {
        for (unsigned int iX = 0; iX < 64; ++iX)
        {
            const Point_0050d0e0& k = g_pkPoints_00b9bb84[iThread].m_akPoints[iY * 65 + iX];
            Slope_00510870 kSlope;
            kSlope.x = (unsigned char)MAX_00510870(0.0f, MIN_00510870(255.0f, k.x * 255.0f + 128.0f));
            kSlope.y = (unsigned char)MAX_00510870(0.0f, MIN_00510870(255.0f, k.y * 255.0f + 128.0f));
            m_pkSlopes[iY * 64 + iX] = kSlope;
        }
    }
}
