#include "Shape.h"
#include <iostream>

Shape::Shape(const std::string& name, const std::string& type) : _name(name), _type(type)
{
}

Shape::~Shape()
{
}

const std::string& Shape::getType() const
{
	return _type;
}

const std::string& Shape::getName() const
{
	return _name;
}

void Shape::printDetails() const
{
	std::cout << _type << " " << _name << "\t" << getArea() << "\t" << getPerimeter() << std::endl;
}