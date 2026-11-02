// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GridPathfinder.generated.h"

UENUM(BlueprintType)
enum class EPathAlgorithm : uint8
{
	BFS UMETA(DisplayName = "Breadth-First Search"),
	DFS UMETA(DisplayName = "Depth-First Search"),
	Dijkstra UMETA(DisplayName = "Dijkstra"),
	AStar UMETA(DisplayName = "A*"),
	Greedy UMETA(DisplayName = "Greedy Best-First")
};

// Other classes (UI, Level Blueprint) can listen for the result
// without the pathfinder knowing about them.
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnPathfindingFinished, bool, bFoundPath, int32, CellsExplored, float, PathCost);
// One cell of the grid

struct FGridCell
{
	bool bWall = false;
	float Cost = 1.f;
};

UCLASS()
class AI_CPP_API AGridPathfinder : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AGridPathfinder();

	UFUNCTION(BlueprintCallable, Category = "Pathfinding")
	void StartSearch();

	UPROPERTY(BlueprintAssignable, Category = "Pathfinding")
	FOnPathfindingFinished OnPathfindingFinished;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	TObjectPtr<USceneComponent> GridRoot;

	UPROPERTY(EditAnywhere, Category = "Pathfinding")
	EPathAlgorithm Algorithm = EPathAlgorithm::BFS;

	UPROPERTY(EditInstanceOnly, Category = "Pathfinding")
	TObjectPtr<AActor> StartActor;

	UPROPERTY(EditInstanceOnly, Category = "Pathfinding")
	TObjectPtr<AActor> GoalActor;

	// Seconds between steps - lower is faster
	UPROPERTY(EditAnywhere, Category = "Pathfinding", meta = (ClampMin = "0.01"))
	float StepInterval = 0.03f;

	UPROPERTY(EditAnywhere, Category = "Grid", meta = (ClampMin = "2"))
	int32 GridWidth = 20;

	UPROPERTY(EditAnywhere, Category = "Grid", meta = (ClampMin = "2"))
	int32 GridHeight = 20;

	UPROPERTY(EditAnywhere, Category = "Grid", meta = (ClampMin = "10.0"))
	float CellSize = 100.f;

	// Actors with this tag block their cells
	UPROPERTY(EditAnywhere, Category = "Grid")
	FName WallTag = TEXT("Wall");

	// Actors with this tag make their cells cost more
	UPROPERTY(EditAnywhere, Category = "Grid")
	FName MudTag = TEXT("Mud");

	UPROPERTY(EditAnywhere, Category = "Grid", meta = (ClampMin = "1.0"))
	float MudCost = 5.f;

private:
	void BuildGrid();

	void Step();

	void FinishSearch(bool bFoundPath);

	int32 PopNextFromFrontier();

	float GetPriority(int32 Index) const;

	float Heuristic(int32 Index) const;

	bool IsInsideAnyActor(const FVector& Point, const TArray<AActor*>& Actors) const;

	bool IsInGrid(int32 X, int32 Y) const;

	int32 ToIndex(int32 X, int32 Y) const;

	FIntPoint ToCoord(int32 Index) const;

	int32 WorldToIndex(const FVector& Location) const;

	FVector IndexToWorld(int32 Index) const;

	void DrawCell(int32 Index, const FColor& Color, float Height, bool bSolid) const;

	TArray<FGridCell> Cells;

	TArray<int32> Frontier; // queue, stack or open list - depends on the algorithm

	TArray<float> CostSoFar; // g(n)

	TArray<int32> CameFrom; // used to trace the path back

	TArray<bool> Explored;

	int32 StartIndex = INDEX_NONE;

	int32 GoalIndex = INDEX_NONE;

	int32 ExploredCount = 0;

	FTimerHandle StepTimerHandle;

};
