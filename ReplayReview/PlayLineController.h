#pragma once
#include "ControllerBase.h"

// Impostazioni condivise con il menu (F2) e con il mirino
extern std::shared_ptr<float> playLineWidth;
extern std::shared_ptr<LinearColor> playLineColor;
extern const std::vector<LinearColor> presetColors;

// Ogni linea ricorda il colore e lo spessore con cui e' stata disegnata
struct PlayLine {
    std::vector<Vector> points;
    LinearColor color;
    float width;
};

class PlayLineController : public ControllerBase {

    public:
        PlayLineController(BakkesMod::Plugin::BakkesModPlugin* p, HUD* h) {
            plugin = p;
            hud = h;
        }

        void DrawPlayLine(CanvasWrapper canvas);
        Vector Get3DIntersectionVector(Vector rayOrigin, Vector rayDirection, Vector planePoint, Vector planeNormal);
        void OnDrawPlayLine(vector<string> params);
        void OnNextColor(vector<string> params);
        Vector RayBoxIntersection(Vector rayOrigin, Vector rayDirection, Vector minAABB, Vector maxAABB);
        float CalculateDistanceToIntersection(Vector& rayOrigin, Vector& rayDirection, Vector& minAABB, Vector& maxAABB);
        float GetIntersectionPoint(float dimRayOrigin, float dimRayDirection, float distance);
        void CheckDim(float& tLow, float& tHigh, float& low, float& high);
        void OnClearPlayLine(vector<string> params);
        void DrawPoints(CanvasWrapper& canvas, CameraWrapper& camera, const std::vector<Vector>& points, LinearColor color, float width);
        void ShowPlayLines(CanvasWrapper& canvas);
        void Render(CanvasWrapper canvas);
        vector<HUD::HUD_ITEM> GetHudItems();
};
