// c5d-cflags: -/EHsc -/arch:SSE2 +/arch:SSE +/GS-
// c5d-review: the exported caller only stands in for the real one (0x00421bb0): like it it has an 8-byte aligned frame
// (from a local that is never read), and the linker pads this function for it.
// #pragma comment keeps the ordinary convention of the socket's constructor, which has more callers in the original.
// Starts to wait for connections at an address: lets go of the socket that waited before and makes a new one in the
// same room.
#include <new>

// src: GUESS (confidence: low)
class Address_0042e0f0;
// src: GUESS (confidence: low) [0x00a17494]
class Base_004224e0;

// src: GUESS (confidence: low)
class Socket_004219a0
{
public:
    virtual ~Socket_004219a0(); // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class ListenSocket_0042dff0
{
public:
    // src: GUESS (confidence: low) [0x0042e410]
    ListenSocket_0042dff0(const Base_004224e0& kAddress, unsigned short usPort, int iWaiting);
    char m_ac00[0x1c]; // src: GUESS (confidence: low)
};
#pragma comment(linker, "/include:??0ListenSocket_0042dff0@@QAE@ABVBase_004224e0@@GH@Z")

// src: GUESS (confidence: low)
class Listener_007820c0
{
public:
    // src: GUESS (confidence: low) [0x004219a0]
    int Listen(const Address_0042e0f0& kAddress, unsigned int uiPort, int iWaiting);

    Socket_004219a0* m_pkSocket; // +0x00, src: GUESS (confidence: low)
    char m_acRoom[0x1c];         // +0x04, src: GUESS (confidence: low)
};

int Listener_007820c0::Listen(const Address_0042e0f0& kAddress, unsigned int uiPort, int iWaiting)
{
    if (m_pkSocket)
    {
        m_pkSocket->~Socket_004219a0();
        m_pkSocket = 0;
    }
    m_pkSocket = (Socket_004219a0*)new (m_acRoom)
        ListenSocket_0042dff0((const Base_004224e0&)kAddress, (unsigned short)uiPort, iWaiting);
    return (int)m_pkSocket;
}

// src: GUESS (confidence: low)
__declspec(dllexport) int ListenCaller_004219a0(Listener_007820c0* pkListener, const Address_0042e0f0& kAddress, int iPort)
{
    __declspec(align(8)) int iUnused = 0;
    return pkListener->Listen(kAddress, iPort, 0x7fffffff - iPort);
}
