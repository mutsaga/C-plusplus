#include "stdafx.h"
#include "MoveAction.h"
#include "Character.h"

MoveAction::MoveAction( Character* parent )
	: CharacterState( parent )
{
	destPos.x = rand() % 700;
	destPos.y = rand() % 500;
}

MoveAction::~MoveAction()
{
}

void MoveAction::move()
{
}

void MoveAction::attack()
{
}

void MoveAction::process( Character* ch )
{
	CRect rect;  // 정찰 범위

	rect.SetRect(	parentObj->getPosition().x - parentObj->getRadius() * 7,
					parentObj->getPosition().y - parentObj->getRadius() * 7,
					parentObj->getPosition().x + parentObj->getRadius() * 7,
					parentObj->getPosition().y + parentObj->getRadius() * 7 );

	if( rect.PtInRect( ch->getPosition() ) == TRUE )				// 정찰 범위 안에 PC 존재 확인
	{		
		parentObj->setTransition( Character::EVENT_FINDTARGET );	// PC 위치 확인
		parentObj->m_AttackNumber = ch->m_AttackNumber;
		return;
	}

	rect.SetRect(	parentObj->getPosition().x - 5,
					parentObj->getPosition().y - 5,
					parentObj->getPosition().x + 5,
					parentObj->getPosition().y + 5 );

	if( rect.PtInRect( destPos ) == TRUE )
	{
		destPos.x = rand() % 800;
		destPos.y = rand() % 600;

		parentObj->setTransition( Character::EVENT_STOPWALK );
		return;
	}

	parentObj->moveTo( destPos.x, destPos.y );
}