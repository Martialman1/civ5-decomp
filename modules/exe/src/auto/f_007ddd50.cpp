// c5d-cflags: -/EHsc -/GL +/GS- -/arch:SSE2 +/arch:SSE
// c5d-pch: string
// Reads the mail server's answer until its last line is there: a line that starts with a three-digit number and has a
// space after it (or nothing). Puts the whole answer into the receive buffer and throws the step's own error code when
// the number isn't the one that this step expects.
#include <windows.h>
#include <ctype.h>
#include <string.h>
#include <string>

// src: GUESS (confidence: low)
struct Timeout_007dc450;
// src: GUESS (confidence: low)
class SecureSocket_007dc450
{
public:
    // src: GUESS (confidence: low) [0x007dd860]
    void Receive_007dd860(const Timeout_007dc450* pTimeout);
};

// An error of the mail code (the class name stands in the game's type information).
// src: EXE
class ECSmtp
{
public:
    // src: GUESS (confidence: low)
    __forceinline ECSmtp(int iCode) : m_iCode(iCode) {}
private:
    int m_iCode;  // src: GUESS (confidence: medium)
};

// One step of the conversation with the server.
// src: GUESS (confidence: low)
struct Slot_007de030
{
    int m_iCommand;  // src: GUESS (confidence: low)
    int m_iSendSeconds;  // src: GUESS (confidence: low)
    int m_iReceiveSeconds;  // src: GUESS (confidence: low)
    int m_iExpected;  // +0x0c, src: GUESS (confidence: medium)
    int m_iError;  // +0x10, src: GUESS (confidence: medium)
};

// src: GUESS (confidence: low)
class Task_007de030
{
private:
    // src: GUESS (confidence: low) [0x007ddd50]
    void Run(Slot_007de030* pkSlot);
    char m_ac000[0x148];  // src: GUESS (confidence: low)
    char* m_pcAnswer;  // +0x148, src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
__forceinline int IsDigit_007ddd50(unsigned char ucLetter)
{
    return isdigit(ucLetter);
}

// src: GUESS (confidence: medium) [0x007ddd50]
void Task_007de030::Run(Slot_007de030* pkSlot)
{
    std::string strAnswer;
    int iNumber = 0;
    bool bDone = false;
    while (!bDone)
    {
        ((SecureSocket_007dc450*)this)->Receive_007dd860((const Timeout_007dc450*)pkSlot);
        strAnswer.append(m_pcAnswer);
        size_t uiLength = strAnswer.length();
        size_t uiStart = 0;
        size_t uiPlace = 0;
        while (true)
        {
            while (uiPlace + 1 < uiLength)
            {
                if (strAnswer[uiPlace] == '\r' && strAnswer[uiPlace + 1] == '\n')
                    break;
                ++uiPlace;
            }
            if (uiPlace + 1 >= uiLength)
                break;
            uiPlace += 2;
            if (uiPlace - uiStart >= 5 && IsDigit_007ddd50(strAnswer[uiStart]) &&
                IsDigit_007ddd50(strAnswer[uiStart + 1]) && IsDigit_007ddd50(strAnswer[uiStart + 2]))
            {
                if (uiPlace - uiStart == 5 || strAnswer[uiStart + 3] == ' ')
                {
                    iNumber = (strAnswer[uiStart] - '0') * 100 + (strAnswer[uiStart + 1] - '0') * 10 + strAnswer[uiStart + 2] - '0';
                    bDone = true;
                    break;
                }
            }
            uiStart = uiPlace;
        }
    }
    strcpy(m_pcAnswer, strAnswer.c_str());
    OutputDebugStringA(m_pcAnswer);
    if (iNumber != pkSlot->m_iExpected)
        throw ECSmtp(pkSlot->m_iError);
}
