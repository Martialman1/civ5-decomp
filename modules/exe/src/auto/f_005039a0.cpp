// c5d-cflags: -/GL -/arch:SSE2 +/arch:SSE
// Puts a unit on the map: writes its place down, or, when it hangs on a part of another model, sets that part's matrix.

// src: GUESS (confidence: low)
struct Vector_00502910
{
    float x;  // src: GUESS (confidence: low)
    float y;  // src: GUESS (confidence: low)
    float z;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Matrix_00502910
{
    float m[4][4];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x00502910]
void BuildMatrix_00502910(Matrix_00502910* pMatrix, float fA, float fB, float fC, const Vector_00502910& kPosition);

// src: GUESS (confidence: low)
struct Place_00504310
{
    Vector_00502910 m_kPosition;  // src: GUESS (confidence: low)
    float m_f0c;                  // src: GUESS (confidence: low)
    float m_fA;                   // src: GUESS (confidence: low)
    float m_fC;                   // src: GUESS (confidence: low)
    float m_fB;                   // src: GUESS (confidence: low)
    int m_iPart;                  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Part_005039a0
{
    int m_ai00[4];             // src: GUESS (confidence: low)
    Matrix_00502910 m_kMatrix;  // +0x10, src: GUESS (confidence: low)
    int m_ai50[24];            // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Model_005039a0
{
    int m_ai00[6];            // src: GUESS (confidence: low)
    Part_005039a0* m_pkParts;  // +0x18, src: GUESS (confidence: low)
    int m_ai1c[16];           // src: GUESS (confidence: low)
    int m_i5c;                // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class UnitVis_00502410
{
public:
    int m_ai00[7];              // src: GUESS (confidence: low)
    Place_00504310 m_kPlace;    // +0x1c, src: GUESS (confidence: low)
    int m_ai3c[4];              // src: GUESS (confidence: low)
    Model_005039a0* m_pkModel;  // +0x4c, src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class HandlerSet_00507ee0
{
private:
    // src: GUESS (confidence: low) [0x005039a0]
    void Place_005039a0(UnitVis_00502410* pkUnit, const Place_00504310* pkPlace);
};

void HandlerSet_00507ee0::Place_005039a0(UnitVis_00502410* pkUnit, const Place_00504310* pkPlace)
{
    const int iPart = pkPlace->m_iPart;
    if (pkUnit->m_pkModel->m_i5c)
    {
        if (iPart == -1)
            pkUnit->m_kPlace = *pkPlace;
        else
            BuildMatrix_00502910(&pkUnit->m_pkModel->m_pkParts[iPart + 1].m_kMatrix, pkPlace->m_fA, pkPlace->m_fB,
                                 pkPlace->m_fC, pkPlace->m_kPosition);
    }
}
