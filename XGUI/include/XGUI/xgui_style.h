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

		struct CornerRadius
		{
			f32 top_left = 0.0f;
			f32 top_right = 0.0f;
			f32 bottom_right = 0.0f;
			f32 bottom_left = 0.0f;
		};

		struct ShadowStyle
		{
			bool enabled = false;

			Colors::Color color = Colors::Color(0.0f, 0.0f, 0.0f, 0.35f);

			f32 blur = 12.0f;

			f32 offset_x = 0.0f;
			f32 offset_y = 4.0f;

			f32 spread = 0.0f;
		};

		struct BorderStyle
		{
			bool enabled = false;

			Colors::Color color = Colors::Color(0.0f, 0.0f, 0.0f, 1.0f);

			f32 top_width = 1.0f;
			f32 right_width = 1.0f;
			f32 bottom_width = 1.0f;
			f32 left_width = 1.0f;
		};

		struct GradientStyle
		{
			bool enabled = false;

			Colors::Color top = Colors::Color(1.0f, 1.0f, 1.0f, 1.0f);
			Colors::Color bottom = Colors::Color(1.0f, 1.0f, 1.0f, 1.0f);
		};

		struct RectStateStyle
		{
			Colors::Color color = Colors::Color(1.0f, 1.0f, 1.0f, 1.0f);
			GradientStyle gradient{};
			BorderStyle border{};
		};

		struct RectStyle
		{
			RectStateStyle defaultState{};
			RectStateStyle hoveredState{};
			RectStateStyle pressedState{};

			CornerRadius corner_radius{};

			ShadowStyle shadow{};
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