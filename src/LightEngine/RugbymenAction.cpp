#include "RugbymenAction.h"
#include "GameScene.h"
 void RugbyMenAction_Defending::OnStart(RugbyMen* pPlant)
 { 
	 RugbyMen** rugby = pPlant->GetScene<GameScene>()->GetRugbyMen();
	 for (int i = 0; i < RUGBYMEN_COUNT; i++)
	 {
		 rugby[i]->

	 }
 }
void RugbyMenAction_Attacking::OnStart(RugbyMen* pRugbyMen)
{
	pRugbyMen->SetDirection(1.f, 0.f, 100.f);
}

void RugbyMenAction_Attacking::OnUpdate(RugbyMen* pRugbyMen)
{

}
