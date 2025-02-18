#include "GameScene.h"

#include "RugbyMen.h"

#include "Ball.h"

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
	int xMaxZone = width;
	int yMaxZone = height / 2;
	int xMaxGoal = width / 10;
	int yMaxGoal = height;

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
		xMaxGoal = width;
	}

	for (int i = 0; i < RUGBYMEN_COUNT / 2; i++)
	{
		rugby[i] = CreateEntity<RugbyMen>(rugbyMenRadius, sf::Color::Green);
		rugby[i]->SetPosition(mPositions[i][0], mPositions[i][1]);
		rugby[i]->SetInTeam(Tag::GREEN);
		rugby[i]->SetZones(mZonesIndex[i][0], mZonesIndex[i][1]);
		RugbyMensGreen.push_back(rugby[i]);
	}

	for (int i = 5; i < RUGBYMEN_COUNT; i++)
	{
		rugby[i] = CreateEntity<RugbyMen>(rugbyMenRadius, sf::Color::Red);
		rugby[i]->SetPosition(mPositions[i][0], mPositions[i][1]);
		rugby[i]->SetInTeam(Tag::RED);
		rugby[i]->SetZones(mZonesIndex[i][0], mZonesIndex[i][1]);
		RugbyMensRed.push_back(rugby[i]);  						 
	}															 

	mBall = CreateEntity<Ball>(10.f, sf::Color::Black);
}

RugbyMen** GameScene::GetRugbyMen()
{
	return rugby;
}
void GameScene::TrySetSelectedEntity(RugbyMen* pEntity, int x, int y)
{
	if (pEntity->IsInside(x, y) == false)
		return;
	if (pEntity->GetSelected())
	{
		pEntity->UnSelected();
		return;
	}
	RugbyMen* rgb = GetPlayerSelected();
	if (rgb == nullptr)
	{
		pEntity->IsSelected();
		return;
	}
		
	if (pEntity != rgb)
	{
		pEntity->IsSelected();
		rgb->UnSelected();				    
	}
	
}
void GameScene::ForcedPass(RugbyMen* pEntity, int x, int y)
{
	if (pEntity->IsInside(x, y) == false)
		return;
	mBall->Pass(pEntity);
}
void GameScene::OnEvent(const sf::Event& event)
{

	if (event.type == sf::Keyboard::isKeyPressed(sf::Keyboard::A))
	{

	}

	if (event.mouseButton.button == sf::Mouse::Button::Right)
	{
		for (int i = 0; i < 10; i++)
		{
			TrySetSelectedEntity(rugby[i], event.mouseButton.x, event.mouseButton.y);
		}
		
	}

	if (event.mouseButton.button == sf::Mouse::Button::Left)
	{
		RugbyMen* pEntitySelected = GetPlayerSelected();
		if (pEntitySelected != nullptr)
		{
			pEntitySelected->GoToPosition(event.mouseButton.x, event.mouseButton.y, 100.f);	    
		}
	}
	if (event.mouseButton.button == sf::Mouse::Button::Middle)
	{
		for (int i = 0; i < 10; i++)
		{
			ForcedPass(rugby[i], event.mouseButton.x, event.mouseButton.y);
		}

	}
	
}

void GameScene::OnUpdate()
{
	/*if (pEntitySelected != nullptr)
	{
		sf::Vector2f position = pEntitySelected->GetPosition();
	}*/
	sf::Color color(100, 10, 10, 255);
	if (DebugMod)
	{
		for (int i = 0; i < NUMBER_OF_AREA; i++)
		{
			const Zone& aabb = mZone[i];
			Debug::DrawRectangle(aabb.xMin, aabb.yMin, aabb.xMax - aabb.xMin, aabb.yMax - aabb.yMin, color);
			color = sf::Color(100, 10 + (i * 50), 10, 255);
		}
	}
	for (int i = 0; i < NUMBER_OF_GOAL; i++)
	{
		const Zone& bbaa = mGoal[i];
		Debug::DrawRectangle(bbaa.xMin, bbaa.yMin, bbaa.xMax, bbaa.yMax, sf::Color::White);
	}
	UpdateScore();
	Debug::DrawText(10, 10, mScore, sf::Color::White);

}

void GameScene::UpdateScore()
{
	//Todo verifie si quelqu'un a marque
	// incremenete score
	mScore = " Score :" + std::to_string(mGreenScore) + " | " + std::to_string(mRedScore);
}

void GameScene::CanPass()
{
	RugbyMen* rgb = GetPlayerWithBall();
	sf::Color color = sf::Color::Red;
	std::vector<RugbyMen*> rgbs =  GetAllies(rgb);
	for (int i = 0; i < rgbs.size(); i++)
	{
		if (true)
		{

		}  
	}
	
}

void GameScene::IncrementScore(RugbyMen* pRugbyMen)
{
	if (pRugbyMen->IsTag(Tag::GREEN))
	{
		mGreenScore++;
		return;
	}
	else if (pRugbyMen->IsTag(Tag::RED))
	{
		mRedScore++;
		return;
	}
}

void GameScene::ResetScene(RugbyMen* pRugbyMen )
{
	IncrementScore(pRugbyMen);
	for (int i = 0; i < RUGBYMEN_COUNT / 2; i++)
	{
		rugby[i]->SetPosition(mPositions[i][0], mPositions[i][1]);
		rugby[i]->SetBaseSate();
	}
	for (int i = 5; i < RUGBYMEN_COUNT; i++)
	{
		rugby[i]->SetPosition(mPositions[i][0], mPositions[i][1]); 
		rugby[i]->SetBaseSate(); 
	}
	int i = rand() % 5;
	std::vector<RugbyMen*> rgb = GetEnnemies(pRugbyMen);
	mBall->ChangeOwner(rgb[i]);
}


bool GameScene::SetDebugMod()
{
	if (DebugMod == true)
		return DebugMod = false;
	else
		return DebugMod = true;
}

Ball* GameScene::GetBall()
{
	return mBall;
}

RugbyMen* GameScene::GetPlayerWithBall()
{
	for (int i = 0; i < RUGBYMEN_COUNT; i++)
	{
		if (rugby[i]->RugbyHasBall())
			return rugby[i];
	}
}

RugbyMen* GameScene::GetPlayerSelected()
{
	for (int i = 0; i < RUGBYMEN_COUNT; i++)
	{
		if (rugby[i]->GetSelected())
			return rugby[i];
	};
	return nullptr;
}

std::vector<RugbyMen*>& GameScene::GetAllies(RugbyMen* pRugbyMen)
{
	if (pRugbyMen->IsTag(Tag::GREEN))
		return RugbyMensGreen;
	else if (pRugbyMen->IsTag(Tag::RED))
		return RugbyMensRed;
}

std::vector<RugbyMen*>& GameScene::GetEnnemies(RugbyMen* pRugbyMen)
{
	if (pRugbyMen->IsTag(Tag::GREEN))
		return 	RugbyMensRed;
	else if (pRugbyMen->IsTag(Tag::RED))
		return 	RugbyMensGreen;
}


