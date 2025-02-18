#include "RugbyMenCondition.h"
#include "GameScene.h"
#include "Utils.h"

bool RugbyMenCondition_EnemiesNear::OnTest(RugbyMen* owner)
{
    //Détecter si des enemies sont trop proches
    std::vector<RugbyMen*>  rgb = owner->GetScene<GameScene>()->GetEnnemies(owner);
    sf::Vector2f ownerPos = owner->GetPosition();
    for (int i = 0; i < rgb.size(); i++)
    {
        sf::Vector2f pos = rgb[i]->GetPosition();
        if (Utils::GetDistance(pos.x, pos.y, ownerPos.x, ownerPos.y) < 5)
        {
            return true;
        }
    }
    return false;
}

bool RugbyMenCondition_AlliesNear::OnTest(RugbyMen* owner)
{
    //Détecter si des Alliés sont assez proches pour une passe
    std::vector<RugbyMen*>  rgb = owner->GetScene<GameScene>()->GetAllies(owner);
    sf::Vector2f ownerPos = owner->GetPosition();
    for (int i = 0; i < rgb.size(); i++)
    {
        sf::Vector2f pos = rgb[i]->GetPosition();
        if (Utils::GetDistance(pos.x, pos.y, ownerPos.x, ownerPos.y) < 5)
        {
            return true;
        }
    }
    return false;
}

bool RugbyMenCondition_EnemiesGotBall::OnTest(RugbyMen* owner) //La ball stocke son owner donc on peut peut-être récupérer le tag de l'owner et le comparer avec notre owner 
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

bool RugbyMenCondition_AlliesGotBall::OnTest(RugbyMen* owner)
{
    std::vector<RugbyMen*>  rgb = owner->GetScene<GameScene>()->GetAllies(owner);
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
    return owner->RugbyHasBall();
}

bool RugbMenCondition_IsSelected::OnTest(RugbyMen* owner)
{
    return owner->GetSelected();
}


