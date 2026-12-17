// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "Plants/PlantBase.h"
#include "Actors/PlantBedTypes.h"
#include "AshPotato.generated.h"

/**
 * 灰烬土豆类
 */
UCLASS(BlueprintType, Blueprintable, meta = (DisplayName = "灰烬土豆基类"))
class ASHFARM_API UAshPotato : public UPlantBase
{
	GENERATED_BODY()

	// 构造函数
	public:
	UAshPotato();

	// 评估肥力
	virtual float EvaluateFertility(float Fertility) const override;

	// 评估湿度
	virtual float EvaluateMoisture(float Moisture) const override;

	// OnMature (override重写)
	virtual void OnMature() override;
	};



 