// Fill out your copyright notice in the Description page of Project Settings.


#include "Plants/PlantBase.h"
#include "UObject/ConstructorHelpers.h"
#include "Engine/StaticMesh.h"
#include "Engine/DataTable.h"
#include "AshFarm.h"

// 初始化植物配置数据表  变量
TObjectPtr<UDataTable> UPlantBase::PlantDataTable = nullptr;

// 当构造完成后调用  PostInitProperties
void UPlantBase::PostInitProperties()
{
    Super::PostInitProperties();
    // 加载植物配置数据表
    LoadPlantDataTable();
    // 从植物配置数据表加载植物配置
    LoadFromPlantDataTable();
}

// PostEditChangeProperty 当属性格改变时调用，用于更新编辑时状态
void UPlantBase::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
{
    Super::PostEditChangeProperty(PropertyChangedEvent);
    
    // NAME_None 为FName的空值
    // 当RowName 改变时并且不为空时候，从植物配置数据表加载植物属性
    if(RowName != NAME_None)
    {
        // 加载植物配置数据表
        LoadPlantDataTable();
        // 从植物配置数据表加载植物属性
        LoadFromPlantDataTable();
    }
}



// 加载植物配置数据表Plant
void UPlantBase::LoadPlantDataTable()
{
  UPlantBase::PlantDataTable = LoadObject<UDataTable>(nullptr,TEXT("/Game/0_/Plants/DT_Plants.DT_Plants"));
  if (!UPlantBase::PlantDataTable)
  {
    UE_LOG(A_LogAshFarm, Error, TEXT(" 植物配置数据表加载失败"));
    return;
  }
  else
  {  
    UE_LOG(A_LogAshFarm, Log, TEXT(" 植物配置数据表加载成功"));
  }

}

// 通过 RowName行命令 从植物配置数据表加载植物配置

bool UPlantBase::LoadFromPlantDataTable()
{
    if (!UPlantBase::PlantDataTable)
    {
        UE_LOG(A_LogAshFarm, Error, TEXT(" 植物配置数据表：未加载"));
        return false;
    }

    FPlantConfig* FoundRow = UPlantBase::PlantDataTable->FindRow<FPlantConfig>(RowName, TEXT(""));
    
    if (!FoundRow)
    {
        UE_LOG(A_LogAshFarm, Error, TEXT(" 植物配置数据表：未找到行命令为 %s 的行"), *RowName.ToString());
        return false;
    }

    PlantConfig = *FoundRow;
    UE_LOG(A_LogAshFarm, Log, TEXT(" 植物配置数据表：加载成功, 植物名称: %s,生长速度: %f"), *PlantConfig.PlantName, PlantConfig.GrowthSpeed);
    return true;
}

// 获取所有植物名称（用于下拉列表）
TArray<FName> UPlantBase::GetPlantNames() const
{
    TArray<FName> PlantNames;
    if (UPlantBase::PlantDataTable)
    {
        PlantNames =  UPlantBase::PlantDataTable->GetRowNames();
    }
    return PlantNames;
}


// 设置生长阶段
void UPlantBase::SetGrowthStage()
{
    float GrowthProgressRatio = GrowthProgress / PlantConfig.MatureProgress;

    // 设置生长阶段
    // 0-30% 幼苗期
    if (GrowthProgressRatio < PlantDefaults::GROWTH_PROGRESS_THRES)
    {
        GrowthStage = EGrowthStage::Seedling;
    }
    else if (GrowthProgressRatio < PlantDefaults::FLOWERING_PROGRESS_THRES)
    {
        GrowthStage = EGrowthStage::Growing;
    }
    else if (GrowthProgressRatio < 1.0f)
    {
        GrowthStage = EGrowthStage::Flowering;
    }
    else
    {
        GrowthStage = EGrowthStage::Mature;
    }
}

// 获取生长阶段文本
FString UPlantBase::GetGrowthStageText() const
{
    switch (GrowthStage)
    {
    case EGrowthStage::Seedling:
        return TEXT("幼苗期");
    case EGrowthStage::Growing:
        return TEXT("生长期");
    case EGrowthStage::Flowering:
        return TEXT("开花期");
    case EGrowthStage::Mature:
        return TEXT("成熟期");
    default:
        return TEXT("未知");
    }
}

// 构造函数
UPlantBase::UPlantBase()
{
    // 初始化植物基础属性
    PlantConfig.PlantName = TEXT("基础植物");
    PlantConfig.GrowthSpeed = 1.0f;
    PlantConfig.WaterConsumption = 0.01f;
    PlantConfig.FertilizerConsumption = 0.01f;
    PlantConfig.MatureProgress = 100.0f;
    GrowthProgress = 0.0f;
    bIsMature = false;
}



