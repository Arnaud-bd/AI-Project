#include "RugbyMen.h"
#include "GameScene.h"

#include "RugbymenAction.h"
#include "RugbyMenCondition.h"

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
		RugbyMenAction_Attacking* pAttacking = mStateMachine.CreateAction<RugbyMenAction_Attacking>(State::Attacking);

		//-> Defending
		{
			auto transition = pAttacking->CreateTransition(State::Defending);

			 transition->AddCondition<RugbyMenCondition_EnemiesGotBall>();
		}

		//-> HasBall
		{
			auto transition = pAttacking->CreateTransition(State::HasBall);

			transition->AddCondition<RugbyMenCondition_GotBall>();
		}
	}

	//Defending
	{
		RugbyMenAction_Defending* pDefending= mStateMachine.CreateAction<RugbyMenAction_Defending>(State::Defending);

		//-> Attacking
		{
			auto transition = pDefending->CreateTransition(State::Attacking);

			transition->AddCondition<RugbyMenCondition_EnemiesGotBall>(false);
		}

		//-> HasBall
		{
			auto transition = pDefending->CreateTransition(State::HasBall);

			transition->AddCondition<RugbyMenCondition_GotBall>();
		}
	}

	//Passing
	{
		RugbyMenAction_Passing* pPassing= mStateMachine.CreateAction<RugbyMenAction_Passing>(State::Passing);

		//-> Attacking
		{
			auto transition = pPassing->CreateTransition(State::Attacking);

			transition->AddCondition<RugbyMenCondition_EnemiesGotBall>(false);
		}
	}

	//HasBall
	{
		RugbyMenAction_HasBall* pHasBall = mStateMachine.CreateAction<RugbyMenAction_HasBall>(State::HasBall);

		//-> Defending
		{
			auto transition = pHasBall->CreateTransition(State::Defending);

			transition->AddCondition<RugbyMenCondition_EnemiesGotBall>();
		}

		//-> Passing
		{
			auto transition = pHasBall->CreateTransition(State::Passing);

			transition->AddCondition<RugbyMenCondition_EnemiesNear>();
			transition->AddCondition<RugbyMenCondition_AlliesNear>();
		}
	}
}

void RugbyMen::SetInTeam(bool id)
{
	if (id == 0)
		SetTag(GameScene::Tag::RED);		
	else
		SetTag(GameScene::Tag::GREEN);
}
