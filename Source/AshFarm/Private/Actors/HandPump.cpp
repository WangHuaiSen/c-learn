// Fill out your copyright notice in the Description page of Project Settings.


#include "Actors/HandPump.h"
#include "AshFarm.h"

// Sets default values
AHandPump::AHandPump()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
    SetRootComponent(Root);

    
    Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));


    // namespace: 命名空间，用于组织代码
    ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (MeshAsset.Succeeded())
    {
        Mesh -> SetStaticMesh(MeshAsset.Object.Get());
    }

    Mesh -> AttachToComponent(Root, FAttachmentTransformRules::KeepRelativeTransform);
}

// Called when the game starts or when spawned
void AHandPump::BeginPlay()
{
	Super::BeginPlay();
	// 检查最大水位和最大耐久度是否为0,如果为0，则输出错误信息
	ensureAlwaysMsgf(MaxWater > 0.0f, TEXT("手压井最大水位必须大于0"));
	ensureAlwaysMsgf(MaxDurability > 0.0f, TEXT("手压井最大耐久度必须大于0"));

	// Ensure Mesh
	ensure(Mesh != nullptr);
	
}

// Called every frame
void AHandPump::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}
// 检查水压井是否损坏
bool AHandPump::IsBroken() const
{
	return bIsBroken;
}
// 检查水压井是否正在泵水
bool AHandPump::IsPumping() const
{
	return bIsPumping;
}

// 取水
float AHandPump::TakeWater(float WaterAmount)
{
	
	// 检查以下几种情况
	// 1. 请求不合理（waterAmount <= 0.0f）
	if(WaterAmount <= 0.0f)
	{
		UE_LOG(A_LogAshFarm, Warning, TEXT("手压井ID: %s 取水请求不合理"),*DeviceID.ToString());
		return 0.0f;
	}

	// 2. 设备坏了（bIsBroken == true）
	if(bIsBroken)
	{
		UE_LOG(A_LogAshFarm, Warning, TEXT("手压井ID: %s 已损坏，无法取水"),*DeviceID.ToString());
		return 0.0f;
	}
	
	// 可放水量 = 当前水位 - 保底水位（最小修复水位）
	float AvailableWater = CurrentWater - HandPumpDefaults::MIN_WATER_FOR_REPAIR;

	// 3. 水箱已经到保底水位（CurrentWater <= HandPumpDefaults::MIN_WATER_FOR_REPAIR）
	if(AvailableWater <= 0.0f)
	{
		UE_LOG(A_LogAshFarm, Warning, TEXT("手压井ID: %s 水箱已经到保底水位，无法取水"),*DeviceID.ToString());
		return 0.0f;
	}
	// 4. 水位不足（CurrentWater < WaterAmount）
	float FinalWaterAmount = FMath::Min(AvailableWater, WaterAmount);// FMath::Max() 取较大的值
	
	CurrentWater -= FinalWaterAmount;

	// 复位空转次数
	DryPumpCount = 0;
	UE_LOG(A_LogAshFarm, Warning, TEXT("手压井ID: %s 取水成功，取水量：%f，当前水位：%f"),*DeviceID.ToString(), FinalWaterAmount, CurrentWater);

	// 同事打印到屏幕
	GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Green, FString::Printf(TEXT("手压井ID: %s 取水成功，取水量：%f，当前水位：%f"),*DeviceID.ToString(), FinalWaterAmount, CurrentWater));
	return FinalWaterAmount;
}


// 泵水 PumpWater() 要考虑只有在水压井没坏 且 水位小于最大水位时 才能泵水 void是没有返回值的 
float AHandPump::PumpWater() //这里主要是实现了一个水量增加 打印水量的一个功能 首先是判断水泵是否损坏或者超过最大水位没，其次设置一个临时变量来储存当前水量 如果目的是为了 打印在屏幕上 告知这次泵水增加了多少 以及float是需要一个返回值的 如果水泵坏了或者满了就返回0 打印在屏幕要用genige这个 创建多个结构体去打印
{
	if (!bIsBroken && CurrentWater < MaxWater)
	{

		float LastWater = CurrentWater;// 45

		CurrentWater = FMath::Clamp(CurrentWater + AddWaterPerTime, 0.0f, MaxWater);// 50

		// 耐久度损耗
		Durability = FMath::Clamp(Durability - DurabilityLossPerPump, 0.0f, MaxDurability);

		// 检查手压井是否低于阈值
		if(Durability <= DurabilityCriticalThres)
		{
			UE_LOG(A_LogAshFarm, Warning, TEXT("手压井ID: %s 耐久度：%f 低于危险阈值：%f"),*DeviceID.ToString(), Durability, DurabilityCriticalThres);
		}
		// 检查手压井是否损坏
		if(Durability <= 0.0f)
		{
			bIsBroken = true;
			UE_LOG(A_LogAshFarm, Warning, TEXT("手压井ID: %s  已损坏"),*DeviceID.ToString());
		}
		//泵水次数增加 放在这一堆逻辑后面 他泵水成功了 自然就增加了。
		PumpCount++;

		//TCHAR*: TCHAR类型的指针，指向一个TCHAR类型的变量
		//*DeviceID.ToString(): 将FString类型的DeviceID转换为TCHAR类型的指针
		//* 解引用 将指针指向的变量转换为TCHAR类型的变量
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Green, FString::Printf(TEXT("手压井ID: %s 当前水位: %f"),*DeviceID.ToString(), CurrentWater));

		return CurrentWater - LastWater;// 50-45
	}
	else
	{
		// 空转次数增加
		DryPumpCount++;
		if(DryPumpCount >= 3)
		{
			UE_LOG(A_LogAshFarm, Warning, TEXT("手压井ID: %s 空转次数：%d 别再压了，手柄要断了"),*DeviceID.ToString(), DryPumpCount);
		}

		FString Reason = TEXT("");
		if(bIsBroken)
		{
			Reason = TEXT("手压井已损坏,需要修复");
		}
		else if(CurrentWater >= MaxWater)
		{
			Reason = TEXT("水位已到最大水位，无法继续泵水");
		}

		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red, FString::Printf(TEXT("手压井ID: %s 泵水失败： %s"),*DeviceID.ToString(), *Reason));

		return 0.0f;
	}
}

