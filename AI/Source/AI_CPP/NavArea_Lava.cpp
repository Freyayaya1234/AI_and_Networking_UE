// Fill out your copyright notice in the Description page of Project Settings.


#include "NavArea_Lava.h"

UNavArea_Lava::UNavArea_Lava()
{
	DrawColor = FColor::Red;
	DefaultCost = 12.f;
	FixedAreaEnteringCost = 100.f;
}
