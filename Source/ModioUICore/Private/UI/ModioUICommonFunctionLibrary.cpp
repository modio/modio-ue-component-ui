/*
 *  Copyright (C) 2024-2026 mod.io Pty Ltd. <https://mod.io>
 *
 *  This file is part of the mod.io UE Plugin.
 *
 *  Distributed under the MIT License. (See accompanying file LICENSE or
 *   view online at <https://github.com/modio/modio-ue/blob/main/LICENSE>)
 *
 */

#include "UI/ModioUICommonFunctionLibrary.h"
#include "Components/TextBlock.h"

#include "Core/ModioModDependencyUI.h"
#include "Core/ModioPropertyOverrides.h"
#include "Core/ModioUserUI.h"
#include "Engine/AssetManager.h"
#include "Internationalization/StringTable.h"
#include "Libraries/ModioModTagOptionsLibrary.h"
#include "Libraries/ModioSDKLibrary.h"
#include "Loc/ModioEnumLocalizationHelpers.h"
#include "ModioSettings.h"
#include "ModioSubsystem.h"
#include "ModioUISubsystem.h"
#include "UI/Interfaces/IModioModCollectionInfoUIDetails.h"
#include "UI/Interfaces/IModioModDependencyUIDetails.h"
#include "UObject/UnrealType.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(ModioUICommonFunctionLibrary)

FText UModioUICommonFunctionLibrary::FormatTimespan(const FTimespan& Timespan, const FText& YearFormat,
                                                    const FText& MonthFormat, const FText& DaysFormat,
                                                    const FText& TodayFormat)
{
	int32 Minutes = Timespan.GetMinutes();
	int32 Hours = Timespan.GetHours();
	int32 Days = Timespan.GetDays();
	int32 Months = Timespan.GetDays() / 30;
	int32 Years = Timespan.GetDays() / 365;

	if (Years > 0)
	{
		return FText::FormatOrdered(YearFormat, Years, Months, Days, Hours, Minutes);
	}
	if (Months > 0)
	{
		return FText::FormatOrdered(MonthFormat, Years, Months, Days, Hours, Minutes);
	}
	if (Days > 0)
	{
		return FText::FormatOrdered(DaysFormat, Years, Months, Days, Hours, Minutes);
	}

	return FText::FormatOrdered(TodayFormat, Years, Months, Days, Hours, Minutes);
}

FText UModioUICommonFunctionLibrary::FormatNumberWithSIUnit(int64 Value, const FText& FormatText)
{
	FFormatOrderedArguments Args;

	static const TCHAR* Prefixes = TEXT("KMGTPEZY");
	int32 Prefix = 0;
	if (Value < 1000)
	{
		Args.Add(FText::AsNumber(Value));
		Args.Add(FText());
		return FText::Format(FormatText, Args);
	}
	while (Value >= (1000000))
	{
		Value /= 1000;
		++Prefix;
	}
	FNumberFormattingOptions Options{};
	Options.MaximumFractionalDigits = 1;
	const double FractionalValue = static_cast<double>(Value) / static_cast<double>(1000);
	Args.Add(FText::AsNumber(FractionalValue, &Options));
	Args.Add(FText::FromString(FString(1, &Prefixes[Prefix])));
	return FText::Format(FormatText, Args);
}

FText UModioUICommonFunctionLibrary::GetLocalizedTagCategory(const FModioTagInfo& InTagInfo)
{
	if (UModioSubsystem* Subsystem = GEngine->GetEngineSubsystem<UModioSubsystem>())
	{
		const FString LanguageCode = UModioSDKLibrary::GetLanguageCodeString(Subsystem->GetLanguage());
		if (const FText* LocalizedText = InTagInfo.TagGroupNameLocalizationData.Find(LanguageCode))
		{
			return *LocalizedText;
		}
	}
	return FText::FromString(InTagInfo.TagGroupName);
}

bool UModioUICommonFunctionLibrary::CheckLogoDownloadEventForDataSource(FModioModID EventModID,
                                                                        EModioLogoSize EventLogoSize,
                                                                        UObject* DataSource,
                                                                        EModioLogoSize RequestedSize)
{
	if (DataSource && DataSource->GetClass()->ImplementsInterface(UModioModInfoUIDetails::StaticClass()))
	{
		FModioModID RequestedID = IModioModInfoUIDetails::Execute_GetModID(DataSource);
		return (EventModID == RequestedID) && (EventLogoSize == RequestedSize);
	}
	return false;
}

