#include "RugbyMenCondition.h"
#include "GameScene.h"
#include "Utils.h"
bool RugbyMenCondition_EnemiesNear::OnTest(RugbyMen* owner)
{
    //#TODO 
    //Détecter si des enemies sont trop proches
    return false;
}

bool RugbyMenCondition_AlliesNear::OnTest(RugbyMen* owner)
{
    //#TODO 
    //Détecter si des Alliés sont assez proches pour une passe
    std::vector<RugbyMen*>  rgb = owner->GetScene<GameScene>()->GetEnnemies(owner);
    sf::Vector2f ownerPos = owner->GetPosition();
    for (int i = 0; i < rgb.size(); i++)
    {
        sf::Vector2f pos = rgb[i]->GetPosition();
        if (Utils::GetDistance(pos.x,pos.y,ownerPos.x, ownerPos.y) < 5)
        {
            return true;
        }
    }
    return false;
}

bool RugbyMenCondition_EnemiesGotBall::OnTest(RugbyMen* owner)
{
    std::vector<RugbyMen*>  rgb = owner->GetScene<GameScene>()->GetEnnemies(owner);
    for (int i = 0; i < rgb.size(); i++)
    {
        if (rgb[i]->RugbyHasBall())
        {
             return true;
        }
    }
    return false;
}

bool RugbyMenCondition_GotBall::OnTest(RugbyMen* owner)
{
    //#TODO
    //Passer en HasBall si on à la balla
    return false;
}
