#pragma once 
 
#include "CoreMinimal.h" 




#define GROWTH_SPEED_SINE    0.0f
#define GROWTH_SPEED_POOR    0.5f
#define GROWTH_SPEED_NORMAL  1.0f
#define GROWTH_SPEED_FERTILE 1.5f




namespace PlantBedDefaults 
{
	static constexpr float DEFAULT_SOIL_FERTILITY             = 60.0f;      // 默认土壤肥力
	static constexpr float DEFAULT_SOIL_MAX_FERTILITY         = 100.0f;     // 默认最大肥力

	static constexpr float FERTILITY_SALINE_THRESHOLD         = 10.0f;      // 肥力盐化阈值 土壤肥力低于此阈值 盐碱地
	static constexpr float FERTILITY_POOR_THRESHOLD           = 30.0f;      // 肥力贫瘠阈值 土壤肥力低于此阈值 贫瘠
	static constexpr float FERTILITY_FERTILE_THRESHOLD        = 70.0f;      // 肥力肥沃阈值 土壤肥力高于此阈值 肥沃

	static constexpr float FERTILITY_LOSS_PER_RADIATION       = 0.01f;      // 辐射等级乘数，土壤肥力损失量
	static constexpr float FERTILITY_LOSS_PER_SECOND          = 0.01f;      // 时间乘数，土壤肥力自然损失量

	static constexpr float MOISTURE_LOSS_PER_SECOND           = 0.005f;     // 归一化，土壤湿度自然流失量
	static constexpr float MOISTURE_SALINE_LOSS_MULTI         = 1.5f;       // 乘数，盐碱地土壤湿度自然流失量
	static constexpr float MOISTURE_POOR_LOSS_MULTI           = 2.0f;       // 乘数，贫瘠土壤湿度自然流失量
	static constexpr float MOISTURE_NORMAL_LOSS_MULTI         = 1.0f;       // 乘数，正常土壤湿度自然流失量
	static constexpr float MOISTURE_FERTILE_LOSS_MULTI        = 1.5f;       // 乘数，肥沃土壤湿度自然流失量

	static constexpr float FERTILITY_SAND_LOSS_MULTI          = 1.5f;       // 乘数，沙土土壤肥力自然流失量
	static constexpr float FERTILITY_LOAM_LOSS_MULTI          = 1.0f;       // 乘数，泥土土壤肥力自然流失量
	static constexpr float FERTILITY_CLAY_LOSS_MULTI          = 0.7f;       // 乘数，黏土土壤肥力自然流失量

	static constexpr float MOISTURE_SAND_LOSS_MULTI         = 2.0f;       // 乘数，沙土土壤湿度自然流失量
	static constexpr float MOISTURE_LOAM_LOSS_MULTI         = 1.0f;       // 乘数，泥土土壤湿度自然流失量
	static constexpr float MOISTURE_CLAY_LOSS_MULTI         = 0.5f;       // 乘数，黏土土壤湿度自然流失量

	static constexpr float FERTILITY_RECOVERY_PER_SECOND     = 0.02f;      // 无辐射时肥力自愈速率（每秒）
}


UENUM(BlueprintType)
enum class ESoilQuality : uint8  // 枚举 只会是我们给出的常量这几个状态 不会出现即使a又是b
{
	Saline    UMETA(DisplayName = "盐碱地"),
	Poor      UMETA(DisplayName = "贫瘠"),
	Normal    UMETA(DisplayName = "正常"),
	Fertile   UMETA(DisplayName = "肥沃"),

 };


 // 土壤类型
 // ESoilType {sand 沙土 Loam 泥土 Clay 黏土}

 UENUM(BlueprintType)
 enum class ESoilType : uint8
 {
	Sand UMETA(DisplayName = "沙土"),
	Loam UMETA(DisplayName = "泥土"),
	Clay UMETA(DisplayName = "黏土"),
 };
// 	None UMETA(DisplayName = "无"),
// 	Wheat UMETA(DisplayName = "小麦"),
// 	Corn UMETA(DisplayName = "玉米"),
// };