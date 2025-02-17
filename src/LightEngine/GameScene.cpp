#include "GameScene.h"

#include "Debug.h"

#define NUMBER_OF_AREA 3 
#define NUMBER_OF_GOAL 2

void GameScene::OnInitialize()
{
	int width = GetWindowWidth();
	int height = GetWindowHeight();

	int xMinZone = 0;
	int yMinZone = 0;
	int xMinGoal = xMinZone;
	int yMinGoal = yMinZone;
	int xMaxZone = width  ;
	int yMaxZone = height / 2 ;
	int xMaxGoal = width / 10 ;
	int yMaxGoal = height ;

	int rugbyMenRadius = 40.f;

	for (int  i = 0; i < NUMBER_OF_AREA; i++)
	{
		mZone[i] = { xMinZone,yMinZone,xMaxZone,yMaxZone };
		yMinZone += height / 4;
		yMaxZone += height / 4;
	}

	for (int i = 0; i < NUMBER_OF_GOAL; i++)
	{
		mGoal[i] = { xMinGoal,yMinGoal,xMaxGoal,yMaxGoal };
		xMinGoal += xMaxGoal * 9;
	}

	for (int i = 0; i < RUGBYMEN_COUNT / 2; i++)
	{
		rugby[i] = CreateEntity<RugbyMen>(rugbyMenRadius, sf::Color::Green);
		rugby[i]->SetPosition(mPositions[i][0], mPositions[i][1]);
		rugby[i]->SetInTeam(Tag::GREEN);
		rugby[i]->SetRigidBody(true);
		rugby[i]->SetZones(mZonesIndex[i][0], mZonesIndex[i][1]);
	}

	for (int i = 5; i < RUGBYMEN_COUNT; i++)
	{
		rugby[i] = CreateEntity<RugbyMen>(rugbyMenRadius, sf::Color::Red);
		rugby[i]->SetPosition(mPositions[i][0], mPositions[i][1]);
		rugby[i]->SetInTeam(Tag::RED);
		rugby[i]->SetRigidBody(true);
		rugby[i]->SetZones(mZonesIndex[i][0], mZonesIndex[i][1]);
	}
}

void GameScene::OnEvent(const sf::Event& event)
{
}

void GameScene::OnUpdate()
{
	sf::Color color(100, 10, 10,255);
	for (int i = 0; i < NUMBER_OF_AREA; i++)
	{
		const Zone& aabb = mZone[i];
		Debug::DrawRectangle(aabb.xMin, aabb.yMin, aabb.xMax - aabb.xMin, aabb.yMax - aabb.yMin , color);
		color = sf::Color(100 , 10 + (i * 50), 10,255);
	}
	for (int i = 0; i < NUMBER_OF_GOAL; i++)
	{
		const Zone& bbaa = mGoal[i];
		Debug::DrawRectangle(bbaa.xMin, bbaa.yMin, bbaa.xMax, bbaa.yMax, sf::Color::White);		 
	}
}
