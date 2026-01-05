#pragma once

struct FGridCell
{
    int32 Index = -1;

    int32 X = 0;
    int32 Y = 0;
    int32 Z = 0;

    bool operator==(const FGridCell& Other) const
    {
        return Index == Other.Index;
    }
};

// Chunk partitioning is not implemented
struct FGrid3D
{
    void Initialize(
        const FVector& pMin,
        const FVector& pMax,
        int32 pCountX,
        int32 pCountY,
        int32 pCountZ);

    bool IsInside(const FVector& pLocation) const;
    FGridCell* GetCellAtWorldLocation(const FVector& pLocation);

    FGridCell* GetCell(int32 X, int32 Y, int32 Z);

    FVector GetCellMin(const FGridCell& Cell) const;
    FVector GetCellMax(const FGridCell& Cell) const;
    FVector GetCellCenter(const FGridCell& Cell) const;

    void GetNeighbours(
        const FGridCell& Cell,
        TArray<FGridCell*>& OutNeighbours,
        bool bIncludeDiagonals = true);
    
    FVector WrapLocation(FVector& pLocation) const;

    int32 GetTotalCellCount() const { return TotalCount; }

private:
    FVector Min;
    FVector Max;
    FVector CellSize;

    int32 CountX = 0;
    int32 CountY = 0;
    int32 CountZ = 0;
    int32 TotalCount = 0;

    TArray<FGridCell> Cells;

    bool IsValidCoord(int32 X, int32 Y, int32 Z) const;
    int32 ToIndex(int32 X, int32 Y, int32 Z) const;
};
