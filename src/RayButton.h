#pragma once
#include <string>
#include <vector>
#include "raylib.h"

class Button {
protected:
	Rectangle rect;
public:
	Button(const std::string& label, Rectangle rect);
	bool isClicked(Vector2 mouse) const;
	virtual void draw() const;
	std::string label;
};

class GlyphButton : public Button {
public:
	GlyphButton(Rectangle rect);
	void draw() const;
	std::vector<unsigned char> glyphCodes;
};
