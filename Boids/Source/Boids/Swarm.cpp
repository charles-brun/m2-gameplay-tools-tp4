#include "Swarm.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Engine/World.h"

ABoidSwarm::ABoidSwarm()
{
	PrimaryActorTick.bCanEverTick = true;

	ISM = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("ISM"));
	RootComponent = ISM;
}

void ABoidSwarm::BeginPlay()
{
	Super::BeginPlay();

	// Init cube grid bounds
	FVector Min = GetActorLocation() - GridSize / 2;
	FVector Max = GetActorLocation() + GridSize / 2;
	Grid3D.Initialize(Min, Max, 25, 25, 25);

	// Init instanced static mesh
	ISM->SetStaticMesh(BoidMesh);
	ISM->SetMobility(EComponentMobility::Movable);
	ISM->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	InitializeBoids();
}

void ABoidSwarm::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	UpdateBoids(DeltaTime);
}

void ABoidSwarm::InitializeBoids()
{
	Boids.Reserve(NumBoids);
	ISM->ClearInstances();

	for (int32 i = 0; i < NumBoids; i++)
	{
		FBoid Boid;
		// Set boids spawn location all around the cube grid
		Boid.Position = GetActorLocation()
			- FVector(GridSize/2, GridSize/2, GridSize/2)
			+ FVector(FMath::FRandRange(0, GridSize), FMath::FRandRange(0, GridSize), FMath::FRandRange(0, GridSize));
		Boid.Velocity = FMath::VRand().GetSafeNormal() * MaxSpeed;
		Boid.Acceleration  = FVector::Zero();

		Boids.Add(Boid);
		ISM->AddInstance(FTransform(GetBoidRotation(Boid), Boid.Position));
	}
}

FQuat ABoidSwarm::GetBoidRotation(FBoid& pBoid)
{
	const FQuat BoidRotation = pBoid.Velocity.GetSafeNormal().ToOrientationQuat();
	const FQuat MeshOffset  = FQuat(FVector::RightVector, FMath::DegreesToRadians(90.f));
	return BoidRotation * MeshOffset;
}

// Object avoidance is not implemented
FVector ABoidSwarm::ObjectAvoidance(FBoid& pBoid)
{
	FVector Steering = FVector::ZeroVector;

	FHitResult Hit;
	bool bHit = GetWorld()->LineTraceSingleByChannel(
		Hit,
		pBoid.Position,
		pBoid.Position + pBoid.Velocity.GetSafeNormal() * AvoidanceRange,
		ECC_WorldStatic
	);

	if (bHit)
	{
		FVector Trajectory = pBoid.Position - Hit.ImpactPoint;
		Steering = FMath::GetReflectionVector(Trajectory, Hit.Normal);
	}

	return Steering;
}

void ABoidSwarm::ApplyBehaviour(FBoid& pBoid)
{
	// Behaviour forces applied to this boid each frame
	FVector AlignmentSteering = FVector::ZeroVector;
	FVector CohesionSteering = FVector::ZeroVector;
	FVector SeparationSteering = FVector::ZeroVector;

	// Number of other boids to behave with
	int AlignmentTotal = 0;
	int CohesionTotal = 0;
	int SeparationTotal = 0;

	// All other boids are parsed, need chunk partitioning
	for (FBoid OtherBoid : Boids)
	{
		if (OtherBoid.Position != pBoid.Position)
		{
			// Perception check for each behaviour
			if ((OtherBoid.Position - pBoid.Position).Length() <= AlignmentPerceptionRadius)
			{
				AlignmentSteering += OtherBoid.Velocity;
				AlignmentTotal++;
			}
			if ((OtherBoid.Position - pBoid.Position).Length() <= CohesionPerceptionRadius)
			{
				CohesionSteering += OtherBoid.Position;
				CohesionTotal++;
			}
			if ((OtherBoid.Position - pBoid.Position).Length() <= SeparationPerceptionRadius)
			{
				float Ratio = 1 - (pBoid.Position - OtherBoid.Position).Length() / MaxSeparationRange;
				FVector OtherDirection = (pBoid.Position - OtherBoid.Position).GetSafeNormal() * Ratio;
				SeparationSteering += OtherDirection;
				SeparationTotal++;
			}
		}
	}

	// For each behaviour, get average needed steering and adapt to the boid velocity
	if (AlignmentTotal > 0)
	{
		AlignmentSteering /= AlignmentTotal;
		AlignmentSteering = AlignmentSteering.GetSafeNormal() * MaxSpeed;
		AlignmentSteering -= pBoid.Velocity;
		AlignmentSteering = AlignmentSteering.GetClampedToMaxSize(MaxForce);
	}

	if (CohesionTotal > 0)
	{
		CohesionSteering /= CohesionTotal;
		CohesionSteering -= pBoid.Position;
		CohesionSteering = CohesionSteering.GetSafeNormal() * MaxSpeed;
		CohesionSteering -= pBoid.Velocity;
		CohesionSteering = CohesionSteering.GetClampedToMaxSize(MaxForce);
	}

	if (SeparationTotal > 0)
	{
		SeparationSteering = SeparationSteering.GetSafeNormal() * MaxSpeed;
		SeparationSteering -= pBoid.Velocity;
		SeparationSteering = SeparationSteering.GetClampedToMaxSize(MaxForce);
	}

	// Apply all forces to the boid acceleration
	pBoid.Acceleration += AlignmentSteering * AlignmentWeight;
	pBoid.Acceleration += CohesionSteering * CohesionWeight;
	pBoid.Acceleration += SeparationSteering * SeparationWeight;
}

void ABoidSwarm::UpdateBoids(float DeltaTime)
{
	for (int32 i = 0; i < Boids.Num(); i++)
	{
		FBoid& Boid = Boids[i];

		// Flock behaviour
		ApplyBehaviour(Boid);

		// Boid movement
		Boid.Velocity += Boid.Acceleration * DeltaTime;
		Boid.Velocity = Boid.Velocity.GetClampedToMaxSize(MaxSpeed);
		Boid.Position += Boid.Velocity * DeltaTime;

		// If the boid is getting out of the grid, teleports it to the other side
		Boid.Position = Grid3D.WrapLocation(Boid.Position);

		// Update instanced mesh transform
		ISM->UpdateInstanceTransform(
			i,
			FTransform(GetBoidRotation(Boid), Boid.Position),
			true,
			true
		);

		// Reset acceleration each frame
		Boid.Acceleration *= 0;
	}

	ISM->MarkRenderStateDirty();
}

