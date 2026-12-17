// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Plants/PlantBase.h"
#include "RadiationCactus.generated.h"

/**
 * 
 */
UCLASS(BlueprintType, meta = (DisplayName = "辐射仙人掌"))
class ASHFARM_API URadiationCactus : public UPlantBase
{
	GENERATED_BODY()
	

public:

	// 构造函数
    URadiationCactus();

	virtual float EvaluateSoilType(ESoilType SoilType) const override;

	virtual float EvaluateRadiation(int32 Radiationlevel) const override;
};
