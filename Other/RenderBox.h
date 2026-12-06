#pragma once
#include "Objects.h"
#include "World.h"
#include "imgui.h"
#include "WorldToScreen.h"
#include "UnrealEngine4/UE4.h"
#include <cmath>
#include <cfloat>

inline void Render2DBox(ImDrawList* drawList, const Vector2& top, const Vector2& bottom, const float height, const float width, const ImVec4& color, bool useGradient = false, const ImVec4& color2 = ImVec4(1, 1, 1, 1))
{
    float left = top.x - width * 0.5f;
    float right = top.x + width * 0.5f;
    float tY = min(top.y, bottom.y);
    float bY = max(top.y, bottom.y);

    if (useGradient)
    {
        ImU32 col1 = ImGui::GetColorU32(color);
        ImU32 col2 = ImGui::GetColorU32(color2);
        drawList->AddLine(ImVec2(left, tY), ImVec2(right, tY), col1, 1.5f);
        drawList->AddLine(ImVec2(left, bY), ImVec2(right, bY), col2, 1.5f);
        drawList->AddLine(ImVec2(left, tY), ImVec2(left, bY), col1, 1.5f);
        drawList->AddLine(ImVec2(right, tY), ImVec2(right, bY), col2, 1.5f);
    }
    else
    {
        uint32_t colorU32 = ImGui::GetColorU32(color);
        drawList->AddRect({ left, tY }, { right, bY }, colorU32, 0.f, 15, 1.5f);
    }
}

inline void Render2DCornerBox(ImDrawList* drawList, float leftX, float topY, float width, float height, ImU32 color, float thickness = 1.5f)
{
    float lineW = width * 0.25f;
    float lineH = height * 0.20f;

    drawList->AddLine(ImVec2(leftX, topY), ImVec2(leftX + lineW, topY), color, thickness);
    drawList->AddLine(ImVec2(leftX, topY), ImVec2(leftX, topY + lineH), color, thickness);

    drawList->AddLine(ImVec2(leftX + width, topY), ImVec2(leftX + width - lineW, topY), color, thickness);
    drawList->AddLine(ImVec2(leftX + width, topY), ImVec2(leftX + width, topY + lineH), color, thickness);

    drawList->AddLine(ImVec2(leftX, topY + height), ImVec2(leftX + lineW, topY + height), color, thickness);
    drawList->AddLine(ImVec2(leftX, topY + height), ImVec2(leftX, topY + height - lineH), color, thickness);

    drawList->AddLine(ImVec2(leftX + width, topY + height), ImVec2(leftX + width - lineW, topY + height), color, thickness);
    drawList->AddLine(ImVec2(leftX + width, topY + height), ImVec2(leftX + width, topY + height - lineH), color, thickness);
}

inline void DrawCornerLine(ImDrawList* draw, const Vector2& a, const Vector2& b, ImU32 col, float frac = 0.28f, float thickness = 1.5f)
{
    ImVec2 pA(a.x, a.y);
    ImVec2 pB(b.x, b.y);
    ImVec2 midA(pA.x + (pB.x - pA.x) * frac, pA.y + (pB.y - pA.y) * frac);
    ImVec2 midB(pB.x + (pA.x - pB.x) * frac, pB.y + (pA.y - pB.y) * frac);
    draw->AddLine(pA, midA, col, thickness);
    draw->AddLine(pB, midB, col, thickness);
}

