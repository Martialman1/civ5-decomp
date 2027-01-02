// Deletes the object through one of its later bases.
// src: GUESS (confidence: low)
class First_00486870
{
public:
    // src: GUESS (confidence: low)
    virtual void* Delete(unsigned int uiFlags);
    char m_acPad[8];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Second_00486870
{
public:
    // src: GUESS (confidence: low)
    virtual void* Delete(unsigned int uiFlags);
};
// src: GUESS (confidence: low)
class Object_00486870 : public First_00486870, public Second_00486870
{
public:
    // src: GUESS (confidence: low)
    Object_00486870();
    // src: GUESS (confidence: low) [0x004863e0]
    virtual void* Delete(unsigned int uiFlags);
};

Object_00486870::Object_00486870() {}
