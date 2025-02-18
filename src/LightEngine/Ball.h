#pragma once
#include "Entity.h"
#include "RugbyMen.h"

class Ball : public Entity
{
	RugbyMen* mOwner;

private:
	void OnInitialize() override;

	void OnUpdate() override;
 public:
	 void ChangeOwner(RugbyMen* newOwner);
};

