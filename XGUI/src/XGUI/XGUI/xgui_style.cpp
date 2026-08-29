#include <XGUI/xgui_style.h>

namespace xgui
{
	namespace Styles
	{
		XAPI void StyleDefaults(Style& style)
		{
			// Colors
			style.scrollBarBackground.defaultState = { 0.15f, 0.15f, 0.15f, 1.0f };
			style.scrollBar.pressedState = { 0.6f, 0.6f, 0.6f, 1.0f };
			style.scrollBar.hoveredState = { 0.5f, 0.5f, 0.5f, 1.0f };
			style.scrollBar.defaultState = { 0.4f, 0.4f, 0.4f, 1.0f };

			style.windowBar.pressedState = { 0.3f, 0.3f, 0.6f, 1.0f };
			style.windowBar.hoveredState = { 0.3f, 0.3f, 0.4f, 1.0f };
			style.windowBar.defaultState = { 0.2f, 0.2f, 0.2f, 1.0f };

			style.windowBackground.defaultState = { 0.1f, 0.1f, 0.1f, 1.0f };

			style.sliderBar.defaultState = { 0.2f, 0.2f, 0.2f, 1.0f };
			style.sliderKnob.pressedState = { 0.1f, 0.1f, 0.1f, 1.0f };
			style.sliderKnob.hoveredState = { 0.3f, 0.3f, 0.3f, 1.0f };
			style.sliderKnob.defaultState = { 0.2f, 0.2f, 0.2f, 1.0f };

			style.textboxCaret.defaultState = Colors::White;
			style.textboxSelectedText.defaultState = { 0.5f, 0.5f, 0.5f, 1.0f };
			style.textbox.pressedState = { 0.2f, 0.2f, 0.4f, 1.0f };
			style.textbox.hoveredState = { 0.3f, 0.3f, 0.3f, 1.0f };
			style.textbox.defaultState = { 0.2f, 0.2f, 0.2f, 1.0f };

			style.menuBar.barStyle.defaultState = { 0.2f, 0.2f, 0.2f, 1.0f };
			style.menuBar.padding = 8.0f;
			
			style.menuBarItem.pressedState = { 0.1f, 0.1f, 0.1f, 1.0f };
			style.menuBarItem.hoveredState = { 0.3f, 0.3f, 0.3f, 1.0f };
			style.menuBarItem.defaultState = { 0.2f, 0.2f, 0.2f, 1.0f };

			style.menu.hoveredState = { 0.3f, 0.3f, 0.3f, 1.0f };
			style.menu.defaultState = { 0.2f, 0.2f, 0.2f, 1.0f };

			style.button.pressedState = { 0.1f, 0.1f, 0.1f, 1.0f };
			style.button.hoveredState  = { 0.3f, 0.3f, 0.3f, 1.0f };
			style.button.defaultState = { 0.2f, 0.2f, 0.2f, 1.0f };

			style.radioButton.defaultState = Colors::White;
			style.radioButtonBackground.pressedState = { 0.1f, 0.1f, 0.1f, 1.0f };
			style.radioButtonBackground.hoveredState = { 0.3f, 0.3f, 0.3f, 1.0f };
			style.radioButtonBackground.defaultState = { 0.2f, 0.2f, 0.2f, 1.0f };

			style.checkbox.pressedState = { 0.1f, 0.1f, 0.1f, 1.0f };
			style.checkbox.hoveredState = { 0.3f, 0.3f, 0.3f, 1.0f };
			style.checkbox.defaultState = { 0.2f, 0.2f, 0.2f, 1.0f };
		}
	}
}