inline bool Render3DBox(ImDrawList* draw, const FVector& origin, const FVector& extent, const FRotator& rotation, const ImVec4& color, const FVector& camLoc, const FRotator& camRot, float camFov, Vector2* outMin = nullptr, Vector2* outMax = nullptr, bool cornersOnly = false)
{
    if (!draw) return false;

    const FVector localVertices[8] = {
        { -extent.X, -extent.Y, -extent.Z },
        {  extent.X, -extent.Y, -extent.Z },
        {  extent.X,  extent.Y, -extent.Z },
        { -extent.X,  extent.Y, -extent.Z },
        { -extent.X, -extent.Y,  extent.Z },
        {  extent.X, -extent.Y,  extent.Z },
        {  extent.X,  extent.Y,  extent.Z },
        { -extent.X,  extent.Y,  extent.Z }
    };

    FRotator uprightRot(0.f, rotation.Yaw, 0.f);
    FTransform transform(uprightRot);
    Vector2 screen[8];

    float minX = FLT_MAX, maxX = -FLT_MAX;
    float minY = FLT_MAX, maxY = -FLT_MAX;

    for (int i = 0; i < 8; i++)
    {
        FVector tempVert = localVertices[i];
        FVector worldPos = transform.TransformPosition(tempVert) + origin;

        if (!WorldToScreen({ worldPos.X, worldPos.Y, worldPos.Z }, &screen[i], camLoc, camRot, camFov))
            return false;

        if (screen[i].x < minX) minX = screen[i].x;
        if (screen[i].x > maxX) maxX = screen[i].x;
        if (screen[i].y < minY) minY = screen[i].y;
        if (screen[i].y > maxY) maxY = screen[i].y;
    }

    if (outMin) *outMin = Vector2(minX, minY);
    if (outMax) *outMax = Vector2(maxX, maxY);

    const ImU32 col = ImGui::GetColorU32(color);

    if (cornersOnly)
    {
        DrawCornerLine(draw, screen[0], screen[1], col);
        DrawCornerLine(draw, screen[1], screen[2], col);
        DrawCornerLine(draw, screen[2], screen[3], col);
        DrawCornerLine(draw, screen[3], screen[0], col);

        DrawCornerLine(draw, screen[4], screen[5], col);
        DrawCornerLine(draw, screen[5], screen[6], col);
        DrawCornerLine(draw, screen[6], screen[7], col);
        DrawCornerLine(draw, screen[7], screen[4], col);

        DrawCornerLine(draw, screen[0], screen[4], col);
        DrawCornerLine(draw, screen[1], screen[5], col);
        DrawCornerLine(draw, screen[2], screen[6], col);
        DrawCornerLine(draw, screen[3], screen[7], col);
    }
    else
    {
        draw->AddLine(ImVec2(screen[0].x, screen[0].y), ImVec2(screen[1].x, screen[1].y), col, 1.5f);
        draw->AddLine(ImVec2(screen[1].x, screen[1].y), ImVec2(screen[2].x, screen[2].y), col, 1.5f);
        draw->AddLine(ImVec2(screen[2].x, screen[2].y), ImVec2(screen[3].x, screen[3].y), col, 1.5f);
        draw->AddLine(ImVec2(screen[3].x, screen[3].y), ImVec2(screen[0].x, screen[0].y), col, 1.5f);

        draw->AddLine(ImVec2(screen[4].x, screen[4].y), ImVec2(screen[5].x, screen[5].y), col, 1.5f);
        draw->AddLine(ImVec2(screen[5].x, screen[5].y), ImVec2(screen[6].x, screen[6].y), col, 1.5f);
        draw->AddLine(ImVec2(screen[6].x, screen[6].y), ImVec2(screen[7].x, screen[7].y), col, 1.5f);
        draw->AddLine(ImVec2(screen[7].x, screen[7].y), ImVec2(screen[4].x, screen[4].y), col, 1.5f);

        draw->AddLine(ImVec2(screen[0].x, screen[0].y), ImVec2(screen[4].x, screen[4].y), col, 1.5f);
        draw->AddLine(ImVec2(screen[1].x, screen[1].y), ImVec2(screen[5].x, screen[5].y), col, 1.5f);
        draw->AddLine(ImVec2(screen[2].x, screen[2].y), ImVec2(screen[6].x, screen[6].y), col, 1.5f);
        draw->AddLine(ImVec2(screen[3].x, screen[3].y), ImVec2(screen[7].x, screen[7].y), col, 1.5f);
    }

    return true;
}

