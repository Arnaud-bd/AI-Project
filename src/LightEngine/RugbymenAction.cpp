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
