#pragma once

class Point
{
public:
	Point();
	Point(double x, double y);
	~Point();

	Point operator+(const Point& other) const;
	Point& operator+=(const Point& other);

	double getX() const;
	double getY() const;

	double distance(const Point& other) const;

private:
	double _x;
	double _y;
};