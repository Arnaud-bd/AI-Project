#include "RugbymenAction.h"
#include "GameScene.h"
#include "Utils.h"
#include <iostream>

void RugbyMenAction_Attacking::OnStart(RugbyMen* pRugbyMen)
{
	std::cout << "Attacking" << std::endl;
	mAllyWithball = pRugbyMen->GetScene<GameScene>()->GetPlayerWithBall();
}

void RugbyMenAction_Attacking::OnUpdate(RugbyMen* pRugbyMen)
{
	float posX = pRugbyMen->GetPosition().x;
	float posY = pRugbyMen->GetPosition().y;
	float posAllieX = mAllyWithball->GetPosition().x;
	float posAllieY = mAllyWithball->GetPosition().y;
	float distWithGoal = abs(posX - pRugbyMen->pMyGoal->xMin);
	float allyDistWithGoal = abs(posAllieX - mAllyWithball->pMyGoal->xMin);

	if (allyDistWithGoal > distWithGoal - 100.f)
	{
		pRugbyMen->GoToDirection((posAllieX - 25.f), posY,50.f);
	}
	else if (posAllieY <= pRugbyMen->pMyZone->yMax && posAllieY >= pRugbyMen->pMyZone->yMin)
	{
		pRugbyMen->GoToDirection(posAllieX, posAllieY, pRugbyMen->mSpeed);
	}
	else
	{
		pRugbyMen->GoToDirection(pRugbyMen->pMyGoal->xMin,posY, pRugbyMen->mSpeed);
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
	pRugbyMen->GoToDirection(pRugbyMen->pMyGoal->xMin, pRugbyMen->GetPosition().y, pRugbyMen->mSpeed);	  
}

void RugbyMenAction_Marking::OnStart(RugbyMen* pRugbyMen)
{
	std::vector<RugbyMen*>  rgb = pRugbyMen->GetScene<GameScene>()->GetEnnemies(pRugbyMen);
	sf::Vector2f ownerPos = pRugbyMen->GetPosition();

	float closestDistance = 100000.f;
	float tmpDistance;

	RugbyMen* closestEnemyInZone = nullptr;

	for (int i = 0; i < rgb.size(); i++)
	{
		if (pRugbyMen->pMyZone != rgb[i]->pMyZone)
			continue;

		sf::Vector2f pos = rgb[i]->GetPosition();

		tmpDistance = Utils::GetDistance(pos.x, pos.y, ownerPos.x, ownerPos.y);

		if (tmpDistance < closestDistance)
		{
			closestDistance = tmpDistance;
			closestEnemyInZone = rgb[i];
		}
	}

	pRugbyMen->SetClosestEnemy(closestEnemyInZone);
}

void RugbyMenAction_Marking::OnUpdate(RugbyMen* pRugbyMen)
{
	RugbyMen* closest = pRugbyMen->GetClosestEnemy();

	if (!closest)
	{
		return;
	}

	sf::Vector2f pos = closest->GetPosition();
	pRugbyMen->GoToDirection(pos.x, pos.y, pRugbyMen->mSpeed);
}
