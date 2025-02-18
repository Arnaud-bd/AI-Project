#include "Ball.h"
#include "GameScene.h"
void Ball::OnInitialize()
{
	mOwner = GetScene<GameScene>()->GetRugbyMen()[3];
	mOwner->ReceiveBall(); 
}

void Ball::OnCollision(Entity* collidedWith)
{
	if (collidedWith == mLastOwner)
		return;

	RugbyMen* owner = dynamic_cast<RugbyMen*>(collidedWith);

	if (!owner)
		return;

	mOwner = owner;
	mOwner->ReceiveBall();
}

void Ball::OnUpdate()
{
	if (mOwner)
	{
		SetPosition(mOwner->GetPosition().x, mOwner->GetPosition().y, 0.5f, 0.5f);
	}
}

void Ball::ChangeOwner(RugbyMen* newOwner)
{
	mOwner->LoseBall();
	mLastOwner = mOwner;
	mOwner = newOwner;
	mOwner->ReceiveBall();
}

void Ball::Pass(RugbyMen* target)
{
	GoToDirection(target->GetPosition().x, target->GetPosition().y, 300.f);
	mLastOwner = mOwner;
	mOwner = nullptr;
}
