#pragma once
#include <string>
#include <vector>
#include "raylib.h"

class Button {
protected:
	Rectangle rect;
public:
	Button(const std::string& label, Rectangle rect, Color color=LIGHTGRAY);
	bool isClicked(Vector2 mouse);
	virtual void draw();
	std::string label;
	Color color{ LIGHTGRAY };
	bool pressed{ false };
};

class GlyphButton : public Button {
public:
	GlyphButton(Rectangle rect);
	void draw() const;
	std::vector<unsigned char> glyphCodes;
};
