#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Boid.h"
#include "Grid3D.h"
#include "Swarm.generated.h"

UCLASS()
class ABoidSwarm : public AActor
{
	GENERATED_BODY()

public:
	ABoidSwarm();

	void BeginPlay() override;
	void Tick(float DeltaTime) override;

	UPROPERTY(EditAnywhere, Category="Boids")
	int32 NumBoids = 1000;

	UPROPERTY(EditAnywhere, Category="Boids")
	float MaxSpeed = 600.f;

	UPROPERTY(EditAnywhere, Category="Boids")
	float MaxForce = 300.f;

	UPROPERTY(EditAnywhere, Category="Boids")
	float AlignmentPerceptionRadius = 400.f;
	
	UPROPERTY(EditAnywhere, Category="Boids")
	float SeparationPerceptionRadius = 300.f;

	UPROPERTY(EditAnywhere, Category="Boids")
	float CohesionPerceptionRadius = 200.f;
	
	UPROPERTY(EditAnywhere, Category="Boids")
	float MaxSeparationRange = 250.f;
	
	UPROPERTY(EditAnywhere, Category="Boids")
	float AvoidanceRange = 400.f;

	UPROPERTY(EditAnywhere, Category="Boids")
	float SeparationWeight = 1.5f;

	UPROPERTY(EditAnywhere, Category="Boids")
	float AlignmentWeight = 1.0f;

	UPROPERTY(EditAnywhere, Category="Boids")
	float CohesionWeight = 1.0f;

	UPROPERTY(EditAnywhere, Category="Boids")
	float AvoidanceWeight = 1.0f;

	UPROPERTY(EditAnywhere, Category="Grid")
	float GridSize = 5000.0f;

	UPROPERTY(EditAnywhere, Category="Rendering")
	UStaticMesh* BoidMesh;

private:

	UPROPERTY()
	UInstancedStaticMeshComponent* ISM;

	FGrid3D Grid3D;
	TArray<FBoid> Boids;

	void InitializeBoids();
	FQuat GetBoidRotation(FBoid& pBoid);
	FVector ObjectAvoidance(FBoid& pBoid);
	void ApplyBehaviour(FBoid& pBoid);
	void UpdateBoids(float DeltaTime);
};
