// Fill out your copyright notice in the Description page of Project Settings.


#include "NavArea_Stream.h"

UNavArea_Stream::UNavArea_Stream()
{
	DrawColor = FColor(40, 120, 255); // blue
	DefaultCost = 20.f;
	FixedAreaEnteringCost = 500.f; // try 50, then 500
}