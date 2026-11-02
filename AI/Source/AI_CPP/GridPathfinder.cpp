// Fill out your copyright notice in the Description page of Project Settings.

#include "GridPathfinder.h"
#include "Components/SceneComponent.h"
#include "DrawDebugHelpers.h"
#include "Engine/Engine.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"

AGridPathfinder::AGridPathfinder()
{
	PrimaryActorTick.bCanEverTick = false;
	GridRoot = CreateDefaultSubobject<USceneComponent>(TEXT("GridRoot"));
	if (IsValid(GridRoot))
	{
		RootComponent = GridRoot;
	}
}

void AGridPathfinder::BeginPlay()
{
	Super::BeginPlay();
	// Wait a moment so you can see the empty grid first
	GetWorldTimerManager().SetTimer(StepTimerHandle, this, &AGridPathfinder::StartSearch, 1.0f, false);
}

bool AGridPathfinder::IsInGrid(int32 X, int32 Y) const
{
	return X >= 0 && X < GridWidth && Y >= 0 && Y < GridHeight;
}

int32 AGridPathfinder::ToIndex(int32 X, int32 Y) const
{
	return Y * GridWidth + X;
}

FIntPoint AGridPathfinder::ToCoord(int32 Index) const
{
	return FIntPoint(Index % GridWidth, Index / GridWidth);
}

int32 AGridPathfinder::WorldToIndex(const FVector& Location) const
{
	// The actor's location is the corner of the grid
	const FVector LocalLocation = Location - GetActorLocation();
	const int32 X = FMath::FloorToInt(LocalLocation.X / CellSize);
	const int32 Y = FMath::FloorToInt(LocalLocation.Y / CellSize);
	if (!IsInGrid(X, Y))
	{
		return INDEX_NONE;
	}
	return ToIndex(X, Y);
}

FVector AGridPathfinder::IndexToWorld(int32 Index) const
{
	const FIntPoint Coord = ToCoord(Index);
	return GetActorLocation() + FVector((Coord.X + 0.5f) * CellSize, (Coord.Y + 0.5f) * CellSize, 0.f);
}

void AGridPathfinder::DrawCell(int32 Index, const FColor& Color, float Height, bool bSolid) const
{
	UWorld* World = GetWorld();
	if (!IsValid(World))
	{
		return;
	}
	// Lift each layer slightly so later colours draw on top
	const FVector CellCentre = IndexToWorld(Index) + FVector(0.f, 0.f, 2.f + Height);
	const FVector CellExtent(CellSize * 0.45f, CellSize * 0.45f, 1.f);
	if (bSolid)
	{
		DrawDebugSolidBox(World, CellCentre, CellExtent, Color, true);
	}
	else
	{
		DrawDebugBox(World, CellCentre, CellExtent, Color, true);
	}
}

bool AGridPathfinder::IsInsideAnyActor(const FVector& Point, const TArray<AActor*>& Actors) const
{
	for (AActor* TaggedActor : Actors)
	{
		if (!IsValid(TaggedActor))
		{
			continue;
		}
		FVector BoundsOrigin;
		FVector BoundsExtent;
		TaggedActor->GetActorBounds(false, BoundsOrigin, BoundsExtent);
		const bool bInsideX = FMath::Abs(Point.X - BoundsOrigin.X) <= BoundsExtent.X;
		const bool bInsideY = FMath::Abs(Point.Y - BoundsOrigin.Y) <= BoundsExtent.Y;
		if (bInsideX && bInsideY)
		{
			return true;
		}
	}
	return false;
}

void AGridPathfinder::BuildGrid()
{
	Cells.Init(FGridCell(), GridWidth * GridHeight);
	TArray<AActor*> WallActors;
	UGameplayStatics::GetAllActorsWithTag(this, WallTag, WallActors);
	TArray<AActor*> MudActors;
	UGameplayStatics::GetAllActorsWithTag(this, MudTag, MudActors);
	
	for (int32 Index = 0; Index < Cells.Num(); ++Index)
	{
		const FVector CellCentre = IndexToWorld(Index);
		if (IsInsideAnyActor(CellCentre, WallActors))
		{
			Cells[Index].bWall = true;
		}
		else if (IsInsideAnyActor(CellCentre, MudActors))
		{
			Cells[Index].Cost = MudCost;
			DrawCell(Index, FColor(139, 90, 43), 0.f, true);
		}
		else
		{
			DrawCell(Index, FColor(90, 90, 90), 0.f, false);
		}
	}
}

