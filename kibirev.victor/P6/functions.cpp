#include "functions.hpp"
#include "../common/shape.hpp"

using namespace kibirev;
void kibirev::isotrop_point(CompositeShape& shape, point_t p, double k)
{
    for (size_t i = 0; i < shape.size(); ++i)
    {
        Shape* item = shape.get(i);
        double x0 = item->center.x;
        double y0 = item->center.y;
        item->move({x0 + (x0 - p.x) * (k - 1), y0 + (y0 - p.y) * (k - 1)});
        item->scale(k);
    }
}

void kibirev::sum_Area(CompositeShape& shape)
{
    double area = 0.0;
    for (size_t i = 0; i < shape.size(); ++i)
    {
        area += shape.at(i)->getArea();
    }
    std::cout << area << '\n';
}

rectangle_t kibirev::getTotalFrame(CompositeShape& shape)
{
    if (shape.size() == 0)
    {
        return {{0.0, 0.0}, 0.0, 0.0};
    }

    rectangle_t r = shape.at(0)->getFrameRect();
    double minX = r.pos.x - r.width / 2;
    double maxX = r.pos.x + r.width / 2;
    double minY = r.pos.y - r.height / 2;
    double maxY = r.pos.y + r.height / 2;

    for (size_t i = 1; i < shape.size(); ++i)
    {
        r = shape.at(i)->getFrameRect();
        minX = std::min(minX, r.pos.x - r.width / 2);
        maxX = std::max(maxX, r.pos.x + r.width / 2);
        minY = std::min(minY, r.pos.y - r.height / 2);
        maxY = std::max(maxY, r.pos.y + r.height / 2);
    }
    return {{(minX + maxX) / 2, (minY + maxY) / 2}, maxX - minX, maxY - minY};
}

void kibirev::get_Info(CompositeShape& shape)
{
    for (size_t i = 0; i < shape.size(); ++i)
    {
        std::cout << shape.at(i)->getArea() << '\n';
    }
    sum_Area(shape);
    for (size_t i = 0; i < shape.size(); ++i)
    {
        rectangle_t frame = shape.at(i)->getFrameRect();
        std::cout << "(" << frame.pos.x << ", " << frame.pos.y << ") "
                  << frame.width << " " << frame.height << '\n';
    }
    rectangle_t totalFrame = getTotalFrame(shape);
    std::cout << "(" << totalFrame.pos.x << ", " << totalFrame.pos.y << ") "
              << totalFrame.width << " " << totalFrame.height << '\n';
}