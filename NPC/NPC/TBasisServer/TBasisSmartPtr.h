#pragma once

// Release algorithm for plain pointer.
template <typename T>
struct TClosePointer
{
    void Close(T handle)
    {
        delete handle;
    }

protected:
    ~TClosePointer()
    {
    }
};
// TAutoPointer<CMyClass>::AutoPtr pMyClass = new CMyClass();
template <class T>
struct TAutoPointer
{
    typedef TBasisSmartHandle<T*, TClosePointer> AutoPtr;
};


// Release algorithm for plain array.
template <typename T> struct TCloseArrayPointer
{
    void Close(T handle)
    {
        delete[] handle;
    }

protected:
    ~TCloseArrayPointer()
    {
    }
};

// TAutoArrayPointer<CMyClass>::AutoPtr = new CMyClass();
template <class T> struct TAutoArrayPointer
{
    typedef TBasisSmartHandle<T*, TCloseArrayPointer> AutoPtr;
};
