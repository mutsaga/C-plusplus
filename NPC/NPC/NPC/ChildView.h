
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

// 특성입니다.
public:
	void updateScreen() ;
	void processCharacter() ;
	void processKey() ;
	void onMouseMove( POINT pos ) ;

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

	CList	< Character*, Character* >		listCharacter;
	Character*			myCharacter;
};

