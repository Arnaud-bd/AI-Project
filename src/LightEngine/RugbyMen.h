#pragma once
#include "Entity.h"
enum Tag;

class RugbyMen :public Entity
{
public:

	void  OnInitialize();	   

	void SetInTeam(bool id);
};

