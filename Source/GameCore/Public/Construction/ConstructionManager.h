#pragma once

#include "CoreMinimal.h"

#include "Buildings/BuildingFactory.h"
#include "Buildings/Stubs/ConstructableStub.h"
#include "GridHex.h"
#include "Resources/ResourceAmount.h"
#include "ConstructionManager.generated.h"

class UCity;



UCLASS(BlueprintType)
class GAMECORE_API UConstructionManager : public UObject, public FTickableGameObject
{
	GENERATED_BODY()

public:
	/**
	 * @brief Calibrates the ConstructionManager for the chosen City
	 * @return A pointer to the ready to work manager
	 */

	UFUNCTION(BlueprintCallable)
	static UConstructionManager* GetConstructionManager(UCity* InCurrentCity);

	//TODO Get Price of BuildingType, check with city resources if affordable => mark building red/normal, repeat every frame for smooth transition
	//TODO once enough resources are available

	//Setup
	//UFUNCTION(BlueprintCallable)
	//void SetCurrentStubSpawnPos(const FVector NewStubSpawnPos) { CurrentStubSpawnPos = NewStubSpawnPos; }
	//Stub
	UFUNCTION(BlueprintCallable)
	void SelectConstructable(EConstructableType ConstructableType);
	UFUNCTION(BlueprintCallable)
	void CancelSelection();
	//Actual Building Placement
	void ConstructableHoveredAt(AGridHex* HitHex, const FVector& LineTraceHitPos);
	//Two Rotation Functions to avoid having to use ERotationDirection in Blueprints
	//This allows us to use a negative enum value to multiply with rotation values
	UFUNCTION(BlueprintCallable)
	void RotateClockwise(); //TODO pull RotationDirection into common enums
	UFUNCTION(BlueprintCallable)
	void RotateCounterclockwise();

	UFUNCTION(BlueprintCallable)
	void PlaceConstructable();

	virtual void Tick(float DeltaTime) override;
	virtual TStatId GetStatId() const override;

private:
	//Internal Setup
	UConstructionManager();
	inline static TObjectPtr<UConstructionManager> Instance = nullptr; //TODO Create ConstructionManager Instances for each city -> store settings
	UPROPERTY()
	UCity* City;
	UPROPERTY()
	APlayerController* PlayerController;
	UPROPERTY()
	UWorld* World;

	UPROPERTY()
	TObjectPtr<AConstructableStub> CurrentConstructableStub;
	FVector CurrentCenter;
	UPROPERTY()
	TArray<AGridHex*> CurrentHexes;
	FResourcePackage CurrentCost;
	bool CurrentLocationValidPlacement;
	UPROPERTY()
	TArray<AGridHex*> CurrentlyMarkedHexes;
	bool CurrentBuildingAffordable;
	bool WasValidLastTick;

	//Reduce wasted computing power/Safety guard to only Tick when a Building was selected
	bool NeedsToTick;

	//Checks whether the ConstructableStub can be placed on the current GridSquares and
	//updates the Stub's and adjacent Tiles' Meshes to reflect that
	void CheckValidPlacement();
	//Getter to combine affordable and valid location
	bool IsValidPlacement() const;
	//Calls the functions required to determine where to place the hovered Constructable, called once per tick
	void HandleBuildingHovering();
	bool GetMouseLineTraceHit(AGridHex*& HitHex, FVector& HitPos) const;

	//Calculations for the Constructable's Squares

	/**
	* @return The Hex that is used as the Center-Point for the current BuildingStub and Position. Null if Center would be OutOfBounds
	*/
	TTuple<AGridHex*, FVector> GetCenterData(AGridHex* HitHex, const FVector& HitPos) const;

	static FVector GetNodePosition(const FVector& CenterPos, const EPositionInHex PositionInHex);

	//These mark/unmark GridSquares to display whether placing the current Constructable on them is valid or not
	static void MarkHexes(TArray<AGridHex*> Hexes);
	static void UnmarkHexes(TArray<AGridHex*> Hexes);
};
