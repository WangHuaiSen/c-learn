// Fill out your copyright notice in the Description page of Project Settings.


#include "Actors/PlantBed.h"
#include "DrawDebugHelpers.h"
#include "Actors/PlantBedTypes.h"
#include "UObject/ConstructorHelpers.h"
#include "Engine/StaticMesh.h"
#include "AshFarm.h"

 
//初始化静态变量
int32 APlantBed::TotalCount = 0;

// Sets default values

APlantBed::APlantBed()
    : BedID(0)
    , SoilFertility(1.0f)
    , MaxSoilFertility(1.0f)
    , Moisture(0.1f)
    , MaxMoisture(1.0f)
    , Temperature(26.0f)
    , RadiationLevel(0)
    , Toxicity(0.0f)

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

    PlantingPoint = CreateDefaultSubobject<USceneComponent>(TEXT("种植点"));
    PlantingPoint -> AttachToComponent(Mesh, FAttachmentTransformRules::KeepRelativeTransform);
    PlantingPoint -> SetRelativeLocation(FVector(0.0f, 0.0f, 20.0f));


    PlantMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PlantMesh"));
    PlantMesh -> AttachToComponent(PlantingPoint, FAttachmentTransformRules::KeepRelativeTransform);
    PlantMesh -> SetCollisionEnabled(ECollisionEnabled::NoCollision);// 植物网格体不开启碰撞

    CollisionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("碰撞盒"));
 
    CollisionBox -> AttachToComponent(Mesh, FAttachmentTransformRules::KeepRelativeTransform);
    // 碰撞盒组件大小
    CollisionBox -> SetBoxExtent( FVector(100.0f, 100.0f, 100.0f));// 按照中心点左右生成 所以这里写50 实际是100
    // 碰撞盒组件的相对位置
    CollisionBox -> SetRelativeLocation( FVector(0.0f, 0.0f, 20.0f));
    // 碰撞盒组件碰撞配置
    CollisionBox -> SetCollisionProfileName(TEXT("OverlapAllDynamic"));



}

void APlantBed::OnConstruction(const FTransform& Transform)

{

    Super::OnConstruction(Transform);

    UpdateSoilQuality();// 初始化土壤肥力
    UpdatePlantMesh();// 初始化植物网格体

}




// 析构函数，用于释放类的变量


// Called when the game starts or when spawned

void APlantBed::BeginPlay()

{

    Super::BeginPlay();

    ensureAlwaysMsgf(MaxSoilFertility > 0.0f, TEXT("土壤肥力必须大于0"));
    ensureAlwaysMsgf(MaxMoisture >= 0.0f, TEXT("土壤湿度必须大于等于0"));

    APlantBed::TotalCount++;

    TransitionCount = 0; // 初始化土壤变化次数为0
    // 初始化土壤肥力
    UpdateSoilQuality();

}
// EndPlay Event
void APlantBed::EndPlay(const EEndPlayReason::Type EndPlayReason)

{

    Super::EndPlay(EndPlayReason);

    // 减少静态变量的值
    APlantBed::TotalCount--;
}

// Called every frame

void APlantBed::Tick(float DeltaTime)

