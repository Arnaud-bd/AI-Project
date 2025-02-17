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
	int xMaxZone = width  ;
	int yMaxZone = height / 2 ;
	int xMaxGoal = width / 10 ;
	int yMaxGoal = height ;

	pEntitySelected = nullptr; 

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

	rugby[0] = CreateEntity<RugbyMen>(rugbyMenRadius, sf::Color::Green);		  
	rugby[0]->SetPosition(70.f, 70.f);
	rugby[0]->SetInTeam(Tag::GREEN);

	rugby[1] = CreateEntity<RugbyMen>(rugbyMenRadius, sf::Color::Green);
	rugby[1]->SetPosition(250.f, 120.f);
	rugby[1]->SetInTeam(Tag::GREEN);

	rugby[2] = CreateEntity<RugbyMen>(rugbyMenRadius, sf::Color::Green);
	rugby[2]->SetPosition(350.f, height/2);
	rugby[2]->SetInTeam(Tag::GREEN);

	rugby[3] = CreateEntity<RugbyMen>(rugbyMenRadius, sf::Color::Green);
	rugby[3]->SetPosition(250.f, height - 120.f);
	rugby[3]->SetInTeam(Tag::GREEN);

	rugby[4] = CreateEntity<RugbyMen>(rugbyMenRadius, sf::Color::Green);
	rugby[4]->SetPosition(70.f, height - 70.f);
	rugby[4]->SetInTeam(Tag::GREEN);

	rugby[5] = CreateEntity<RugbyMen>(rugbyMenRadius, sf::Color::Red);
	rugby[5]->SetPosition(width - 70.f, 70.f);
	rugby[5]->SetInTeam(Tag::RED);

	rugby[6] = CreateEntity<RugbyMen>(rugbyMenRadius, sf::Color::Red);
	rugby[6]->SetPosition(width - 250.f, 120.f);
	rugby[6]->SetInTeam(Tag::RED);

	rugby[7] = CreateEntity<RugbyMen>(rugbyMenRadius, sf::Color::Red);
	rugby[7]->SetPosition(width - 350.f, height/2);
	rugby[7]->SetInTeam(Tag::RED);

	rugby[8] = CreateEntity<RugbyMen>(rugbyMenRadius, sf::Color::Red);
	rugby[8]->SetPosition(width - 250.f, height - 120.f);
	rugby[8]->SetInTeam(Tag::RED);

	rugby[9] = CreateEntity<RugbyMen>(rugbyMenRadius, sf::Color::Red);
	rugby[9]->SetPosition(width - 70.f, height - 70.f);
	rugby[9]->SetInTeam(Tag::RED);

	Ball* ball = CreateEntity<Ball>(10, sf::Color(255, 239, 50, 250));
	//for (int i = 0; i < RUGBYMEN_COUNT; i++) //Changer le spawn des RugbyMen
	//{
	//	rubgy[i] = CreateEntity<RugbyMen>(50.f, sf::Color::Red);		  
	//	rubgy[i]->SetInTeam(Tag::RED);
	//}
	DebugMod = false;
}
RugbyMen** GameScene::GetRugbyMen()
{
	return rugby;
}
void GameScene::TrySetSelectedEntity(RugbyMen* pEntity, int x, int y)
{
	if (pEntity->IsInside(x, y) == false)
		return;

	pEntitySelected = pEntity;
}
void GameScene::OnEvent(const sf::Event& event)
{
	if ( sf::Keyboard::isKeyPressed (sf::Keyboard::A) )
	{
		SetDebugMod();
	} 
	if (event.type != sf::Event::EventType::MouseButtonPressed)
		return;

	if (event.mouseButton.button == sf::Mouse::Button::Right)
	{
		for (int i = 0; i < 10; i++)
		{
			TrySetSelectedEntity(rugby[i], event.mouseButton.x, event.mouseButton.y);
		}
		
	}

	if (event.mouseButton.button == sf::Mouse::Button::Left)
	{
		if (pEntitySelected != nullptr)
		{
			pEntitySelected->GoToPosition(event.mouseButton.x, event.mouseButton.y, 100.f);
		}
	}
	
}

void GameScene::OnUpdate()
{
	if (pEntitySelected != nullptr)
	{
		sf::Vector2f position = pEntitySelected->GetPosition();
	}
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
	//Todo verifie si quelqu'un a marqué
	// incremenete score
	mScore = " Score :" + std::to_string(mGreenScore) + " | " + std::to_string(mGreenScore);
}

bool GameScene::SetDebugMod()
{
	if (DebugMod == true)
		return DebugMod = false;
	else
		return DebugMod = true;
}
