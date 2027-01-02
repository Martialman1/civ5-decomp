// Deletes the object through one of its later bases.
// src: GUESS (confidence: low)
class First_004868b0
{
public:
    // src: GUESS (confidence: low)
    virtual void* Delete(unsigned int uiFlags);
};
// src: GUESS (confidence: low)
class Second_004868b0
{
public:
    // src: GUESS (confidence: low)
    virtual void* Delete(unsigned int uiFlags);
};
// src: GUESS (confidence: low)
class Object_004868b0 : public First_004868b0, public Second_004868b0
{
public:
    // src: GUESS (confidence: low)
    Object_004868b0();
    // src: GUESS (confidence: low) [0x004863e0]
    virtual void* Delete(unsigned int uiFlags);
};

Object_004868b0::Object_004868b0() {}
