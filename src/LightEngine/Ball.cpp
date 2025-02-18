#include "Ball.h"
#include "GameScene.h"
void Ball::OnInitialize()
{
	mOwner = GetScene<GameScene>()->GetRugbyMen()[3];
	mOwner->ReceiveBall(); 
}

void Ball::OnUpdate()
{
	SetPosition(mOwner->GetPosition().x, mOwner->GetPosition().y, 0.5f, 0.5f);
}

void Ball::ChangeOwner(RugbyMen* newOwner)
{
	mOwner->LoseBall();
	mOwner = newOwner;
	mOwner->ReceiveBall();
}