{
    // DeltaTime: 帧之间的间隔时间
    Super::Tick(DeltaTime);

    // %d: decimal整数占位符，用于打印整数
    // %s: string符，用于打印字符串
    // %f: float符，用于打印浮点数
    // print Log 打印APlantBed::TotalCount
    //UE_LOG(A_LogAshFarm, Warning, TEXT("种植床数量: %d"), APlantBed::TotalCount);
    



    SetFertilityLossPerSecond(DeltaTime); // 设置土壤肥力流失

    // 无辐射时，土壤肥力自愈
    if(RadiationLevel == 0)
    {
        SoilFertility += PlantBedDefaults::FERTILITY_RECOVERY_PER_SECOND * DeltaTime;
        SoilFertility =  FMath::Clamp(SoilFertility, 0.0f, MaxSoilFertility);
    }

    SoilFertility = FMath::Clamp(SoilFertility, 0.0f, MaxSoilFertility);

    SetMoistureLossPerSecond(DeltaTime);  // 设置土壤湿度流失

    // 更新土壤肥力
    UpdateSoilQuality();

    // 植物生长
    if (CurrentPlant != nullptr)
    
    {
        // 更新生长上下文
        FPlantGrowthContext Context;
        Context.SoilQuality = SoilQuality;
        Context.SoilType = SoilType;
        Context.Fertility = SoilFertility;
        Context.Moisture = Moisture;
        Context.Temperature = Temperature;
        Context.Radiationlevel = RadiationLevel;
        Context.Toxicity = Toxicity;

        // 运行了子类的Grow函数
        CurrentPlant -> Grow(DeltaTime, Context);
        // 土壤水分消耗
        if(Moisture >= 0.0f)
        {
            Moisture -= CurrentPlant -> PlantConfig.WaterConsumption*DeltaTime;
            Moisture = FMath::Clamp(Moisture, 0.0f, MaxMoisture);
        }

        if(SoilFertility >= 0.0f)
        {
            SoilFertility -= CurrentPlant -> PlantConfig.FertilizerConsumption*DeltaTime;
            SoilFertility = FMath::Clamp(SoilFertility, 0.0f, MaxSoilFertility);
        }
        // 设置植物网格体
        UpdatePlantMesh();

    FVector TextLocation = GetActorLocation() + FVector(0.0f, 0.0f, 100.0f);    // 文本位置 FVector:3D向量

    DrawDebugString(
        GetWorld(), 
        TextLocation, 
        FString::Printf(TEXT("种植床ID: %d \n\n \
            土壤肥力：%f, 土壤品质：%s, 土壤类型：%s, 土壤湿度：%f, \n\n \
            目前作物：%s, 生长进度：%s (%f %s) - %s, 逆境：%f, 品质：%s, \n\n \
            预计产量：%f"), 
        BedID, 
        SoilFertility, 
        *GetSoilQualityText(), 
        *GetSoilTypeText(), 
        Moisture, 
        *CurrentPlant -> GetPlantName(),
        *CurrentPlant -> GetGrowthStageText(),
        CurrentPlant -> GrowthProgress,
        *CurrentPlant -> GetGrowthTimeText(),
        CurrentPlant -> IsDead()? TEXT("已死亡") : TEXT("正常"),
        CurrentPlant -> stress,
        *CurrentPlant -> GetPlantQualityText(),
        CurrentPlant -> CalculateHarvest()), 
     nullptr,
     CurrentPlant -> IsDead()? FColor::Red : FColor::White, 
     0.5f           // 文本显示时间
     );      
    }   
}


// 获取土壤肥力

float APlantBed::GetSoilFertility() const

{

    return SoilFertility;

}


// 设置土壤肥力

void APlantBed::SetSoilFertility(float Fertility)

{

    SoilFertility = Fertility;

}





int32 APlantBed::GetTotalCount()
{
    return TotalCount;
}


// 更新土壤肥力

void APlantBed::UpdateSoilQuality()
{
    ESoilQuality NewSoilQuality = SoilQuality;
    // 如果土壤肥力低于阈值，土壤状态为盐碱地
    if (SoilFertility < PlantBedDefaults::FERTILITY_SALINE_THRESHOLD)
    {
        NewSoilQuality = ESoilQuality::Saline;
    }
    
    // 如果土壤肥力低于阈值，土壤状态为贫瘠
    else if (SoilFertility < PlantBedDefaults::FERTILITY_POOR_THRESHOLD)
    {
        NewSoilQuality = ESoilQuality::Poor;
    }

    // 如果土壤肥力在阈值之间，土壤状态为正常
    else if (SoilFertility < PlantBedDefaults::FERTILITY_FERTILE_THRESHOLD)
    {
        NewSoilQuality = ESoilQuality::Normal;
    }


    // 如果土壤肥力高于阈值，土壤状态为肥沃
    else
    {
        NewSoilQuality = ESoilQuality::Fertile;
    }

    if (NewSoilQuality != SoilQuality)
    {
        SoilQuality = NewSoilQuality;
        TransitionCount++;
        UE_LOG(A_LogAshFarm, Warning, TEXT("种植床ID: %d, 土壤状态: %s , 土壤肥力: %f （第 %d 次转换）"), BedID, *GetSoilQualityText(), SoilFertility, TransitionCount);
    }

}

