#include "RayButton.h"

Button::Button(const std::string& label, Rectangle rect, Color color)
	: label(label), rect(rect), color(color)
{}

bool Button::isClicked(Vector2 mouse)
{
	if (CheckCollisionPointRec(mouse, rect))
	{
		pressed = true;
		return true;
	}
	return false;
}

void Button::draw()
{
	if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
	{
		pressed = false;
	}
	// shadow
	DrawRectangleRounded({ rect.x, rect.y+5, rect.width, rect.height }, 0.25f, 12, DARKGRAY);
	if (pressed)
	{
		DrawRectangleRounded({ rect.x, rect.y + 5, rect.width, rect.height }, 0.25f, 12, color);
	}
	else
	{
		DrawRectangleRounded(rect, 0.25f, 12, color);
	}

	int fontSize = 20;
	int textWidth = MeasureText(label.c_str(), fontSize);

	DrawText(
		label.c_str(),
		rect.x + (rect.width - textWidth) / 2,
		rect.y + (rect.height - fontSize) / 2,
		fontSize,
		DARKGRAY);
}

GlyphButton::GlyphButton(Rectangle rect) :
	Button("", rect)
{}

void GlyphButton::draw() const
{
	DrawRectangleRec(rect, LIGHTGRAY);

	const int x_offset = 7;
	const int y_offset = 7;
	const int radius = 3;
	int x = rect.x + x_offset;
	int y = rect.y + y_offset;
	for (size_t col = 0; col < glyphCodes.size(); ++col)
	{
		unsigned char columnData = glyphCodes[col];
		for (int row = 0; row < 8; ++row)
		{
			bool isOn = (columnData & (1 << row)) != 0;
			if (isOn)
			{
				DrawCircle(x + x_offset * col, y + y_offset * row, radius, RED);
			}
		}
	}

}
