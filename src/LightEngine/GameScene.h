#pragma once

#include "Scene.h"
#include "RugbyMen.h"


#define RUGBYMEN_COUNT 10

class RugbyMen;
class Ball;
struct Zone
{
	int xMin;
	int yMin;
	int xMax;
	int yMax;
};

class GameScene : public Scene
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
	Ball* mBall;
	RugbyMen* mSelected;
	float mPositions[RUGBYMEN_COUNT][2] =
	{
		{70.f, 70.f},
		{250.f, 120.f},
		{350.f, 360.f},
		{250.f, 600.f},
		{70.f, 650.f},
		{1210.f, 70.f},
		{1030.f, 120.f},
		{930.f, 360.f},
		{1030.f, 600.f},
		{1210.f, 650.f }
	};

	Zone* mZonesIndex[RUGBYMEN_COUNT][2] =
	{
		{&mZone[0], &mGoal[1]},
		{&mZone[0], &mGoal[1]},
		{&mZone[1], &mGoal[1]},
		{&mZone[2], &mGoal[1]},
		{&mZone[2], &mGoal[1]},
		{&mZone[0], &mGoal[0]},
		{&mZone[0], &mGoal[0]},
		{&mZone[1], &mGoal[0]},
		{&mZone[2], &mGoal[0]},
		{&mZone[2], &mGoal[0]}
	};
 
	std::vector<RugbyMen*> RugbyMensRed;	  
	std::vector<RugbyMen*> RugbyMensGreen;
	int mRedScore, mGreenScore;
	std::string mScore;
	bool DebugMod = false;
	bool drawEnablePass = false;

public:
	RugbyMen** GetRugbyMen();
	void TrySetSelectedEntity(RugbyMen* pEntity, int x, int y); 
	void ForcedPass(RugbyMen* pEntity, int x, int y);
	void OnInitialize() override;   
	void OnEvent(const sf::Event& event) override;
	void OnUpdate() override;
	void AssembleScore();
	void SetDrawEnablePass();
	void IncrementScore(RugbyMen* pRugbyMen);
	void ResetScene(RugbyMen* pRugbyMen);  
	bool SetDebugMod();
	void DrawEnablePass();
	Ball* GetBall();
	RugbyMen* GetPlayerWithBall();
	RugbyMen* GetPlayerSelected();
	std::vector<RugbyMen*>& GetAllies(RugbyMen* pRugbyMen);
	std::vector<RugbyMen*>& GetEnnemies(RugbyMen* pRugbyMen);	  
};

