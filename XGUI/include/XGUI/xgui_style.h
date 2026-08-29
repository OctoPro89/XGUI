#pragma once

#include <XGUI/xgui_colors.h>

namespace xgui
{
	struct UIState
	{
		enum State : u32
		{
			Default,
			Hovered,
			Pressed
		};
	};

	namespace Styles
	{
		struct StyleType
		{
			enum Type : u32
			{
				MenuBar,
				MenuBarItem,
				WindowBar,
				WindowBackground,
				Button,
				Textbox,
				TextboxSelectedText,
				TextboxCaret,
				Checkbox,
				Menu,
				Popup,
				SliderBar,
				SliderKnob,
				ScrollBar,
				ScrollBarBackground,
				RadioButton,
				RadioButtonBackground
			};
		};

		struct BorderStyle
		{
			bool enabled = false;
			Colors::Color color = Colors::Color(0.0f, 0.0f, 0.0f, 1.0f);
			f32 width = 1.0f;
		};

		struct GradientStyle
		{
			bool enabled = false;

			Colors::Color top = Colors::Color(1.0f, 1.0f, 1.0f, 1.0f);
			Colors::Color bottom = Colors::Color(1.0f, 1.0f, 1.0f, 1.0f);
		};

		struct RectStyle
		{
			Colors::Color defaultState = Colors::Color(1.0f, 1.0f, 1.0f, 1.0f);
			Colors::Color hoveredState = Colors::Color(1.0f, 1.0f, 1.0f, 1.0f);
			Colors::Color pressedState = Colors::Color(1.0f, 1.0f, 1.0f, 1.0f);

			f32 corner_radius = 0.0f;

			GradientStyle gradient{};
			BorderStyle border{};
		};

		struct MenuBarStyle
		{
			f32 padding = 8.0f;
			RectStyle barStyle;
		};

		struct Style
		{
			MenuBarStyle menuBar;
			RectStyle menuBarItem;
			RectStyle windowBar;
			RectStyle windowBackground;
			RectStyle button;
			RectStyle textbox;
			RectStyle textboxSelectedText;
			RectStyle textboxCaret;
			RectStyle checkbox;
			RectStyle menu;
			RectStyle popup;
			RectStyle sliderBar;
			RectStyle sliderKnob;
			RectStyle scrollBar;
			RectStyle scrollBarBackground;
			RectStyle radioButton;
			RectStyle radioButtonBackground;
			// TextStyle text;
		};

		XAPI void StyleDefaults(Style& style);
	}
}