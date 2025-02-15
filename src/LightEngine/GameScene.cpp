#include "GameScene.h"

#include "RugbyMen.h"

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
	int xMaxGoal = width / 6 ;
	int yMaxGoal = height ;

	RugbyMen* rubgy[6];


	for (int  i = 0; i < NUMBER_OF_AREA; i++)
	{
		mZone[i] = { xMinZone,yMinZone,xMaxZone,yMaxZone };
		yMinZone += height / 4;
	}

	for (int i = 0; i < NUMBER_OF_GOAL; i++)
	{
		mGoal[i] = { xMinGoal,yMinGoal,xMaxGoal,yMaxGoal };
		xMinGoal += width / 6 * 5;
	}

	for (int i = 0; i < 6; i++)
	{
		rubgy[i] = CreateEntity<RugbyMen>(50.f, sf::Color::Red);		  
		rubgy[i]->SetInTeam(Tag::RED);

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
		Debug::DrawRectangle(aabb.xMin, aabb.yMin, aabb.xMax , aabb.yMax , color);
		color = sf::Color(100 , 10 + (i * 50), 10,255);
	}
	for (int i = 0; i < NUMBER_OF_GOAL; i++)
	{
		const Zone& bbaa = mGoal[i];
		Debug::DrawRectangle(bbaa.xMin, bbaa.yMin, bbaa.xMax, bbaa.yMax, sf::Color::White);		 
	}
}
