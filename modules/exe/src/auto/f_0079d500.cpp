// c5d-cflags: -/EHsc -/GL
// Passes a turn of the mouse wheel on to the camera.

// src: GUESS (confidence: low)
class Camera_0079d500
{
public:
    // src: GUESS (confidence: low) [0x0079c960]
    void OnMouseWheel(int iDelta);

    int m_i00;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class View_0079d500
{
public:
    // src: GUESS (confidence: low) [0x0079d500]
    void OnMouseWheel(int iDelta);

    char m_ac00000[0x27c];  // src: GUESS (confidence: low)
    Camera_0079d500 m_kCamera;  // +0x27c, src: GUESS (confidence: low)
};

void View_0079d500::OnMouseWheel(int iDelta)
{
    m_kCamera.OnMouseWheel(iDelta);
}
