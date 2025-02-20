#include "Ball.h"
#include "GameScene.h"
void Ball::OnInitialize()
{
	mOwner = GetScene<GameScene>()->GetRugbyMen()[3];
	Scene* scene = GetScene<GameScene>();
	mWindowHeight = scene->GetWindowHeight();
	mWindowWidth = scene->GetWindowWidth();
	mOwner->ReceiveBall(); 
}

void Ball::OnCollision(Entity* collidedWith)
{
	if (collidedWith == mLastOwner)
		return;

	if (collidedWith == mOwner)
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

	float xPos = GetPosition().x;
	float yPos = GetPosition().y;
	float radius = GetRadius();
	if (xPos < 0.f + radius)
		xPos = 0.f + radius;

	if (xPos > mWindowWidth - radius)
		xPos = mWindowWidth - radius;

	if (yPos < 0.f + radius)
		yPos = 0.f + radius;

	if (yPos > mWindowHeight - radius)
		yPos = mWindowHeight - radius;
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
	GoToDirection(target->GetPosition().x, target->GetPosition().y, 500.f);
	mLastOwner = mOwner;
	mOwner = nullptr;
 
}

RugbyMen* Ball::GetOwner()
{
	return mOwner;
}