inline bool RenderCapsule(ImDrawList* draw, const FVector& center, float radius, float halfHeight, const ImVec4& color, const FVector& camLoc, const FRotator& camRot, float camFov, Vector2* outMin = nullptr, Vector2* outMax = nullptr)
{
    if (!draw) return false;

    float cylHalfH = halfHeight - radius;
    if (cylHalfH < 0.f) cylHalfH = 0.f;

    FVector topCenter(center.X, center.Y, center.Z + cylHalfH);
    FVector botCenter(center.X, center.Y, center.Z - cylHalfH);

    constexpr int kSegments = 12;
    Vector2 topCircle[kSegments];
    Vector2 botCircle[kSegments];
    bool valid = true;

    float minX = FLT_MAX, maxX = -FLT_MAX;
    float minY = FLT_MAX, maxY = -FLT_MAX;

    auto updateBounds = [&](const Vector2& pt) {
        if (pt.x < minX) minX = pt.x;
        if (pt.x > maxX) maxX = pt.x;
        if (pt.y < minY) minY = pt.y;
        if (pt.y > maxY) maxY = pt.y;
    };

    for (int i = 0; i < kSegments; i++)
    {
        float angle = (float)i * (2.0f * 3.14159265f / (float)kSegments);
        float dx = cosf(angle) * radius;
        float dy = sinf(angle) * radius;

        FVector ptTop(topCenter.X + dx, topCenter.Y + dy, topCenter.Z);
        FVector ptBot(botCenter.X + dx, botCenter.Y + dy, botCenter.Z);

        if (!WorldToScreen({ ptTop.X, ptTop.Y, ptTop.Z }, &topCircle[i], camLoc, camRot, camFov) ||
            !WorldToScreen({ ptBot.X, ptBot.Y, ptBot.Z }, &botCircle[i], camLoc, camRot, camFov))
        {
            valid = false;
            break;
        }

        updateBounds(topCircle[i]);
        updateBounds(botCircle[i]);
    }

    Vector2 topDome, botDome;
    FVector ptTopDome(center.X, center.Y, center.Z + halfHeight);
    FVector ptBotDome(center.X, center.Y, center.Z - halfHeight);
    if (WorldToScreen({ ptTopDome.X, ptTopDome.Y, ptTopDome.Z }, &topDome, camLoc, camRot, camFov)) updateBounds(topDome);
    if (WorldToScreen({ ptBotDome.X, ptBotDome.Y, ptBotDome.Z }, &botDome, camLoc, camRot, camFov)) updateBounds(botDome);

    if (!valid) return false;

    if (outMin) *outMin = Vector2(minX, minY);
    if (outMax) *outMax = Vector2(maxX, maxY);

    const ImU32 col = ImGui::GetColorU32(color);

    for (int i = 0; i < kSegments; i++)
    {
        int next = (i + 1) % kSegments;
        draw->AddLine(ImVec2(topCircle[i].x, topCircle[i].y), ImVec2(topCircle[next].x, topCircle[next].y), col, 1.5f);
        draw->AddLine(ImVec2(botCircle[i].x, botCircle[i].y), ImVec2(botCircle[next].x, botCircle[next].y), col, 1.5f);
        if (i % 3 == 0)
        {
            draw->AddLine(ImVec2(topCircle[i].x, topCircle[i].y), ImVec2(botCircle[i].x, botCircle[i].y), col, 1.5f);
        }
    }

    draw->AddLine(ImVec2(topCircle[0].x, topCircle[0].y), ImVec2(topDome.x, topDome.y), col, 1.5f);
    draw->AddLine(ImVec2(topCircle[6].x, topCircle[6].y), ImVec2(topDome.x, topDome.y), col, 1.5f);
    draw->AddLine(ImVec2(topCircle[3].x, topCircle[3].y), ImVec2(topDome.x, topDome.y), col, 1.5f);
    draw->AddLine(ImVec2(topCircle[9].x, topCircle[9].y), ImVec2(topDome.x, topDome.y), col, 1.5f);

    draw->AddLine(ImVec2(botCircle[0].x, botCircle[0].y), ImVec2(botDome.x, botDome.y), col, 1.5f);
    draw->AddLine(ImVec2(botCircle[6].x, botCircle[6].y), ImVec2(botDome.x, botDome.y), col, 1.5f);
    draw->AddLine(ImVec2(botCircle[3].x, botCircle[3].y), ImVec2(botDome.x, botDome.y), col, 1.5f);
    draw->AddLine(ImVec2(botCircle[9].x, botCircle[9].y), ImVec2(botDome.x, botDome.y), col, 1.5f);

    return true;
}

