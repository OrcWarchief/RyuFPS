#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ChatBox.generated.h"

class UScrollBox;
class UVerticalBox;
class UEditableTextBox;
class UTextBlock;

UCLASS()
class BLASTER_API UChatBox : public UUserWidget
{
    GENERATED_BODY()

public:
    virtual void NativeConstruct() override;

    UFUNCTION(BlueprintCallable, Category = "Chat")
    void AppendLine(const FString& Sender, const FString& Message);

    UFUNCTION()
    void HandleTextCommitted(const FText& Text, ETextCommit::Type CommitMethod);

    UPROPERTY(meta = (BindWidgetOptional)) UScrollBox* ChatScroll;

    UPROPERTY(meta = (BindWidget)) UEditableTextBox* ChatInput;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Chat")
    int32 MaxLines = 200;

    UFUNCTION(BlueprintCallable) 
    bool HasInputFocus(APlayerController* PC) const;
    UFUNCTION(BlueprintCallable) 
    void FocusInput(APlayerController* PC); // 채팅 모드로 진입
    UFUNCTION(BlueprintCallable) 
    void BlurInput(APlayerController* PC);  // 게임 모드로 복귀

protected:
    UTextBlock* MakeLineWidget(const FText& Text);

private:
    UPROPERTY() APlayerController* OwningController = nullptr;
    UPROPERTY() TArray<UTextBlock*> LineWidgets;
};