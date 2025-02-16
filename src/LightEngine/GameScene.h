#pragma once
#include "Scene.h"

struct Zone
{
	int xMin;
	int yMin;
	int xMax;
	int yMax;
};

class GameScene	  : public Scene
{
public:
	enum Tag
	{
		RED,
		BLUE,
		HASBALL
	};

	Zone mZone[3];
	Zone mGoal[2];
private:

public:
	
	void OnInitialize() override;
	void OnEvent(const sf::Event& event) override;
	void OnUpdate() override;

};