inline void RenderOffscreenArrow(ImDrawList* draw, float deltaYaw, const ImVec2& displaySize, ImU32 color)
{
    if (!draw) return;

    float screenCenterX = displaySize.x * 0.5f;
    float t = (deltaYaw > 0.0f) ? (180.0f - deltaYaw) / 90.0f : -(180.0f + deltaYaw) / 90.0f;
    float posX = screenCenterX + t * (displaySize.x * 0.22f);
    float posY = displaySize.y - 75.0f;

    float angleRad = (deltaYaw - 90.0f) * (3.1415926535f / 180.0f);

    float arrowSize = 16.0f;
    float halfWidth = 9.0f;
    float backOffset = 6.0f;

    float dirX = cosf(angleRad);
    float dirY = sinf(angleRad);
    float perpX = -dirY;
    float perpY = dirX;

    ImVec2 tip(posX + dirX * arrowSize, posY + dirY * arrowSize);
    ImVec2 base1(posX - dirX * backOffset + perpX * halfWidth, posY - dirY * backOffset + perpY * halfWidth);
    ImVec2 base2(posX - dirX * backOffset - perpX * halfWidth, posY - dirY * backOffset - perpY * halfWidth);

    draw->AddTriangleFilled(tip, base1, base2, color);
    draw->AddTriangle(tip, base1, base2, IM_COL32(0, 0, 0, 255), 1.5f);
}

inline bool RenderSkeleton(ImDrawList* dl, USkeletalMeshComponent* mesh, ImVec4 color, const std::pair<const BYTE*, const BYTE> skeleton[], int count, const FVector& camLoc, const FRotator& camRot, float camFov, bool useGradient = false, const ImVec4& color2 = ImVec4(1, 1, 1, 1), float headZ = 0.f, float footZ = 0.f)
{
    float totalH = abs(headZ - footZ);
    if (totalH <= 1.0f) totalH = 180.0f;

    auto getGradCol = [&](float z) -> ImU32 {
        if (!useGradient || footZ == 0.f)
            return ImGui::ColorConvertFloat4ToU32(color);
        float t = clampf((z - footZ) / totalH, 0.0f, 1.0f);
        float r = color2.x + (color.x - color2.x) * t;
        float g = color2.y + (color.y - color2.y) * t;
        float b = color2.z + (color.z - color2.z) * t;
        float a = color2.w + (color.w - color2.w) * t;
        return IM_COL32((int)(r * 255.f), (int)(g * 255.f), (int)(b * 255.f), (int)(a * 255.f));
    };

    for (int i = 0; i < count; i++)
    {
        const BYTE* arr = skeleton[i].first;
        const BYTE size = skeleton[i].second;

        Vector2 prevScreen;
        float prevZ = 0.f;
        bool hasPrev = false;

        for (int j = 0; j < size; j++)
        {
            FVector bonePos = mesh->GetBoneLocation(arr[j]);
            Vector2 boneScreen;
            if (!WorldToScreen(Vector3(bonePos.X, bonePos.Y, bonePos.Z), &boneScreen, camLoc, camRot, camFov))
                continue;

            if (hasPrev)
            {
                if (useGradient)
                {
                    const int boneSub = 4;
                    ImVec2 p0(prevScreen.x, prevScreen.y);
                    ImVec2 p1(boneScreen.x, boneScreen.y);
                    ImVec2 curP = p0;
                    for (int k = 1; k <= boneSub; k++)
                    {
                        float f = (float)k / boneSub;
                        ImVec2 nextP(p0.x + (p1.x - p0.x) * f, p0.y + (p1.y - p0.y) * f);
                        float subZ = prevZ + (bonePos.Z - prevZ) * f;
                        dl->AddLine(curP, nextP, getGradCol(subZ), 1.5f);
                        curP = nextP;
                    }
                }
                else
                {
                    dl->AddLine(ImVec2(prevScreen.x, prevScreen.y), ImVec2(boneScreen.x, boneScreen.y), ImGui::ColorConvertFloat4ToU32(color), 1.5f);
                }
            }
            prevScreen = boneScreen;
            prevZ = bonePos.Z;
            hasPrev = true;
        }
    }
    return true;
}
