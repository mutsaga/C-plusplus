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
			
			POINT		getPosition(){ return position; }
			int			getRadius(){ return radius; }
			DWORD		getState();

			void		setTransition( DWORD event );
			void		moveTo( int x, int y );

public:
			POINT		position;		// 위치
			int			radius;			// 각도
			int			speed;			// 속도
			DWORD		m_dwState;			// 상태값

			CharacterState*			action;
			CharacterState*			arrayAction[STATE_COUNT];
			FiniteStateMachine*		stateMachine;


};

#endif