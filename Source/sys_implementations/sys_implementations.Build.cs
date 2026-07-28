// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class sys_implementations : ModuleRules
{
	public sys_implementations(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore", "EnhancedInput", "audio_subsystem", "Grim_and_Gore", "MenuManager" });
	}
}
