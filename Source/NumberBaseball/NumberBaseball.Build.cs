using UnrealBuildTool;

public class NumberBaseball : ModuleRules
{
	public NumberBaseball(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		// Public/Private 폴더 없이 Core/·UI/ 하위 폴더로 구성 → 모듈 루트를 include 경로에 추가
		// (이게 없으면 "Core/NBGameMode.h" 등 포함 파일을 못 찾음)
		PublicIncludePaths.Add(ModuleDirectory);

		// UMG/Slate: 입력·결과 위젯, EnhancedInput: 입력 모드. 멀티플레이 RPC/Replication은 Engine에 포함
		PublicDependencyModuleNames.AddRange(new[]
		{
			"Core", "CoreUObject", "Engine", "InputCore",
			"UMG", "Slate", "SlateCore", "EnhancedInput"
		});
	}
}
