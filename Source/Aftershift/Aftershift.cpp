#include "Aftershift.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "CanvasItem.h"
#include "Engine/Font.h"
#include "GameFramework/PlayerController.h"
#include "InputCoreTypes.h"
#include "Modules/ModuleManager.h"
#define SHIFT_SQRT FMath::Sqrt
#include "View.h"
#undef SHIFT_SQRT

IMPLEMENT_PRIMARY_GAME_MODULE(FDefaultGameModuleImpl, Aftershift, "Aftershift");

AAftershiftMode::AAftershiftMode()
{
    HUDClass = AAftershiftHUD::StaticClass();
    DefaultPawnClass = nullptr;
}

void AAftershiftHUD::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (!PlayerOwner)
        return;
    const auto Down = [this](const FKey &Key) {
        return PlayerOwner->IsInputKeyDown(Key) || PlayerOwner->WasInputKeyJustPressed(Key);
    };
    int Mask = 0;
    if (Down(EKeys::A) || Down(EKeys::Left))
        Mask |= Shift::Left;
    if (Down(EKeys::D) || Down(EKeys::Right))
        Mask |= Shift::Right;
    if (Down(EKeys::S) || Down(EKeys::Down))
        Mask |= Shift::Brake;
    if (Down(EKeys::SpaceBar))
        Mask |= Shift::Turbo;
    if (Down(EKeys::Enter) || Down(EKeys::LeftMouseButton))
        Mask |= Shift::Start;
    if (Down(EKeys::P))
        Mask |= Shift::Pause;
    if (Down(EKeys::R))
        Mask |= Shift::Restart;
    Run.frame(DeltaSeconds, Mask);
}

namespace
{
FLinearColor FromRgb(unsigned Value)
{
    return FLinearColor::FromSRGBColor(FColor(uint8(Value >> 16), uint8(Value >> 8), uint8(Value), 255));
}

struct FTrackPainter
{
    UCanvas *Surface;
    float Scale;
    FVector2D Origin;
    TArray<FCanvasUVTri> Batch;
    FVector2D Point(float X, float Y) const
    {
        return Origin + FVector2D(X * Scale, Y * Scale);
    }

    void Flush()
    {
        if (Batch.Num())
            Surface->K2_DrawTriangle(nullptr, Batch);
        Batch.Reset();
    }
    void quad(float X, float Y, float A, float B, float C, float D, float E, float F, unsigned Tint)
    {
        FCanvasUVTri Tri;
        Tri.V0_Color = Tri.V1_Color = Tri.V2_Color = FromRgb(Tint);
        Tri.V0_UV = Tri.V1_UV = Tri.V2_UV = FVector2D::ZeroVector;
        Tri.V0_Pos = Point(X, Y);
        Tri.V1_Pos = Point(A, B);
        Tri.V2_Pos = Point(C, D);
        Batch.Add(Tri);
        Tri.V1_Pos = Tri.V2_Pos;
        Tri.V2_Pos = Point(E, F);
        Batch.Add(Tri);
    }
    void word(float X, float Y, float Size, const char *Text, unsigned Tint, int Anchor)
    {
        Flush();
        struct FLabel : FCanvasTextItem
        {
            using FCanvasTextItem::FCanvasTextItem;
            using FCanvasTextItem::GetTextSize;
        };
        const FSlateFontInfo Font(GEngine->GetLargeFont(), FMath::Max(1.f, Size * Scale * .74f),
            Size >= 44 ? TEXT("BoldItalic") : TEXT("Bold"));
        FLabel Item(Point(X, Y), FText::FromString(UTF8_TO_TCHAR(Text)), Font, FromRgb(Tint));
        const FVector2D Extent = Item.GetTextSize(1.f);
        Item.Position -= FVector2D(Extent.X * Anchor * .5, Extent.Y * .5);
        Surface->DrawItem(Item);
    }
};
} // namespace

void AAftershiftHUD::DrawHUD()
{
    Super::DrawHUD();
    if (!Canvas || !GEngine)
        return;
    float Scale = FMath::Min(Canvas->SizeX / 1280.f, Canvas->SizeY / 720.f);
    float X = (Canvas->SizeX - 1280 * Scale) * .5f, Y = (Canvas->SizeY - 720 * Scale) * .5f;
    FTrackPainter Painter{Canvas, Scale, FVector2D(X, Y), {}};
    Painter.Batch.Reserve(6000);
    Shift::View<FTrackPainter>{Painter, Run}.draw();
    Painter.Flush();
    if (X > 0)
    {
        DrawRect(FLinearColor::Black, 0, 0, X, Canvas->SizeY);
        DrawRect(FLinearColor::Black, Canvas->SizeX - X, 0, X, Canvas->SizeY);
    }
    if (Y > 0)
    {
        DrawRect(FLinearColor::Black, 0, 0, Canvas->SizeX, Y);
        DrawRect(FLinearColor::Black, 0, Canvas->SizeY - Y, Canvas->SizeX, Y);
    }
}