bool UModioUICommonFunctionLibrary::CheckCollectionLogoDownloadEventForDataSource(
	FModioModCollectionID EventModCollectionID, EModioLogoSize EventLogoSize, UObject* DataSource,
	EModioLogoSize RequestedSize)
{
	if (DataSource && DataSource->GetClass()->ImplementsInterface(UModioModCollectionInfoUIDetails::StaticClass()))
	{
		FModioModCollectionID RequestedID = IModioModCollectionInfoUIDetails::Execute_GetModCollectionID(DataSource);
		return (EventModCollectionID == RequestedID) && (EventLogoSize == RequestedSize);
	}
	return false;
}

bool UModioUICommonFunctionLibrary::CheckLogoDownloadEvent(FModioModID EventModID, EModioLogoSize EventLogoSize,
                                                           FModioModID RequestedModID, EModioLogoSize RequestedSize)
{
	return (EventModID == RequestedModID) && (EventLogoSize == RequestedSize);
}

bool UModioUICommonFunctionLibrary::CheckCollectionLogoDownloadEvent(FModioModCollectionID EventModCollectionID,
                                                                     EModioLogoSize EventLogoSize,
                                                                     FModioModCollectionID RequestedModCollectionID,
                                                                     EModioLogoSize RequestedSize)
{
	return (EventModCollectionID == RequestedModCollectionID) && (EventLogoSize == RequestedSize);
}

bool UModioUICommonFunctionLibrary::MapValueIntoRangeIndex(const TArray<FInt32Range>& ValueRanges, int32 Value,
                                                           int32& OutIndex)
{
	OutIndex = -1;
	for (int32 RangeIndex = 0; RangeIndex < ValueRanges.Num(); RangeIndex++)
	{
		if (ValueRanges[RangeIndex].Contains(Value))
		{
			OutIndex = RangeIndex;
			return true;
		}
	}
	return false;
}

UModioModTagOptionsUI* UModioUICommonFunctionLibrary::CreateBindableModTagOptions(
	const FModioModTagOptions& InRawOptions)
{
	UModioModTagOptionsUI* BindableOptions = NewObject<UModioModTagOptionsUI>();
	BindableOptions->Underlying = InRawOptions;
	TArray<UModioModTagInfoUI*> BoundTagCategories;
	for (const FModioTagInfo& CurrentTagCategory : UModioModTagOptionsLibrary::GetTags(InRawOptions))
	{
		BoundTagCategories.Add(CreateBindableModTagInfo(CurrentTagCategory));
	}
	BindableOptions->BindableTagCategories = BoundTagCategories;
	return BindableOptions;
}

UModioModTagInfoUI* UModioUICommonFunctionLibrary::CreateBindableModTagInfo(const FModioTagInfo& InRawTagInfo)
{
	UModioModTagInfoUI* BindableTagInfo = NewObject<UModioModTagInfoUI>();
	BindableTagInfo->Underlying = InRawTagInfo;
	BindableTagInfo->LocalizedCategoryName = GetLocalizedTagCategory(InRawTagInfo);
	TArray<UModioModTagUI*> BoundTagValues;
	if (InRawTagInfo.TagGroupValueLocalizationData.Num() > 0)
	{
		for (const FModioModTagLocalizationData& CurrentTag : InRawTagInfo.TagGroupValueLocalizationData)
		{
			BoundTagValues.Add(CreateBindableModTag(CurrentTag));
		}
	}
	else
	{
		for (const FString& CurrentTag : InRawTagInfo.TagGroupValues)
		{
			BoundTagValues.Add(CreateBindableModTagRawValue({CurrentTag, FText::FromString(CurrentTag)}));
		}
	}
	BindableTagInfo->BindableTags = BoundTagValues;
	return BindableTagInfo;
}

UModioModTagUI* UModioUICommonFunctionLibrary::CreateBindableModTag(
	const FModioModTagLocalizationData& InTagLocalizationData)
{
	UModioModTagUI* BindableTag = NewObject<UModioModTagUI>();
	BindableTag->bSelectionState = false;
	BindableTag->Underlying = InTagLocalizationData.Tag;
	BindableTag->LocalizedText = GetLocalizedTagValue(InTagLocalizationData);
	return BindableTag;
}

