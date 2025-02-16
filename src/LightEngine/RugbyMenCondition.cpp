#include "RugbyMenCondition.h"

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
    return false;
}

bool RugbyMenCondition_EnemiesGotBall::OnTest(RugbyMen* owner)
{
    //#TODO
    //Détecter si les ennemis ont la balle
    return false;
}

bool RugbyMenCondition_GotBall::OnTest(RugbyMen* owner)
{
    //#TODO
    //Passer en HasBall si on à la balla
    return false;
}
