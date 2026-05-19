#include "ProceduralMountainActor.h"
#include "ProceduralMeshComponent.h"
#include "PhysicsEngine/BodySetup.h"

AProceduralMountainActor::AProceduralMountainActor()
{
	PrimaryActorTick.bCanEverTick = false;
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	MountainMesh = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("MountainMesh"));
	MountainMesh->SetupAttachment(RootComponent);
	MountainMesh->bUseAsyncCooking = true;

	MountainHeight = 1000.0f;
	NoiseScale = 0.005f;
	Roughness = 0.6f;
	RandomSeed = 12345;
	GridResolution = 100;
	GridSize = 5000.0f;
	bGenerateCollision = true;
	NumClimbRoutes = 3;
	ClimbRouteWidth = 200.0f;
}

void AProceduralMountainActor::BeginPlay()
{
	Super::BeginPlay();
}

void AProceduralMountainActor::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	GenerateMountain();
}

void AProceduralMountainActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AProceduralMountainActor::GenerateMountain()
{
	if (!MountainMesh) return;

	Vertices.Empty();
	Triangles.Empty();
	Normals.Empty();
	UV0.Empty();
	VertexColors.Empty();

	GenerateClimbRoutes();
	CreateMeshGeometry();

	MountainMesh->CreateMeshSection_Deprecated(
		0,
		Vertices,
		Triangles,
		Normals,
		UV0,
		VertexColors,
		TArray<FProcMeshTangent>(),
		bGenerateCollision
	);

	if (bGenerateCollision)
	{
		UpdateMeshCollision();
	}
}

void AProceduralMountainActor::RegenerateMountain()
{
	if (MountainMesh)
	{
		MountainMesh->ClearAllMeshSections();
	}
	GenerateMountain();
}

void AProceduralMountainActor::CreateMeshGeometry()
{
	const float HalfGridSize = GridSize * 0.5f;
	const float CellSize = GridSize / (float)GridResolution;

	for (int32 Y = 0; Y <= GridResolution; ++Y)
	{
		for (int32 X = 0; X <= GridResolution; ++X)
		{
			float WorldX = -HalfGridSize + (X * CellSize);
			float WorldY = -HalfGridSize + (Y * CellSize);
			float Height = CalculateHeightAtPosition(WorldX, WorldY);

			FVector Vertex(WorldX, WorldY, Height);
			Vertices.Add(Vertex);

			FVector2D TexCoord((float)X / GridResolution, (float)Y / GridResolution);
			UV0.Add(TexCoord);

			FColor VertexColor;
			float NormalizedHeight = Height / MountainHeight;

			if (NormalizedHeight < 0.3f)
			{
				VertexColor = FColor::Green;
			}
			else if (NormalizedHeight < 0.6f)
			{
				VertexColor = FColor(139, 90, 43);
			}
			else if (NormalizedHeight < 0.85f)
			{
				VertexColor = FColor(128, 128, 128);
			}
			else
			{
				VertexColor = FColor::White;
			}

			VertexColors.Add(VertexColor);
		}
	}

	int32 VerticesPerRow = GridResolution + 1;

	for (int32 Y = 0; Y < GridResolution; ++Y)
	{
		for (int32 X = 0; X < GridResolution; ++X)
		{
			int32 BottomLeft = (Y * VerticesPerRow) + X;
			int32 BottomRight = BottomLeft + 1;
			int32 TopLeft = BottomLeft + VerticesPerRow;
			int32 TopRight = TopLeft + 1;

			Triangles.Add(BottomLeft);
			Triangles.Add(TopLeft);
			Triangles.Add(BottomRight);

			Triangles.Add(BottomRight);
			Triangles.Add(TopLeft);
			Triangles.Add(TopRight);
		}
	}

	Normals.SetNum(Vertices.Num());
	FMemory::Memset(Normals.GetData(), 0, Normals.Num() * sizeof(FVector));

	for (int32 i = 0; i < Triangles.Num(); i += 3)
	{
		FVector& V0 = Vertices[Triangles[i]];
		FVector& V1 = Vertices[Triangles[i + 1]];
		FVector& V2 = Vertices[Triangles[i + 2]];

		FVector Normal = FVector::CrossProduct(V1 - V0, V2 - V0).GetSafeNormal();

		Normals[Triangles[i]] += Normal;
		Normals[Triangles[i + 1]] += Normal;
		Normals[Triangles[i + 2]] += Normal;
	}

	for (FVector& Normal : Normals)
	{
		Normal = Normal.GetSafeNormal();
	}
}

