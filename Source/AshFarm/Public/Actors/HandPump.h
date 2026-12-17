// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "HandPump.generated.h"

namespace HandPumpDefaults
{
	// C++中 我们定义某一个宏和变量的时候 一般全大写
	// constexpr 定义常量 效率最高 编译时计算 不能再运行时修改   
	// constexpr 仅用于int float bool C++原生数据
	// constexpr 不能使用UPROPERTY
	static constexpr float MIN_WATER_FOR_REPAIR              = 10.0f;            // 最小修复水位
	static constexpr float REPAIR_RESTORE_PERCENT            = 0.80f;            // 修复耐久度占比

	static constexpr float DEFAULT_WATER                     = 40.0f;			 // 默认水位
	static constexpr float DEFAULT_MAX_WATER                 = 100.0f;			 // 默认最大水位
	static constexpr float DEFAULT_LOW_WATER_THRES           = 0.5f;			 // 默认低水位阈值 = 0.5f

	static constexpr float DEFAULT_ADD_WATER_PER_TIME        = 10.0f;            // 默认每次按下泵增加的水位
	static constexpr float DEFAULT_DURABILITY                = 100.0f;	         // 默认最大耐久度
	static constexpr float DEFAULT_MAX_DURABILITY            = 100.0f;           // 默认耐久度
	static constexpr float DEFAULT_DURABILITY_LOSS_PER_PUMP  = 2.0f;             // 默认泵水消耗
	static constexpr float DEFAULT_DURABILITY_CRITICAL_THRES = 10.0f;            // 默认耐久度危险阈值
	static constexpr int32 DEFAULT_REPAIR_ATTEMPTS           = 20;	             // 默认可修复次数
 
}

UCLASS()
class ASHFARM_API AHandPump : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AHandPump(); 



	// ===============================
	// 水位参数
	// ===============================
	#pragma region 水位参数
	// 当前水位
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "水箱状态",meta = (DisplayName = "当前水位",ClampMin = "0"))
	float CurrentWater = HandPumpDefaults::DEFAULT_WATER;
	// 最大水位
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "水箱状态",meta = (DisplayName = "最大水位",ClampMin = "50",ClampMax = "500"))
	float MaxWater = HandPumpDefaults::DEFAULT_MAX_WATER;	

	// 每次按下泵的增加的水位
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "水箱状态",meta = (DisplayName = "每次按下泵的增加的水位",ClampMin = "0"))
	float AddWaterPerTime = HandPumpDefaults::DEFAULT_ADD_WATER_PER_TIME;
	#pragma endregion 水位参数

	// ===============================
	// 手压井状态
	// ===============================
	#pragma region 手压井状态

 	// ------------------------------
	// 耐久度相关
	// ------------------------------

	// 修复次数
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "手压井状态",meta = (DisplayName = "修复次数",ClampMin = "0"))
	int32 RepairAttempts = HandPumpDefaults::DEFAULT_REPAIR_ATTEMPTS;

	// 耐久度相关
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "手压井状态",meta = (DisplayName = "耐久度"))
	float Durability = HandPumpDefaults::DEFAULT_DURABILITY; // 耐久度
	
	// 最大耐久度
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "手压井状态",meta = (DisplayName = "最大耐久度",ClampMin = "50",ClampMax = "200"))
	float MaxDurability = HandPumpDefaults::DEFAULT_MAX_DURABILITY;


	// 泵水损耗
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "手压井状态",meta = (DisplayName = "泵水损耗",ClampMin = "0.5",ClampMax = "10"))
	float DurabilityLossPerPump = HandPumpDefaults::DEFAULT_DURABILITY_LOSS_PER_PUMP;

	// 耐久度危险阈值
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "手压井状态",meta = (DisplayName = "耐久度危险阈值",ClampMin = "0",ClampMax = "100"))
	float DurabilityCriticalThres = HandPumpDefaults::DEFAULT_DURABILITY_CRITICAL_THRES;

	// 手压井是否损坏
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "手压井状态",meta = (DisplayName = "手压井是否损坏"))
	bool bIsBroken = false; // 是否损坏 b是否 bisBroken 是否损坏 flase 未损坏 true 已损坏

	// 手压井是否正在泵水
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "手压井状态",meta = (DisplayName = "手压井是否正在泵水"))
	bool bIsPumping = false; // 是否正在泵水


	// 检查水压井是否损坏
	UFUNCTION(BlueprintCallable, Category = "手压井状态",meta = (DisplayName = "水压井是否损坏"))
	bool IsBroken() const;
	// 检查水压井是否正在泵水
	UFUNCTION(BlueprintCallable, Category = "手压井状态",meta = (DisplayName = "水压井是否正在泵水"))
	bool IsPumping() const;
	#pragma endregion 手压井状态


	// ===============================
	// 设备参数
	// ===============================

	#pragma region 设备参数

	// 设备名称
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "手压井状态",meta = (DisplayName = "设备名称"))
	FString DeviceName = TEXT("手压井"); 

	// 设备ID
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "手压井状态",meta = (DisplayName = "设备ID"))
	FName DeviceID = FName("Pump_Default");

	// 设备描述
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "手压井状态",meta = (DisplayName = "设备描述"))
	FText DeviceDescription = FText::FromString(TEXT("一口老旧但是还能用的手压井"));	
	#pragma endregion 设备参数

	// ===============================
	// 功能函数
	// ===============================

	// 取水
	UFUNCTION(BlueprintCallable, Category = "手压井功能",meta = (DisplayName = "取水"))
	float TakeWater(float WaterAmount = 10.0f);
	
	// 泵水 PumpWater() 考虑到水位可能不是一整数到最大水位时 所以最好还是用float进行
	UFUNCTION(BlueprintCallable, Category = "手压井功能",meta = (DisplayName = "泵水"))
	float PumpWater();

	// 修复手压井
	UFUNCTION(BlueprintCallable, Category = "手压井功能",meta = (DisplayName = "修复手压井"))
	bool Repair();

	// 巡检手压井 Maintain	
	UFUNCTION(BlueprintCallable, Category = "手压井功能",meta = (DisplayName = "巡检"))
	FString Maintain();

	// 测试修复手压井
	UFUNCTION(CallInEditor, Category = "手压井功能",meta = (DisplayName = "测试修复手压井"))
	void TestRepair(){Repair();};


	// ===============================
	// 统计和数据函数
	// ===============================

	// 获取当前水位占比
	UFUNCTION(BlueprintCallable, Category = "手压井状态",meta = (DisplayName = "获取当前水位占比"))
	float GetWaterPercentage() const;

	// 获取当前耐久度占比
	UFUNCTION(BlueprintCallable, Category = "手压井状态",meta = (DisplayName = "获取当前耐久度占比"))
	float GetDurabilityPercentage() const;

	
	// 泵水次数（变量）
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "手压井状态", meta = (DisplayName = "泵水次数"))// 泵水次数是不能编辑的
	int32 PumpCount = 0;

	// 空转次数（变量）
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "手压井状态", meta = (DisplayName = "空转次数"))
	int32 DryPumpCount = 0;





protected:

	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = "Root")
	TObjectPtr<USceneComponent> Root;

	// 静态网格体组件
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadWrite, Category = "Mesh")
	TObjectPtr<UStaticMeshComponent> Mesh;

	// Called when the game starts or when spawned0
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};


