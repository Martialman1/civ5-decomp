// Starts a frame for the unit jobs: gives every thread's animators the three times, points them at their own masks and
// goes back to the first job.

// src: GUESS (confidence: low)
class Frame_00504db0
{
public:
    // src: GUESS (confidence: low) [0x00504db0]
    void Begin(const char* szName);
};
// Plays one clip.
// src: GUESS (confidence: low)
struct Clip_00503e40
{
    int m_i00;      // src: GUESS (confidence: low)
    float m_fFrom;  // src: GUESS (confidence: low)
    float m_fTo;    // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Pose_00504c70
{
    void* m_pFirst;   // src: GUESS (confidence: low)
    void* m_pSecond;  // src: GUESS (confidence: low)
    int m_i08;        // src: GUESS (confidence: low)
    int m_i0c;        // src: GUESS (confidence: low)
    float m_fTime;    // src: GUESS (confidence: low)
    // src: GUESS (confidence: low)
    __forceinline void Set(void* pFirst, void* pSecond, int i08, int i0c, float fTime)
    {
        m_pFirst = pFirst;
        m_pSecond = pSecond;
        m_i08 = i08;
        m_i0c = i0c;
        m_fTime = fTime;
    }
    // src: GUESS (confidence: low)
    __forceinline void Set4(void* pFirst, void* pSecond, int i08, int i0c)
    {
        m_pFirst = pFirst;
        m_pSecond = pSecond;
        m_i08 = i08;
        m_i0c = i0c;
    }
};
// src: GUESS (confidence: low)
struct Blend_0084b810
{
    int m_i00;  // src: GUESS (confidence: low)
    int m_i04;  // src: GUESS (confidence: low)
    int m_i08;  // src: GUESS (confidence: low)
};
// The plain animator.
// src: GUESS (confidence: low)
struct Animator_00505320
{
    char m_ac000[0x204];  // src: GUESS (confidence: low)
    float m_fTime;        // +0x204, src: GUESS (confidence: low)
    int m_ai208[3];       // src: GUESS (confidence: low)
    float m_fBlendTime;   // +0x214, src: GUESS (confidence: low)
    int m_ai218[3];       // src: GUESS (confidence: low)
    // src: GUESS (confidence: low)
    __forceinline void Set(float a, float b) { m_fTime = a; m_fBlendTime = b; }
};
// The animator for models that blend.
// src: GUESS (confidence: low)
struct Animator_00505430
{
    char m_ac000[0x200];     // src: GUESS (confidence: low)
    Clip_00503e40 m_kClip;   // +0x200, src: GUESS (confidence: low)
    Pose_00504c70 m_kPose;   // +0x20c, src: GUESS (confidence: low)
    void* m_pFirst;          // +0x220, src: GUESS (confidence: low)
    void* m_pSecond;         // +0x224, src: GUESS (confidence: low)
    Blend_0084b810 m_kBlend; // +0x228, src: GUESS (confidence: low)
    char m_ac234[0x100];     // src: GUESS (confidence: low)
    char m_ac334[0x100];     // src: GUESS (confidence: low)
};
// One thread's animators.
// src: GUESS (confidence: low)
struct Group_00505d00
{
    Animator_00505320 m_kPlain;   // src: GUESS (confidence: low)
    Animator_00505430 m_kBlended; // +0x224, src: GUESS (confidence: low)
    float m_fTime;                // +0x658, src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Job_00505d00
{
    int m_ai00[6];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Scene_00505d00
{
public:
    // src: GUESS (confidence: low) [0x00505520]
    void BeginFrame(const char* szName, float fFrom, float fTo, float fBlend);

    unsigned int m_uiThreads;       // src: GUESS (confidence: low)
    char m_ac004[0x84c];            // src: GUESS (confidence: low)
    Group_00505d00 m_akGroups[16];  // +0x850, src: GUESS (confidence: low)
    int m_i6e10;                    // src: GUESS (confidence: low)
    Job_00505d00* m_pkNextJob;      // +0x6e14, src: GUESS (confidence: low)
    Job_00505d00 m_akJobs[2048];    // +0x6e18, src: GUESS (confidence: low)
};
extern Scene_00505d00* g_pkJobs_00b877a0;  // src: GUESS (confidence: low) [0x00b877a0]

void Scene_00505d00::BeginFrame(const char* szName, float fFrom, float fTo, float fBlend)
{
    ((Frame_00504db0*)this)->Begin(szName);
    for (unsigned int ui = 0; ui < m_uiThreads; ++ui)
    {
        Group_00505d00& kGroup = m_akGroups[ui];
        kGroup.m_fTime = fFrom;
        kGroup.m_kPlain.m_fTime = fFrom;
        kGroup.m_kPlain.m_fBlendTime = fBlend;
        Animator_00505430& k = kGroup.m_kBlended;
        k.m_kClip.m_fFrom = fFrom;
        k.m_kClip.m_fTo = fTo;
        k.m_kPose.m_fTime = fBlend;
        k.m_kPose.Set4(k.m_ac334, k.m_ac234, k.m_kBlend.m_i08, k.m_kBlend.m_i04);
        k.m_pFirst = k.m_ac334;
        k.m_pSecond = k.m_ac234;
    }
    m_pkNextJob = m_akJobs;
    g_pkJobs_00b877a0 = this;
}
