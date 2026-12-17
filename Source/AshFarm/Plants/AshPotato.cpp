// Fill out your copyright notice in the Description page of Project Settings.


#include "Plants/AshPotato.h"


// 构造函数
UAshPotato::UAshPotato()
{
    // 已经设置在PlantConfig中 可以在UE中编辑这部分就可以不要了
    // PlantConfig.PlantName = TEXT("灰烬土豆");
    // PlantConfig.GrowthSpeed = 0.8f;
    // PlantConfig.WaterConsumption = 0.025f;
}

// 评估肥力
float UAshPotato::EvaluateFertility(float Fertility) const
{
    // 土豆不喜欢肥力为0的环境
    if (Fertility >= 50.0f)
    {
        return 1.0f;
    }
    else if (Fertility >= 20.0f)
    {
        return 0.8f;
    } 
    else
    {
        return 0.0f;
    }
}
// 评估湿度
float UAshPotato::EvaluateMoisture(float Moisture) const
{
    // 土豆喜欢80%以下的湿度，
    if (Moisture >= 0.8f)
    {
        return 0.5f;
    }
    else
    {
        return 1.0f;
    }
}

// OnMature
void UAshPotato::OnMature()
{
    
    Super::OnMature() ;
    UE_LOG(LogTemp, Warning, TEXT("土豆鼓起来一个包"));
}