void AProceduralMountainActor::UpdateMeshCollision()
{
	if (MountainMesh && MountainMesh->GetBodySetup())
	{
		MountainMesh->GetBodySetup()->CollisionTraceFlag = CTF_UseComplexAsSimple;
		MountainMesh->GetBodySetup()->bGenerateNonMirroredCollision = false;
		MountainMesh->GetBodySetup()->InvalidatePhysicsData();
		MountainMesh->GetBodySetup()->CreatePhysicsMeshes();
	}
}

float AProceduralMountainActor::CalculateHeightAtPosition(float X, float Y)
{
	float Distance = FMath::Sqrt((X * X) + (Y * Y));
	float CenterHeight = MountainHeight * (1.0f - FMath::Min(Distance / (GridSize * 0.4f), 1.0f));

	float NoiseValue = GetPerlinNoise(X * NoiseScale, Y * NoiseScale, RandomSeed);
	NoiseValue = FMath::Clamp(NoiseValue, 0.0f, 1.0f);

	float BaseHeight = CenterHeight * NoiseValue * Roughness;

	float ClimbRouteInfluence = 0.0f;

	for (const FVector2D& RoutePos : ClimbRoutePositions)
	{
		float RouteDist = FVector2D(X - RoutePos.X, Y - RoutePos.Y).Length();
		float RouteInfluence = FMath::Max(0.0f, 1.0f - (RouteDist / ClimbRouteWidth));

		float RouteHeight = CenterHeight * (1.0f + (RouteInfluence * 0.3f));
		ClimbRouteInfluence = FMath::Max(ClimbRouteInfluence, RouteHeight);
	}

	if (ClimbRouteInfluence > 0.0f)
	{
		BaseHeight = FMath::Lerp(BaseHeight, ClimbRouteInfluence, 0.5f);
	}

	return FMath::Max(0.0f, BaseHeight);
}

void AProceduralMountainActor::GenerateClimbRoutes()
{
	ClimbRoutePositions.Empty();

	const float RouteAngleStep = (2.0f * PI) / (float)NumClimbRoutes;
	const float RouteDistance = GridSize * 0.25f;

	for (int32 i = 0; i < NumClimbRoutes; ++i)
	{
		float Angle = i * RouteAngleStep;
		float RouteX = FMath::Cos(Angle) * RouteDistance;
		float RouteY = FMath::Sin(Angle) * RouteDistance;

		ClimbRoutePositions.Add(FVector2D(RouteX, RouteY));
	}
}

float AProceduralMountainActor::GetPerlinNoise(float X, float Y, int32 Seed)
{
	int32 Xi = FMath::FloorToInt(X);
	int32 Yi = FMath::FloorToInt(Y);

	float Xf = X - Xi;
	float Yf = Y - Yi;

	float U = Xf * Xf * (3.0f - 2.0f * Xf);
	float V = Yf * Yf * (3.0f - 2.0f * Yf);

	float N00 = DotGridGradient(Xi, Yi, Xf, Yf, Seed);
	float N10 = DotGridGradient(Xi + 1, Yi, Xf - 1.0f, Yf, Seed);
	float N01 = DotGridGradient(Xi, Yi + 1, Xf, Yf - 1.0f, Seed);
	float N11 = DotGridGradient(Xi + 1, Yi + 1, Xf - 1.0f, Yf - 1.0f, Seed);

	float IX0 = Interpolate(N00, N10, U);
	float IX1 = Interpolate(N01, N11, U);

	return Interpolate(IX0, IX1, V) * 0.5f + 0.5f;
}

float AProceduralMountainActor::Interpolate(float A, float B, float T)
{
	return A + (B - A) * T;
}

float AProceduralMountainActor::DotGridGradient(int32 IX, int32 IY, float X, float Y, int32 Seed)
{
	uint32 Hash = Seed;
	Hash ^= (uint32)(IX * 73856093);
	Hash ^= (uint32)(IY * 19349663);
	Hash = Hash * 16777619 ^ Hash >> 16;

	int32 Direction = Hash & 3;

	float Gx, Gy;

	switch (Direction)
	{
		case 0:
			Gx = 1.0f;
			Gy = 0.0f;
			break;
		case 1:
			Gx = -1.0f;
			Gy = 0.0f;
			break;
		case 2:
			Gx = 0.0f;
			Gy = 1.0f;
			break;
		case 3:
		default:
			Gx = 0.0f;
			Gy = -1.0f;
			break;
	}

	return (Gx * X + Gy * Y);
}