// 获取当前水位占比
float AHandPump::GetWaterPercentage() const
{
	ensureAlwaysMsgf(MaxWater > 0.0f, TEXT("手压井最大水位必须大于0"));
	
	if(MaxWater == 0.0f)
	{
		return 0.0f;
	}

	return CurrentWater / MaxWater;
}
// 获取当前耐久度占比
float AHandPump::GetDurabilityPercentage() const
{
	ensureAlwaysMsgf(MaxDurability > 0.0f, TEXT("手压井耐久度必须大于0"));

	if(MaxDurability == 0.0f)
	{
		return 0.0f;
	}
	return Durability / MaxDurability;
}

// 修复手压井
bool AHandPump::Repair()
{

	if(!bIsBroken)
	{
		UE_LOG(A_LogAshFarm, Warning, TEXT("手压井ID: %s 未损坏 无需修复"),*DeviceID.ToString());
		return false;

	}

	//  检查修复次数够不够
	if(RepairAttempts <=0)
	{
		UE_LOG(A_LogAshFarm, Warning, TEXT("手压井ID: %s 已修复次数不足 无法修复"),*DeviceID.ToString());
		return false;
	}
	// 检查水位是否足够10.0..HandPumpDefaults::MIN_WATER_FOR_REPAIR（10.0）
	if(CurrentWater < HandPumpDefaults::MIN_WATER_FOR_REPAIR)
	{
		UE_LOG(A_LogAshFarm, Warning, TEXT("手压井ID: %s 水位不足 无法修复"),*DeviceID.ToString());
		return false;
	}

	RepairAttempts--;
		

	CurrentWater -= HandPumpDefaults::MIN_WATER_FOR_REPAIR;
	CurrentWater = FMath::Clamp(CurrentWater, 0.0f, MaxWater);

	// 复位空转次数
	DryPumpCount = 0;

	// TODO: 需要耗材修复
	// 恢复手压井的耐久度
	Durability = MaxDurability * HandPumpDefaults::REPAIR_RESTORE_PERCENT;

	bIsBroken = false;
	UE_LOG(A_LogAshFarm, Warning, TEXT("手压井ID: %s 已修复, 修复剩余次数：%d, 耐久度修复到：%f"), *DeviceID.ToString(), RepairAttempts, Durability);
	return true;
}

// Maintain()
FString AHandPump::Maintain()
{
	FString Report = TEXT("");   // 巡检报告
	bool bDidSomething = false;	 // 是否有需要修复的问题： 这一趟有没有干活。

	// ============== 第一关 检查手压井是否损坏 ==============
	if(bIsBroken)
	{
		// TODO: Repair只返回了是否修复成功 但是没有返回失败原因 有待优化
		if(Repair())
		{
			Report += TEXT("手压井坏了 已修复\n");
			bDidSomething = true;
		}
		else
		{
			Report += TEXT("手压井坏了 修复失败\n");
			
			// 修复失败 并坏了 巡检到此结束
			return Report;
		}
	}

	// ================ 第二关：耐久度检查 ================
	if(GetWaterPercentage() <= HandPumpDefaults::DEFAULT_LOW_WATER_THRES) // 调用百分比的原因是 不同手压井的最大储水量是不一样的
	{
		float PumpedWater = PumpWater();
		Report += FString::Printf(TEXT("手压井水位不足，已泵水 %f 单位水。"), PumpedWater);
		bDidSomething = true;
	} 

	if(!bDidSomething)
	{
		Report += TEXT("手压井一切正常");

	}
	return Report;
}	



