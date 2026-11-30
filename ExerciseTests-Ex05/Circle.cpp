#include "Circle.h"
#include <iostream>
#include <cstdlib>

Circle::Circle(const Point& center, double radius, const std::string& type, const std::string& name)
	: Shape(name, type), _center(center), _radius(radius)
{
	if (_radius <= 0)
	{
		std::cerr << "Error: Circle radius must be positive." << std::endl;
		std::exit(1);
	}
}

Circle::~Circle()
{
}

const Point& Circle::getCenter() const
{
	return _center;
}

double Circle::getRadius() const
{
	return _radius;
}

double Circle::getArea() const
{
	return PI * _radius * _radius;
}

double Circle::getPerimeter() const
{
	return 2.0 * PI * _radius;
}

void Circle::move(const Point& other)
{
	_center += other;
}

void Circle::draw(const Canvas& canvas)
{
	canvas.draw_circle(getCenter(), getRadius(), Color());
}

void Circle::clearDraw(const Canvas& canvas)
{
	canvas.clear_circle(getCenter(), getRadius());
}