UModioModTagUI* UModioUICommonFunctionLibrary::CreateBindableModTagRawValue(const FModioModTag& InTag)
{
	UModioModTagUI* NewWrappedTag = NewObject<UModioModTagUI>();
	NewWrappedTag->Underlying = InTag.Tag;
	NewWrappedTag->LocalizedText = InTag.TagLocalized;
	// If your project uses runtime localization for mod tags, do it here - will likely need to do a lookup to get the
	// category of the tag and pass that to GetLocalizedTagValue
	return NewWrappedTag;
}

UModioModTagUI* UModioUICommonFunctionLibrary::CreateBindableModTagRawValueFromString(const FString& InTag)
{
	UModioModTagUI* NewWrappedTag = NewObject<UModioModTagUI>();
	NewWrappedTag->Underlying = InTag;
	return NewWrappedTag;
}

TArray<UModioModTagUI*> UModioUICommonFunctionLibrary::CreateBindableModTagArray(const TArray<FModioModTag>& InTags)
{
	TArray<UModioModTagUI*> OutBoundTags;
	Algo::Transform(InTags, OutBoundTags, &CreateBindableModTagRawValue);
	return OutBoundTags;
}

TArray<UModioModTagUI*> UModioUICommonFunctionLibrary::CreateBindableModTagArrayFromStringArray(
	const TArray<FString>& InTags)
{
	TArray<UModioModTagUI*> OutBoundTags;
	Algo::Transform(InTags, OutBoundTags, &CreateBindableModTagRawValueFromString);
	return OutBoundTags;
}

UModioUserUI* UModioUICommonFunctionLibrary::CreateBindableUser(const FModioUser& InRawUser)
{
	UModioUserUI* NewUserObject = NewObject<UModioUserUI>();
	NewUserObject->Underlying = InRawUser;
	return NewUserObject;
}

TArray<UModioUserUI*> UModioUICommonFunctionLibrary::CreateBindableUserArrayFromArray(
	const TArray<FModioUser>& InUserArray)
{
	TArray<UModioUserUI*> OutBoundUsers;
	Algo::Transform(InUserArray, OutBoundUsers, &CreateBindableUser);
	return OutBoundUsers;
}

UModioModCollectionInfoUI* UModioUICommonFunctionLibrary::CreateBindableModCollection(
	const FModioModCollectionInfo& InRawCollection)
{
	UModioModCollectionInfoUI* CollectionObject = NewObject<UModioModCollectionInfoUI>();
	CollectionObject->Underlying = InRawCollection;
	return CollectionObject;
}

TArray<UModioModCollectionInfoUI*> UModioUICommonFunctionLibrary::CreateBindableModCollectionArrayFromList(
	const FModioModCollectionInfoList& InModCollectionList)
{
	TArray<UModioModCollectionInfoUI*> OutCollections;
	Algo::Transform(InModCollectionList.InternalList, OutCollections, &CreateBindableModCollection);
	return OutCollections;
}

UModioEnumEntryUI* UModioUICommonFunctionLibrary::CreateBindableEnum(const uint8 InValue, const FText InText)
{
	UModioEnumEntryUI* NewEnumObject = NewObject<UModioEnumEntryUI>();
	NewEnumObject->UnderlyingEnumValue = InValue;
	NewEnumObject->UnderlyingEnumValueDisplayText = InText;
	return NewEnumObject;
}

TArray<UModioEnumEntryUI*> UModioUICommonFunctionLibrary::CreateBindableReportTypeEnumArray()
{
	TArray<UModioEnumEntryUI*> OutArray;

	for (EModioReportType ReportType : TEnumRange<EModioReportType>())
	{
		uint8 EnumValue = static_cast<uint8>(ReportType);
		FText EntryText = UModioUIEnumLocalizationLibrary::GetLocalizedTextForEnumByName(
			StaticEnum<EModioReportType>()->GetNameByValue(EnumValue));

		OutArray.Add(CreateBindableEnum(EnumValue, EntryText));
	}

	return OutArray;
}

UModioModDependencyUI* UModioUICommonFunctionLibrary::CreateBindableModDependency(
	const FModioModDependency& InModDependency)
{
	UModioModDependencyUI* BindableModeDependency = NewObject<UModioModDependencyUI>();
	BindableModeDependency->Underlying = InModDependency;
	return BindableModeDependency;
}

