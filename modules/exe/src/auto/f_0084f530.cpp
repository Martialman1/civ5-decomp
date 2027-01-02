// c5d-cflags: -/EHsc -/GL
// The functions behind the tables of objects with several interfaces: the compiler makes them itself, they find the object from
// the interface and go on to its own function. The constructors are here so that the compiler writes the tables.

// src: GUESS (confidence: low)
class First_0084f530
{
public:
    virtual void* DeletingDestructor(unsigned int uiFlags);  // src: GUESS (confidence: low)
    int m_ai04[1];  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Second_0084f530
{
public:
    virtual void* DeletingDestructor(unsigned int uiFlags);  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Third_0084f530
{
public:
    virtual void* DeletingDestructor(unsigned int uiFlags);  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Object_0084f530 : public First_0084f530, public Second_0084f530, public Third_0084f530
{
public:
    // src: GUESS (confidence: low)
    Object_0084f530();
    // src: GUESS (confidence: low) (0x0084f6b0)
    virtual void* DeletingDestructor(unsigned int uiFlags);
};

Object_0084f530::Object_0084f530()
{
}

// src: GUESS (confidence: low)
class First_00863070
{
public:
    virtual void* DeletingDestructor(unsigned int uiFlags);  // src: GUESS (confidence: low)
    int m_ai04[1];  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Second_00863070
{
public:
    virtual void* DeletingDestructor(unsigned int uiFlags);  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Third_00863070
{
public:
    virtual void* DeletingDestructor(unsigned int uiFlags);  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Object_00863070 : public First_00863070, public Second_00863070, public Third_00863070
{
public:
    // src: GUESS (confidence: low)
    Object_00863070();
    // src: GUESS (confidence: low) (0x00863090)
    virtual void* DeletingDestructor(unsigned int uiFlags);
};

Object_00863070::Object_00863070()
{
}

// src: GUESS (confidence: low)
class First_00864af0
{
public:
    virtual void* DeletingDestructor(unsigned int uiFlags);  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Second_00864af0
{
public:
    virtual void* DeletingDestructor(unsigned int uiFlags);  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Third_00864af0
{
public:
    virtual void* DeletingDestructor(unsigned int uiFlags);  // src: GUESS (confidence: low)
    int m_ai04[9];  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Fourth_00864af0
{
public:
    virtual void* DeletingDestructor(unsigned int uiFlags);  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Object_00864af0 : public First_00864af0, public Second_00864af0, public Third_00864af0, public Fourth_00864af0
{
public:
    // src: GUESS (confidence: low)
    Object_00864af0();
    // src: GUESS (confidence: low) (0x008657e0)
    virtual void* DeletingDestructor(unsigned int uiFlags);
};

Object_00864af0::Object_00864af0()
{
}

// src: GUESS (confidence: low)
class First_00864b70
{
public:
    virtual void* DeletingDestructor(unsigned int uiFlags);  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Second_00864b70
{
public:
    virtual void* DeletingDestructor(unsigned int uiFlags);  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Third_00864b70
{
public:
    virtual void* DeletingDestructor(unsigned int uiFlags);  // src: GUESS (confidence: low)
    int m_ai04[3];  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Fourth_00864b70
{
public:
    virtual void* DeletingDestructor(unsigned int uiFlags);  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Object_00864b70 : public First_00864b70, public Second_00864b70, public Third_00864b70, public Fourth_00864b70
{
public:
    // src: GUESS (confidence: low)
    Object_00864b70();
    // src: GUESS (confidence: low) (0x00865850)
    virtual void* DeletingDestructor(unsigned int uiFlags);
};

Object_00864b70::Object_00864b70()
{
}

// src: GUESS (confidence: low)
class First_008657b0
{
public:
    virtual void* DeletingDestructor(unsigned int uiFlags);  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Second_008657b0
{
public:
    virtual void* DeletingDestructor(unsigned int uiFlags);  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Third_008657b0
{
public:
    virtual void* DeletingDestructor(unsigned int uiFlags);  // src: GUESS (confidence: low)
    int m_ai04[3];  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Fourth_008657b0
{
public:
    virtual void* DeletingDestructor(unsigned int uiFlags);  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Object_008657b0 : public First_008657b0, public Second_008657b0, public Third_008657b0, public Fourth_008657b0
{
public:
    // src: GUESS (confidence: low)
    Object_008657b0();
    // src: GUESS (confidence: low) (0x00865810)
    virtual void* DeletingDestructor(unsigned int uiFlags);
};

Object_008657b0::Object_008657b0()
{
}

// src: GUESS (confidence: low)
class First_00865cc0
{
public:
    virtual void* GetType();  // src: GUESS (confidence: low)
    int m_ai04[1];  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Second_00865cc0
{
public:
    virtual void* GetType();  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Object_00865cc0 : public First_00865cc0, public Second_00865cc0
{
public:
    // src: GUESS (confidence: low)
    Object_00865cc0();
    // src: GUESS (confidence: low) (0x00865ca0)
    virtual void* GetType();
};

Object_00865cc0::Object_00865cc0()
{
}

// src: GUESS (confidence: low)
class First_00865cd0
{
public:
    virtual void* GetType();  // src: GUESS (confidence: low)
    int m_ai04[1];  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Second_00865cd0
{
public:
    virtual void* GetType();  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Object_00865cd0 : public First_00865cd0, public Second_00865cd0
{
public:
    // src: GUESS (confidence: low)
    Object_00865cd0();
    // src: GUESS (confidence: low) (0x00865710)
    virtual void* GetType();
};

Object_00865cd0::Object_00865cd0()
{
}

// src: GUESS (confidence: low)
class First_00865ce0
{
public:
    virtual void* GetType();  // src: GUESS (confidence: low)
    int m_ai04[1];  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Second_00865ce0
{
public:
    virtual void* GetType();  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Object_00865ce0 : public First_00865ce0, public Second_00865ce0
{
public:
    // src: GUESS (confidence: low)
    Object_00865ce0();
    // src: GUESS (confidence: low) (0x008655f0)
    virtual void* GetType();
};

Object_00865ce0::Object_00865ce0()
{
}

// src: GUESS (confidence: low)
class First_00865f90
{
public:
    virtual void* GetType();  // src: GUESS (confidence: low)
    int m_ai04[1];  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Second_00865f90
{
public:
    virtual void* GetType();  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Object_00865f90 : public First_00865f90, public Second_00865f90
{
public:
    // src: GUESS (confidence: low)
    Object_00865f90();
    // src: GUESS (confidence: low) (0x00865c60)
    virtual void* GetType();
};

Object_00865f90::Object_00865f90()
{
}

// src: GUESS (confidence: low)
class First_00865fa0
{
public:
    virtual void* GetType();  // src: GUESS (confidence: low)
    int m_ai04[1];  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Second_00865fa0
{
public:
    virtual void* GetType();  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Object_00865fa0 : public First_00865fa0, public Second_00865fa0
{
public:
    // src: GUESS (confidence: low)
    Object_00865fa0();
    // src: GUESS (confidence: low) (0x00865170)
    virtual void* GetType();
};

Object_00865fa0::Object_00865fa0()
{
}

// src: GUESS (confidence: low)
class First_00865fb0
{
public:
    virtual void* GetType();  // src: GUESS (confidence: low)
    int m_ai04[1];  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Second_00865fb0
{
public:
    virtual void* GetType();  // src: GUESS (confidence: low)
    int m_ai04[9];  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Third_00865fb0
{
public:
    virtual void* GetType();  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Object_00865fb0 : public First_00865fb0, public Second_00865fb0, public Third_00865fb0
{
public:
    // src: GUESS (confidence: low)
    Object_00865fb0();
    // src: GUESS (confidence: low) (0x00865c90)
    virtual void* GetType();
};

Object_00865fb0::Object_00865fb0()
{
}

// src: GUESS (confidence: low)
class First_00865fc0
{
public:
    virtual void* GetType();  // src: GUESS (confidence: low)
    int m_ai04[1];  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Second_00865fc0
{
public:
    virtual void* GetType();  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Object_00865fc0 : public First_00865fc0, public Second_00865fc0
{
public:
    // src: GUESS (confidence: low)
    Object_00865fc0();
    // src: GUESS (confidence: low) (0x00865000)
    virtual void* GetType();
};

Object_00865fc0::Object_00865fc0()
{
}

// src: GUESS (confidence: low)
class First_00865fd0
{
public:
    virtual void* GetType();  // src: GUESS (confidence: low)
    int m_ai04[1];  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Second_00865fd0
{
public:
    virtual void* GetType();  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Object_00865fd0 : public First_00865fd0, public Second_00865fd0
{
public:
    // src: GUESS (confidence: low)
    Object_00865fd0();
    // src: GUESS (confidence: low) (0x008652c0)
    virtual void* GetType();
};

Object_00865fd0::Object_00865fd0()
{
}

// src: GUESS (confidence: low)
class First_00865fe0
{
public:
    virtual void* GetType();  // src: GUESS (confidence: low)
    int m_ai04[1];  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Second_00865fe0
{
public:
    virtual void* GetType();  // src: GUESS (confidence: low)
    int m_ai04[3];  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Third_00865fe0
{
public:
    virtual void* GetType();  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Object_00865fe0 : public First_00865fe0, public Second_00865fe0, public Third_00865fe0
{
public:
    // src: GUESS (confidence: low)
    Object_00865fe0();
    // src: GUESS (confidence: low) (0x00865590)
    virtual void* GetType();
};

Object_00865fe0::Object_00865fe0()
{
}

// src: GUESS (confidence: low)
class First_00865ff0
{
public:
    virtual void* GetType();  // src: GUESS (confidence: low)
    int m_ai04[1];  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Second_00865ff0
{
public:
    virtual void* GetType();  // src: GUESS (confidence: low)
    int m_ai04[3];  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Third_00865ff0
{
public:
    virtual void* GetType();  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Object_00865ff0 : public First_00865ff0, public Second_00865ff0, public Third_00865ff0
{
public:
    // src: GUESS (confidence: low)
    Object_00865ff0();
    // src: GUESS (confidence: low) (0x008654e0)
    virtual void* GetType();
};

Object_00865ff0::Object_00865ff0()
{
}

// src: GUESS (confidence: low)
class First_00866000
{
public:
    virtual void* GetType();  // src: GUESS (confidence: low)
    int m_ai04[1];  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Second_00866000
{
public:
    virtual void* GetType();  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Object_00866000 : public First_00866000, public Second_00866000
{
public:
    // src: GUESS (confidence: low)
    Object_00866000();
    // src: GUESS (confidence: low) (0x00865c70)
    virtual void* GetType();
};

Object_00866000::Object_00866000()
{
}

// src: GUESS (confidence: low)
class First_00866010
{
public:
    virtual void* GetType();  // src: GUESS (confidence: low)
    int m_ai04[1];  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Second_00866010
{
public:
    virtual void* GetType();  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Object_00866010 : public First_00866010, public Second_00866010
{
public:
    // src: GUESS (confidence: low)
    Object_00866010();
    // src: GUESS (confidence: low) (0x008655b0)
    virtual void* GetType();
};

Object_00866010::Object_00866010()
{
}

// src: GUESS (confidence: low)
class First_00866020
{
public:
    virtual void* GetType();  // src: GUESS (confidence: low)
    int m_ai04[1];  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Second_00866020
{
public:
    virtual void* GetType();  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Object_00866020 : public First_00866020, public Second_00866020
{
public:
    // src: GUESS (confidence: low)
    Object_00866020();
    // src: GUESS (confidence: low) (0x00865c40)
    virtual void* GetType();
};

Object_00866020::Object_00866020()
{
}

// src: GUESS (confidence: low)
class First_00866050
{
public:
    virtual void* GetType();  // src: GUESS (confidence: low)
    int m_ai04[1];  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Second_00866050
{
public:
    virtual void* GetType();  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Object_00866050 : public First_00866050, public Second_00866050
{
public:
    // src: GUESS (confidence: low)
    Object_00866050();
    // src: GUESS (confidence: low) (0x008650c0)
    virtual void* GetType();
};

Object_00866050::Object_00866050()
{
}

// src: GUESS (confidence: low)
class First_00866070
{
public:
    virtual void* GetType();  // src: GUESS (confidence: low)
    int m_ai04[1];  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Second_00866070
{
public:
    virtual void* GetType();  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Object_00866070 : public First_00866070, public Second_00866070
{
public:
    // src: GUESS (confidence: low)
    Object_00866070();
    // src: GUESS (confidence: low) (0x00865c80)
    virtual void* GetType();
};

Object_00866070::Object_00866070()
{
}

// src: GUESS (confidence: low)
class First_00866800
{
public:
    virtual void* DeletingDestructor(unsigned int uiFlags);  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Second_00866800
{
public:
    virtual void* DeletingDestructor(unsigned int uiFlags);  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Object_00866800 : public First_00866800, public Second_00866800
{
public:
    // src: GUESS (confidence: low)
    Object_00866800();
    // src: GUESS (confidence: low) (0x00867580)
    virtual void* DeletingDestructor(unsigned int uiFlags);
};

Object_00866800::Object_00866800()
{
}

// src: GUESS (confidence: low)
class First_00866810
{
public:
    virtual int Call(int i);  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Second_00866810
{
public:
    virtual int Call(int i);  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Object_00866810 : public First_00866810, public Second_00866810
{
public:
    // src: GUESS (confidence: low)
    Object_00866810();
    // src: GUESS (confidence: low) (0x00866780)
    virtual int Call(int i);
};

Object_00866810::Object_00866810()
{
}

// src: GUESS (confidence: low)
class First_00867160
{
public:
    virtual void* GetType();  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Second_00867160
{
public:
    virtual void* GetType();  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Object_00867160 : public First_00867160, public Second_00867160
{
public:
    // src: GUESS (confidence: low)
    Object_00867160();
    // src: GUESS (confidence: low) (0x00866b90)
    virtual void* GetType();
};

Object_00867160::Object_00867160()
{
}

// src: GUESS (confidence: low)
class First_00867700
{
public:
    virtual void* DeletingDestructor(unsigned int uiFlags);  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Second_00867700
{
public:
    virtual void* DeletingDestructor(unsigned int uiFlags);  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Object_00867700 : public First_00867700, public Second_00867700
{
public:
    // src: GUESS (confidence: low)
    Object_00867700();
    // src: GUESS (confidence: low) (0x00867c10)
    virtual void* DeletingDestructor(unsigned int uiFlags);
};

Object_00867700::Object_00867700()
{
}

// src: GUESS (confidence: low)
class First_00867720
{
public:
    virtual void* GetType();  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Second_00867720
{
public:
    virtual void* GetType();  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Object_00867720 : public First_00867720, public Second_00867720
{
public:
    // src: GUESS (confidence: low)
    Object_00867720();
    // src: GUESS (confidence: low) (0x00867710)
    virtual void* GetType();
};

Object_00867720::Object_00867720()
{
}

// src: GUESS (confidence: low)
class First_00869ca0
{
public:
    virtual void* GetType();  // src: GUESS (confidence: low)
    int m_ai04[1];  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Second_00869ca0
{
public:
    virtual void* GetType();  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Object_00869ca0 : public First_00869ca0, public Second_00869ca0
{
public:
    // src: GUESS (confidence: low)
    Object_00869ca0();
    // src: GUESS (confidence: low) (0x008655d0)
    virtual void* GetType();
};

Object_00869ca0::Object_00869ca0()
{
}