float AGridPathfinder::Heuristic(int32 Index) const
{
	// Manhattan distance : cells left to the goal, ignoring walls
	const FIntPoint Coord = ToCoord(Index);
	const FIntPoint GoalCoord = ToCoord(GoalIndex);
	return static_cast<float>(FMath::Abs(Coord.X - GoalCoord.X) + FMath::Abs(Coord.Y - GoalCoord.Y));
}

float AGridPathfinder::GetPriority(int32 Index) const
{
	switch (Algorithm)
	{
	case EPathAlgorithm::Dijkstra:
		return CostSoFar[Index]; // g(n)
	case EPathAlgorithm::AStar:
		return CostSoFar[Index] + Heuristic(Index); // g(n) + h(n)
	case EPathAlgorithm::Greedy:
		return Heuristic(Index); // h(n)
	default:
		return 0.f;
	}
}

int32 AGridPathfinder::PopNextFromFrontier()
{
	if (Algorithm == EPathAlgorithm::BFS)
	{
		// Queue : first in, first out
		const int32 NextIndex = Frontier[0];
		Frontier.RemoveAt(0);
		return NextIndex;
	}
	
	if (Algorithm == EPathAlgorithm::DFS)
	{
		// Stack : last in, first out
		return Frontier.Pop();
	}
	
	// Priority : lowest score first
	int32 BestSlot = 0;
	float BestScore = GetPriority(Frontier[0]);
	for (int32 Slot = 1; Slot < Frontier.Num(); ++Slot)
	{
		const float Score = GetPriority(Frontier[Slot]);
		if (Score < BestScore)
		{
			BestScore = Score;
			BestSlot = Slot;
		}
	}
	const int32 NextIndex = Frontier[BestSlot];
	Frontier.RemoveAtSwap(BestSlot);
	return NextIndex;
}

void AGridPathfinder::StartSearch()
{
	UWorld* World = GetWorld();
	if (!IsValid(World))
	{
		return;
	}
	if (!IsValid(StartActor) || !IsValid(GoalActor))
	{
		UE_LOG(LogTemp, Warning, TEXT("%s : assign a Start Actor and a Goal Actor."), *GetName());
		return;
	}
	GetWorldTimerManager().ClearTimer(StepTimerHandle);
	FlushPersistentDebugLines(World);
	BuildGrid();
	
	StartIndex = WorldToIndex(StartActor->GetActorLocation());
	GoalIndex = WorldToIndex(GoalActor->GetActorLocation());
	if (StartIndex == INDEX_NONE || GoalIndex == INDEX_NONE)
	{
		UE_LOG(LogTemp, Warning, TEXT("%s : the Start or Goal actor is outside the grid."), *GetName());
		return;
	}
	
	const int32 NumCells = Cells.Num();
	CostSoFar.Init(TNumericLimits<float>::Max(), NumCells);
	CameFrom.Init(INDEX_NONE, NumCells);
	Explored.Init(false, NumCells);
	Frontier.Reset();
	ExploredCount = 0;
	
	// 1. Put the start in the frontier
	CostSoFar[StartIndex] = 0.f;
	CameFrom[StartIndex] = StartIndex;
	Frontier.Add(StartIndex);
	DrawCell(StartIndex, FColor::Blue, 6.f, true);
	DrawCell(GoalIndex, FColor::Magenta, 6.f, true);
	GetWorldTimerManager().SetTimer(StepTimerHandle, this, &AGridPathfinder::Step, StepInterval, true);
}

