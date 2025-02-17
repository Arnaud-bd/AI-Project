#include "RugbymenAction.h"

void RugbyMenAction_Attacking::OnStart(RugbyMen* pRugbyMen)
{
	pRugbyMen->SetDirection(1.f, 0.f, 100.f);
}

void RugbyMenAction_Attacking::OnUpdate(RugbyMen* pRugbyMen)
{

}
