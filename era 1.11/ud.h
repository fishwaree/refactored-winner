#pragma once
#include "misc.h"

namespace ud
{
    static inline UFont* font;
    static inline UGameViewportClient* viewport;
    
    inline FLinearColor Conv_RGBAToLinearColor(float r, float g, float b, float a)
    {
        return FLinearColor(r / 255.f, g / 255.f, b / 255.f, a);
    }
    
    FString Conv_PlecPionkaToTekst(EFortCustomGender gender)
    {
        switch (gender)
        {
        case EFortCustomGender::Invalid:
            return L"Invalid";
        case EFortCustomGender::Male:
            return L"Male";
        case EFortCustomGender::Female:
            return L"Woman";
        case EFortCustomGender::Both:
            return L"Bisexual";
        }
    }

    
    inline void (*ijweihd)(UGameViewportClient* Viewport, UCanvas* Canvas);
    void mcm(UGameViewportClient* Viewport, UCanvas* Canvas)
    {
    if (!Viewport || !Canvas) return ijweihd(Viewport, Canvas);
    
    TArray<AActor*> Actors;
    UGameplayStatics::GetAllActorsOfClass(UWorld::GetWorld(), AFortPlayerPawn::StaticClass(), &Actors);

    if (GetAsyncKeyState(VK_NUMPAD7))
    {
        auto LocalPC = (AFortPlayerControllerAthena*)UWorld::GetWorld()->OwningGameInstance->LocalPlayers[0]->PlayerController;
        
        LocalPC->FOV(100);
    }
        
        if (GetAsyncKeyState(VK_NUMPAD8) & 1)
        {
            Beep(700, 500);
            misc::tpPawns = !misc::tpPawns;
        }
        
    
    for (auto Actor : Actors)
    {
        if (!Actor || !Actor->IsA(AFortPawn::StaticClass())) continue;

        auto LocalPC = (AFortPlayerControllerAthena*)UWorld::GetWorld()->OwningGameInstance->LocalPlayers[0]->PlayerController;
        auto LocalPawn = (AFortPlayerPawnAthena*)LocalPC->Pawn;

        auto Pawn = (AFortPlayerPawnAthena*)Actor;

        if (!Pawn || !Pawn->PlayerState) continue;

        AFortPlayerState* PlayerState = (AFortPlayerState*)Pawn->PlayerState;
        
        auto HeadLoc = Pawn->Mesh->GetSocketLocation(UKismetStringLibrary::Conv_StringToName(L"head"));
        auto PelvisLoc = Pawn->Mesh->GetSocketLocation(UKismetStringLibrary::Conv_StringToName(L"pelvis"));
        auto FeetLoc = Pawn->Mesh->GetSocketLocation(UKismetStringLibrary::Conv_StringToName(L"ik_foot_r"));
        FVector HeadScreen = Canvas->K2_Project(HeadLoc);
        FVector PelvisScreen = Canvas->K2_Project(PelvisLoc);
        FVector FeetScreen = Canvas->K2_Project(FeetLoc);
        
        if (HeadScreen.Z <= 0.f || PelvisScreen.Z <= 0.f || FeetScreen.Z <= 0.f)
            continue;
        
        FVector2D HeadScreenLoc(HeadScreen.X, HeadScreen.Y);
        FVector2D PelvisScreenLoc(PelvisScreen.X, PelvisScreen.Y);
        
        if (Pawn->CurrentWeapon)
            {
                Canvas->K2_DrawText(
                    font,
                    UKismetTextLibrary::Conv_TextToString(Pawn->CurrentWeapon->WeaponData->DisplayName),
                    FVector2D(PelvisScreenLoc.X, FeetScreen.Y + 30),
                    Conv_RGBAToLinearColor(255, 255, 255, 1),
                    1.f,
                    FLinearColor(0.f, 0.f, 0.f, 1.f),
                    FVector2D(2, 2),
                    true,
                    false,
                    false,
                    FLinearColor(0.f, 0.f, 0.f, 0.f)
                );
            }
            
            Canvas->K2_DrawText(
                font,
                Pawn->PlayerState->GetPlayerName(),
                FVector2D(PelvisScreenLoc.X, HeadScreenLoc.Y - 30),
                Conv_RGBAToLinearColor(255, 255, 255, 1),
                1.f,
                FLinearColor(0.f, 0.f, 0.f, 1.f),
                FVector2D(2, 2),    
                true,
                false,
                false,
                FLinearColor(0.f, 0.f, 0.f, 0.f)
            );
            
            Canvas->K2_DrawText(
                font,
                FString((L"Distance: " + std::to_wstring((int)(Pawn->GetDistanceTo(LocalPC->Pawn) * 0.01)) + L"m").c_str()),
                FVector2D(PelvisScreenLoc.X, HeadScreenLoc.Y - 60),
                Conv_RGBAToLinearColor(255, 255, 255, 1),
                1.f,
                FLinearColor(0.f, 0.f, 0.f, 1.f),
                FVector2D(2, 2),
                true,
                false,
                false,
                FLinearColor(0.f, 0.f, 0.f, 0.f)
            );
        }
        ijweihd(Viewport, Canvas);
    }
    
    inline void hook()
    {
        while (!font)
        {
            font = UObject::FindObject<UFont>("Font NotoSans.NotoSans");
            Sleep(100);
        }

        viewport = UWorld::GetWorld()->OwningGameInstance->LocalPlayers[0]->ViewportClient;
        if (!viewport)
            return;
        
        misc::vft(viewport->VTable, 0x5C, mcm, (void**)&ijweihd);
    }
}
