// Fill out your copyright notice in the Description page of Project Settings.


#include "NavArea_Muddy.h"

UNavArea_Muddy::UNavArea_Muddy()
{
	DrawColor = FColor(139, 90, 43); // brown
	DefaultCost = 20.f; // try 5, then 50, then 20
	FixedAreaEnteringCost = 0.f;
}
