#include "RugbymenAction.h"
#include "GameScene.h"

void RugbyMenAction_Attacking::OnStart(RugbyMen* pRugbyMen)
{
	mAllyWithball = pRugbyMen->GetScene<GameScene>()->GetPlayerWithBall();
}

void RugbyMenAction_Attacking::OnUpdate(RugbyMen* pRugbyMen)
{
	if (pRugbyMen->GetPosition().x > mAllyWithball->GetPosition().x)
	{
		pRugbyMen->SetDirection(0.f, 0.f, 0.f);
	}

	pRugbyMen->GoToPosition(pRugbyMen->pMyZone->xMin, pRugbyMen->GetPosition().y, pRugbyMen->mSpeed);
}
void RugbyMenAction_Defending::OnStart(RugbyMen* pRubgyMen)
{
	mPosBall = pRubgyMen->GetScene<GameScene>()->GetBall();
}

void RugbyMenAction_Defending::OnUpdate(RugbyMen* pRugbyMen)
{
	pRugbyMen->GoToDirection(mPosBall->GetPosition().x, mPosBall->GetPosition().y);
}
