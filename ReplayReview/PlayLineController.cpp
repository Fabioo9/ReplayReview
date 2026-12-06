#include "pch.h"
#include "PlayLineController.h"
#include "HUD.h"
#include <RenderingTools.h>
#include <cmath>

std::shared_ptr<float> playLineWidth = std::make_shared<float>(1.0f);
std::shared_ptr<LinearColor> playLineColor = std::make_shared<LinearColor>(255.0f, 255.0f, 0.0f, 255.0f);

// Giallo, rosso, verde, blu, ciano, viola
const std::vector<LinearColor> presetColors = {
    LinearColor(255.0f, 255.0f,   0.0f, 255.0f),
    LinearColor(255.0f,  40.0f,  40.0f, 255.0f),
    LinearColor( 40.0f, 230.0f,  40.0f, 255.0f),
    LinearColor( 40.0f, 110.0f, 255.0f, 255.0f),
    LinearColor(  0.0f, 255.0f, 255.0f, 255.0f),
    LinearColor(180.0f,  60.0f, 255.0f, 255.0f),
};

vector<PlayLine> playLines = {};
vector<Vector> currentPlayLine = {};
bool isDrawingPlayLines = false;

HUD::HUD_ITEM playLineItem = { "V", "Draw" };
HUD::HUD_ITEM clearPlayLineItem = { "C", "Clear" };
HUD::HUD_ITEM nextColorItem = { "N", "Color" };


void PlayLineController::OnDrawPlayLine(vector<string> params)
{
    if (isDrawingPlayLines)
    {
        // la linea finita si "congela" con il colore e lo spessore attuali
        playLines.push_back({ currentPlayLine, *playLineColor, *playLineWidth });
        currentPlayLine = {};
    }
    isDrawingPlayLines = !isDrawingPlayLines;
}


void PlayLineController::OnNextColor(vector<string> params)
{
    CVarWrapper colorCvar = this->plugin->cvarManager->getCvar("replayreview_line_color");
    if (!colorCvar) {
        return;
    }

    // se il colore attuale e' uno dei preset passa al successivo, altrimenti riparte dal primo
    size_t next = 0;
    LinearColor current = *playLineColor;
    for (size_t i = 0; i < presetColors.size(); i++) {
        const LinearColor& c = presetColors[i];
        if (std::fabs(c.R - current.R) < 1.0f && std::fabs(c.G - current.G) < 1.0f && std::fabs(c.B - current.B) < 1.0f) {
            next = (i + 1) % presetColors.size();
            break;
        }
    }
    colorCvar.setValue(presetColors[next]);
}


void PlayLineController::DrawPlayLine(CanvasWrapper canvas) 
{

    CameraWrapper camera = this->plugin->gameWrapper->GetCamera();
    ReplayServerWrapper replay = this->plugin->gameWrapper->GetGameEventAsReplay();

    if (!replay.IsNull() && !camera.IsNull()) {
        if (isDrawingPlayLines) {

            Vector cameraPoint = camera.GetLocation();
            Vector cameraRot = RotatorToVector(camera.GetRotation()).getNormalized();

            try {
                Vector intersection = RayBoxIntersection(cameraPoint, cameraRot, Vector{ -4096, -5120, 50 }, Vector{ 4096, 5120, 2044 });
                currentPlayLine.push_back(intersection);
            }
            catch (const char* msg) {

            }
        }
    }
}


Vector PlayLineController::Get3DIntersectionVector(Vector rayOrigin, Vector rayDirection, Vector planePoint, Vector planeNormal) {
    double rayPlaneDirection = Vector().dot(rayDirection, planeNormal); //tests if ray and plane are parallel
    if (rayPlaneDirection != 0)
    {
        //line and plane intersect
        double scalar = Vector().dot(planePoint - rayOrigin, planeNormal) / Vector().dot(rayDirection, planeNormal); //aka 't' in many examples
        if (scalar > 0)
        {
            // surface is 'in front of' ray
            return rayOrigin + rayDirection * scalar; //intersection point
        }
    }
    throw "No intersection Present";
}


