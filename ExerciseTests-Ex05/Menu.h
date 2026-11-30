#pragma once
#include "Shape.h"
#include "Canvas.h"
#include <vector>

class Menu
{
public:
	Menu();
	~Menu();

	void run();

private:
	void addShape();
	void modifyShape();
	void deleteAllShapes();
	void redrawAll() const;

	Canvas _canvas;
	std::vector<Shape*> _shapes;
};