#pragma once
#include "Entity.h"
#include "StateMachine.h"

struct Zone;
enum Tag;

class RugbyMen :public Entity
{
	StateMachine<RugbyMen> mStateMachine;
	RugbyMen* mClosestMate;
	RugbyMen* mClosestEnemy;
	Zone* pMyZone;
	Zone* pMyGoal;
	float mSpeed = 100.f;
	bool mGotBall = false;
	bool mInvincible = false;
	bool mSelected = false;
	enum State
	{
		StartGame,
		Attacking,
		Defending,
		Passing,
		HasBall,
		Marking,


		Count
	};

public:
	RugbyMen();

	void SetInTeam(bool id);
	void LoseInvicibility();
	void ReceiveBall();
	void SetZones(Zone* _zone, Zone* _goal);
	bool RugbyHasBall();
	const char* GetStateName(State state) const;
	void LoseBall();
	void Pass();
	void SetClosestMate(RugbyMen* mate);
	void SetClosestEnemy(RugbyMen* mate);
	RugbyMen* GetClosestEnemy();

	void CheckGoal(); 
	void SetBaseSate();
	bool GetInvicibility();
	bool GetSelected();
	void UnSelected();
	void IsSelected();
protected:
	void OnCollision(Entity* collidedWith) override;
	void OnInitialize() override;
	void OnUpdate() override;

	friend class RugbyMenAction_StartGame;
	friend class RugbyMenAction_Attacking;
	friend class RugbyMenAction_Defending;
	friend class RugbyMenAction_Passing;
	friend class RugbyMenAction_HasBall;
	friend class RugbyMenAction_Marking;

	friend class RugbyMenCondition_EnemiesNear;
	friend class RugbyMenCondition_AlliesNear;
	friend class RugbyMenCondition_EnemiesGotBall;
	friend class RugbyMenCondition_AlliesGotBall;
	friend class RugbyMenCondition_GotBall;
	friend class RugbyMenCondition_IsNotInvincible;
	friend class RugbyMenCondition_BallIsFar;
};