void AGridPathfinder::Step()
{
	if (Frontier.Num() == 0)
	{
		// Nothing left to explore - the goal cannot be reached
		FinishSearch(false);
		return;
	}
	
	// 2. Take the next cell out
	const int32 CurrentIndex = PopNextFromFrontier();
	if (Explored[CurrentIndex])
	{
		// Already explored through a cheaper route
		return;
	}
	Explored[CurrentIndex] = true;
	ExploredCount++;
	
	// 3. Is it the goal?
	if (CurrentIndex == GoalIndex)
	{
		FinishSearch(true);
		return;
	}
	
	if (CurrentIndex != StartIndex)
	{
		DrawCell(CurrentIndex, FColor::Yellow, 2.f, true);
	}
	// 4. Add its neighbours to the frontier
	const FIntPoint Coord = ToCoord(CurrentIndex);
	const FIntPoint Directions[4] = { FIntPoint(1, 0), FIntPoint(-1, 0), FIntPoint(0, 1), FIntPoint(0, -1) };
	
	for (const FIntPoint& Direction : Directions)
	{
		const int32 NeighbourX = Coord.X + Direction.X;
		const int32 NeighbourY = Coord.Y + Direction.Y;
		if (!IsInGrid(NeighbourX, NeighbourY))
		{
			continue;
		}
		
		const int32 NeighbourIndex = ToIndex(NeighbourX, NeighbourY);
		if (Cells[NeighbourIndex].bWall || Explored[NeighbourIndex])
		{
			continue;
		}
		
		const float NewCost = CostSoFar[CurrentIndex] + Cells[NeighbourIndex].Cost;
		bool bAddToFrontier = false;
		if (Algorithm == EPathAlgorithm::BFS)
		{
			// Only add a cell the first time it is found
			bAddToFrontier = (CameFrom[NeighbourIndex] == INDEX_NONE);
		}
		else if (Algorithm == EPathAlgorithm::DFS)
		{
			// Always add - the newest cell is explored next
			bAddToFrontier = true;
		}
		else
		{
			// Dijkstra, A*, Greedy : add if this route is cheaper
			bAddToFrontier = (NewCost < CostSoFar[NeighbourIndex]);
		}
		
		if (bAddToFrontier)
		{
			CostSoFar[NeighbourIndex] = NewCost;
			CameFrom[NeighbourIndex] = CurrentIndex;
			Frontier.Add(NeighbourIndex);
			if (NeighbourIndex != GoalIndex)
			{
				DrawCell(NeighbourIndex, FColor::Green, 1.f, true);
			}
		}
	}
}

void AGridPathfinder::FinishSearch(bool bFoundPath)
{
	GetWorldTimerManager().ClearTimer(StepTimerHandle);
	float PathCost = 0.f;
	int32 PathLength = 0;
	if (bFoundPath)
	{
		// Follow CameFrom back from the goal to the start
		int32 CurrentIndex = GoalIndex;
		int32 SafetyCount = Cells.Num();
		while (CurrentIndex != StartIndex && SafetyCount > 0)
		{
			if (CurrentIndex == INDEX_NONE)
			{
				break;
			}
			PathCost += Cells[CurrentIndex].Cost;
			PathLength++;
			
			if (CurrentIndex != GoalIndex)
			{
				DrawCell(CurrentIndex, FColor::Orange, 4.f, true);
			}
			CurrentIndex = CameFrom[CurrentIndex];
			SafetyCount--;
		}
	}
	const FString AlgorithmName = UEnum::GetDisplayValueAsText(Algorithm).ToString();
	const FString Result = bFoundPath? FString::Printf(TEXT("%s : explored %d cells, path %d cells, cost %.0f"), *AlgorithmName, ExploredCount, PathLength, PathCost): FString::Printf(TEXT("%s : no path found after exploring %d cells"), *AlgorithmName, ExploredCount);
	
	UE_LOG(LogTemp, Log, TEXT("%s"), *Result);
	if (IsValid(GEngine))
	{
		GEngine->AddOnScreenDebugMessage(-1, 30.f, FColor::White, Result);
	}
	OnPathfindingFinished.Broadcast(bFoundPath, ExploredCount, PathCost);
}