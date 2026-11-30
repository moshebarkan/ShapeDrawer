#pragma once
#include "Polygon.h"

namespace myShapes
{
	class Rectangle : public Polygon
	{
	public:
		Rectangle(const Point& a, double length, double width, const std::string& type, const std::string& name);
		~Rectangle() override;

		void draw(const Canvas& canvas) override;
		void clearDraw(const Canvas& canvas) override;

		double getArea() const override;
	};
}