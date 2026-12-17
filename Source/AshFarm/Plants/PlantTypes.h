#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "Actors/PlantBedTypes.h"
#include "PlantTypes.generated.h"

namespace PlantDefaults
{
    // 植物品质阈值  
    const float QUALITY_PREMIUM_THRESHOLD        = 5.0f;   // 优质阈值
    const float QUALITY_NORMAL_THRESHOLD         = 15.0f;  // 普通阈值
    const float QUALITY_WITHERED_THRESHOLD       = 30.0f;  // 干瘪阈值

    const float QUALITY_PREMIUM_HARVEST_MULTI    = 1.2f;   // 优质倍率
    const float QUALITY_NORMAL_HARVEST_MULTI     = 1.0f;   // 普通倍率
    const float QUALITY_WITHERED_HARVEST_MULTI   = 0.5f;   // 干瘪倍率

};
// {幼苗期，生长期，开花期，成熟期}
UENUM(BlueprintType) 
enum class EGrowthStage : uint8
{
    Seedling     UMETA(DisplayName = "幼苗期"),
    Growing      UMETA(DisplayName = "生长期"),
    Flowering    UMETA(DisplayName = "开花期"),
    Mature       UMETA(DisplayName = "成熟期"),
    Dead         UMETA(DisplayName = "死亡期"),
};
 

// 植物品质{优质 普通 干缩}
UENUM(BlueprintType)
enum class EPlantQuality : uint8
{
    Premium     UMETA(DisplayName = "优质"),
    Normal      UMETA(DisplayName = "普通"),
    Withered    UMETA(DisplayName = "干瘪"),
};

// 植物生长环境 上下文（context）/ 参数（Params）
USTRUCT(BlueprintType)
struct FPlantGrowthContext
{
    GENERATED_BODY()

    // 构造函数
    FPlantGrowthContext():
        SoilQuality(ESoilQuality::Normal),
        SoilType(ESoilType::Loam),
        Fertility(50.0f),
        Moisture(0.5f),
        Temperature(25.0f),
        Radiationlevel(0),
        Toxicity(0.0f)

    {

    }

    // =================
    // 土壤数据
    // =================
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "植物|生长环境", meta = (DisplayName = "土壤品质")) 
    ESoilQuality SoilQuality;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "植物|生长环境", meta = (DisplayName = "土壤类型")) 
    ESoilType SoilType;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "植物|生长环境", meta = (DisplayName = "土壤肥力")) 
    float Fertility;    

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "植物|生长环境", meta = (DisplayName = "土壤湿度")) 
    float Moisture;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "植物|生长环境", meta = (DisplayName = "环境温度")) 
    float Temperature;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "植物|生长环境", meta = (DisplayName = "辐射等级")) 
    int Radiationlevel; 

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "植物|生长环境", meta = (DisplayName = "毒性等级")) 
    float Toxicity;

    // =================
    // 环境
    // =================
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "植物|生长环境", meta = (DisplayName = "风速", ClampMin = "0.0", ClampMax = "10.0")) 
    float WindSpeed = 0.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "植物|生长环境", meta = (DisplayName = "光照强度", ClampMin = "0.0", ClampMax = "1.0")) 
    float LightIntensity = 0.5f;
};

USTRUCT(BlueprintType,meta = (DisplayName = "植物环境值范围"))
struct FPlantRange{
    GENERATED_BODY() // 改数据表格相关结构体的时候 改完了 需要先关UE 删除Binary文件夹 重新打开UE 不然数据表可能会消失。
    
    // 构造函数
    FPlantRange():
        Min(0.0f),
        OptimalMin(0.4f),
        OptimalMax(0.6f),
        Max(1.0f)
    
    {

    }
   
  
    FPlantRange(float Min, float OptimalMin, float OptimalMax, float Max):
        Min(Min),
        OptimalMin(OptimalMin),
        OptimalMax(OptimalMax),
        Max(Max)
    {

    }

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "植物|生长环境", meta = (DisplayName = "最小值")) 
    float Min = 0.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "植物|生长环境", meta = (DisplayName = "最优最小值")) 
    float OptimalMin = 0.4f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "植物|生长环境", meta = (DisplayName = "最优最大值")) 
    float OptimalMax = 0.6f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "植物|生长环境", meta = (DisplayName = "最大值")) 
    float Max = 1.0f;


    // 评估值
    float Evaluate(float Value) const
    {
        if (Value < Min || Value > Max)
        {
            return 0.0f;
        }

        if (Value >= OptimalMin && Value <= OptimalMax)
        {
            return 1.0f;
        }

        if (Value < OptimalMin)
        {
            float Range = OptimalMin - Min;
            if(Range <= 0.0f)
            {
                return 1.0f;
            }

            float Alpha = (Value - Min) / Range;

            return FMath::Lerp(0.0f, 1.0f, Alpha);
        }

        if (Value > OptimalMax)
        {
            float Range = Max - OptimalMax;
            if(Range <= 0.0f)
            {
                return 0.0f;
            }

            float Alpha = (Value - OptimalMax) / Range;

            return FMath::Lerp(1.0f, 0.0f, Alpha);
        }

        return 1.0f;
    }

};

