// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "WidgetBlueprint.h"
#include "Components/TextBlock.h"
#include "ChatTextBlock.generated.h"

/**
 * 
 */
UCLASS()
class BLASTER_API UChatTextBlock : public UWidgetBlueprint
{
	GENERATED_BODY()
public:
	UPROPERTY(meta = (BindWidget))
	UTextBlock* ChatTextSlot;
};
