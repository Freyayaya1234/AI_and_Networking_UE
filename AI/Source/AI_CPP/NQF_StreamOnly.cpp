// Fill out your copyright notice in the Description page of Project Settings.


#include "NQF_StreamOnly.h"
#include "NavArea_Stream.h"

UNQF_StreamOnly::UNQF_StreamOnly()
{
	// Override the stream so it is very cheap for NPCs using this filter
	FNavigationFilterArea StreamOverride;
	StreamOverride.AreaClass = UNavArea_Stream::StaticClass();
	StreamOverride.bOverrideTravelCost = true;
	StreamOverride.TravelCostOverride = 1.f;
	StreamOverride.bOverrideEnteringCost = true;
	StreamOverride.EnteringCostOverride = 0.f;
	Areas.Add(StreamOverride);
}