#include <algorithm>
#include <cassert>
#include <cmath>
#include <iostream>
#include <raylib.h>
#include <set>
#include <string>
#include <vector>

// MARK: - SETTINGS
const int screenWidth = 800;
const int screenHeight = 600;
const int speed = 4;
const int cellSize = 100;

// MARK: - SHAPES
struct Circle {
    int x, y, radius, xVelocity, yVelocity;

    static std::pair<int, int> getCellCordinates(Vector2 cellPosition) {
        int validCellPositionX =
            std::clamp(static_cast<int>(cellPosition.x / cellSize), 0,
                       (screenWidth / cellSize) - 1);

        int validCellPositionY =
            std::clamp(static_cast<int>(cellPosition.y / cellSize), 0,
                       (screenHeight / cellSize) - 1);

        return {validCellPositionX, validCellPositionY};
    }

    std::vector<std::pair<int, int>> getOccupiedCells() const {
        std::vector<std::pair<int, int>> occupiedCells;

        std::pair<int, int> cellPosXYMin =
            getCellCordinates({static_cast<float>(this->x - this->radius),
                               static_cast<float>(this->y - this->radius)});

        std::pair<int, int> cellPosXYMax =
            getCellCordinates({static_cast<float>(this->x + this->radius),
                               static_cast<float>(this->y + this->radius)});

        for (int y = cellPosXYMin.second; y <= cellPosXYMax.second; y++) {
            for (int x = cellPosXYMin.first; x <= cellPosXYMax.first; x++) {
                occupiedCells.push_back({x, y});
            }
        }

        return occupiedCells;
    }
};
struct Box {
    int x, y, width, height;
};
struct Polygon {
    std::vector<Vector2> points;
};
struct Ray2D {
    Vector2 start;
    Vector2 end;
};
struct Projection {
    float min, max;
};
struct Cell {
    std::vector<int> circleIDs;

    std::vector<std::pair<int, int>> getCandidatePairs() const {
        std::vector<std::pair<int, int>> candidatePairs;
        for (size_t i = 0; i < circleIDs.size(); i++) {
            for (size_t j = i + 1; j < circleIDs.size(); j++) {
                const int firstID{circleIDs[i]};
                const int secondID{circleIDs[j]};
                const int maxID{std::max(firstID, secondID)};
                const int minID{std::min(firstID, secondID)};
                candidatePairs.push_back({minID, maxID});
            }
        }

        return candidatePairs;
    }
};
struct SpatialGrid {
    int rows;
    int cols;
    std::vector<Cell> gridCells;

    static SpatialGrid initializeSpatialGrid() {
        SpatialGrid spatialGrid;
        spatialGrid.cols = screenWidth / cellSize;
        spatialGrid.rows = screenHeight / cellSize;
        spatialGrid.gridCells.resize(spatialGrid.rows * spatialGrid.cols);
        return spatialGrid;
    }

    int getCellIndex(int x, int y) const { return (y * this->cols) + x; }

    void registerCircle(int circleID, const Circle &circle) {
        const std::vector<std::pair<int, int>> occupiedCells{
            circle.getOccupiedCells()};

        for (const auto &occupiedCell : occupiedCells) {
            const int cellIndex{
                this->getCellIndex(occupiedCell.first, occupiedCell.second)};
            this->gridCells[cellIndex].circleIDs.push_back(circleID);
        }
    }

    void clearGrid() {
        for (auto &cell : gridCells) {
            cell.circleIDs.clear();
        }
    }

    void rebuildGrid(const std::vector<Circle> &circles) {
        clearGrid();
        for (size_t i = 0; i < circles.size(); i++) {
            registerCircle(static_cast<int>(i), circles[i]);
        }
    }

    void drawCellOccupancy() const {
        for (size_t i = 0; i < gridCells.size(); i++) {
            size_t occupyCount{gridCells[i].circleIDs.size()};
            std::string occupyCountSTR{std::to_string(occupyCount)};
            const char *occupyCountCHR{occupyCountSTR.c_str()};
            int padding{5};
            int xCoordinate{static_cast<int>(i) % (this->cols)};
            int yCoordinate{static_cast<int>(i) / (this->cols)};
            int pixelX{xCoordinate * cellSize};
            int pixelY{yCoordinate * cellSize};

            DrawText(occupyCountCHR, pixelX + padding, pixelY + padding, 20,
                     ORANGE);
        }
    }