UModioModInfoUI* UModioUICommonFunctionLibrary::CreateBindableModInfo(const FModioModInfo& InModInfo)
{
	UModioModInfoUI* BindableMod = NewObject<UModioModInfoUI>();
	BindableMod->Underlying = InModInfo;
	return BindableMod;
}

UModioPlacementsUI* UModioUICommonFunctionLibrary::CreateBindablePlacement(const FModioPlacement& InPlacement)
{
	UModioPlacementsUI* ModioPlacementsUI = NewObject<UModioPlacementsUI>();
	ModioPlacementsUI->Underlying = InPlacement;
	return ModioPlacementsUI;
}

UModioPlacementsUI* UModioUICommonFunctionLibrary::CreateBindablePlacementFromPreset(
	const FModioPresetFilterParams& InPresetFilter, int32 Index)
{
	UModioPlacementsUI* ModioPlacementsUI = NewObject<UModioPlacementsUI>();

	ModioPlacementsUI->Underlying.Name = InPresetFilter.PresetName.ToString();
	ModioPlacementsUI->Underlying.DisplayPosition = Index;
	ModioPlacementsUI->Underlying.Total = InPresetFilter.Count;
	ModioPlacementsUI->Underlying.Type = EModioPlacementType::Filters;
	ModioPlacementsUI->Underlying.ID = Index;
	ModioPlacementsUI->Underlying.Filters = InPresetFilter.ToFilterParams();
	ModioPlacementsUI->Underlying.bEnabled = true;
	ModioPlacementsUI->Underlying.NameLocalized = InPresetFilter.PresetName.ToString();
	ModioPlacementsUI->Underlying.Size = static_cast<EModioPlacementSize>(InPresetFilter.DisplaySize);


	return ModioPlacementsUI;
}

TArray<UModioPlacementsUI*> UModioUICommonFunctionLibrary::CreateBindablePlacementArrayFromList(
	const TArray<FModioPlacement>& InPlacementArray)
{
	TArray<UModioPlacementsUI*> ResultArray;
	Algo::Transform(InPlacementArray, ResultArray, &CreateBindablePlacement);
	return ResultArray;
}

TArray<UModioPlacementsUI*> UModioUICommonFunctionLibrary::CreateBindablePlacementArrayFromPresetList(
	const TArray<FModioPresetFilterParams>& InPresetFilterArray)
{
	TArray<UModioPlacementsUI*> ResultArray;
	int Index = 0;
	for (const FModioPresetFilterParams& InPresetFilter : InPresetFilterArray)
	{
		ResultArray.Add(CreateBindablePlacementFromPreset(InPresetFilter, ++Index));
	}
	return ResultArray;
}

FModioFilterParams UModioUICommonFunctionLibrary::PlacementToFilterParams(
	const TScriptInterface<IModioPlacementsUIDetails>& Placement, bool& bSuccess)
{
	UObject* PlacementObject = Placement.GetObject();
	if (!PlacementObject || IModioPlacementsUIDetails::Execute_GetPlacementType(PlacementObject) !=
	    EModioPlacementType::Filters)
	{
		bSuccess = false;
		return FModioFilterParams();
	}

	bSuccess = true;
	FModioFilterParams Filter = IModioPlacementsUIDetails::Execute_GetPlacementFilter(PlacementObject);
	const int64 Total = IModioPlacementsUIDetails::Execute_GetTotal(PlacementObject);

	return Filter.IndexedResults(0, static_cast<uint64>(Total));
}

TArray<UModioModInfoUI*> UModioUICommonFunctionLibrary::CreateBindableModInfoArrayFromList(
	const FModioModInfoList& InModInfoList)
{
	TArray<UModioModInfoUI*> OutBoundModInfos;
	Algo::Transform(InModInfoList.InternalList, OutBoundModInfos, &CreateBindableModInfo);
	return OutBoundModInfos;
}

TArray<UModioModDependencyUI*> UModioUICommonFunctionLibrary::CreateBindableModDependencyArrayFromArray(
	const TArray<FModioModDependency>& InModDependencyArray)
{
	TArray<UModioModDependencyUI*> OutBoundModDependencies;
	Algo::Transform(InModDependencyArray, OutBoundModDependencies, &CreateBindableModDependency);
	return OutBoundModDependencies;
}

