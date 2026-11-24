// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class AI_CPP : ModuleRules
{
	public AI_CPP(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] {
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"AIModule",
			"NavigationSystem",
			"GameplayTasks",
			"StateTreeModule",
			"GameplayStateTreeModule",
			"GameplayTags",
			"SmartObjectsModule",
			"GameplayBehaviorsModule", //American english here!
			"GameplayBehaviorSmartObjectsModule",
			"UMG",
			"Slate"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"AI_CPP",
			"AI_CPP/Variant_Platforming",
			"AI_CPP/Variant_Platforming/Animation",
			"AI_CPP/Variant_Combat",
			"AI_CPP/Variant_Combat/AI",
			"AI_CPP/Variant_Combat/Animation",
			"AI_CPP/Variant_Combat/Gameplay",
			"AI_CPP/Variant_Combat/Interfaces",
			"AI_CPP/Variant_Combat/UI",
			"AI_CPP/Variant_SideScrolling",
			"AI_CPP/Variant_SideScrolling/AI",
			"AI_CPP/Variant_SideScrolling/Gameplay",
			"AI_CPP/Variant_SideScrolling/Interfaces",
			"AI_CPP/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