// 更新植物网格体
void APlantBed::UpdatePlantMesh()
{
    if(CurrentPlant != nullptr)
    {
        UStaticMesh*StageMesh = CurrentPlant -> GetStageMesh();
        if(StageMesh != nullptr)
        {
            PlantMesh -> SetStaticMesh(StageMesh);
        }
    }
    else
    {
        PlantMesh -> SetStaticMesh(nullptr);
    }
}



// 获取生长速度
float APlantBed::GetGrowthSpeed() const
{
    switch (SoilQuality)
    {
    case ESoilQuality::Saline:
        return GROWTH_SPEED_SINE;
    case ESoilQuality::Poor:
        return GROWTH_SPEED_POOR;
    case ESoilQuality::Normal:
        return GROWTH_SPEED_NORMAL;
    case ESoilQuality::Fertile:
        return GROWTH_SPEED_FERTILE;
 
    default:
        UE_LOG(A_LogAshFarm, Warning, TEXT("种植床ID: %d, 未知的土壤状态"), BedID);
        return GROWTH_SPEED_NORMAL;
    }
}

// 获取土壤品质文本
FString APlantBed::GetSoilQualityText() const
{
    switch (SoilQuality){
        case ESoilQuality::Saline:
            return TEXT("盐碱地");
        case ESoilQuality::Poor:
            return TEXT("贫瘠");
        case ESoilQuality::Normal:
            return TEXT("正常");
        case ESoilQuality::Fertile:
            return TEXT("肥沃");

        default:
            return TEXT("未知");
    }
}

// 获取土壤类型文本
FString APlantBed::GetSoilTypeText() const
{
    switch (SoilType){
        case ESoilType::Sand:
            return TEXT(" 沙土");
        case ESoilType::Loam:
            return TEXT(" 泥土");
        case ESoilType::Clay:
            return TEXT(" 黏土");
        default:
            return TEXT("未知");
    }
}

// 根据土壤类型获取土壤肥力流失率
float APlantBed::GetFertilityLossRateBySoilType() const
{
    switch (SoilType)
    {
    case ESoilType::Sand:
        return PlantBedDefaults::FERTILITY_SAND_LOSS_MULTI;
    case ESoilType::Loam:
        return PlantBedDefaults::FERTILITY_LOAM_LOSS_MULTI;
    case ESoilType::Clay:
        return PlantBedDefaults::FERTILITY_CLAY_LOSS_MULTI;
    default:
        UE_LOG(A_LogAshFarm, Warning, TEXT("种植床ID: %d, 未知的土壤类型"), BedID);
        return 0.0f;
    }
}

// 根据土壤品质获取土壤湿度流失率
float APlantBed::GetMoistureLossRateBySoilQuality() const
{
    switch (SoilQuality)
    {
    case ESoilQuality::Saline:
        return PlantBedDefaults::MOISTURE_SALINE_LOSS_MULTI;
    case ESoilQuality::Poor:
        return PlantBedDefaults::MOISTURE_POOR_LOSS_MULTI;
    case ESoilQuality::Normal:
        return PlantBedDefaults::MOISTURE_NORMAL_LOSS_MULTI;
    default:
        UE_LOG(A_LogAshFarm, Warning, TEXT("种植床ID: %d, 未知的土壤品质"), BedID);
        return 0.0f;
    }
}

// 根据土壤类型获取土壤湿度流失率
float APlantBed::GetMoistureLossRateBySoilType() const
{
    switch (SoilType)
    {
    case ESoilType::Sand:
        return PlantBedDefaults::MOISTURE_SAND_LOSS_MULTI;
    case ESoilType::Loam:
        return PlantBedDefaults::MOISTURE_LOAM_LOSS_MULTI;
    case ESoilType::Clay:
        return PlantBedDefaults::MOISTURE_CLAY_LOSS_MULTI;

    default:
        UE_LOG(A_LogAshFarm, Warning, TEXT("种植床ID: %d, 未知的土壤类型"), BedID);
        return 0.0f;
    }
}

