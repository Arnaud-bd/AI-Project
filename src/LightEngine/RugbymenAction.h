#pragma once
#include "Action.h"
#include "RugbyMen.h"

class RugbyMenAction_Attacking : public Action<RugbyMen>
{
public:
	void OnStart(RugbyMen* pPlant) override {}
	void OnUpdate(RugbyMen* pPlant) override {}
	void OnEnd(RugbyMen* pPlant) override {}
};

class RugbyMenAction_Defending : public Action<RugbyMen>
{
	sf::Vector2f mPosBall;
public:
	void OnStart(RugbyMen* pPlant) override {}
	void OnUpdate(RugbyMen* pPlant) override {}
	void OnEnd(RugbyMen* pPlant) override {}
};

class RugbyMenAction_Passing : public Action<RugbyMen>
{

public:
	void OnStart(RugbyMen* pPlant) override {}
	void OnUpdate(RugbyMen* pPlant) override {}
	void OnEnd(RugbyMen* pPlant) override {}

	friend RugbyMen;
};

class RugbyMenAction_HasBall : public Action<RugbyMen>
{
	float mBoostTimer = 0.0f;

public:
	void OnStart(RugbyMen* pPlant) override {}
	void OnUpdate(RugbyMen* pPlant) override {}
	void OnEnd(RugbyMen* pPlant) override {}

	friend RugbyMen;
};

