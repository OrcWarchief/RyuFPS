#include "HUD/ChatBox.h"
#include "Components/Widget.h"
#include "Components/ScrollBox.h"
#include "Components/ScrollBoxSlot.h"
#include "Components/EditableTextBox.h"
#include "Components/TextBlock.h"
#include "Blueprint/WidgetTree.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/PlayerState.h"
#include "PlayerController/BlasterPlayerController.h"
#include "Framework/Application/SlateApplication.h"

void UChatBox::NativeConstruct()
{
    Super::NativeConstruct();

    OwningController = GetOwningPlayer();

    if (ChatInput)
    {
        ChatInput->OnTextCommitted.AddDynamic(this, &UChatBox::HandleTextCommitted);
    }
}

void UChatBox::HandleTextCommitted(const FText& Text, ETextCommit::Type CommitMethod)
{
    if (CommitMethod != ETextCommit::OnEnter || Text.IsEmpty()) return;

    // 보낸 사람 이름은 로컬 변수로 확보
    APlayerState* PS = OwningController ? OwningController->PlayerState : nullptr;
    const FString Sender = PS ? PS->GetPlayerName() : TEXT("Player");
    const FString Msg = Text.ToString();

    if (OwningController)
    {
        if (ABlasterPlayerController* PC = Cast<ABlasterPlayerController>(OwningController))
        {
            PC->ServerSendChat(Msg);
        }
    }

    // 입력창 정리 + 포커스 유지
    if (ChatInput)
    {
        ChatInput->SetText(FText::GetEmpty());
        if (OwningController) ChatInput->SetUserFocus(OwningController);
    }
    BlurInput(OwningController);
}

bool UChatBox::HasInputFocus(APlayerController* PC) const
{
    return ChatInput && (ChatInput->HasUserFocus(PC) || ChatInput->HasKeyboardFocus());
}

void UChatBox::FocusInput(APlayerController* PC)
{
    if (!ChatInput || !PC) return;

    PC->bShowMouseCursor = false;
    PC->SetIgnoreLookInput(true);

    FInputModeGameAndUI Mode;
    Mode.SetWidgetToFocus(ChatInput->TakeWidget());
    Mode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
    Mode.SetHideCursorDuringCapture(true);
    PC->SetInputMode(Mode);

    ChatInput->SetUserFocus(PC);
}

void UChatBox::BlurInput(APlayerController* PC)
{
    if (!PC) return;

    PC->SetIgnoreLookInput(false);
    FInputModeGameOnly GameOnly;
    PC->SetInputMode(GameOnly);
    PC->bShowMouseCursor = false;

    FSlateApplication::Get().ClearKeyboardFocus(EFocusCause::SetDirectly);
}

UTextBlock* UChatBox::MakeLineWidget(const FText& Text)
{
    if (!WidgetTree) return nullptr;

    UTextBlock* Line = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass());
    if (Line)
    {
        Line->SetAutoWrapText(true);
        Line->SetText(Text);
    }
    return Line;
}

void UChatBox::AppendLine(const FString& Sender, const FString& Message)
{
    const FText LineText = FText::Format(
        FText::FromString(TEXT("{0}: {1}")),
        FText::FromString(Sender),
        FText::FromString(Message)
    );

    UTextBlock* LineWidget = MakeLineWidget(LineText);
    if (!LineWidget) return;

    if (ChatScroll) // ScrollBox가 있으면 우선 사용
    {
        if (UScrollBoxSlot* ChatSlot = Cast<UScrollBoxSlot>(ChatScroll->AddChild(LineWidget)))
        {
            ChatSlot->SetPadding(FMargin(4.f, 2.f));
        }
        ChatScroll->ScrollToEnd();
    }

    LineWidgets.Add(LineWidget);

    // 라인 개수 제한
    if (MaxLines > 0 && LineWidgets.Num() > MaxLines)
    {
        if (UTextBlock* First = LineWidgets[0])
        {
            if (ChatScroll)
                ChatScroll->RemoveChild(First);
        }
        LineWidgets.RemoveAt(0);
    }
}