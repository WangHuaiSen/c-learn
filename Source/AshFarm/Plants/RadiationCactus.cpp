// Fill out your copyright notice in the Description page of Project Settings.


#include "Plants/RadiationCactus.h"

// 构造函数
URadiationCactus::URadiationCactus()
{
    // 已经设置在PlantConfig中 可以在UE中编辑这部分就可以不要了
    // PlantConfig.PlantName = TEXT("辐射仙人掌");
    // PlantConfig.WaterConsumption = 0.005f;
    RowName = TEXT("辐射仙人掌");
}

// 评估土壤类型
float URadiationCactus::EvaluateSoilType(ESoilType SoilType) const
{
    if (SoilType == ESoilType::Sand)
    {
        return 1.5f;
    }
        return 1.0f;
}

float URadiationCactus::EvaluateRadiation(int32 Radiationlevel) const
{
    if (Radiationlevel == 1)
    {
        return 1.0f;
    }
        return 0.0f;
}
