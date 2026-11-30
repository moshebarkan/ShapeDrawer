#include "Arrow.h"
#include <iostream>
#include <cstdlib>

Arrow::Arrow(const Point& a, const Point& b, const std::string& type, const std::string& name)
	: Shape(name, type), _source(a), _destination(b)
{
	if (_source.getX() == _destination.getX() && _source.getY() == _destination.getY())
	{
		std::cerr << "Error: Arrow source and destination cannot be the same point." << std::endl;
		std::exit(1);
	}
}

Arrow::~Arrow()
{
}

const Point& Arrow::getSource() const
{
	return _source;
}

const Point& Arrow::getDestination() const
{
	return _destination;
}

double Arrow::getArea() const
{
	return 0.0;
}

double Arrow::getPerimeter() const
{
	return _source.distance(_destination);
}

void Arrow::move(const Point& other)
{
	_source += other;
	_destination += other;
}

void Arrow::draw(const Canvas& canvas)
{
	canvas.draw_arrow(_source, _destination, Color());
}

void Arrow::clearDraw(const Canvas& canvas)
{
	canvas.clear_arrow(_source, _destination);
}