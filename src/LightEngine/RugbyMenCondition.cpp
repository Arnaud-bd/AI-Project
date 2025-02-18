#include "RugbyMenCondition.h"
#include "GameScene.h"
#include "Utils.h"

bool RugbyMenCondition_EnemiesNear::OnTest(RugbyMen* owner)
{
    //D�tecter si des enemies sont trop proches
    std::vector<RugbyMen*>  rgb = owner->GetScene<GameScene>()->GetEnnemies(owner);
    sf::Vector2f ownerPos = owner->GetPosition();

    float EnemiDistWithGoal;
    float distWithGoal = abs(ownerPos.x - owner->pMyGoal->xMin);

    for (int i = 0; i < rgb.size(); i++)
    {
        if (owner == rgb[i])
            continue;

        sf::Vector2f pos = rgb[i]->GetPosition();

        EnemiDistWithGoal = abs(pos.x - owner->pMyGoal->xMin);

        if (EnemiDistWithGoal > distWithGoal)
            continue;

        if (Utils::GetDistance(pos.x, pos.y, ownerPos.x, ownerPos.y) < 300.f)
        {
            return true;
        }
    }
    return false;
}

bool RugbyMenCondition_AlliesNear::OnTest(RugbyMen* owner)
{
    //D�tecter si des Alli�s sont assez proches pour une passe
    std::vector<RugbyMen*>  rgb = owner->GetScene<GameScene>()->GetAllies(owner);
    sf::Vector2f ownerPos = owner->GetPosition();

    float closestDistance = 100000.f;
    float tmpDistance;
    float allyDistWithGoal;

    RugbyMen* closestMate = nullptr;

    float distWithGoal = abs(ownerPos.x - owner->pMyGoal->xMin);

    for (int i = 0; i < rgb.size(); i++)
    {
        if (owner == rgb[i])
            continue;

        sf::Vector2f pos = rgb[i]->GetPosition();

        allyDistWithGoal = abs(pos.x - rgb[i]->pMyGoal->xMin);

        if (allyDistWithGoal < distWithGoal)
            continue;

        tmpDistance = Utils::GetDistance(pos.x, pos.y, ownerPos.x, ownerPos.y);

        if (tmpDistance < closestDistance)
        {
            closestDistance = tmpDistance;
            closestMate = rgb[i];
        }
    }

    if (closestDistance < 300.f)
    {
        owner->SetClosestMate(closestMate);
        return true;
    }

    return false;
}

bool RugbyMenCondition_EnemiesGotBall::OnTest(RugbyMen* owner) //La ball stocke son owner donc on peut peut-�tre r�cup�rer le tag de l'owner et le comparer avec notre owner 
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

bool RugbyMenCondition_IsNotInvincible::OnTest(RugbyMen* owner)
{
    return !owner->GetInvicibility();
}
bool RugbMenCondition_IsSelected::OnTest(RugbyMen* owner)
{
    return owner->GetSelected();
}


