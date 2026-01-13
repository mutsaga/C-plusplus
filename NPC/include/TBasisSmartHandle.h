#pragma once
#include <Windows.h>
#include <iostream>

template <typename T> struct TCloseHandle
{
    void Close(T handle)
    {
        cout << "Handle is released" << endl;         // for testing
        CloseHandle(handle);
    }

protected:
    ~TCloseHandle()
    {
    }
};



template <typename T> struct TCloseRegKey
{
    void Close(T handle)
    {
        RegCloseKey(handle);
    }

protected:
    ~TCloseRegKey()
    {
    }
};


template <typename T> struct TCloseLibrary
{
    void Close(T handle)
    {
        cout << "Library is released" << endl;        // for testing
        FreeLibrary(handle);
    }

protected:
    ~TCloseLibrary()
    {
    }
};


template <typename T> struct TCloseViewOfFile
{
    void Close(T handle)
    {
        UnmapViewOfFile(handle);
    }

protected:
    ~TCloseViewOfFile()
    {
    }
};


template <typename HandleType, 
          template <typename> class ReleaseAlgorithm, 
          HandleType NULL_VALUE = NULL>
class TBasisSmartHandle : public ReleaseAlgorithm<HandleType>
{
public:
    TBasisSmartHandle()
    {
        m_Handle = NULL_VALUE;
    }

    TBasisSmartHandle(HandleType h)
    {
        m_Handle = h;
    }

    HandleType operator=(HandleType h) 
    { 
        CleanUp(); 
        m_Handle = h;
        return(*this);  
    }

    operator HandleType()
    {
        return m_Handle;
    }

    HandleType operator->()                 // for using as smart pointer
    {
        return m_Handle;
    }

    BOOL IsValid()
    {
        return m_Handle != NULL_VALUE;
    }


    ~TBasisSmartHandle()
    {
        CleanUp();
    }


protected:
    void CleanUp()
    {
        if ( m_Handle != NULL_VALUE )
        {
            Close(m_Handle);
            m_Handle = NULL_VALUE;
        }
    }


    HandleType m_Handle;
};

typedef TBasisSmartHandle<HANDLE,  TCloseHandle>                         TAutoGeneralHandle;
typedef TBasisSmartHandle<HKEY,    TCloseRegKey>                         TAutoRegKey;
typedef TBasisSmartHandle<PVOID,   TCloseViewOfFile>                     TAutoViewOfFile;
typedef TBasisSmartHandle<HMODULE, TCloseLibrary>                        TAutoLibrary;
typedef TBasisSmartHandle<HANDLE,  TCloseHandle, INVALID_HANDLE_VALUE>   TAutoFile;

/*
// test smart handles
    CAutoLibrary hLibrary;
    hLibrary = LoadLibrary(_T("psapi.dll"));

    CAutoGeneralHandle hEvent = CreateEvent(NULL, TRUE, FALSE, NULL);
    SetEvent(hEvent);

    CAutoPointer<CTestClass>::AutoPtr pTest = new CTestClass();
    pTest->DoSomething();

    CAutoArrayPointer<CTestClass>::AutoPtr pArrayTest = new CTestClass[2];

*/
