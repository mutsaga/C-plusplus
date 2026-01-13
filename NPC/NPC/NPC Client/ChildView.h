
// ChildView.h : CChildView 클래스의 인터페이스
//
#pragma once

#include <AfxTempl.h>
#include "Character.h"
#include "ClientSocket.h"
#include "TPacket.h"

// CChildView 창

class CChildView : public CWnd
{
// 생성입니다.
public:
	CChildView();

// 특성입니다.
public:
	void				updateScreen() ;
//	void				processCharacter() ;
	void				processKey() ;
	void				onMouseMove( POINT pos ) ;
	void				PacketParsing( TPacket& packet );
	void				ConnectionSuccessAck( TPacket& packet ) ; 
	void				onNpcInfoAck( TPacket& packet );
	void				onPcInfoAck( TPacket& packet );
	virtual	void		parseMessage();

// 작업입니다.
public:

// 재정의입니다.
public:
	virtual BOOL PreTranslateMessage( MSG* pMsg) ;
protected:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);

// 구현입니다.
public:
	virtual ~CChildView();

	// 생성된 메시지 맵 함수
protected:
	afx_msg void OnPaint();
	DECLARE_MESSAGE_MAP()

	CList	< Character*, Character* >  listEnemyCharacters;
	CList	< Character*, Character* >  listPlayerCharacters;
	Character*			m_pMyCharacter;
//	TClientSocket*		m_ClientSocket ;
};

