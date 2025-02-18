#include "RugbyMen.h"
#include "GameScene.h"

#include "RugbymenAction.h"
#include "RugbyMenCondition.h"
#include <iostream>
#include "Debug.h"						



void RugbyMen::OnInitialize()
{
	SetRigidBody(true);

	//StartGame
	{
		RugbyMenAction_StartGame* pStartGame = mStateMachine.CreateAction<RugbyMenAction_StartGame>(State::StartGame);

		//-> Attacking
		{
			auto transition = pStartGame->CreateTransition(State::Attacking);
			
			transition->AddCondition<RugbyMenCondition_AlliesGotBall>();
		}

		//-> Defending
		{
			auto transition = pStartGame->CreateTransition(State::Defending);

			transition->AddCondition<RugbyMenCondition_EnemiesGotBall>();
		}
	}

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
		//-> Selected
		{
			auto transition = pAttacking->CreateTransition(State::Selected);

			transition->AddCondition<RugbMenCondition_IsSelected>();
		}
	}

	//Defending
	{
		RugbyMenAction_Defending* pDefending = mStateMachine.CreateAction<RugbyMenAction_Defending>(State::Defending);

		//-> Attacking
		{
			auto transition = pDefending->CreateTransition(State::Attacking);

			transition->AddCondition<RugbyMenCondition_AlliesGotBall>();
		}

		//-> HasBall
		{
			auto transition = pDefending->CreateTransition(State::HasBall);

			transition->AddCondition<RugbyMenCondition_GotBall>();
		}
		//-> Selected
		{
			auto transition = pDefending->CreateTransition(State::Selected);

			transition->AddCondition<RugbMenCondition_IsSelected>();
		}
	}

	//Passing
	{
		RugbyMenAction_Passing* pPassing = mStateMachine.CreateAction<RugbyMenAction_Passing>(State::Passing);

		//-> Attacking
		{
			auto transition = pPassing->CreateTransition(State::Attacking);

			transition->AddCondition<RugbyMenCondition_AlliesGotBall>();
		}

		//-> Defending
		{
			auto transition = pPassing->CreateTransition(State::Defending);

			transition->AddCondition<RugbyMenCondition_EnemiesGotBall>();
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
			transition->AddCondition<RugbyMenCondition_IsNotInvincible>();
		}
		//-> Selected
		{
			auto transition = pHasBall->CreateTransition(State::Selected);

			transition->AddCondition<RugbMenCondition_IsSelected>();
		}
	}
	//Selected
	{
		RugbyMenAction_Selected* pSelected = mStateMachine.CreateAction<RugbyMenAction_Selected>(State::Selected);
		//-> StartGame
		{
			auto transition =pSelected->CreateTransition(State::StartGame);

			transition->AddCondition<RugbMenCondition_IsSelected>(false);
		}
	}
	mStateMachine.SetState(State::StartGame);
}							

RugbyMen::RugbyMen() : mStateMachine(this, State::Count)
{
}

const char* RugbyMen::GetStateName(State state) const
{
	switch (state)
	{
	case StartGame: return "StartGame";
	case Attacking: return "Attacking";
	case Defending: return "Defending";
	case Passing: return "Passing";
	case HasBall: return "HasBall";
	default: return "Unknown";
	}
}

void RugbyMen::LoseBall()
{
	mGotBall = false;
}

void RugbyMen::Pass()
{
	if (!mGotBall)
		return;

	Ball* ball = GetScene<GameScene>()->GetBall();
	ball->Pass(mClosestmate);
	LoseBall();

}

void RugbyMen::SetClosestMate(RugbyMen* mate)
{
	mClosestmate = mate;
}

void RugbyMen::CheckGoal()
{
	sf::Vector2f pos = GetPosition();
	if (pos.x > pMyGoal->xMin && pos.x < pMyGoal->xMax)
	{
		GameScene* scene = GetScene<GameScene>();
		scene->ResetScene(this);
	}
}

void RugbyMen::SetBaseSate()
{
	mSpeed = 100.f;
	mInvincible = false;
	mStateMachine.SetState(StartGame);
}

bool RugbyMen::GetInvicibility()
{
	return mInvincible;
}

bool RugbyMen::GetSelected()	    
{
	return mSelected;
}

void RugbyMen::UnSelected()		  
{
	mSelected = false;
}

void RugbyMen::IsSelected()
{
	 mSelected = true;
}

void RugbyMen::OnUpdate()
{
	
	const sf::Vector2f& position = GetPosition();
	const char* stateName = GetStateName((RugbyMen::State)mStateMachine.GetCurrentState());

	if (mGotBall)
		CheckGoal();

	Debug::DrawText(position.x, position.y - 50, stateName, 0.5f, 0.5f, sf::Color::Red);

	mStateMachine.Update();

	float xPos = GetPosition().x;
	float yPos = GetPosition().y;
	float radius = GetRadius();
	if (GetPosition().x < pMyZone->xMin + radius)
		xPos = pMyZone->xMin + radius;

	if (GetPosition().x > pMyZone->xMax - radius)
		xPos = pMyZone->xMax - radius;

	if (GetPosition().y < pMyZone->yMin + radius)
		yPos = pMyZone->yMin + radius;

	if (GetPosition().y > pMyZone->yMax - radius)
		yPos = pMyZone->yMax - radius;

	SetPosition(xPos, yPos);
}

void RugbyMen::SetInTeam(bool id)
{
	if (id == 0)
		SetTag(GameScene::Tag::RED);			  
	else
		SetTag(GameScene::Tag::GREEN);
}

void RugbyMen::LoseInvicibility()
{
	mInvincible = false;
	mSpeed = 100.f;
}

void RugbyMen::ReceiveBall()
{
	mGotBall = true;
	mInvincible = true;
	mSpeed += 50.f;
}

void RugbyMen::SetZones(Zone* _zone, Zone* _goal)
{
	pMyZone = _zone;
	pMyGoal = _goal;
}

bool RugbyMen::RugbyHasBall()
{
	return mGotBall;
}

void RugbyMen::OnCollision(Entity* collidedWith)
{
	if (collidedWith->IsTag(this->mTag))
		return;

	RugbyMen* rgb = dynamic_cast<RugbyMen*>(collidedWith);
	if (rgb == NULL)
		return;

	if (rgb->GetInvicibility())
		return;																				  

	GameScene* scene = GetScene<GameScene>();
	if (rgb == scene->GetPlayerWithBall())
	{
		scene->GetBall()->ChangeOwner(this);
	}

}