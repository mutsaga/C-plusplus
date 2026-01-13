
// ChildView.h : CChildView 클래스의 인터페이스
//


#pragma once

#include <AfxTempl.h>
#include "Character.h"


// CChildView 창
class CChildView : public CWnd
{
// 생성입니다.
public:
	CChildView();
	CList	< Character*, Character* >  listEnemyCharacter;	

// 특성입니다.
public:
	void updateScreen() ;
	void processCharacter() ;	
//	void processKey() ;
//	void onMouseMove( POINT pos ) ;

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

	Character*			m_TempCharacter;
public:
	virtual BOOL Create(LPCTSTR lpszClassName, LPCTSTR lpszWindowName, DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID, CCreateContext* pContext = NULL);
};




