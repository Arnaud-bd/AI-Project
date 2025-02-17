#include "Ball.h"
#include "GameScene.h"
void Ball::OnInitialize()
{
	mOwner = GetScene<GameScene>()->GetRugbyMen()[3];
}

void Ball::OnUpdate()
{
	SetPosition(mOwner->GetPosition().x, mOwner->GetPosition().y, 0.5f, 0.5f);
}
