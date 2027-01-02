// c5d-cflags: -/EHsc +/GS-
// c5d-review: the exported caller only stands in for the real one, which isn't known yet, so the linker picks the calling
// convention: the address of the result comes in a register.
// std::map's or std::set's erase of a range (VC9), written out by hand because of its calling convention: a range of all
// elements clears the tree, any other one goes element by element.

// A tree node, as in VC9's <xtree>.
// src: LIB
struct Node_004752b0
{
    Node_004752b0* m_pkLeft;    // src: LIB
    Node_004752b0* m_pkParent;  // src: LIB
    Node_004752b0* m_pkRight;   // src: LIB
    char m_acValue[20];         // src: GUESS (confidence: low)
    char m_cColor;              // src: LIB
    char m_cIsNil;              // src: LIB
};

// src: LIB
struct Iterator_004752b0
{
    // src: LIB
    __forceinline Iterator_004752b0(Node_004752b0* pkNode) : m_pkNode(pkNode) {}
    // src: LIB
    __forceinline bool operator==(const Iterator_004752b0& kOther) const { return m_pkNode == kOther.m_pkNode; }
    // src: LIB
    __forceinline bool operator!=(const Iterator_004752b0& kOther) const { return !(*this == kOther); }
    // Goes to the next node in order.
    // src: LIB
    __forceinline Iterator_004752b0& operator++()
    {
        if (m_pkNode->m_cIsNil)
            ;
        else if (!m_pkNode->m_pkRight->m_cIsNil)
        {
            Node_004752b0* pkNode = m_pkNode->m_pkRight;
            while (!pkNode->m_pkLeft->m_cIsNil)
                pkNode = pkNode->m_pkLeft;
            m_pkNode = pkNode;
        }
        else
        {
            Node_004752b0* pkParent;
            while (!(pkParent = m_pkNode->m_pkParent)->m_cIsNil && m_pkNode == pkParent->m_pkRight)
                m_pkNode = pkParent;
            m_pkNode = pkParent;
        }
        return *this;
    }
    // src: LIB
    __forceinline Iterator_004752b0 operator++(int)
    {
        Iterator_004752b0 kOld = *this;
        ++*this;
        return kOld;
    }

    Node_004752b0* m_pkNode;  // src: LIB
};

// The head of the one tree of this type.
// src: GUESS (confidence: low) [0x060277fc]
extern Node_004752b0* g_pkHead_00474b80;

// src: GUESS (confidence: low) [0x00473010]
void ClearTree_00473010();
// Erases one element; answers the one after it.
// src: GUESS (confidence: low) [0x004752b0]
Iterator_004752b0 __stdcall EraseFrom_004752b0(Iterator_004752b0 kWhere);

// src: GUESS (confidence: low) [0x00474b80]
Iterator_004752b0 __stdcall EraseRange_00474b80(Iterator_004752b0 kFirst, Iterator_004752b0 kLast)
{
    if (kFirst == Iterator_004752b0(g_pkHead_00474b80->m_pkLeft) && kLast == Iterator_004752b0(g_pkHead_00474b80))
    {
        ClearTree_00473010();
        return Iterator_004752b0(g_pkHead_00474b80->m_pkLeft);
    }
    while (kFirst != kLast)
        EraseFrom_004752b0(kFirst++);
    return kFirst;
}

// src: GUESS (confidence: low)
__declspec(dllexport) Node_004752b0* EraseRangeCaller_00474b80(Node_004752b0* pkFirst)
{
    return EraseRange_00474b80(Iterator_004752b0(pkFirst), Iterator_004752b0(g_pkHead_00474b80)).m_pkNode;
}
