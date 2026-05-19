#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ProceduralMeshComponent.h"
#include "ProceduralMountainActor.generated.h"

UCLASS()
class PROCEDURALMOUNTAIN_API AProceduralMountainActor : public AActor
{
	GENERATED_BODY()

public:
	AProceduralMountainActor();

	virtual void BeginPlay() override;
	virtual void OnConstruction(const FTransform& Transform) override;
	virtual void Tick(float DeltaTime) override;

	UFUNCTION(BlueprintCallable, Category = "Procedural Mountain")
	void GenerateMountain();

	UFUNCTION(BlueprintCallable, Category = "Procedural Mountain")
	void RegenerateMountain();

protected:
	UPROPERTY(VisibleAnywhere, Category = "Components")
	UProceduralMeshComponent* MountainMesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mountain Settings")
	float MountainHeight = 1000.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mountain Settings")
	float NoiseScale = 0.005f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mountain Settings")
	float Roughness = 0.6f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mountain Settings")
	int32 RandomSeed = 12345;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mountain Settings")
	int32 GridResolution = 100;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mountain Settings")
	float GridSize = 5000.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mountain Settings")
	bool bGenerateCollision = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mountain Settings")
	int32 NumClimbRoutes = 3;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mountain Settings")
	float ClimbRouteWidth = 200.0f;

	TArray<FVector> Vertices;
	TArray<int32> Triangles;
	TArray<FVector> Normals;
	TArray<FVector2D> UV0;
	TArray<FColor> VertexColors;

	float GetPerlinNoise(float X, float Y, int32 Seed);
	float Interpolate(float A, float B, float T);
	float DotGridGradient(int32 IX, int32 IY, float X, float Y, int32 Seed);
	float CalculateHeightAtPosition(float X, float Y);
	void GenerateClimbRoutes();
	void CreateMeshGeometry();
	void UpdateMeshCollision();

private:
	TArray<FVector2D> ClimbRoutePositions;
};
