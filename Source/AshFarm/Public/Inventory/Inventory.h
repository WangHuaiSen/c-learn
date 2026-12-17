// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Inventory/InventoryTypes.h"
#include "Plants/PlantBase.h"
#include "Inventory.generated.h"

UCLASS()
class ASHFARM_API AInventory : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AInventory();
	// ===========================
	// 仓库数据
	// ===========================

	// 资源配置数组
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "仓库", meta = (DisplayName = "资源配置表"))
	TArray<FResourcesConfig> ResourceConfigs;

	// 资源仓库（资源数量映射）<Key, value>
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "仓库", meta = (DisplayName = "资源仓库"))
	TMap<EResourcesType, int32> ResourcesInventory;

	// 已解锁的种子类型，TSet不会有重复元素
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "仓库", meta = (DisplayName = "已解锁的种子类型"))
	TSet<TSubclassOf<UPlantBase>> UnlockedPlantTypes;
	
	// ===========================
	// 仓库功能
	// ===========================	

	// 添加资源

	UFUNCTION(BlueprintCallable, Category = "仓库", meta = (DisplayName = "添加资源"))
	int32 AddResource(EResourcesType Type, int32 Count);

	// 移除资源
	UFUNCTION(BlueprintCallable, Category = "仓库", meta = (DisplayName = "移除资源"))
	int32 RemoveResource(EResourcesType Type, int32 Count);

	// 查询资源数量

	UFUNCTION(BlueprintCallable, Category = "仓库", meta = (DisplayName = "查询资源数量"))
	int32 GetResourceCount(EResourcesType Type, int32 Count);

	// 检查资源是否足够

	UFUNCTION(BlueprintCallable, Category = "仓库", meta = (DisplayName = "检查资源是否足够"))
	bool HasEnoughResource(EResourcesType Type, int32 Count) const;

	// 获取资源类型文本
	UFUNCTION(BlueprintCallable, Category = "仓库", meta = (DisplayName = "获取资源类型文本"))
	FString GetResourceTypeText(EResourcesType Type) const;


protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	// 组件就不需要给其他类调用
 
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = "Root")
	TObjectPtr<USceneComponent> Root;

	// 静态网格体组件
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = "Mesh")
	TObjectPtr<UStaticMeshComponent> Mesh;

	 
	// 碰撞盒组件
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = "CollisionBox")
	TObjectPtr<UBoxComponent> CollisionBox;
public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
