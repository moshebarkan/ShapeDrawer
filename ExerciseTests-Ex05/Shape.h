#pragma once
#include "Point.h"
#include "Canvas.h"
#include <string>

class Shape
{
public:
	Shape(const std::string& name, const std::string& type);
	virtual ~Shape();

	const std::string& getType() const;
	const std::string& getName() const;

	virtual double getArea() const = 0;
	virtual double getPerimeter() const = 0;
	virtual void move(const Point& other) = 0;
	virtual void printDetails() const;

	virtual void draw(const Canvas& canvas) = 0;
	virtual void clearDraw(const Canvas& canvas) = 0;

private:
	std::string _name;
	std::string _type;
};