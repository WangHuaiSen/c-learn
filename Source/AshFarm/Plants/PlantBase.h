// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "PlantTypes.h"
#include "Actors/PlantBedTypes.h"
#include "PlantBase.generated.h"


namespace PlantDefaults
{
	const float GROWTH_PROGRESS_THRES    = 0.3f; // 生长期阈值
	const float FLOWERING_PROGRESS_THRES = 0.6f; // 开花期阈值
}


/**
 * 植物基类
 * 
 * Abstract: 抽象类，不能直接实例化
 * BlueprintType: 蓝图类型，可以在蓝图中使用作为蓝图变量
 * Blueprintable：允许使用这个C++类作为蓝图类的父类
 */
UCLASS(Abstract, BlueprintType, Blueprintable,DefaultToInstanced, EditInlineNew, meta = (DisplayName = "植物基类"))
class ASHFARM_API UPlantBase : public UObject
{
	GENERATED_BODY()

	public:
	// 构造函数
	UPlantBase() ;

	// 析构函数
	~UPlantBase() = default;

	// 当构造完成后调用  PostInitProperties
	virtual void PostInitProperties() override;

	// PostEditChangeProperty 当属性格改变时调用，用于更新编辑时状态
	virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;

	// ======================
	// 植物数据配置表
	// ======================

	static TObjectPtr<UDataTable> PlantDataTable;
	static void LoadPlantDataTable();

	// 通过 Rowname行命名 从植物配置数据表加载植物配置
	bool LoadFromPlantDataTable();
	// ======================
	// 植物配置
	// ======================

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "植物", meta = (DisplayName = "行命名", GetOptions = "GetPlantNames"))
	FName RowName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "植物", meta = (DisplayName = "植物属性配置"))
	FPlantConfig PlantConfig;

	// 获取所有植物名称（用于下拉列表）
	
	UFUNCTION(CallInEditor)
	TArray<FName> GetPlantNames() const;


	// ======================
	// 运行时状态 RuntimeState
	// ======================

	// 生长进度
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "植物|生长数据", meta = (DisplayName = "生长进度"))
	float GrowthProgress = 0.0f;

	// 总生长时间
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "植物|生长数据", meta = (DisplayName = "总生长时间"))
	float TotalGrowthTime = 0.0f;


	// 生长阶段
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "植物|生长数据", meta = (DisplayName = "生长阶段"))
	EGrowthStage GrowthStage = EGrowthStage::Seedling;

	// 逆境值（生长过程中，只要环境综合倍率（环境适应程度）低于1.0（作物受罪），就按差距累积逆境值 算出来的不能人工调整）
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "植物|生长数据", meta = (Displayname = "压力等级"))
	float stress = 0.0f;

	// 当前品质
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "植物|生长数据", meta = (Displayname = "当前品质"))
	EPlantQuality CurrentQuality = EPlantQuality::Premium;

	
	// 是否成熟

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "植物|生长数据", meta = (DisplayName = "是否成熟"))
	bool bIsMature = false;



	// ======================
	// 植物功能函数
	// ======================

	// 获取植物名称
	UFUNCTION(BlueprintCallable, Category = "植物", meta = (DisplayName = "获取植物名称"))
	virtual FString GetPlantName() const { return PlantConfig.PlantName; }

	
	// 设置生长阶段
	UFUNCTION(BlueprintCallable, Category = "植物", meta = (DisplayName = "设置生长阶段"))
	void SetGrowthStage();

	// 获取生长阶段
	UFUNCTION(BlueprintCallable, Category = "植物", meta = (DisplayName = "获取生长阶段"))
	virtual EGrowthStage GetGrowthStage() const { return GrowthStage; }
		
	// 获取生长阶段文本
	UFUNCTION(BlueprintCallable, Category = "植物", meta = (DisplayName = "获取生长阶段文本"))
	virtual FString GetGrowthStageText() const; 
	// 获取植物描述
	UFUNCTION(BlueprintCallable, Category = "植物", meta = (DisplayName = "获取植物描述"))
	virtual FText GetPlantDescription() const { return PlantConfig.Description; }
	
	// 根据生长进度获取网格体
	UFUNCTION(BlueprintCallable, Category = "植物", meta = (DisplayName = "根据生长进度获取网格体"))
	virtual UStaticMesh* GetStageMesh() const;

	// 生长
	UFUNCTION(BlueprintCallable, Category = "植物")
	virtual void Grow(
		UPARAM(DisplayName = "时间间隔") float DeltaTime, 
		const FPlantGrowthContext&  GrowthContext
	);
		

	// 设置品质
	UFUNCTION(BlueprintCallable, Category = "植物", meta = (DisplayName = "设置品质"))
	void SetPlantQuality();

	// 获取品质文本
	UFUNCTION(BlueprintCallable, Category = "植物", meta = (DisplayName = "获取品质文本"))
	virtual FString GetPlantQualityText() const;

		
	// 当成熟时调用
	UFUNCTION(BlueprintCallable, Category = "植物", meta = (DisplayName = "当成熟时调用"))
	virtual void OnMature();
	
	// 是否成熟
	UFUNCTION(BlueprintCallable, Category = "植物", meta = (DisplayName = "是否成熟"))
	virtual bool IsMature() const { return bIsMature; }

	// 当死亡时调用
	UFUNCTION(BlueprintCallable, Category = "植物", meta = (DisplayName = "当死亡时调用"))
	virtual void OnDeath();

	// 是否死亡
	UFUNCTION(BlueprintCallable, Category = "植物", meta = (DisplayName = "是否死亡"))
	virtual bool IsDead() const;

	// 计算收获量
	UFUNCTION(BlueprintCallable, Category = "植物", meta = (DisplayName = "计算收获量"))
	virtual float CalculateHarvest() const;

	// 获取生长时间文本
	UFUNCTION(BlueprintCallable, Category = "植物", meta = (DisplayName = "获取生长时间文本"))
	FString GetGrowthTimeText() const;

	// ======================
	// 环境适应函数
	// ======================

	virtual float EvaluateSoilQuality(ESoilQuality SoilQuality) const { return 1.0f; }
	virtual float EvaluateSoilType(ESoilType SoilType) const { return PlantConfig.PreferredSoilType == SoilType ? 1.2f :  1.0f ; }
 	virtual float EvaluateFertility(float Fertility) const { return PlantConfig.FertilityRange.Evaluate(Fertility); }
  	virtual float EvaluateMoisture(float Moisture) const { return PlantConfig.MoistureRange.Evaluate(Moisture); }
	virtual float EvaluateTemperature(float Temperature) const { return PlantConfig.TemperatureRange.Evaluate(Temperature); }	
	virtual float EvaluateRadiation(int32 RadiationLevel) const { return PlantConfig.RadiationRange.Evaluate(RadiationLevel); }
	virtual float EvaluateToxicity(float Toxicity) const { return PlantConfig.ToxicityRange.Evaluate(Toxicity); }	
	virtual float EvaluateWindSpeed(float WindSpeed) const { return PlantConfig.WindSpeedRange.Evaluate(WindSpeed); }
	virtual float EvaluateLightIntensity(float LightIntensity) const { return PlantConfig.LightIntensityRange.Evaluate(LightIntensity); }

};
