#include "Triangle.h"
#include <iostream>
#include <cmath>
#include <cstdlib>

Triangle::Triangle(const Point& a, const Point& b, const Point& c, const std::string& type, const std::string& name)
	: Polygon(type, name)
{
	_points.push_back(a);
	_points.push_back(b);
	_points.push_back(c);

	if (getArea() == 0.0)
	{
		std::cerr << "Error: Points do not form a valid triangle." << std::endl;
		std::exit(1);
	}
}

Triangle::~Triangle()
{
}

double Triangle::getArea() const
{
	double a = _points[0].distance(_points[1]);
	double b = _points[1].distance(_points[2]);
	double c = _points[2].distance(_points[0]);
	double s = (a + b + c) / 2.0;

	double val = s * (s - a) * (s - b) * (s - c);
	if (val <= 1e-9)
	{
		return 0.0;
	}
	return std::sqrt(val);
}

void Triangle::draw(const Canvas& canvas)
{
	canvas.draw_triangle(_points[0], _points[1], _points[2], Color());
}

void Triangle::clearDraw(const Canvas& canvas)
{
	canvas.clear_triangle(_points[0], _points[1], _points[2]);
}