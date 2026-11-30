#pragma once
#include "Shape.h"

class Arrow : public Shape
{
public:
	Arrow(const Point& a, const Point& b, const std::string& type, const std::string& name);
	~Arrow() override;

	const Point& getSource() const;
	const Point& getDestination() const;

	void draw(const Canvas& canvas) override;
	void clearDraw(const Canvas& canvas) override;

	double getArea() const override;
	double getPerimeter() const override;
	void move(const Point& other) override;

private:
	Point _source;
	Point _destination;
};