    std::set<std::pair<int, int>> getAllCandidatePairs() const {
        std::set<std::pair<int, int>> gridCandidatePairs;

        for (const auto &cell : gridCells) {
            std::vector<std::pair<int, int>> currentCellCandidatePairs;
            currentCellCandidatePairs = cell.getCandidatePairs();
            gridCandidatePairs.insert(currentCellCandidatePairs.begin(),
                                      currentCellCandidatePairs.end());
        }
        return gridCandidatePairs;
    }
};

// MARK: - SEPARATING AXIS THEOREM
Vector2 getNormal(const Vector2 &firstPoint, const Vector2 &secondPoint) {
    Vector2 edgeVector;
    edgeVector.x = secondPoint.x - firstPoint.x;
    edgeVector.y = secondPoint.y - firstPoint.y;

    Vector2 normalEdge;
    normalEdge.x = -edgeVector.y;
    normalEdge.y = edgeVector.x;

    return normalEdge;
}
Projection projectPolygon(const Polygon &polygon, const Vector2 &axis) {
    std::vector<float> pointsDotProduct;
    Projection projection;
    for (const auto &point : polygon.points) {
        pointsDotProduct.push_back((point.x * axis.x) + (point.y * axis.y));
    }
    projection.min =
        *std::min_element(pointsDotProduct.begin(), pointsDotProduct.end());

    projection.max =
        *std::max_element(pointsDotProduct.begin(), pointsDotProduct.end());

    return projection;
}

bool projectionsOverlap(const Projection &polygonProjectionOne,
                        const Projection &polygonProjectionTwo) {
    if (polygonProjectionOne.max < polygonProjectionTwo.min ||
        polygonProjectionTwo.max < polygonProjectionOne.min) {
        return false;
    }
    return true;
}

bool polygonsOverlap(const Polygon &polygonOne, const Polygon &polygonTwo) {
    Vector2 firstPoint;
    Vector2 secondPoint;
    Vector2 normalEdge;

    Projection projectionOne;
    Projection projectionTwo;
    bool isProjectionOverlap;

    for (size_t i = 0; i < polygonOne.points.size(); i++) {
        firstPoint = polygonOne.points[i];
        if (i != polygonOne.points.size() - 1) {
            secondPoint = polygonOne.points[i + 1];
        } else {
            secondPoint = polygonOne.points[0];
        }
        normalEdge = getNormal(firstPoint, secondPoint);
        projectionOne = projectPolygon(polygonOne, normalEdge);
        projectionTwo = projectPolygon(polygonTwo, normalEdge);

        isProjectionOverlap = projectionsOverlap(projectionOne, projectionTwo);

        if (!isProjectionOverlap) {
            return false;
        }
    }

    for (size_t i = 0; i < polygonTwo.points.size(); i++) {
        firstPoint = polygonTwo.points[i];
        if (i != polygonTwo.points.size() - 1) {
            secondPoint = polygonTwo.points[i + 1];
        } else {
            secondPoint = polygonTwo.points[0];
        }
        normalEdge = getNormal(firstPoint, secondPoint);
        projectionOne = projectPolygon(polygonOne, normalEdge);
        projectionTwo = projectPolygon(polygonTwo, normalEdge);

        isProjectionOverlap = projectionsOverlap(projectionOne, projectionTwo);

        if (!isProjectionOverlap) {
            return false;
        }
    }
    return true;
}

// MARK: - Collision Detection
bool circlesOverlap(const Circle &circleA, const Circle &circleB) {
    // Pythagoras Theorem
    const int dx = circleB.x - circleA.x, dy = circleB.y - circleA.y;
    double distance = std::sqrt(std::pow(dx, 2) + std::pow(dy, 2));
    return (distance <= circleA.radius + circleB.radius);
}
bool boxesOverlap(const Box &boxA, const Box &boxB) {
    return (boxA.x <= boxB.x + boxB.width && boxA.y <= boxB.y + boxB.height &&
            boxA.x + boxA.width >= boxB.x && boxA.y + boxA.height >= boxB.y);
}

bool pointInBox(double x, double y, const Box &box) {
    return (x >= box.x && x <= box.x + box.width && y >= box.y &&
            y <= box.y + box.height);
}