Vector PlayLineController::RayBoxIntersection(Vector rayOrigin, Vector rayDirection, Vector minAABB, Vector maxAABB) {
    float distance = CalculateDistanceToIntersection(rayOrigin, rayDirection, minAABB, maxAABB);
    if (distance == INFINITY) {
        throw "No Intersection Present";
    }

    Vector intersectionPoint = { 0, 0, 0 };

    intersectionPoint.X = GetIntersectionPoint(rayOrigin.X, rayDirection.X, distance);
    intersectionPoint.Y = GetIntersectionPoint(rayOrigin.Y, rayDirection.Y, distance);
    intersectionPoint.Z = GetIntersectionPoint(rayOrigin.Z, rayDirection.Z, distance);

    return intersectionPoint;
}


float PlayLineController::CalculateDistanceToIntersection(Vector& rayOrigin, Vector& rayDirection, Vector& minAABB, Vector& maxAABB)
{
    float low = -INFINITY;
    float high = INFINITY;

    float tLowX = (minAABB.X - rayOrigin.X) / rayDirection.X;
    float tHighX = (maxAABB.X - rayOrigin.X) / rayDirection.X;

    float tLowY = (minAABB.Y - rayOrigin.Y) / rayDirection.Y;
    float tHighY = (maxAABB.Y - rayOrigin.Y) / rayDirection.Y;

    float tLowZ = (minAABB.Z - rayOrigin.Z) / rayDirection.Z;
    float tHighZ = (maxAABB.Z - rayOrigin.Z) / rayDirection.Z;

    CheckDim(tLowX, tHighX, low, high);
    CheckDim(tLowY, tHighY, low, high);
    CheckDim(tLowZ, tHighZ, low, high);

    if (low > high) {
        return INFINITY;
    }
    if (low < 0) {
        return high;
    }
    return low;

}


float PlayLineController::GetIntersectionPoint(float dimRayOrigin, float dimRayDirection, float distance) {
    return dimRayOrigin + (dimRayDirection * distance);
}


void PlayLineController::CheckDim(float& tLow, float& tHigh, float& low, float& high)
{
    if (tLow > tHigh) {
        swap(tLow, tHigh);
    }
    if (tHigh < low || tLow > high) {
        throw "No intersection present";
    }
    if (tLow > low) {
        low = tLow;
    }
    if (tHigh < high) {
        high = tHigh;
    }
}


void PlayLineController::OnClearPlayLine(vector<string> params) {
    playLines.clear();
}


void PlayLineController::DrawPoints(CanvasWrapper& canvas, CameraWrapper& camera, const std::vector<Vector>& points, LinearColor color, float width)
{
    if (points.size() < 2) {
        return;
    }

    canvas.SetColor(color);
    RT::Frustum frustum = RT::Frustum(canvas, camera);
    for (size_t j = 0; j + 1 < points.size(); j++) {
        RT::Line line = RT::Line(points[j], points[j + 1], width);
        line.DrawWithinFrustum(canvas, frustum);
    }
}


void PlayLineController::ShowPlayLines(CanvasWrapper& canvas)
{
    CameraWrapper camera = this->plugin->gameWrapper->GetCamera();
    if (camera.IsNull()) {
        return;
    }

    for (const PlayLine& playLine : playLines) {
        DrawPoints(canvas, camera, playLine.points, playLine.color, playLine.width);
    }

    //current play line may not have been added to play lines yet (bc it might not be finished) but we still want to draw it
    //i.e. this is the line the user is currently drawing.
    DrawPoints(canvas, camera, currentPlayLine, *playLineColor, *playLineWidth);
}

void PlayLineController::Render(CanvasWrapper canvas) {
    if (isDrawingPlayLines) {
        DrawPlayLine(canvas);
    }
    ShowPlayLines(canvas);
}

vector<HUD::HUD_ITEM> PlayLineController::GetHudItems() {
    return {playLineItem, clearPlayLineItem, nextColorItem};
}
