#include "Ball.h"

void Ball::OnUpdate()
{
	SetPosition(mOwner->GetPosition().x, mOwner->GetPosition().y, 0.5f, 0.5f);
}
