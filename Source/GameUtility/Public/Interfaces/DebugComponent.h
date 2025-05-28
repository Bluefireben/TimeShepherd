// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "DebugComponent.generated.h"

DECLARE_DELEGATE(FOnPerformDebug)

UCLASS(ClassGroup=(Custom))
class GAMEUTILITY_API UDebugComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UDebugComponent();
	void Init(UStaticMeshComponent* StaticMeshComponent);

	UFUNCTION(BlueprintCallable)
	void PerformDebug() const {OnPerformDebug.Execute();}

	FOnPerformDebug OnPerformDebug;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;
};
