// c5d-cflags: -/EHsc -/GL
// The functions behind the tables of objects with several interfaces: the compiler makes them itself, they find the object from
// the interface and go on to its own function. The constructors are here so that the compiler writes the tables.

// src: GUESS (confidence: low)
class First_006734a0
{
public:
    virtual void Update();  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Second_006734a0
{
public:
    virtual void Update();  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Object_006734a0 : public First_006734a0, public Second_006734a0
{
public:
    // src: GUESS (confidence: low)
    Object_006734a0();
    // src: GUESS (confidence: low) (0x00665200)
    virtual void Update();
};

Object_006734a0::Object_006734a0()
{
}

// src: GUESS (confidence: low)
class First_00673560
{
public:
    virtual void SetValue(char c);  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Second_00673560
{
public:
    virtual void SetValue(char c);  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Object_00673560 : public First_00673560, public Second_00673560
{
public:
    // src: GUESS (confidence: low)
    Object_00673560();
    // src: GUESS (confidence: low) (0x00665370)
    virtual void SetValue(char c);
};

Object_00673560::Object_00673560()
{
}

// src: GUESS (confidence: low)
class First_006735d0
{
public:
    virtual void SetValue(int i);  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Second_006735d0
{
public:
    virtual void SetValue(int i);  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Object_006735d0 : public First_006735d0, public Second_006735d0
{
public:
    // src: GUESS (confidence: low)
    Object_006735d0();
    // src: GUESS (confidence: low) (0x00665030)
    virtual void SetValue(int i);
};

Object_006735d0::Object_006735d0()
{
}

// src: GUESS (confidence: low)
class First_006738d0
{
public:
    virtual void Toggle();  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Second_006738d0
{
public:
    virtual void Toggle();  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Object_006738d0 : public First_006738d0, public Second_006738d0
{
public:
    // src: GUESS (confidence: low)
    Object_006738d0();
    // src: GUESS (confidence: low) (0x0066af80)
    virtual void Toggle();
};

Object_006738d0::Object_006738d0()
{
}

// src: GUESS (confidence: low)
class First_00673af0
{
public:
    virtual void Update();  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Second_00673af0
{
public:
    virtual void Update();  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Object_00673af0 : public First_00673af0, public Second_00673af0
{
public:
    // src: GUESS (confidence: low)
    Object_00673af0();
    // src: GUESS (confidence: low) (0x00672a30)
    virtual void Update();
};

Object_00673af0::Object_00673af0()
{
}