bool circleBoxOverlap(const Circle &circle, const Box &box) {
    for (int angle = 0; angle < 360; angle += 15) {
        double dotX = circle.x + circle.radius * std::cos(angle * DEG2RAD);
        double dotY = circle.y + circle.radius * std::sin(angle * DEG2RAD);
        if (pointInBox(dotX, dotY, box)) {
            return true;
        }
    }
    return false;
}
bool pointInPolygon(const Vector2 &point, const Polygon &polygon) {
    int count = 0;
    Vector2 firstPoint;
    Vector2 secondPoint;
    float fraction;
    float crossX;

    for (size_t i = 0; i < polygon.points.size(); i++) {
        firstPoint = polygon.points[i];
        if (i != polygon.points.size() - 1) {
            secondPoint = polygon.points[i + 1];
        } else {
            secondPoint = polygon.points[0];
        }

        if ((point.y >= firstPoint.y && point.y <= secondPoint.y) ||
            (point.y <= firstPoint.y && point.y >= secondPoint.y)) {
            fraction =
                (point.y - firstPoint.y) / (secondPoint.y - firstPoint.y);
            crossX = firstPoint.x + (fraction * (secondPoint.x - firstPoint.x));
            if (crossX > point.x) {
                count++;
            }
        }
    }
    if (count % 2) {
        return true;
    }
    return false;
}

bool circlePolygonOverlap(const Circle &circle, const Polygon &polygon) {
    Vector2 points;
    for (int angle = 0; angle < 360; angle += 15) {
        float dotX = circle.x + circle.radius * std::cos(angle * DEG2RAD);
        float dotY = circle.y + circle.radius * std::sin(angle * DEG2RAD);
        points = {dotX, dotY};
        if (pointInPolygon(points, polygon)) {
            return true;
        }
    }
    return false;
}

// MARK: - CONTROLS
void movePolygon(Polygon &polygon, const int speed) {
    if (IsKeyDown(KEY_A)) {
        for (auto &point : polygon.points) {
            point.x -= speed;
        }
    }
    if (IsKeyDown(KEY_D)) {
        for (auto &point : polygon.points) {
            point.x += speed;
        }
    }
    if (IsKeyDown(KEY_W)) {
        for (auto &point : polygon.points) {
            point.y -= speed;
        }
    }
    if (IsKeyDown(KEY_S)) {
        for (auto &point : polygon.points) {
            point.y += speed;
        }
    }
}

void moveCircle(Circle &circle, const int speed) {
    if (IsKeyDown(KEY_LEFT)) {
        circle.x -= speed;
        if (circle.x - circle.radius <= 0) {
            circle.x = 0 + circle.radius;
        }
    }
    if (IsKeyDown(KEY_RIGHT)) {
        circle.x += speed;
        if (circle.x + circle.radius >= screenWidth) {
            circle.x = screenWidth - circle.radius;
        }
    }
    if (IsKeyDown(KEY_UP)) {
        circle.y -= speed;
        if (circle.y - circle.radius <= 0) {
            circle.y = 0 + circle.radius;
        }
    }
    if (IsKeyDown(KEY_DOWN)) {
        circle.y += speed;
        if (circle.y + circle.radius >= screenHeight) {
            circle.y = screenHeight - circle.radius;
        }
    }
}
// MARK: - RENDER
void drawSpatialGrid() {
    // DRAW VERTICAL LINES
    for (int i = 0; i < screenHeight; i += cellSize) {
        DrawLine(0, i, screenWidth, i, GRAY);
    }
    // DRAW HORIZONTAL LINES
    for (int j = 0; j < screenWidth; j += cellSize) {
        DrawLine(j, 0, j, screenHeight, GRAY);
    }
}

// MARK: - DRAW FUNCTIONS
void drawPolygon(const Polygon &polygon, const Color &polygonColor) {
    for (size_t i = 0; i < polygon.points.size(); i++) {
        if (i != polygon.points.size() - 1) {
            DrawLineV(polygon.points[i], polygon.points[i + 1], polygonColor);
        } else {
            DrawLineV(polygon.points[i], polygon.points[0], polygonColor);
        }
    }
}

