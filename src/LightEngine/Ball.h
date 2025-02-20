#pragma once
#include "Entity.h"
#include "RugbyMen.h"

class Ball : public Entity
{
	RugbyMen* mOwner;
	RugbyMen* mLastOwner;
	float mWindowHeight;
	float mWindowWidth;

private:
	void OnInitialize() override;
	void OnCollision(Entity* collidedWith) override;
	void OnUpdate() override;
 public:
	 void ChangeOwner(RugbyMen* newOwner);
	 void Pass(RugbyMen* target);
	 RugbyMen* GetOwner();
};

