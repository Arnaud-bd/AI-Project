#pragma once
#include "Condition.h"
#include "RugbyMen.h"

class RugbyMenCondition_EnemiesNear : public Condition<RugbyMen>
{
public:
	bool OnTest(RugbyMen* owner) override;
};

class RugbyMenCondition_AlliesNear : public Condition<RugbyMen>
{
public:
	bool OnTest(RugbyMen* owner) override;
};

class RugbyMenCondition_EnemiesGotBall : public Condition<RugbyMen>
{
public:
	bool OnTest(RugbyMen* owner) override;
};

class RugbyMenCondition_AlliesGotBall : public Condition<RugbyMen>
{
public:
	bool OnTest(RugbyMen* owner) override;
};

class RugbyMenCondition_GotBall : public Condition<RugbyMen>
{
public:
	bool OnTest(RugbyMen* owner) override;
};

class RugbyMenCondition_IsNotInvincible : public Condition<RugbyMen>
{
public:
	bool OnTest(RugbyMen* owner) override;
};

class RugbyMenCondition_BallIsFar : public Condition<RugbyMen>
{
public:
	bool OnTest(RugbyMen* owner) override;
};

