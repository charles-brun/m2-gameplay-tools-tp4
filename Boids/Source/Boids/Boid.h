#pragma once

struct FBoid
{
	FVector Position;
	FVector Velocity;
	FVector Acceleration;

	FBoid()
		: Position(FVector::ZeroVector)
		, Velocity(FVector::ZeroVector)
		, Acceleration(FVector::ZeroVector)
	{}
};
