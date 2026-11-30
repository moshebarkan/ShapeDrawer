#pragma once
#include "Shape.h"
#include <vector>

class Polygon : public Shape
{
public:
	Polygon(const std::string& type, const std::string& name);
	~Polygon() override;

	const std::vector<Point>& getPoints() const;

	double getPerimeter() const override;
	void move(const Point& other) override;

protected:
	std::vector<Point> _points;
};