TArray<UModioModDependencyUI*> UModioUICommonFunctionLibrary::CreateBindableModDependencyArrayFromList(
	const FModioModDependencyList& InModDependencyList)
{
	TArray<UModioModDependencyUI*> OutBoundModDependencies;
	Algo::Transform(InModDependencyList.InternalList, OutBoundModDependencies, &CreateBindableModDependency);
	return OutBoundModDependencies;
}

void UModioUICommonFunctionLibrary::AsyncLoadClassArray(const TArray<TSoftClassPtr<UObject>>& SoftClassPtrs,
														const FModioAsyncLoadClassesComplete& OnComplete)
{
	TArray<FSoftObjectPath> AssetsToLoad;
	for (const TSoftClassPtr<UObject>& CurrentSoftClass : SoftClassPtrs)
	{
		AssetsToLoad.Add(CurrentSoftClass.ToSoftObjectPath());
	}

	FStreamableDelegate Delegate = FStreamableDelegate::CreateLambda([AssetsToLoad, OnComplete]() {
		TArray<UClass*> LoadedClasses;
		for (const FSoftObjectPath& CurrentAsset : AssetsToLoad)
		{
			if (UClass* LoadedClass = Cast<UClass>(CurrentAsset.ResolveObject()))
			{
				LoadedClasses.Add(LoadedClass);
			}
		}
		OnComplete.ExecuteIfBound(LoadedClasses);
	});

	FStreamableManager& StreamableManager = UAssetManager::GetStreamableManager();
	StreamableManager.RequestAsyncLoad(AssetsToLoad, MoveTemp(Delegate));
}

FText UModioUICommonFunctionLibrary::GetModioText(FName StringKey)
{
	if (const UModioSettings* PluginSettings = GetDefault<UModioSettings>())
	{
		UStringTable* ModioStringTableAsset = Cast<UStringTable>(PluginSettings->LocalizationStringTable.TryLoad());

		if (ModioStringTableAsset)
		{
			auto StaticLocDataTable = ModioStringTableAsset->GetMutableStringTable();
			return FText::FromStringTable(ModioStringTableAsset->GetStringTableId(), StringKey.ToString());
		}
	}
	return {};
}

bool UModioUICommonFunctionLibrary::IsDesignTime(UWidget* Target)
{
	return (Target && Target->IsDesignTime());
}

bool UModioUICommonFunctionLibrary::IsDesignTimeAsExec(UWidget* Target)
{
	return IsDesignTime(Target);
}

void UModioUICommonFunctionLibrary::ApplyTextPropertyOverridesHelper(
	const struct FSlateFontInfoOverride& FontPropertiesOverride,
	const struct FHAlignOverride& TextJustificationOverride, const struct FTextTransformOverride& TextTransformOverride,
	UObject* Target)
{
	// TODO: This should use a configuration interface rather than relying on the underlying type
	UTextBlock* UnderlyingWidget = Cast<UTextBlock>(Target);
	if (UnderlyingWidget)
	{
		bool bFontPropertiesSet = false;
		FSlateFontInfo ResolvedFontProps =
			UPropertyOverridesLibrary::ResolveFontInfoOverride(FontPropertiesOverride, bFontPropertiesSet);
		if (bFontPropertiesSet)
		{
			UnderlyingWidget->SetFont(ResolvedFontProps);
		}
		bool bTextJustificationSet = false;
		EHorizontalAlignment ResolvedAlignment =
			UPropertyOverridesLibrary::ResolveHAlignOverride(TextJustificationOverride, bTextJustificationSet);
		if (bTextJustificationSet)
		{
			switch (ResolvedAlignment)
			{
				case HAlign_Center:
				case HAlign_Fill:
					UnderlyingWidget->SetJustification(ETextJustify::Center);
					break;
				case HAlign_Left:
					UnderlyingWidget->SetJustification(ETextJustify::Left);
					break;
				case HAlign_Right:
					UnderlyingWidget->SetJustification(ETextJustify::Right);
					break;
			}
		}
		bool bTextTransformSet = false;
		ETextTransformPolicy ResolvedTransform =
			UPropertyOverridesLibrary::ResolveTextTransformOverride(TextTransformOverride, bTextTransformSet);
		if (bTextTransformSet)
		{
			UnderlyingWidget->SetTextTransformPolicy(ResolvedTransform);
		}
	}
}

