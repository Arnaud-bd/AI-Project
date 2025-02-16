#include "RugbyMen.h"
#include "GameScene.h"
void RugbyMen::OnInitialize()
{
}

void RugbyMen::OnUpdate()
{
}

RugbyMen::RugbyMen() : mStateMachine(this, State::Count)
{
	//Attacking
	{
		//-> Defending

		//-> HasBall
	}

	//Defending
	{
		//-> Attacking

		//-> HasBall
	}

	//Passing
	{
		//-> Attacking
	}

	//HasBall
	{
		//-> Defending

		//-> Passing
	}
}

void RugbyMen::SetInTeam(bool id)
{
	if (id == 0)
		SetTag(GameScene::Tag::RED);
	else
		SetTag(GameScene::Tag::GREEN);
}
