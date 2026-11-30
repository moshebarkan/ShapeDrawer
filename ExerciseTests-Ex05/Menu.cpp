#include "Menu.h"
#include "Point.h"
#include "Arrow.h"
#include "Circle.h"
#include "Triangle.h"
#include "Rectangle.h"
#include <iostream>
#include <string>

Menu::Menu()
{
}

Menu::~Menu()
{
	deleteAllShapes();
}

void Menu::redrawAll() const
{
	for (size_t i = 0; i < _shapes.size(); ++i)
	{
		_shapes[i]->draw(_canvas);
	}
}

void Menu::addShape()
{
	int choice = 0;
	std::cout << "\nChoose shape type:\n"
		<< "1. Arrow\n"
		<< "2. Circle\n"
		<< "3. Triangle\n"
		<< "4. Rectangle\n"
		<< "Choice: ";
	std::cin >> choice;

	std::string name;
	std::cout << "Enter shape name: ";
	std::cin >> name;

	Shape* newShape = nullptr;

	if (choice == 1)
	{
		double x1 = 0, y1 = 0, x2 = 0, y2 = 0;
		std::cout << "Enter start point (x y): ";
		std::cin >> x1 >> y1;
		std::cout << "Enter end point (x y): ";
		std::cin >> x2 >> y2;
		newShape = new Arrow(Point(x1, y1), Point(x2, y2), "Arrow", name);
	}
	else if (choice == 2)
	{
		double x = 0, y = 0, radius = 0;
		std::cout << "Enter center point (x y): ";
		std::cin >> x >> y;
		std::cout << "Enter radius: ";
		std::cin >> radius;
		newShape = new Circle(Point(x, y), radius, "Circle", name);
	}
	else if (choice == 3)
	{
		double x1 = 0, y1 = 0, x2 = 0, y2 = 0, x3 = 0, y3 = 0;
		std::cout << "Enter point 1 (x y): ";
		std::cin >> x1 >> y1;
		std::cout << "Enter point 2 (x y): ";
		std::cin >> x2 >> y2;
		std::cout << "Enter point 3 (x y): ";
		std::cin >> x3 >> y3;
		newShape = new Triangle(Point(x1, y1), Point(x2, y2), Point(x3, y3), "Triangle", name);
	}
	else if (choice == 4)
	{
		double x = 0, y = 0, length = 0, width = 0;
		std::cout << "Enter top-left point (x y): ";
		std::cin >> x >> y;
		std::cout << "Enter length and width: ";
		std::cin >> length >> width;
		newShape = new myShapes::Rectangle(Point(x, y), length, width, "Rectangle", name);
	}
	else
	{
		std::cout << "Invalid choice." << std::endl;
		return;
	}

	newShape->draw(_canvas);
	_shapes.push_back(newShape);
}

void Menu::modifyShape()
{
	if (_shapes.empty())
	{
		std::cout << "\nNo shapes available." << std::endl;
		return;
	}

	std::cout << "\nSelect shape:\n";
	for (size_t i = 0; i < _shapes.size(); ++i)
	{
		std::cout << i << " - " << _shapes[i]->getType() << " (" << _shapes[i]->getName() << ")" << std::endl;
	}

	size_t idx = 0;
	std::cout << "Index: ";
	std::cin >> idx;

	if (idx >= _shapes.size())
	{
		std::cout << "Invalid index." << std::endl;
		return;
	}

	int action = 0;
	std::cout << "\nChoose action:\n"
		<< "1. Move shape\n"
		<< "2. Print shape details\n"
		<< "3. Remove shape\n"
		<< "Choice: ";
	std::cin >> action;

	Shape* target = _shapes[idx];

	if (action == 1)
	{
		double dx = 0, dy = 0;
		std::cout << "Enter move offset (dx dy): ";
		std::cin >> dx >> dy;
		target->clearDraw(_canvas);
		target->move(Point(dx, dy));
		target->draw(_canvas);
	}
	else if (action == 2)
	{
		target->printDetails();
	}
	else if (action == 3)
	{
		target->clearDraw(_canvas);
		delete target;
		_shapes.erase(_shapes.begin() + static_cast<long long>(idx));
		redrawAll();
	}
	else
	{
		std::cout << "Invalid action." << std::endl;
	}
}

void Menu::deleteAllShapes()
{
	for (size_t i = 0; i < _shapes.size(); ++i)
	{
		_shapes[i]->clearDraw(_canvas);
		delete _shapes[i];
	}
	_shapes.clear();
}

void Menu::run()
{
	int choice = 0;
	while (choice != 4)
	{
		std::cout << "\n=== Shape Drawer Menu ===\n"
			<< "1. Add a new shape\n"
			<< "2. Get info or modify an existing shape\n"
			<< "3. Delete all shapes\n"
			<< "4. Exit\n"
			<< "Choice: ";
		std::cin >> choice;

		if (choice == 1)
		{
			addShape();
		}
		else if (choice == 2)
		{
			modifyShape();
		}
		else if (choice == 3)
		{
			deleteAllShapes();
			std::cout << "All shapes deleted." << std::endl;
		}
		else if (choice == 4)
		{
			deleteAllShapes();
			std::cout << "Exiting..." << std::endl;
		}
		else
		{
			std::cout << "Invalid choice." << std::endl;
		}
	}
}