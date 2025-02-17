#include "RugbymenAction.h"
#include "GameScene.h"

void RugbyMenAction_Attacking::OnStart(RugbyMen* pRugbyMen)
{
	pRugbyMen->SetDirection(1.f, 0.f, 100.f);
}

void RugbyMenAction_Attacking::OnUpdate(RugbyMen* pRugbyMen)
{

}
void RugbyMenAction_Defending::OnStart(RugbyMen* pRubgyMen)
{
	/*  = pRubgyMen->GetScene<GameScene>()->GetPlayerWithBall();
	mPosBall = rgb->GetPosition();*/
}