void drawCircleInteractiveBoundaries(const Circle &circle, const Box &box) {
    for (int angle = 0; angle < 360; angle += 15) {
        double dotX = circle.x + circle.radius * std::cos(angle * DEG2RAD);
        double dotY = circle.y + circle.radius * std::sin(angle * DEG2RAD);
        Color dotColor = pointInBox(dotX, dotY, box) ? BLUE : ORANGE;
        DrawCircle(dotX, dotY, 4, dotColor);
    }
}
void generateRandomCircles(std::vector<Circle> &circles, size_t amount) {
    for (size_t i = 0; i < amount; i++) {
        // PROPERTIES
        const int radius = 15;
        int randomPosX = GetRandomValue(radius, screenWidth - radius);
        int randomPosY = GetRandomValue(radius, screenHeight - radius);
        int randomVelocityX = GetRandomValue(-3, 3);
        int randomVelocityY = GetRandomValue(-3, 3);

        // NEW CIRCLE
        Circle circle;
        circle.radius = radius;
        circle.x = randomPosX;
        circle.y = randomPosY;
        if (randomVelocityX == 0 && randomVelocityY == 0) {
            randomVelocityX = 1;
        }
        circle.xVelocity = randomVelocityX;
        circle.yVelocity = randomVelocityY;
        // ADD CIRCLE TO VECTOR
        circles.push_back(circle);
    }
}
void drawGeneratedRandomCircles(const std::vector<Circle> &circles) {
    for (const auto &circle : circles) {
        DrawCircle(circle.x, circle.y, circle.radius, BLUE);
    }
}
void updateCirclePositions(std::vector<Circle> &circles) {
    for (auto &circle : circles) {
        circle.x += circle.xVelocity;
        circle.y += circle.yVelocity;

        if (circle.x - circle.radius <= 0) {
            circle.x = 0 + circle.radius;
            circle.xVelocity = -circle.xVelocity;
        } else if (circle.x + circle.radius >= screenWidth) {
            circle.x = screenWidth - circle.radius;
            circle.xVelocity = -circle.xVelocity;
        }
        if (circle.y + circle.radius >= screenHeight) {
            circle.y = screenHeight - circle.radius;
            circle.yVelocity = -circle.yVelocity;
        } else if (circle.y - circle.radius <= 0) {
            circle.y = 0 + circle.radius;
            circle.yVelocity = -circle.yVelocity;
        }
    }
}

// MARK: - DEMO
int main() {
    
    SpatialGrid spatialGrid = SpatialGrid::initializeSpatialGrid();

    // WINDOW SETTINGS
    InitWindow(screenWidth, screenHeight, "Collision Engine");
    SetTargetFPS(60);

    // SHAPES
    Box redBox{200, 350, 200, 100};
    Circle circleBlack{600, 450, 40};
    Circle circlePurple{425, 225, 25};
    Polygon rock{{{500, 100}, {650, 90}, {700, 220}, {600, 320}, {480, 280}}};
    Polygon triangle{{{0, 100}, {50, 100}, {25, 50}}};
    Ray2D ray{{450, 200}, {screenWidth, 200}};

    std::vector<Circle> randomCircles;
    generateRandomCircles(randomCircles, 30);

    // COLORS
    Color boxColor;
    Color circleColor;
    Color rockColor;
    Color triangleColor;

    while (!WindowShouldClose()) {
        // ACTIVATE CONTROLS
        moveCircle(circleBlack, speed);
        movePolygon(triangle, speed);

        // UPDATE
        updateCirclePositions(randomCircles);
        spatialGrid.rebuildGrid(randomCircles);
        // GENERATE COLORS
        boxColor = circleBoxOverlap(circleBlack, redBox) ? YELLOW : RED;
        circleColor =
            circlesOverlap(circleBlack, circlePurple) ? BLACK : PURPLE;
        rockColor = circlePolygonOverlap(circleBlack, rock) ? PURPLE : BLACK;
        triangleColor = polygonsOverlap(triangle, rock) ? ORANGE : PURPLE;

        // DRAWING

        BeginDrawing();
        // START

        ClearBackground(WHITE);
        // DRAW SHAPES

        //        DrawRectangle(redBox.x, redBox.y, redBox.width, redBox.height,
        //                      boxColor);
        //        DrawCircle(circlePurple.x, circlePurple.y,
        //        circlePurple.radius,
        //                   circleColor);
        //        DrawCircle(circleBlack.x, circleBlack.y, circleBlack.radius,
        //                   circleColor);
        //        DrawCircleV(ray.start, 4, RED);
        //        DrawLineV(ray.start, ray.end, RED);

        //        drawPolygon(rock, rockColor);
        //        drawPolygon(triangle, triangleColor);
        //        drawCircleInteractiveBoundaries(circleBlack, redBox);
        drawGeneratedRandomCircles(randomCircles);
        drawSpatialGrid();
        spatialGrid.drawCellOccupancy();

        // END
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
