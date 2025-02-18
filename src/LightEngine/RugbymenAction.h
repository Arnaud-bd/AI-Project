#pragma once
#include "Action.h"
#include "RugbyMen.h"

#include "Ball.h"

class RugbyMenAction_StartGame: public Action<RugbyMen>
{

public:
	void OnStart(RugbyMen* pRugbyMen) override {}
	void OnUpdate(RugbyMen* pRugbyMen) override {}
	void OnEnd(RugbyMen* pRugbyMen) override {}
};

class RugbyMenAction_Attacking : public Action<RugbyMen>
{
	RugbyMen* mAllyWithball;

public:
	void OnStart(RugbyMen* pRugbyMen) override;
	void OnUpdate(RugbyMen* pRugbyMen) override;
	void OnEnd(RugbyMen* pRugbyMen) override {}
};

class RugbyMenAction_Defending : public Action<RugbyMen>
{
	Ball* mPosBall;
public:
	void OnStart(RugbyMen* pRugbyMen) override;
	void OnUpdate(RugbyMen* pRugbyMen) override;
	void OnEnd(RugbyMen* pRugbyMen) override {}
};

class RugbyMenAction_Passing : public Action<RugbyMen>
{

public:
	void OnStart(RugbyMen* pRugbyMen) override;
	void OnUpdate(RugbyMen* pRugbyMen) override {}
	void OnEnd(RugbyMen* pRugbyMen) override {}

	friend RugbyMen;
};

class RugbyMenAction_HasBall : public Action<RugbyMen>
{
	float mBoostTimer = 3.f;
	float mBoostProcess = 0.f;

public:
	void OnStart(RugbyMen* pRugbyMen) override;
	void OnUpdate(RugbyMen* pRugbyMen) override;
	void OnEnd(RugbyMen* pRugbyMen) override {}

	friend RugbyMen;
};
class RugbyMenAction_Selected : public Action<RugbyMen>
{
	
public:
	void OnStart(RugbyMen* pRugbyMen) override;
	void OnUpdate(RugbyMen* pRugbyMen) override;
	void OnEnd(RugbyMen* pRugbyMen) override {}

	friend RugbyMen;
};

