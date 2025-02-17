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
	/*  = pRubgyMen->GetScene<GameScene>()->GetPlayerWithBall();
	mPosBall = rgb->GetPosition();*/
}
