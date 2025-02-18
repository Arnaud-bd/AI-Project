#include "RugbymenAction.h"
#include "GameScene.h"
#include <iostream>

void RugbyMenAction_Attacking::OnStart(RugbyMen* pRugbyMen)
{
	std::cout << "Attacking" << std::endl;
	mAllyWithball = pRugbyMen->GetScene<GameScene>()->GetPlayerWithBall();
}

void RugbyMenAction_Attacking::OnUpdate(RugbyMen* pRugbyMen)
{
	float posX = pRugbyMen->GetPosition().x;

	float distWithGoal = abs(posX - pRugbyMen->pMyGoal->xMin);
	float allyDistWithGoal = abs(mAllyWithball->GetPosition().x - mAllyWithball->pMyGoal->xMin);

	if (allyDistWithGoal > distWithGoal - 100.f)
	{
		pRugbyMen->SetDirection(0.f, 0.f, 0.f);
	}
	else
	{
		pRugbyMen->GoToPosition(pRugbyMen->pMyGoal->xMin, pRugbyMen->GetPosition().y, pRugbyMen->mSpeed);
	}
}

void RugbyMenAction_Defending::OnStart(RugbyMen* pRugbyMen)
{
	std::cout << "Defending" << std::endl;
	mPosBall = pRugbyMen->GetScene<GameScene>()->GetBall();
}

void RugbyMenAction_Defending::OnUpdate(RugbyMen* pRugbyMen)
{
	pRugbyMen->GoToDirection(mPosBall->GetPosition().x, mPosBall->GetPosition().y, pRugbyMen->mSpeed);
}

void RugbyMenAction_Passing::OnStart(RugbyMen* pRugbyMen)
{
	std::cout << "Passing" << std::endl;
	pRugbyMen->Pass();
}

void RugbyMenAction_HasBall::OnStart(RugbyMen* pRugbyMen)
{
	std::cout << "HasBall" << std::endl;
	mBoostProcess = 0.f;
}
void RugbyMenAction_HasBall::OnUpdate(RugbyMen* pRugbyMen)
{		
	mBoostProcess += pRugbyMen->GetDeltaTime();
	if (mBoostProcess >= mBoostTimer)
		pRugbyMen->LoseInvicibility();
	pRugbyMen->GoToPosition(pRugbyMen->pMyGoal->xMin, pRugbyMen->GetPosition().y, pRugbyMen->mSpeed);	  
}

void RugbyMenAction_Selected::OnStart(RugbyMen* pRugbyMen)
{
	
}

void RugbyMenAction_Selected::OnUpdate(RugbyMen* pRugbyMen)
{

}
