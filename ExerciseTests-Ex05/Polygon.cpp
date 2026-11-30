#include "Polygon.h"

Polygon::Polygon(const std::string& type, const std::string& name) : Shape(name, type)
{
}

Polygon::~Polygon()
{
}

const std::vector<Point>& Polygon::getPoints() const
{
	return _points;
}

double Polygon::getPerimeter() const
{
	double perimeter = 0.0;
	size_t n = _points.size();
	if (n < 2)
	{
		return 0.0;
	}

	for (size_t i = 0; i < n; ++i)
	{
		perimeter += _points[i].distance(_points[(i + 1) % n]);
	}

	return perimeter;
}

void Polygon::move(const Point& other)
{
	for (size_t i = 0; i < _points.size(); ++i)
	{
		_points[i] += other;
	}
}