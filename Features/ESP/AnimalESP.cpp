#include "AnimalESP.h"
#include "Includes.h"

namespace Features
{
    AnimalESP::AnimalESP() : Xore::Module("AnimalESP") {}


    const char* AnimalESP::GetFaunaName(AFauna* fauna)
    {
        if (!fauna) return "Animal";

        if (fauna->FaunaSpecies)
        {
            const char* speciesName = fauna->FaunaSpecies->GetNameFast();
            if (speciesName)
            {
                if (strstr(speciesName, "Pig"))      return "Pig";
                if (strstr(speciesName, "Chicken"))  return "Chicken";
                if (strstr(speciesName, "Snake"))    return "Snake";
                if (strstr(speciesName, "Crow"))     return "Crow";
                if (strstr(speciesName, "Boar"))     return "Boar";
            }
        }

        const char* raw = fauna->GetNameFast();
        if (raw)
        {
            if (strstr(raw, "Pig"))      return "Pig";
            if (strstr(raw, "Chicken"))  return "Chicken";
            if (strstr(raw, "Snake"))    return "Snake";
            if (strstr(raw, "Crow"))     return "Crow";
            if (strstr(raw, "Boar"))     return "Boar";
        }

        return "Animal";
    }


    bool AnimalESP::CanExecute()
    {
        return cfg.ESP.AnimalESP.enable && IsPlaying() && Cache::Controller && Cache::Pawn
            && FaunasExist();
    }


    void AnimalESP::Tick()
    {
        const ImVec2 displaySize  = ImGui::GetIO().DisplaySize;
        const ImVec2 screenCenter(displaySize.x * 0.5f, displaySize.y);

        for (AFauna* fauna : Cache::Faunas)
        {
            if (!fauna) continue;

            const FVector location = fauna->K2_GetActorLocation();
            if (location.IsZero()) continue;

            const float dist = Cache::location.DistTo(location) * 0.01f;
            if (dist >= cfg.ESP.AnimalESP.maxDistance) continue;

            FRotator lookAt = UKismetMathLibrary::FindLookAtRotation(Cache::cameraloc, location);
            FRotator delta  = UKismetMathLibrary::NormalizedDeltaRotator(lookAt, Cache::camerarot);
            if (abs(delta.Yaw) >= 85.0f) continue;

            FVector headWorld = location; headWorld.Z += 60.f;
            FVector footWorld = location; footWorld.Z -= 20.f;

            Vector2 headPos, footPos;
            if (!WorldToScreen({ headWorld.X, headWorld.Y, headWorld.Z }, &headPos, Cache::cameraloc, Cache::camerarot, Cache::camerafov) ||
                !WorldToScreen({ footWorld.X, footWorld.Y, footWorld.Z }, &footPos, Cache::cameraloc, Cache::camerarot, Cache::camerafov))
                continue;

            const float height  = abs(footPos.y - headPos.y);
            if (height < 1.f) continue;
            const float width   = height * 0.7f;
            const float topY    = min(headPos.y, footPos.y);
            const float bottomY = max(headPos.y, footPos.y);
            const float centerX = headPos.x;
            const float leftX   = centerX - width * 0.5f;
            const float rightX  = centerX + width * 0.5f;

            ImColor boxColor(cfg.ESP.AnimalESP.color);

            Overlay::worldDL->AddRect(ImVec2(leftX, topY), ImVec2(rightX, bottomY), boxColor, 0.f, 0, 1.0f);

            const char* name = GetFaunaName(fauna);
            char labelBuf[64];
            snprintf(labelBuf, sizeof(labelBuf), "%s [%.0fm]", name, dist);
            float textW = ImGui::CalcTextSize(labelBuf).x;
            Overlay::worldDL->AddText(nullptr, 12.f, ImVec2(centerX - textW * 0.5f, topY - 14.f), ImColor(1.f, 1.f, 1.f, 1.f), labelBuf);

            if (cfg.ESP.AnimalESP.tracers)
                Overlay::worldDL->AddLine(screenCenter, ImVec2(footPos.x, footPos.y), ImColor(cfg.ESP.AnimalESP.tracelineColor), 1.0f);
        }
    }
}