// 生长
void UPlantBase::Grow(float DeltaTime, const FPlantGrowthContext&  Context)
{
    // 植物死亡则不生长
    if(IsDead())
    {
        return;
    }
    
    TotalGrowthTime += DeltaTime;
    if (TotalGrowthTime >= PlantConfig.MaxGrowthTime)
    {
        GrowthStage = EGrowthStage::Dead;
        OnDeath();
        return;
    }

	// 没有水活已成熟则不生长
	if (bIsMature)
	{
		return;
	}   

    float EvaluatedMulti = EvaluateSoilQuality(Context.SoilQuality) * 
    EvaluateSoilType(Context.SoilType)* 
    EvaluateFertility(Context.Fertility) * 
    EvaluateMoisture(Context.Moisture) * 
    EvaluateTemperature(Context.Temperature) * 
    EvaluateRadiation(Context.Radiationlevel) * 
    EvaluateToxicity(Context.Toxicity)* 
    EvaluateWindSpeed(Context.WindSpeed)* 
    EvaluateLightIntensity(Context.LightIntensity);

    // ======================逆境累积=====================

    if (EvaluatedMulti < 1.0f)
    {
        stress +=  PlantConfig.sensitivity *(1.0f-EvaluatedMulti) * DeltaTime;
        stress = FMath::Clamp(stress, 0.0f, 100.0f);
        SetPlantQuality();
    }
    

    // 计算生长进度
	GrowthProgress += PlantConfig.GrowthSpeed * EvaluatedMulti * DeltaTime;
    GrowthProgress = FMath::Clamp(GrowthProgress, 0.0f, PlantConfig.MatureProgress);

   
    
    if (GrowthProgress >= PlantConfig.MatureProgress)
    {
        bIsMature = true;
		OnMature();
    }

    SetGrowthStage();
}

// 设置品质
void UPlantBase::SetPlantQuality()
{

    // 设置品质
    if (stress < PlantDefaults::QUALITY_PREMIUM_THRESHOLD)
    {
        CurrentQuality = EPlantQuality::Premium;
    }
    else if (stress < PlantDefaults::QUALITY_NORMAL_THRESHOLD)
    {
        CurrentQuality = EPlantQuality::Normal;
    }
    else
    {
        CurrentQuality = EPlantQuality::Withered;
    }
}

// 获取品质文本
FString UPlantBase::GetPlantQualityText() const
{
    switch (CurrentQuality)
    {
    case EPlantQuality::Premium:
        return TEXT("优质");
    case EPlantQuality::Normal:
        return TEXT("普通");
    case EPlantQuality::Withered:
        return TEXT("干瘪");
    default:
        return TEXT("未知");
    }
}

// 当成熟时调用
void UPlantBase::OnMature()
{
    // 成熟后的逻辑
    UE_LOG(A_LogAshFarm, Warning, TEXT("植物 %s 成熟了"), *GetPlantName());
}

// OnDeath() 当死亡后调用
void UPlantBase::OnDeath()
{
    // 死亡后的逻辑
    UE_LOG(A_LogAshFarm, Warning, TEXT("植物 %s 死亡了"), *GetPlantName());
}

bool UPlantBase::IsDead() const
{
    return GrowthStage == EGrowthStage::Dead;
}   

// 根据生长进度获取网格体
UStaticMesh* UPlantBase::GetStageMesh() const
{

    switch (GrowthStage)
    {
    case EGrowthStage::Seedling:    
        return PlantConfig.SeedlingMesh.LoadSynchronous();
    case EGrowthStage::Growing:
        return PlantConfig.GrowthMesh.LoadSynchronous();
    case EGrowthStage::Flowering:
        return PlantConfig.FloweringMesh.LoadSynchronous();
    case EGrowthStage::Mature:
        return PlantConfig.MatureMesh.LoadSynchronous();
    
        default:
        return nullptr;
    }
 
}


// 计算收获量
float UPlantBase::CalculateHarvest() const
{
    // 植物死亡则不收获
    if(GrowthStage == EGrowthStage::Dead)
    {
        return 0.0f;
    }

    // 计算品质倍率
    float QualityMulti = 1.0f;
    switch(CurrentQuality)
    {
    case EPlantQuality::Premium:
        QualityMulti = PlantDefaults::QUALITY_PREMIUM_HARVEST_MULTI;
        break;
    case EPlantQuality::Normal:
        QualityMulti = PlantDefaults::QUALITY_NORMAL_HARVEST_MULTI;
        break;
    case EPlantQuality::Withered:
        QualityMulti = PlantDefaults::QUALITY_WITHERED_HARVEST_MULTI;
        break;
    default:
        break;
    }

    return PlantConfig.BaseHarvestAmount * QualityMulti;
}


// 获取生长时间文本
FString UPlantBase::GetGrowthTimeText() const
{
    int TotalSeconds = FMath::RoundToInt(TotalGrowthTime);  // 四舍五入舍去小数部分

    int Hours = TotalSeconds / 3600;
    int Minutes = (TotalSeconds % 3600) / 60;
    int Seconds = TotalSeconds % 60;
    
    if(Hours > 0)
    {
        return FString::Printf(TEXT("%d小时%d分钟%d秒"), Hours, Minutes, Seconds);
    }
    else if(Minutes > 0)
    {
        return FString::Printf(TEXT("%d分钟%d秒"), Minutes, Seconds);
    }
    else
    {
        return FString::Printf(TEXT("%d秒"), Seconds);
    }
}