// Registers the function that makes a kind of network message.
#include <hash_map>

// A standard hash map from int to int (VC9 <hash_map>); the linker merged the maps of all four-byte values.
// src: LIB
class HashMap_0042f0a0 : public stdext::hash_map<int, int>
{
public:
    // operator[]: the value of a key, which gets an entry with 0 if it has none.
    // src: LIB [0x0042f0a0]
    int& GetOrAdd(const int& iKey);
};

// Knows how to make each kind of message.
// src: GUESS (confidence: low)
class MessageFactory_00425510
{
public:
    // src: GUESS (confidence: low) [0x0042f070]
    void RegisterCreator(void* (*pfnCreate)(), int iType);

    int m_i00; // src: GUESS (confidence: low)
    HashMap_0042f0a0 m_kCreators; // src: GUESS (confidence: low)
};

void MessageFactory_00425510::RegisterCreator(void* (*pfnCreate)(), int iType)
{
    // The original looks for an older entry and does nothing with the answer (probably an assertion of the debug build).
    m_kCreators.lower_bound(iType);
    m_kCreators.GetOrAdd(iType) = (int)pfnCreate;
}