// 植物配置
USTRUCT(BlueprintType, meta = (DisplayName = "植物配置"))
struct FPlantConfig : public FTableRowBase
{
    GENERATED_BODY()

    // 构造函数
    FPlantConfig():
        PlantName(TEXT("未命名植物")),
        Description(FText::FromString(TEXT("未命名植物的描述"))),
        GrowthSpeed(1.0f),
        WaterConsumption(0.01f),
        FertilizerConsumption(0.01f),
        MatureProgress(100.0f),
        sensitivity(1.0f)
    {

    }

   
	// ======================
	// 植物属性 配置Config
	// ======================

	// 植物名称
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "植物", meta = (DisplayName = "植物名称"))
	FString PlantName;

    // 植物描述
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "植物", meta = (DisplayName = "植物描述"))
    FText Description;

	// 生长速度
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "植物|生长数据", meta = (DisplayName = "生长速度"))
	float GrowthSpeed = 1.0f;

	
	// // 生长速度乘数 已废弃 后续设置了其他乘数 
	// UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "植物|生长数据", meta = (DisplayName = "生长速度乘数"))
	// float GrowthSpeedMulti = 1.0f;

	// 每秒耗水量
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "植物|生长数据", meta = (DisplayName = "每秒耗水量"))
	float WaterConsumption = 0.01f;

	// 每秒肥料损耗

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "植物|生长数据", meta = (DisplayName = "每秒肥料损耗"))
	float FertilizerConsumption = 0.01f;

	// 成熟所需进度
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "植物|生长数据", meta = (DisplayName = "成熟所需进度"))
	float MatureProgress = 100.0f;

	
	// 敏感度（植物的敏感度影响逆境值，土豆（1.5）娇气，仙人掌0.5（皮实）） 
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "植物|生长数据", meta = (Displayname = "敏感度"))
	float sensitivity = 1.0f;

    // 最大生长时间(Sec)(说明：植物油最大生长时间限制：如果超过MaxGrowthTime 还没成熟，植物就死亡)
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "植物|生长数据", meta = (DisplayName = "最大生长时间(Sec)"))
    float MaxGrowthTime = 10.0f;

    // ======================
    // 环境需求
    // ======================

    // 偏好土壤类型
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "植物|环境需求", meta = (DisplayName = "偏好土壤类型"))
    ESoilType PreferredSoilType = ESoilType::Loam;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "植物|环境需求", meta = (DisplayName = "肥力范围"))
    FPlantRange FertilityRange = FPlantRange(0.0f, 10.0f, 90.0f, 100.0f);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "植物|环境需求", meta = (DisplayName = "湿度范围"))
    FPlantRange MoistureRange = FPlantRange(0.0f, 0.3f, 1.0f, 1.0f);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "植物|环境需求", meta = (DisplayName = "温度范围"))
    FPlantRange TemperatureRange = FPlantRange(0.0f, 20.0f, 30.0f, 40.0f);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "植物|环境需求", meta = (DisplayName = "辐射范围"))
    FPlantRange RadiationRange = FPlantRange(0.0f, 0.0f, 0.0f, 0.0f);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "植物|环境需求", meta = (DisplayName = "毒性范围"))
    FPlantRange ToxicityRange = FPlantRange(0.0f, 0.0f, 0.0f, 0.0f);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "植物|环境需求", meta = (DisplayName = "风速范围"))
    FPlantRange WindSpeedRange = FPlantRange(0.0f, 0.0f, 3.0f, 3.0f);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "植物|环境需求", meta = (DisplayName = "光照范围"))
    FPlantRange LightIntensityRange = FPlantRange(0.3f, 0.8f, 1.0f, 1.0f);

 
   
   
   
    // ======================
	// 植物外观 配置Config
	// ======================

	// 幼苗期网络体
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "植物|外观", meta = (DisplayName = "幼苗期网络体"))
	TSoftObjectPtr<UStaticMesh> SeedlingMesh;

	// 生长期网格体
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "植物|外观", meta = (DisplayName = "生长期网格体"))
	TSoftObjectPtr<UStaticMesh> GrowthMesh;
	
	// 开花期网格体
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "植物|外观", meta = (DisplayName = "开花期网格体"))
	TSoftObjectPtr<UStaticMesh> FloweringMesh;

	// 成熟网络体
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "植物|外观", meta = (DisplayName = "成熟网络体"))
	TSoftObjectPtr<UStaticMesh> MatureMesh;  // 这里用了指针 是为了指向某个固定的网络体 而不是直接使用网络体对象

    // ======================
    // 收获物
    // ======================

    // 收获物名称
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "植物|收获物", meta = (DisplayName = "收获物名称"))
    FName HarvestName;

    // 基础收获量
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "植物|收获物", meta = (DisplayName = "基础收获量"))
    float BaseHarvestAmount = 10.0f;

    // 副产品名称
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "植物|收获物", meta = (DisplayName = "副产品名称"))
    FName ByproductName;
    
    // 副产品概率
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "植物|收获物", meta = (DisplayName = "副产品概率", ClampMin = "0", ClampMax = "1"))
    float ByproductChance = 0.0f;

    // 副产品数量
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "植物|收获物", meta = (DisplayName = "副产品数量"))
    float ByproductAmount = 0.0f;





};