FText UModioUICommonFunctionLibrary::GetModDisplayPriceText(const FModioModInfo& InModInfo)
{
	UModioUISubsystem* ModioUISubsystem = GEngine->GetEngineSubsystem<UModioUISubsystem>();
	if (!ModioUISubsystem)
	{
		return FText::GetEmpty();
	}

	if (!ModioUISubsystem->IsUGCFeatureEnabled(EModioUIFeatureFlags::FiatMonetization))
	{
		return UModioUnsigned64Library::Conv_FModioUnsigned64ToText(InModInfo.Price);
	}

	bool bValid = false;
	FModioTokenPack FoundSKU = ModioUISubsystem->GetSKUMappingBySKUMappingArray(InModInfo.SKUMappings, bValid);
	if (bValid)
	{
		return FoundSKU.GetDisplayPrice();
	}

	return FText::GetEmpty();
}

#if WITH_EDITORONLY_DATA
bool& UModioUICommonFunctionLibrary::GetLoadPreviewDataFlagMutable()
{
	static bool InternalValue = false;
	return InternalValue;
}

void UModioUICommonFunctionLibrary::SetLoadPreviewDataOverride(bool bEnabled)
{
	GetLoadPreviewDataFlagMutable() = bEnabled;
}

bool UModioUICommonFunctionLibrary::ShouldLoadPreviewData()
{
	return GetLoadPreviewDataFlagMutable();
}
#endif

FText UModioUICommonFunctionLibrary::GetLocalizedTagValue(const FModioModTagLocalizationData& InTagLocalizationData)
{
	if (UModioSubsystem* Subsystem = GEngine->GetEngineSubsystem<UModioSubsystem>())
	{
		const FString LanguageCode = UModioSDKLibrary::GetLanguageCodeString(Subsystem->GetLanguage());
		if (const FText* LocalizedText = InTagLocalizationData.Translations.Find(LanguageCode))
		{
			return *LocalizedText;
		}
	}
	return FText::FromString(InTagLocalizationData.Tag);
}

DEFINE_FUNCTION(UModioUICommonFunctionLibrary::execAsObjectArray)
{
	Stack.MostRecentProperty = nullptr;
	Stack.StepCompiledIn<FArrayProperty>(nullptr);
	void* ArrayAddr = Stack.MostRecentPropertyAddress;
	FArrayProperty* ArrayProperty = CastField<FArrayProperty>(Stack.MostRecentProperty);
	if (!ArrayProperty)
	{
		Stack.bArrayContextFailed = true;
		return;
	}

	P_FINISH;
	P_NATIVE_BEGIN;
		*static_cast<TArray<UObject*>*>(RESULT_PARAM) = BPCastInterfaceToObjectArrayHelper(ArrayAddr, ArrayProperty);
	P_NATIVE_END;
}

DEFINE_FUNCTION(UModioUICommonFunctionLibrary::execValidateWidget)
{
	Stack.MostRecentProperty = nullptr;
	Stack.StepCompiledIn<FInterfaceProperty>(nullptr);
	void* InterfaceAddr = Stack.MostRecentPropertyAddress;
	FInterfaceProperty* InterfaceProperty = CastField<FInterfaceProperty>(Stack.MostRecentProperty);
	if (!InterfaceProperty)
	{
		Stack.bAbortingExecution = true;
		return;
	}

	P_FINISH;
	P_NATIVE_BEGIN;

		// if InterfaceClass member is ever treated as private, get the name from the property and load the uclass by name
		// FString ActualClassName;
		// InterfaceProperty->GetCPPMacroType(ActualClassName);
		// ActualClassName.RightChopInline(1);
		// UClass::TryFindTypeSlow<UClass>(*ActualClassName);

		const FScriptInterface& ScriptInterface = InterfaceProperty->GetPropertyValue(InterfaceAddr);
		UObject* WidgetObject = ScriptInterface.GetObject();
		if (WidgetObject && WidgetObject->GetClass()->ImplementsInterface(InterfaceProperty->InterfaceClass))
		{
			*static_cast<UWidget**>(RESULT_PARAM) = Cast<UWidget>(WidgetObject);
		}
		else
		{
			*static_cast<UWidget**>(RESULT_PARAM) = nullptr;
		}
	P_NATIVE_END;
}