#pragma once

#include "Scene.h"

#define RUGBYMEN_COUNT 10

class RugbyMen;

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
		GREEN,
	};

	Zone mZone[3];
	Zone mGoal[2];
private:
	RugbyMen* rugby[RUGBYMEN_COUNT];

	
	RugbyMen* pEntitySelected;
	
	int mRedScore,mGreenScore;
	std::string mScore;
	bool DebugMod;
public:
	RugbyMen** GetRugbyMen();
	void TrySetSelectedEntity(RugbyMen* pEntity, int x, int y); 
	void OnInitialize() override;
	void OnEvent(const sf::Event& event) override;
	void OnUpdate() override;
	void UpdateScore();
	bool SetDebugMod();
};

