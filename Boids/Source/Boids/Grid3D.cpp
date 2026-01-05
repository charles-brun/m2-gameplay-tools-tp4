#include "Grid3D.h"

void FGrid3D::Initialize(
    const FVector& pMin,
    const FVector& pMax,
    int32 pCountX,
    int32 pCountY,
    int32 pCountZ)
{
    Min = pMin;
    Max = pMax;

    CountX = pCountX;
    CountY = pCountY;
    CountZ = pCountZ;

    TotalCount = CountX * CountY * CountZ;
    CellSize = (Max - Min) / FVector(CountX, CountY, CountZ);

    Cells.Reset();
    Cells.Reserve(TotalCount);

    int32 Index = 0;
    for (int32 Z = 0; Z < CountZ; ++Z)
    {
        for (int32 Y = 0; Y < CountY; ++Y)
        {
            for (int32 X = 0; X < CountX; ++X)
            {
                FGridCell Cell;
                Cell.Index = Index;
                Cell.X = X;
                Cell.Y = Y;
                Cell.Z = Z;

                Cells.Add(Cell);
                ++Index;
            }
        }
    }
}

bool FGrid3D::IsInside(const FVector& pLocation) const
{
    // Check if location is within all the cube sides
    return pLocation.X >= Min.X && pLocation.X < Max.X && pLocation.Y >= Min.Y && pLocation.Y < Max.Y && pLocation.Z >= Min.Z && pLocation.Z < Max.Z;
}

FGridCell* FGrid3D::GetCellAtWorldLocation(const FVector& pLocation)
{
    if (!IsInside(pLocation))
    {
        return nullptr;
    }

    const FVector Local = pLocation - Min;

    const int32 X = FMath::FloorToInt(Local.X / CellSize.X);
    const int32 Y = FMath::FloorToInt(Local.Y / CellSize.Y);
    const int32 Z = FMath::FloorToInt(Local.Z / CellSize.Z);

    return GetCell(X, Y, Z);
}

FGridCell* FGrid3D::GetCell(int32 X, int32 Y, int32 Z)
{
    if (!IsValidCoord(X, Y, Z))
    {
        return nullptr;
    }

    return &Cells[ToIndex(X, Y, Z)];
}

FVector FGrid3D::GetCellMin(const FGridCell& Cell) const
{
    return Min + FVector(Cell.X, Cell.Y, Cell.Z) * CellSize;
}

FVector FGrid3D::GetCellMax(const FGridCell& Cell) const
{
    return GetCellMin(Cell) + CellSize;
}

FVector FGrid3D::GetCellCenter(const FGridCell& Cell) const
{
    return GetCellMin(Cell) + CellSize * 0.5f;
}

void FGrid3D::GetNeighbours(
    const FGridCell& Cell,
    TArray<FGridCell*>& OutNeighbours,
    bool bIncludeDiagonals)
{
    OutNeighbours.Reset();

    for (int32 DZ = -1; DZ <= 1; ++DZ)
    {
        for (int32 DY = -1; DY <= 1; ++DY)
        {
            for (int32 DX = -1; DX <= 1; ++DX)
            {
                if (DX == 0 && DY == 0 && DZ == 0)
                {
                    continue;
                }

                if (!bIncludeDiagonals &&
                    FMath::Abs(DX) + FMath::Abs(DY) + FMath::Abs(DZ) > 1)
                {
                    continue;
                }

                const int32 NX = Cell.X + DX;
                const int32 NY = Cell.Y + DY;
                const int32 NZ = Cell.Z + DZ;

                if (IsValidCoord(NX, NY, NZ))
                {
                    OutNeighbours.Add(GetCell(NX, NY, NZ));
                }
            }
        }
    }
}

bool FGrid3D::IsValidCoord(int32 X, int32 Y, int32 Z) const
{
    return
        X >= 0 && X < CountX &&
        Y >= 0 && Y < CountY &&
        Z >= 0 && Z < CountZ;
}

int32 FGrid3D::ToIndex(int32 X, int32 Y, int32 Z) const
{
    return X + Y * CountX + Z * CountX * CountY;
}

FVector FGrid3D::WrapLocation(FVector& pLocation) const
{
    float Margin = 0.01f;
    FVector NewLocation = pLocation;

    if (pLocation.X < Min.X)
    {
        NewLocation.X = Max.X - Margin;
    }
    else if (pLocation.X >= Max.X)
    {
        NewLocation.X = Min.X + Margin;
    }

    if (pLocation.Y < Min.Y)
    {
        NewLocation.Y = Max.Y - Margin;
    }
    else if (pLocation.Y >= Max.Y)
    {
        NewLocation.Y = Min.Y + Margin;
    }

    if (pLocation.Z < Min.Z)
    {
        NewLocation.Z = Max.Z - Margin;
    }
    else if (pLocation.Z >= Max.Z)
    {
        NewLocation.Z = Min.Z + Margin;
    }

    return NewLocation;
}
