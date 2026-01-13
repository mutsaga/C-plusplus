#include "TException.h"

TException::TException(void)
{
}
TException::TException( TString strMessage )
{
	m_strMessage = strMessage;
	Err_Quit(m_strMessage);
}
TException::~TException(void)
{
}
// 소켓 함수 오류 출력 후 종료
void TException::Err_Quit(TString strMessage)
{
	LPVOID lpMsgBuf;
	FormatMessage( 
		FORMAT_MESSAGE_ALLOCATE_BUFFER|
		FORMAT_MESSAGE_FROM_SYSTEM,
		NULL, WSAGetLastError(),
		MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
		(LPTSTR)&lpMsgBuf, 0, NULL);
	MessageBox(NULL, (LPCTSTR)lpMsgBuf, strMessage, MB_ICONERROR);
	LocalFree(lpMsgBuf);
	exit(-1);
}

// 소켓 함수 오류 출력
// Err_Display 개선: ANSI FormatMessageA 사용하여 유니코드/ANSI 불일치 방지, 끝의 개행 제거,
// 메시지 획득 실패 시 대체 출력 제공
void TException::Err_Display(TString strMessage)
{
	LPSTR lpMsgBuf = NULL;
	DWORD dwErr = WSAGetLastError();

	DWORD dwFlags = FORMAT_MESSAGE_ALLOCATE_BUFFER |
				FORMAT_MESSAGE_FROM_SYSTEM |
				FORMAT_MESSAGE_IGNORE_INSERTS;

	DWORD nChars = FormatMessageA(
		dwFlags,
		NULL,
		dwErr,
		MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
		(LPSTR)&lpMsgBuf,
		0,
		NULL);

	if (lpMsgBuf != NULL && nChars > 0)
	{
		// FormatMessage가 추가하는 끝의 CR/LF 제거
		size_t len = strlen(lpMsgBuf);
		while (len > 0 && (lpMsgBuf[len - 1] == '\n' || lpMsgBuf[len - 1] == '\r'))
		{
			lpMsgBuf[--len] = '\0';
		}

		printf("[%s] %s\n", strMessage, lpMsgBuf);
		LocalFree(lpMsgBuf);
	}
	else
	{
		printf("[%s] 알 수 없는 오류 (코드 %u)\n", strMessage, (unsigned)dwErr);
		if (lpMsgBuf)
			LocalFree(lpMsgBuf);
	}
}
TSessionAbortException::TSessionAbortException( TString strMessage ): TException( strMessage )
{
}
TSessionAbortException::TSessionAbortException( LPCTSTR message ): TException( message )
{
}

TSessionAbortException::~TSessionAbortException()
{
}
