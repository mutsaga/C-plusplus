#ifndef  __Character_H
#define  __Character_H

#include "FiniteStateMachine.h"
#include "CharacterState.h"

class Character
{
public:
	enum State		// 상태 값
	{
		STATE_STAND = 0,
		STATE_MOVE,
		STATE_ATTACK,
		STATE_RUNAWAY,
		STATE_COUNT
	};

	enum Event		//행동 변이 값
	{
		EVENT_FINDTARGET = 0,
		EVENT_LOSTTARGET,
		EVENT_BEATTACKED,
		EVENT_HEALTHDRYUP,
		EVENT_STOPWALK,
		EVENT_PATROL
	};

public:
			Character( FiniteStateMachine* fsm, int r, int spd );
	virtual ~Character();

	virtual	void		process( Character* target );

			void		setPosition( int x, int y ){ position.x = x; position.y = y; }
			void		setPosition( POINT pos ){ position = pos; }

			POINT		getPosition()	{ return position; }
			int			getRadius()		{ return radius; }
			int			getSpeed()		{ return speed; }
			DWORD		getState();

			void		setTransition( DWORD event );
			void		moveTo( int x, int y );

			DWORD		m_AttackNumber;	// 공격중인 클라이언트 넘버
protected:
			POINT		position;		// 위치
			int			radius;			// 방향
			int			speed;			// 속도


private:
			CharacterState*			action;						// 처리할 상태값
			CharacterState*			arrayAction[STATE_COUNT];	// 상태값 배열
			FiniteStateMachine*		stateMachine;				// 유한상태값			
};

#endif