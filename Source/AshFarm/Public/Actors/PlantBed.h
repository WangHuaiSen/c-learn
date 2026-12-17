// Fill out your copyright notice in the Description page of Project Settings. 
 
#pragma once 
 
#include "CoreMinimal.h" 
#include "GameFramework/Actor.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Plants/PlantBase.h"
#include "Actors/PlantBedTypes.h"
#include "PlantBed.generated.h"


UCLASS()
class ASHFARM_API APlantBed : public AActor 
{ 
	GENERATED_BODY() 
 
	// public: 公开，下面的函数和变量可以在外部调用（蓝图、其他类） 
public:	 
	// Sets default values for this actor's properties 
	 
	// 构造函数，用于初始化类的变量 
	APlantBed();  

	// Bed ID 
	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "种植床", meta = (DisplayName = "种植床ID"))
	int32 BedID = 0;
	




	// 目前种植的作物类型
	UPROPERTY(EditAnywhere,Instanced, BlueprintReadWrite, Category = "种植", meta = (DisplayName = "当前作物类型"))
	TObjectPtr<UPlantBase> CurrentPlant;

	// 土壤状态
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "土壤", meta = (DisplayName = "土壤状态"))
	ESoilQuality SoilQuality = ESoilQuality::Normal; // 在某个范围内取中间的值 我们都用 ：： 两个冒号  这个地方是一个枚举
 
	// 土壤类型 ESoilStatus SoilType 
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "土壤", meta = (DisplayName = "土壤类型"))
	ESoilType SoilType = ESoilType::Loam;
	
	
	// 土壤肥力 
	// UPROPERTY: 定义一个属性，告诉UE这个变量要注册进反射系统，选的变量可以在蓝图中编辑和使用
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "土壤", meta = (DisplayName = "土壤肥力")) // 公开到蓝图
	float SoilFertility = PlantBedDefaults::DEFAULT_SOIL_FERTILITY;
	
 	// 最大肥力
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "土壤", meta = (DisplayName = "最大肥力"))
	float MaxSoilFertility = PlantBedDefaults::DEFAULT_SOIL_MAX_FERTILITY; 
	
	// 土壤湿度
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "土壤", meta = (DisplayName = "土壤湿度"))
	float Moisture = 0.1f; 

	// 最大土壤湿度
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "土壤", meta = (DisplayName = "最大土壤湿度"))
	float MaxMoisture = 1.0f; 

	// 土壤温度
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "土壤", meta = (DisplayName = "土壤温度"))
	float Temperature = 26.0f;

	// 辐射等级
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "土壤", meta = (DisplayName = "辐射等级"))
	int32 RadiationLevel = 0;
 
	// 毒性等级
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "土壤", meta = (DisplayName = "毒性等级"))
	float Toxicity = 0.0f;



	//获取土壤肥力 
	UFUNCTION(BlueprintCallable,Category = "土壤", meta = (DisplayName = "获取土壤肥力")) 
	float GetSoilFertility() const; 
 
	//设置土壤肥力 
	UFUNCTION(BlueprintCallable,Category = "土壤", meta = (DisplayName = "设置土壤肥力")) 
	void SetSoilFertility(float Fertility); 

	// 获取所有种植床实例的数量
	UFUNCTION(BlueprintCallable,Category = "土壤", meta = (DisplayName = "获取所有种植床实例的数量"))
	static int32 GetTotalCount();

	// 获取生长速度
	UFUNCTION(BlueprintCallable,Category = "土壤", meta = (DisplayName = "获取生长速度")) 
	float GetGrowthSpeed() const;


	// 获取土壤品质文本
	UFUNCTION(BlueprintCallable,Category = "土壤", meta = (DisplayName = "获取土壤状态文本")) 
	FString GetSoilQualityText() const;

	// 获取土壤类型文本
	UFUNCTION(BlueprintCallable,Category = "土壤", meta = (DisplayName = "获取土壤类型文本")) 
	FString GetSoilTypeText() const;
	
	// 根据土壤品质获取土壤湿度流失率
	UFUNCTION(BlueprintCallable,Category = "土壤", meta = (DisplayName = "根据土壤品质获取土壤湿度流失率")) 
	float GetMoistureLossRateBySoilQuality() const;

	// 根据土壤类型获取土壤肥力流失率
	UFUNCTION(BlueprintCallable,Category = "土壤", meta = (DisplayName = "根据土壤类型获取土壤肥力流失率")) 
	float GetFertilityLossRateBySoilType() const;

	// 根据土壤类型获取土壤湿度流失率
	UFUNCTION(BlueprintCallable,Category = "土壤", meta = (DisplayName = "根据土壤类型获取土壤湿度流失率")) 
	float GetMoistureLossRateBySoilType() const;

	// 设置土壤湿度流失
	UFUNCTION(BlueprintCallable,Category = "土壤", meta = (DisplayName = "设置土壤湿度流失量")) 
	void SetMoistureLossPerSecond(float DeltaTime);



	// 设置土壤肥力流失
	UFUNCTION(BlueprintCallable,Category = "土壤", meta = (DisplayName = "设置土壤肥力流失量")) 
	void SetFertilityLossPerSecond(float DeltaTime);

	
	// 清除死亡植物
	UFUNCTION(BlueprintCallable,Category = "土壤", meta = (DisplayName = "清除死亡植物"))
	void ClearDeadPlant();

	// 收获植物
	UFUNCTION(BlueprintCallable,Category = "土壤", meta = (DisplayName = "收获植物"))
	void Harvest();
	
	// 类似于蓝图中的构造脚本，每次拖动或修改值的时都会被调用
	virtual void OnConstruction(const FTransform& Transform) override;

	// // 评估种植结果
	// UFUNCTION(BlueprintCallable,Category = "土壤", meta = (DisplayName = "评估种植结果"))
	// FString EvaluatePlanted(ECropType Crop) const;

	// // 获取作物名称
	// UFUNCTION(BlueprintCallable,Category = "土壤", meta = (DisplayName = "获取作物名称"))
	// FString GetCropName(ECropType Crop) const;
	
	// ==========================
	// 统计数据
	// ==========================

	// 记录土壤状态转换次数
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "土壤", meta = (DisplayName = "土壤状态转换次数"))
	int32 TransitionCount = 0;
 
	// 保护 下面的函数和变量可以在本类内部和子类调用，其他类不能调用
