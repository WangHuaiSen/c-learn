// Fill out your copyright notice in the Description page of Project Settings.


#include "Plants/AshCorn.h"



// 构造函数
UAshCorn::UAshCorn()
{
    // 已经设置在PlantConfig中 可以在UE中编辑这部分就可以不要了
    // PlantConfig.PlantName = TEXT("灰烬玉米");
    // PlantConfig.GrowthSpeed = 2.0f;
    // PlantConfig.WaterConsumption = 0.02f;
    // PlantConfig.FertilizerConsumption = 0.02f;
    // PlantConfig.MatureProgress = 80.0f;
}

// Grow
void UAshCorn::Grow(float DeltaTime, const FPlantGrowthContext& Context)
{
    // 父级
    Super::Grow(DeltaTime, Context);
}

// 成熟
void UAshCorn::OnMature()
{
    Super::OnMature() ;
    UE_LOG(LogTemp, Warning, TEXT("灰烬玉米可以收割了"));
}

// 评估辐射等级
float UAshCorn::EvaluateRadiation(int32 RadiationLevel) const
{
    // 玉米喜欢辐射等级为0的环境
    if (RadiationLevel > 0)
    {
        return 0.0f;
    }
        return 1.0f;
}

// 评估湿度
float UAshCorn::EvaluateMoisture(float Moisture) const
{
    // 玉米喜欢90%以下的湿度，

    if (Moisture > 0.9f)
    {
        return 0.5f;
    }
        return 1.0f;
   
}

// 评估温度
float UAshCorn::EvaluateTemperature(float Temperature) const
{
    // 玉米低于5摄氏度的环境 停止生长
    if (Temperature < 5.0f )
    {
        return 0.0f;
    }
        return 1.0f;
}

// 评估肥力
float UAshCorn::EvaluateFertility(float Fertility) const
{
    // 玉米喜欢肥力为0的环境
    if (Fertility < 30.0f)
    {
        return 0.8f;
    }
        return 1.0f;
}
