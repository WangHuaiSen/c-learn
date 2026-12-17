// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Plants/PlantBase.h"
#include "Actors/PlantBedTypes.h"
#include "AshCorn.generated.h"

/**
 * 玉米类
 */
UCLASS(BlueprintType, Blueprintable, meta = (DisplayName = "灰烬玉米基类"))
class ASHFARM_API UAshCorn : public UPlantBase
{
	GENERATED_BODY()

	public:
	// 构造函数
	UAshCorn();
	// 生长 (override重写)
	virtual void Grow(float DeltaTime, const FPlantGrowthContext&  GrowthContext) override;
	
	// 成熟 (override重写)
	virtual void OnMature() override;

	virtual float EvaluateRadiation(int32 RadiationLevel) const override;
	virtual float EvaluateMoisture(float Moisture) const override;
	virtual float EvaluateTemperature(float Temperature) const override;
	virtual float EvaluateFertility(float Fertility) const override;
	};
 