 // Fill out your copyright notice in the Description page of Project Settings.


#include "Inventory/Inventory.h"
#include "UObject/ConstructorHelpers.h"


// Sets default values
AInventory::AInventory()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	// 降低tick频率， Interval间隔
    PrimaryActorTick.TickInterval = 0.5f;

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

	CollisionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("碰撞盒"));
 
    CollisionBox -> AttachToComponent(Mesh, FAttachmentTransformRules::KeepRelativeTransform);
    // 碰撞盒组件大小
    CollisionBox -> SetBoxExtent( FVector(100.0f, 100.0f, 100.0f));// 按照中心点左右生成 所以这里写50 实际是100
    // 碰撞盒组件的相对位置
    CollisionBox -> SetRelativeLocation( FVector(0.0f, 0.0f, 20.0f));
    // 碰撞盒组件碰撞配置
    CollisionBox -> SetCollisionProfileName(TEXT("OverlapAllDynamic"));



}

// Called when the game starts or when spawned
void AInventory::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AInventory::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}
// 获取资源类型文本
FString AInventory::GetResourceTypeText(EResourcesType Type) const
{
	switch (Type)
	{
	case EResourcesType::Water:
		return TEXT("水");
	case EResourcesType::Wood:
		return TEXT("木材");
	case EResourcesType::Soil:
		return TEXT("土壤");
	case EResourcesType::Fertilizer:
		return TEXT("肥料");
	case EResourcesType::Waste:
		return TEXT("废料");
	case EResourcesType::Gold:
		return TEXT("金币");
	case EResourcesType::Tool:
		return TEXT("工具");
	case EResourcesType::Plant:
		return TEXT("种子");
	default:
		return TEXT("未知资源类型");
	}
}	

// 添加资源 
int32 AInventory::AddResource(EResourcesType Type, int32 Count)
{
	if(Count <= 0)
	{
		UE_LOG(LogTemp, Warning, TEXT("AddResource: 添加资源数量必须大于0"));
		return 0;
	}

	// 限制最大添加数量，不能超过最大容量
	// 查询TArry数组（通过Type）
	// FindByPredicate 从数组中查找第一个满足条件的元素
	// * lambda 表达式: 匿名函数，可以把它当作一个参数传递
	// [Type] 表示捕获 Type 变量，使 Type 变量可以在 lambda 中使用
	// (const FResourcesConfig& Config) 表示 lambda 函数的参数，用于遍历 ResourcesConfig 数组中的每个元素 传递给Config

	const FResourcesConfig* Config = ResourceConfigs.FindByPredicate(
		[Type](const FResourcesConfig& Config)
		{
			return Config.Type == Type;
		}

	);
	// CurrentCount + Count <= Config->MaxCapacity;
	// 获取这个Type的当前数量 CurrentCount
	// TMap.Find(Type) Type为Key 键 ，通过Key查找Value值
	// *CurrentCount 表示解引用指针，获取当前值
	const int32*CurrentCount = ResourcesInventory.Find(Type);
	int32 Current = CurrentCount ? *CurrentCount : 0; 

	// 还能塞多少资源
	int32 CanAdd = FMath::Min(Count,Config->MaxCapacity - Current);

	if(CanAdd <= 0)
	{
		UE_LOG(LogTemp, Warning, TEXT("RemoveResource: 仓库资源 %s] 剩余数量：%d"), *GetResourceTypeText(Type), Current+CanAdd);
		return 0;
	}

	// 添加资源
	// Add: 如果键存在，更新value值
	// 如果键不存在，添加键值对
	ResourcesInventory.Add(Type, Current + CanAdd);
	
	UE_LOG(LogTemp, Warning, TEXT("AddResource: 添加资源成功"));
	return CanAdd;
}

// 移除资源
int32 AInventory::RemoveResource(EResourcesType Type, int32 Count)
{
	if(Count <= 0)
	{
		UE_LOG(LogTemp, Warning, TEXT("RemoveResource: 移除资源数量必须大于0"));
		return 0;
	}

	// 查库存
	const int32*CurrentCount = ResourcesInventory.Find(Type);
	if(!CurrentCount || *CurrentCount <= 0)
	{
		UE_LOG(LogTemp, Warning, TEXT("RemoveResource: 仓库中没有该资源"));
		return 0;
	}
	
	int32 Current = CurrentCount ? *CurrentCount : 0; 
	int32 CanRemove = FMath::Min(Count, Current);

	// 移除资源
	int32 NewCount = Current - CanRemove;
	if(NewCount > 0)
	{
		ResourcesInventory.Add(Type, NewCount); // 更新库存数量
	}
	else
	{
		ResourcesInventory.Remove(Type); // 移除资源
	}
	UE_LOG(LogTemp, Warning, TEXT("RemoveResource: 仓库资源 %s] 剩余数量：%d"), *GetResourceTypeText(Type), NewCount);
	return CanRemove;
}
	


// 查询资源数量
int32 AInventory::GetResourceCount(EResourcesType Type, int32 Count)
{
	const int32*CurrentCount = ResourcesInventory.Find(Type);
	return CurrentCount ? *CurrentCount : 0; 
}

// 检查资源是否足够
bool AInventory::HasEnoughResource(EResourcesType Type, int32 Count) const
{
	const int32*CurrentCount = ResourcesInventory.Find(Type);
	int32 Current = CurrentCount ? *CurrentCount : 0; 
	return Current >= Count;
}