// 设置土壤湿度流失
void APlantBed::SetMoistureLossPerSecond(float DeltaTime)
{
    Moisture -= PlantBedDefaults::MOISTURE_LOSS_PER_SECOND * 
        GetMoistureLossRateBySoilQuality() * 
        GetMoistureLossRateBySoilType() *DeltaTime;
    Moisture = FMath::Clamp(Moisture, 0.0f, MaxMoisture);
}

// 设置土壤肥力流失
 void APlantBed::SetFertilityLossPerSecond(float DeltaTime)
{
    SoilFertility -= 
        RadiationLevel * PlantBedDefaults::FERTILITY_LOSS_PER_RADIATION * DeltaTime  // 辐射等级乘数，土壤肥力损失量
        + PlantBedDefaults::FERTILITY_LOSS_PER_SECOND * 
        GetFertilityLossRateBySoilType() *DeltaTime;                   // 时间乘数，土壤肥力自然损失量

    SoilFertility = FMath::Clamp(SoilFertility, 0.0f, MaxSoilFertility);
}



// 清除死亡植物
void APlantBed::ClearDeadPlant()
{
    if(!CurrentPlant)
    {
        UE_LOG(A_LogAshFarm, Warning, TEXT("种植床ID: %d, 没有植物"), BedID);
        return;
    }

    if(!CurrentPlant -> IsDead())
    {
        UE_LOG(A_LogAshFarm, Warning, TEXT("种植床ID: %d 当前植物不是死亡状态"), BedID);
        return;
    }
    UE_LOG(A_LogAshFarm, Warning, TEXT("种植床ID: %d 清除死亡植物"), BedID);
    CurrentPlant = nullptr;
    UpdatePlantMesh();
}
void APlantBed::Harvest()
{
    if(!CurrentPlant)
    {
        UE_LOG(A_LogAshFarm, Warning, TEXT("种植床ID: %d, 没有植物"), BedID);
        return;
    }
    if(CurrentPlant -> IsDead())
    {
        UE_LOG(A_LogAshFarm, Warning, TEXT("种植床ID: %d 当前植物已死亡"), BedID);
        return;
    }

    if(!CurrentPlant -> IsMature())
    {
        UE_LOG(A_LogAshFarm, Warning, TEXT("种植床ID: %d 当前植物未成熟"), BedID);
        return;
    }   
        
    UE_LOG(A_LogAshFarm, Warning, TEXT("种植床ID: %d 收获成熟植物"), BedID);

    FString PlantName          = CurrentPlant -> GetPlantName();
    FName HarvestName          = CurrentPlant -> PlantConfig.HarvestName;
    FString PlantQualityText   = CurrentPlant -> GetPlantQualityText();
    float HarvestAmount        = CurrentPlant -> CalculateHarvest();

    
    // 计算副产品数量
    FString ByproductName = CurrentPlant -> PlantConfig.ByproductName.ToString();
    float ByproductAmount = 0.0f;
    float ByproductChance = CurrentPlant -> PlantConfig.ByproductChance;

    // Fmath::FRand() 生成0-1之间的随机数
    if(FMath::FRand() <= ByproductChance)
    {
        HarvestAmount += ByproductAmount;
    }
    
    UE_LOG(A_LogAshFarm, Warning, 
        TEXT("种植床ID: %d 收获成熟植物，植物名称 %s, 收获物名称 %s, 品质： %s, 收获量 %f\n\n \
              副产品名称 %s, 数量 %f"), 
              BedID, 
              *PlantName, 
              *HarvestName.ToString(), 
              *PlantQualityText, 
              HarvestAmount, 
              *ByproductName, 
              ByproductAmount
            );
    
    CurrentPlant = nullptr;
    UpdatePlantMesh();
}