#include "Rectangle.h"
#include <iostream>
#include <cmath>
#include <cstdlib>

namespace myShapes
{
	Rectangle::Rectangle(const Point& a, double length, double width, const std::string& type, const std::string& name)
		: Polygon(type, name)
	{
		if (length == 0.0 || width == 0.0)
		{
			std::cerr << "Error: Rectangle length and width cannot be zero." << std::endl;
			std::exit(1);
		}

		_points.push_back(a);
		_points.push_back(Point(a.getX() + length, a.getY()));
		_points.push_back(Point(a.getX() + length, a.getY() + width));
		_points.push_back(Point(a.getX(), a.getY() + width));
	}

	Rectangle::~Rectangle()
	{
	}

	double Rectangle::getArea() const
	{
		double length = _points[0].distance(_points[1]);
		double width = _points[1].distance(_points[2]);
		return std::abs(length * width);
	}

	void Rectangle::draw(const Canvas& canvas)
	{
		canvas.draw_rectangle(_points[0], _points[2], Color());
	}

	void Rectangle::clearDraw(const Canvas& canvas)
	{
		canvas.clear_rectangle(_points[0], _points[2]);
	}
}