protected: 

	// Called when the game starts or when spawned 
	virtual void BeginPlay() override; 


	// 组件就不需要给其他类调用
 
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = "Root")
	TObjectPtr<USceneComponent> Root;

	// 静态网格体组件
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadWrite, Category = "Mesh")
	TObjectPtr<UStaticMeshComponent> Mesh;
 
	// 种植点组件
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadWrite, Category = "PlantingPoint")
	TObjectPtr<USceneComponent> PlantingPoint;
 
	// 碰撞盒组件
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadWrite, Category = "CollisionBox")
	TObjectPtr<UBoxComponent> CollisionBox;


	// 静态网格体组件
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadWrite, Category = "Mesh", meta = (DisplayName = "植物网格体"))
	TObjectPtr<UStaticMeshComponent> PlantMesh;


	// 更新土壤肥力
	UFUNCTION(BlueprintCallable,Category = "土壤", meta = (DisplayName = "更新土壤肥力"))
	void UpdateSoilQuality();

	// 更新植物网格体
	UFUNCTION(BlueprintCallable,Category = "土壤", meta = (DisplayName = "更新植物网格体"))
	void UpdatePlantMesh();



public: 
	// Called every frame 
	virtual void Tick(float DeltaTime) override; 

	// EndPlay Event
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
 
private: 
	//static 静态变量
	//统计所有APlantBed实例的数量
	static int32 TotalCount;
 
};