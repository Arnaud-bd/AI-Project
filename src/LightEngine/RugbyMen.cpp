#include "RugbyMen.h"
#include "GameScene.h"
void RugbyMen::OnInitialize()
{
}

void RugbyMen::SetInTeam(bool id)
{
	if (id == 0)
		SetTag(GameScene::Tag::RED);
	else
		SetTag(GameScene::Tag::BLUE);
}
