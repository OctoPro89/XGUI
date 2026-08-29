#include <XGUI/xgui_style.h>

namespace xgui
{
	namespace Styles
	{
		XAPI void StyleDefaults(Style& style)
		{
			// ============================================================
			// Scrollbar
			// ============================================================

			style.scrollBarBackground.defaultState.color = { 0.055f, 0.057f, 0.062f, 0.28f };
			style.scrollBarBackground.defaultState.gradient.enabled = true;
			style.scrollBarBackground.defaultState.gradient.top = { 0.065f, 0.067f, 0.072f, 0.30f };
			style.scrollBarBackground.defaultState.gradient.bottom = { 0.048f, 0.050f, 0.055f, 0.27f };
			style.scrollBarBackground.defaultState.border.enabled = false;

			style.scrollBarBackground.hoveredState.color = { 0.065f, 0.067f, 0.072f, 0.36f };
			style.scrollBarBackground.hoveredState.gradient.enabled = true;
			style.scrollBarBackground.hoveredState.gradient.top = { 0.075f, 0.077f, 0.082f, 0.38f };
			style.scrollBarBackground.hoveredState.gradient.bottom = { 0.056f, 0.058f, 0.063f, 0.34f };
			style.scrollBarBackground.hoveredState.border.enabled = false;

			style.scrollBarBackground.pressedState.color = { 0.075f, 0.077f, 0.082f, 0.44f };
			style.scrollBarBackground.pressedState.gradient.enabled = true;
			style.scrollBarBackground.pressedState.gradient.top = { 0.085f, 0.087f, 0.092f, 0.46f };
			style.scrollBarBackground.pressedState.gradient.bottom = { 0.066f, 0.068f, 0.073f, 0.42f };
			style.scrollBarBackground.pressedState.border.enabled = false;

			style.scrollBarBackground.corner_radius.top_left = 7.0f;
			style.scrollBarBackground.corner_radius.top_right = 7.0f;
			style.scrollBarBackground.corner_radius.bottom_right = 7.0f;
			style.scrollBarBackground.corner_radius.bottom_left = 7.0f;

			style.scrollBar.defaultState.color = { 0.390f, 0.395f, 0.405f, 0.60f };
			style.scrollBar.defaultState.gradient.enabled = true;
			style.scrollBar.defaultState.gradient.top = { 0.420f, 0.425f, 0.435f, 0.62f };
			style.scrollBar.defaultState.gradient.bottom = { 0.365f, 0.370f, 0.380f, 0.58f };
			style.scrollBar.defaultState.border.enabled = false;

			style.scrollBar.hoveredState.color = { 0.465f, 0.470f, 0.480f, 0.70f };
			style.scrollBar.hoveredState.gradient.enabled = true;
			style.scrollBar.hoveredState.gradient.top = { 0.495f, 0.500f, 0.510f, 0.72f };
			style.scrollBar.hoveredState.gradient.bottom = { 0.440f, 0.445f, 0.455f, 0.68f };
			style.scrollBar.hoveredState.border.enabled = false;

			style.scrollBar.pressedState.color = { 0.540f, 0.545f, 0.555f, 0.80f };
			style.scrollBar.pressedState.gradient.enabled = true;
			style.scrollBar.pressedState.gradient.top = { 0.565f, 0.570f, 0.580f, 0.82f };
			style.scrollBar.pressedState.gradient.bottom = { 0.515f, 0.520f, 0.530f, 0.78f };
			style.scrollBar.pressedState.border.enabled = false;

			style.scrollBar.corner_radius.top_left = 7.0f;
			style.scrollBar.corner_radius.top_right = 7.0f;
			style.scrollBar.corner_radius.bottom_right = 7.0f;
			style.scrollBar.corner_radius.bottom_left = 7.0f;


			// ============================================================
			// Window
			// ============================================================

			style.windowBar.defaultState.color = { 0.105f, 0.107f, 0.112f, 1.0f };
			style.windowBar.defaultState.gradient.enabled = true;
			style.windowBar.defaultState.gradient.top = { 0.112f, 0.114f, 0.120f, 1.0f };
			style.windowBar.defaultState.gradient.bottom = { 0.099f, 0.101f, 0.106f, 1.0f };
			style.windowBar.defaultState.border.enabled = true;
			style.windowBar.defaultState.border.top_width = 1.0f;
			style.windowBar.defaultState.border.right_width = 1.0f;
			style.windowBar.defaultState.border.bottom_width = 0.0f;
			style.windowBar.defaultState.border.left_width = 1.0f;
			style.windowBar.defaultState.border.color = { 0.105f, 0.107f, 0.112f, 0.01f };

			style.windowBar.hoveredState = style.windowBar.defaultState;
			style.windowBar.hoveredState.color = { 0.110f, 0.112f, 0.118f, 1.0f };
			style.windowBar.hoveredState.gradient.top = { 0.118f, 0.120f, 0.126f, 1.0f };
			style.windowBar.hoveredState.gradient.bottom = { 0.104f, 0.106f, 0.112f, 1.0f };
			style.windowBar.hoveredState.border.color = { 0.105f, 0.107f, 0.112f, 0.01f };

			style.windowBar.pressedState = style.windowBar.defaultState;
			style.windowBar.pressedState.color = { 0.095f, 0.097f, 0.102f, 1.0f };
			style.windowBar.pressedState.gradient.top = { 0.102f, 0.104f, 0.110f, 1.0f };
			style.windowBar.pressedState.gradient.bottom = { 0.090f, 0.092f, 0.097f, 1.0f };
			style.windowBar.pressedState.border.color = { 0.095f, 0.097f, 0.102f, 0.01f };

			style.windowBar.corner_radius.top_left = 11.0f;
			style.windowBar.corner_radius.top_right = 11.0f;
			style.windowBar.corner_radius.bottom_right = 0.0f;
			style.windowBar.corner_radius.bottom_left = 0.0f;

			style.windowBackground.defaultState.color = { 0.075f, 0.077f, 0.082f, 1.0f };
			style.windowBackground.defaultState.gradient.enabled = true;
			style.windowBackground.defaultState.gradient.top = { 0.080f, 0.082f, 0.088f, 1.0f };
			style.windowBackground.defaultState.gradient.bottom = { 0.070f, 0.072f, 0.077f, 1.0f };
			style.windowBackground.defaultState.border.enabled = true;
			style.windowBackground.defaultState.border.top_width = 0.0f;
			style.windowBackground.defaultState.border.right_width = 1.0f;
			style.windowBackground.defaultState.border.bottom_width = 1.0f;
			style.windowBackground.defaultState.border.left_width = 1.0f;
			style.windowBackground.defaultState.border.color = { 0.084f, 0.086f, 0.092f, 0.01f };

			style.windowBackground.hoveredState = style.windowBackground.defaultState;
			style.windowBackground.hoveredState.color = { 0.078f, 0.080f, 0.085f, 1.0f };
			style.windowBackground.hoveredState.gradient.top = { 0.084f, 0.086f, 0.092f, 1.0f };
			style.windowBackground.hoveredState.gradient.bottom = { 0.073f, 0.075f, 0.080f, 1.0f };

			style.windowBackground.pressedState = style.windowBackground.defaultState;
			style.windowBackground.pressedState.color = { 0.070f, 0.072f, 0.077f, 1.0f };
			style.windowBackground.pressedState.gradient.top = { 0.076f, 0.078f, 0.083f, 1.0f };
			style.windowBackground.pressedState.gradient.bottom = { 0.066f, 0.068f, 0.073f, 1.0f };

			style.windowBackground.corner_radius.top_left = 0.0f;
			style.windowBackground.corner_radius.top_right = 0.0f;
			style.windowBackground.corner_radius.bottom_right = 11.0f;
			style.windowBackground.corner_radius.bottom_left = 11.0f;


			// ============================================================
			// Buttons
			// ============================================================

			style.button.defaultState.color = { 0.175f, 0.177f, 0.182f, 1.0f };
			style.button.defaultState.gradient.enabled = true;
			style.button.defaultState.gradient.top = { 0.188f, 0.190f, 0.196f, 1.0f };
			style.button.defaultState.gradient.bottom = { 0.164f, 0.166f, 0.171f, 1.0f };
			style.button.defaultState.border.enabled = true;
			style.button.defaultState.border.top_width = 1.0f;
			style.button.defaultState.border.right_width = 1.0f;
			style.button.defaultState.border.bottom_width = 1.0f;
			style.button.defaultState.border.left_width = 1.0f;
			style.button.defaultState.border.color = { 0.175f, 0.177f, 0.182f, 0.01f };

			style.button.hoveredState.color = { 0.210f, 0.212f, 0.218f, 1.0f };
			style.button.hoveredState.gradient.enabled = true;
			style.button.hoveredState.gradient.top = { 0.224f, 0.226f, 0.232f, 1.0f };
			style.button.hoveredState.gradient.bottom = { 0.198f, 0.200f, 0.206f, 1.0f };
			style.button.hoveredState.border.enabled = true;
			style.button.hoveredState.border.top_width = 1.0f;
			style.button.hoveredState.border.right_width = 1.0f;
			style.button.hoveredState.border.bottom_width = 1.0f;
			style.button.hoveredState.border.left_width = 1.0f;
			style.button.hoveredState.border.color = { 0.210f, 0.212f, 0.218f, 0.01f };

			style.button.pressedState.color = { 0.145f, 0.147f, 0.152f, 1.0f };
			style.button.pressedState.gradient.enabled = true;
			style.button.pressedState.gradient.top = { 0.154f, 0.156f, 0.162f, 1.0f };
			style.button.pressedState.gradient.bottom = { 0.138f, 0.140f, 0.145f, 1.0f };
			style.button.pressedState.border.enabled = true;
			style.button.pressedState.border.top_width = 1.0f;
			style.button.pressedState.border.right_width = 1.0f;
			style.button.pressedState.border.bottom_width = 1.0f;
			style.button.pressedState.border.left_width = 1.0f;
			style.button.pressedState.border.color = { 0.145f, 0.147f, 0.152f, 0.01f };

			style.button.corner_radius.top_left = 7.0f;
			style.button.corner_radius.top_right = 7.0f;
			style.button.corner_radius.bottom_right = 7.0f;
			style.button.corner_radius.bottom_left = 7.0f;


			// ============================================================
			// Textbox
			// ============================================================

			style.textbox.defaultState.color = { 0.105f, 0.107f, 0.112f, 1.0f };
			style.textbox.defaultState.gradient.enabled = true;
			style.textbox.defaultState.gradient.top = { 0.111f, 0.113f, 0.119f, 1.0f };
			style.textbox.defaultState.gradient.bottom = { 0.100f, 0.102f, 0.107f, 1.0f };
			style.textbox.defaultState.border.enabled = true;
			style.textbox.defaultState.border.top_width = 1.0f;
			style.textbox.defaultState.border.right_width = 1.0f;
			style.textbox.defaultState.border.bottom_width = 1.0f;
			style.textbox.defaultState.border.left_width = 1.0f;
			style.textbox.defaultState.border.color = { 0.105f, 0.107f, 0.112f, 0.01f };

			style.textbox.hoveredState.color = { 0.120f, 0.122f, 0.128f, 1.0f };
			style.textbox.hoveredState.gradient.enabled = true;
			style.textbox.hoveredState.gradient.top = { 0.127f, 0.129f, 0.135f, 1.0f };
			style.textbox.hoveredState.gradient.bottom = { 0.114f, 0.116f, 0.121f, 1.0f };
			style.textbox.hoveredState.border.enabled = true;
			style.textbox.hoveredState.border.top_width = 1.0f;
			style.textbox.hoveredState.border.right_width = 1.0f;
			style.textbox.hoveredState.border.bottom_width = 1.0f;
			style.textbox.hoveredState.border.left_width = 1.0f;
			style.textbox.hoveredState.border.color = { 0.120f, 0.122f, 0.128f, 0.01f };

			style.textbox.pressedState.color = { 0.095f, 0.097f, 0.102f, 1.0f };
			style.textbox.pressedState.gradient.enabled = true;
			style.textbox.pressedState.gradient.top = { 0.102f, 0.104f, 0.110f, 1.0f };
			style.textbox.pressedState.gradient.bottom = { 0.090f, 0.092f, 0.097f, 1.0f };
			style.textbox.pressedState.border.enabled = true;
			style.textbox.pressedState.border.top_width = 1.0f;
			style.textbox.pressedState.border.right_width = 1.0f;
			style.textbox.pressedState.border.bottom_width = 1.0f;
			style.textbox.pressedState.border.left_width = 1.0f;
			style.textbox.pressedState.border.color = { 0.095f, 0.097f, 0.102f, 0.01f };

			style.textbox.corner_radius.top_left = 6.0f;
			style.textbox.corner_radius.top_right = 6.0f;
			style.textbox.corner_radius.bottom_right = 6.0f;
			style.textbox.corner_radius.bottom_left = 6.0f;

			style.textboxCaret.defaultState.color = { 0.039f, 0.518f, 1.0f, 1.0f };
			style.textboxSelectedText.defaultState.color = { 0.039f, 0.518f, 1.0f, 0.72f };


			// ============================================================
			// Slider
			// ============================================================

			style.sliderBar.defaultState.color = { 0.105f, 0.107f, 0.112f, 1.0f };
			style.sliderBar.defaultState.gradient.enabled = true;
			style.sliderBar.defaultState.gradient.top = { 0.112f, 0.114f, 0.120f, 1.0f };
			style.sliderBar.defaultState.gradient.bottom = { 0.098f, 0.100f, 0.105f, 1.0f };
			style.sliderBar.defaultState.border.enabled = false;

			style.sliderBar.hoveredState.color = { 0.125f, 0.127f, 0.133f, 1.0f };
			style.sliderBar.hoveredState.gradient.enabled = true;
			style.sliderBar.hoveredState.gradient.top = { 0.132f, 0.134f, 0.140f, 1.0f };
			style.sliderBar.hoveredState.gradient.bottom = { 0.118f, 0.120f, 0.126f, 1.0f };
			style.sliderBar.hoveredState.border.enabled = false;

			style.sliderBar.pressedState.color = { 0.090f, 0.092f, 0.097f, 1.0f };
			style.sliderBar.pressedState.gradient.enabled = true;
			style.sliderBar.pressedState.gradient.top = { 0.097f, 0.099f, 0.104f, 1.0f };
			style.sliderBar.pressedState.gradient.bottom = { 0.084f, 0.086f, 0.091f, 1.0f };
			style.sliderBar.pressedState.border.enabled = false;

			style.sliderBar.corner_radius.top_left = 5.0f;
			style.sliderBar.corner_radius.top_right = 5.0f;
			style.sliderBar.corner_radius.bottom_right = 5.0f;
			style.sliderBar.corner_radius.bottom_left = 5.0f;

			style.sliderKnob.defaultState.color = { 0.600f, 0.605f, 0.615f, 1.0f };
			style.sliderKnob.defaultState.gradient.enabled = true;
			style.sliderKnob.defaultState.gradient.top = { 0.635f, 0.640f, 0.650f, 1.0f };
			style.sliderKnob.defaultState.gradient.bottom = { 0.570f, 0.575f, 0.585f, 1.0f };
			style.sliderKnob.defaultState.border.enabled = true;
			style.sliderKnob.defaultState.border.top_width = 1.0f;
			style.sliderKnob.defaultState.border.right_width = 1.0f;
			style.sliderKnob.defaultState.border.bottom_width = 1.0f;
			style.sliderKnob.defaultState.border.left_width = 1.0f;
			style.sliderKnob.defaultState.border.color = { 0.0f, 0.0f, 0.0f, 0.22f };

			style.sliderKnob.hoveredState.color = { 0.690f, 0.695f, 0.705f, 1.0f };
			style.sliderKnob.hoveredState.gradient.enabled = true;
			style.sliderKnob.hoveredState.gradient.top = { 0.720f, 0.725f, 0.735f, 1.0f };
			style.sliderKnob.hoveredState.gradient.bottom = { 0.655f, 0.660f, 0.670f, 1.0f };
			style.sliderKnob.hoveredState.border.enabled = true;
			style.sliderKnob.hoveredState.border.top_width = 1.0f;
			style.sliderKnob.hoveredState.border.right_width = 1.0f;
			style.sliderKnob.hoveredState.border.bottom_width = 1.0f;
			style.sliderKnob.hoveredState.border.left_width = 1.0f;
			style.sliderKnob.hoveredState.border.color = { 0.0f, 0.0f, 0.0f, 0.20f };

			style.sliderKnob.pressedState.color = { 0.750f, 0.755f, 0.765f, 1.0f };
			style.sliderKnob.pressedState.gradient.enabled = true;
			style.sliderKnob.pressedState.gradient.top = { 0.775f, 0.780f, 0.790f, 1.0f };
			style.sliderKnob.pressedState.gradient.bottom = { 0.720f, 0.725f, 0.735f, 1.0f };
			style.sliderKnob.pressedState.border.enabled = true;
			style.sliderKnob.pressedState.border.top_width = 1.0f;
			style.sliderKnob.pressedState.border.right_width = 1.0f;
			style.sliderKnob.pressedState.border.bottom_width = 1.0f;
			style.sliderKnob.pressedState.border.left_width = 1.0f;
			style.sliderKnob.pressedState.border.color = { 0.0f, 0.0f, 0.0f, 0.18f };

			style.sliderKnob.corner_radius.top_left = 8.0f;
			style.sliderKnob.corner_radius.top_right = 8.0f;
			style.sliderKnob.corner_radius.bottom_right = 8.0f;
			style.sliderKnob.corner_radius.bottom_left = 8.0f;


			// ============================================================
			// Checkbox
			// ============================================================

			style.checkbox.defaultState.color = { 0.170f, 0.172f, 0.178f, 1.0f };
			style.checkbox.defaultState.gradient.enabled = true;
			style.checkbox.defaultState.gradient.top = { 0.180f, 0.182f, 0.188f, 1.0f };
			style.checkbox.defaultState.gradient.bottom = { 0.160f, 0.162f, 0.168f, 1.0f };
			style.checkbox.defaultState.border.enabled = true;
			style.checkbox.defaultState.border.top_width = 1.0f;
			style.checkbox.defaultState.border.right_width = 1.0f;
			style.checkbox.defaultState.border.bottom_width = 1.0f;
			style.checkbox.defaultState.border.left_width = 1.0f;
			style.checkbox.defaultState.border.color = { 0.170f, 0.172f, 0.178f, 0.01f };

			style.checkbox.hoveredState.color = { 0.205f, 0.207f, 0.213f, 1.0f };
			style.checkbox.hoveredState.gradient.enabled = true;
			style.checkbox.hoveredState.gradient.top = { 0.215f, 0.217f, 0.223f, 1.0f };
			style.checkbox.hoveredState.gradient.bottom = { 0.195f, 0.197f, 0.203f, 1.0f };
			style.checkbox.hoveredState.border.enabled = true;
			style.checkbox.hoveredState.border.top_width = 1.0f;
			style.checkbox.hoveredState.border.right_width = 1.0f;
			style.checkbox.hoveredState.border.bottom_width = 1.0f;
			style.checkbox.hoveredState.border.left_width = 1.0f;
			style.checkbox.hoveredState.border.color = { 0.205f, 0.207f, 0.213f, 0.01f };

			style.checkbox.pressedState.color = { 0.140f, 0.142f, 0.148f, 1.0f };
			style.checkbox.pressedState.gradient.enabled = true;
			style.checkbox.pressedState.gradient.top = { 0.148f, 0.150f, 0.156f, 1.0f };
			style.checkbox.pressedState.gradient.bottom = { 0.132f, 0.134f, 0.140f, 1.0f };
			style.checkbox.pressedState.border.enabled = true;
			style.checkbox.pressedState.border.top_width = 1.0f;
			style.checkbox.pressedState.border.right_width = 1.0f;
			style.checkbox.pressedState.border.bottom_width = 1.0f;
			style.checkbox.pressedState.border.left_width = 1.0f;
			style.checkbox.pressedState.border.color = { 0.140f, 0.142f, 0.148f, 0.01f };

			style.checkbox.corner_radius.top_left = 5.0f;
			style.checkbox.corner_radius.top_right = 5.0f;
			style.checkbox.corner_radius.bottom_right = 5.0f;
			style.checkbox.corner_radius.bottom_left = 5.0f;

			style.radioButton.defaultState.color = { 0.039f, 0.518f, 1.0f, 1.0f };
			style.radioButton.hoveredState.color = { 0.180f, 0.620f, 1.0f, 1.0f };
			style.radioButton.pressedState.color = { 0.025f, 0.430f, 0.900f, 1.0f };
			style.radioButton.corner_radius.top_left = 12.0f;
			style.radioButton.corner_radius.top_right = 12.0f;
			style.radioButton.corner_radius.bottom_left = 12.0f;
			style.radioButton.corner_radius.bottom_right = 12.0f;


			// ============================================================
			// Radio Button
			// ============================================================

			style.radioButtonBackground.defaultState.color = { 0.155f, 0.157f, 0.163f, 1.0f };
			style.radioButtonBackground.defaultState.gradient.enabled = true;
			style.radioButtonBackground.defaultState.gradient.top = { 0.165f, 0.167f, 0.173f, 1.0f };
			style.radioButtonBackground.defaultState.gradient.bottom = { 0.145f, 0.147f, 0.153f, 1.0f };
			style.radioButtonBackground.defaultState.border.enabled = true;
			style.radioButtonBackground.defaultState.border.top_width = 1.0f;
			style.radioButtonBackground.defaultState.border.right_width = 1.0f;
			style.radioButtonBackground.defaultState.border.bottom_width = 1.0f;
			style.radioButtonBackground.defaultState.border.left_width = 1.0f;
			style.radioButtonBackground.defaultState.border.color = { 0.155f, 0.157f, 0.163f, 0.01f };

			style.radioButtonBackground.hoveredState.color = { 0.190f, 0.192f, 0.198f, 1.0f };
			style.radioButtonBackground.hoveredState.gradient.enabled = true;
			style.radioButtonBackground.hoveredState.gradient.top = { 0.202f, 0.204f, 0.210f, 1.0f };
			style.radioButtonBackground.hoveredState.gradient.bottom = { 0.180f, 0.182f, 0.188f, 1.0f };
			style.radioButtonBackground.hoveredState.border.enabled = true;
			style.radioButtonBackground.hoveredState.border.top_width = 1.0f;
			style.radioButtonBackground.hoveredState.border.right_width = 1.0f;
			style.radioButtonBackground.hoveredState.border.bottom_width = 1.0f;
			style.radioButtonBackground.hoveredState.border.left_width = 1.0f;
			style.radioButtonBackground.hoveredState.border.color = { 0.190f, 0.192f, 0.198f, 0.01f };

			style.radioButtonBackground.pressedState.color = { 0.130f, 0.132f, 0.138f, 1.0f };
			style.radioButtonBackground.pressedState.gradient.enabled = true;
			style.radioButtonBackground.pressedState.gradient.top = { 0.138f, 0.140f, 0.146f, 1.0f };
			style.radioButtonBackground.pressedState.gradient.bottom = { 0.122f, 0.124f, 0.130f, 1.0f };
			style.radioButtonBackground.pressedState.border.enabled = true;
			style.radioButtonBackground.pressedState.border.top_width = 1.0f;
			style.radioButtonBackground.pressedState.border.right_width = 1.0f;
			style.radioButtonBackground.pressedState.border.bottom_width = 1.0f;
			style.radioButtonBackground.pressedState.border.left_width = 1.0f;
			style.radioButtonBackground.pressedState.border.color = { 0.130f, 0.132f, 0.138f, 0.01f };

			style.radioButtonBackground.corner_radius.top_left = 8.0f;
			style.radioButtonBackground.corner_radius.top_right = 8.0f;
			style.radioButtonBackground.corner_radius.bottom_right = 8.0f;
			style.radioButtonBackground.corner_radius.bottom_left = 8.0f;


			// ============================================================
			// Menu Bar
			// ============================================================

			style.menuBar.barStyle.defaultState.color = { 0.075f, 0.077f, 0.082f, 0.94f };
			style.menuBar.barStyle.defaultState.gradient.enabled = true;
			style.menuBar.barStyle.defaultState.gradient.top = { 0.082f, 0.084f, 0.090f, 0.95f };
			style.menuBar.barStyle.defaultState.gradient.bottom = { 0.068f, 0.070f, 0.075f, 0.94f };
			style.menuBar.barStyle.defaultState.border.enabled = true;
			style.menuBar.barStyle.defaultState.border.top_width = 0.0f;
			style.menuBar.barStyle.defaultState.border.right_width = 0.0f;
			style.menuBar.barStyle.defaultState.border.bottom_width = 1.0f;
			style.menuBar.barStyle.defaultState.border.left_width = 0.0f;
			style.menuBar.barStyle.defaultState.border.color = { 0.075f, 0.077f, 0.082f, 0.01f };

			style.menuBar.barStyle.hoveredState = style.menuBar.barStyle.defaultState;
			style.menuBar.barStyle.hoveredState.color = { 0.082f, 0.084f, 0.090f, 0.96f };
			style.menuBar.barStyle.hoveredState.gradient.top = { 0.090f, 0.092f, 0.098f, 0.97f };
			style.menuBar.barStyle.hoveredState.gradient.bottom = { 0.075f, 0.077f, 0.083f, 0.96f };

			style.menuBar.barStyle.pressedState = style.menuBar.barStyle.defaultState;
			style.menuBar.barStyle.pressedState.color = { 0.068f, 0.070f, 0.075f, 0.98f };
			style.menuBar.barStyle.pressedState.gradient.top = { 0.075f, 0.077f, 0.083f, 0.99f };
			style.menuBar.barStyle.pressedState.gradient.bottom = { 0.061f, 0.063f, 0.068f, 0.98f };

			style.menuBar.barStyle.corner_radius.top_left = 0.0f;
			style.menuBar.barStyle.corner_radius.top_right = 0.0f;
			style.menuBar.barStyle.corner_radius.bottom_right = 0.0f;
			style.menuBar.barStyle.corner_radius.bottom_left = 0.0f;

			style.menuBar.padding = 8.0f;


			// ============================================================
			// Menu Bar Item
			// ============================================================

			style.menuBarItem.defaultState.color = { 0.0f, 0.0f, 0.0f, 0.0f };
			style.menuBarItem.defaultState.gradient.enabled = false;
			style.menuBarItem.defaultState.border.enabled = false;

			style.menuBarItem.hoveredState.color = { 0.180f, 0.182f, 0.188f, 0.90f };
			style.menuBarItem.hoveredState.gradient.enabled = true;
			style.menuBarItem.hoveredState.gradient.top = { 0.190f, 0.192f, 0.198f, 0.92f };
			style.menuBarItem.hoveredState.gradient.bottom = { 0.170f, 0.172f, 0.178f, 0.90f };
			style.menuBarItem.hoveredState.border.enabled = false;

			style.menuBarItem.pressedState.color = { 0.140f, 0.142f, 0.148f, 1.0f };
			style.menuBarItem.pressedState.gradient.enabled = true;
			style.menuBarItem.pressedState.gradient.top = { 0.148f, 0.150f, 0.156f, 1.0f };
			style.menuBarItem.pressedState.gradient.bottom = { 0.132f, 0.134f, 0.140f, 1.0f };
			style.menuBarItem.pressedState.border.enabled = false;

			style.menuBarItem.corner_radius.top_left = 5.0f;
			style.menuBarItem.corner_radius.top_right = 5.0f;
			style.menuBarItem.corner_radius.bottom_right = 5.0f;
			style.menuBarItem.corner_radius.bottom_left = 5.0f;


			// ============================================================
			// Menus
			// ============================================================

			style.menu.defaultState.color = { 0.115f, 0.117f, 0.123f, 0.98f };
			style.menu.defaultState.gradient.enabled = true;
			style.menu.defaultState.gradient.top = { 0.122f, 0.124f, 0.130f, 0.98f };
			style.menu.defaultState.gradient.bottom = { 0.108f, 0.110f, 0.116f, 0.98f };
			style.menu.defaultState.border.enabled = true;
			style.menu.defaultState.border.top_width = 1.0f;
			style.menu.defaultState.border.right_width = 1.0f;
			style.menu.defaultState.border.bottom_width = 1.0f;
			style.menu.defaultState.border.left_width = 1.0f;
			style.menu.defaultState.border.color = { 0.115f, 0.117f, 0.123f, 0.01f };

			style.menu.hoveredState = style.menu.defaultState;
			style.menu.hoveredState.color = { 0.190f, 0.192f, 0.198f, 1.0f };
			style.menu.hoveredState.gradient.enabled = true;
			style.menu.hoveredState.gradient.top = { 0.202f, 0.204f, 0.210f, 1.0f };
			style.menu.hoveredState.gradient.bottom = { 0.180f, 0.182f, 0.188f, 1.0f };
			style.menu.hoveredState.border.enabled = false;
			style.menu.hoveredState.border.color = { 0.190f, 0.192f, 0.198f, 0.01f };

			style.menu.pressedState = style.menu.defaultState;
			style.menu.pressedState.color = { 0.039f, 0.518f, 1.0f, 1.0f };
			style.menu.pressedState.gradient.enabled = true;
			style.menu.pressedState.gradient.top = { 0.075f, 0.560f, 1.0f, 1.0f };
			style.menu.pressedState.gradient.bottom = { 0.025f, 0.450f, 0.930f, 1.0f };
			style.menu.pressedState.border.enabled = false;
			style.menu.pressedState.border.color = { 0.039f, 0.518f, 1.0f, 0.01f };

			style.menu.corner_radius.top_left = 8.0f;
			style.menu.corner_radius.top_right = 8.0f;
			style.menu.corner_radius.bottom_right = 8.0f;
			style.menu.corner_radius.bottom_left = 8.0f;


			// ============================================================
			// Popup
			// ============================================================

			style.popup.defaultState.color = { 0.115f, 0.117f, 0.123f, 0.98f };
			style.popup.defaultState.gradient.enabled = true;
			style.popup.defaultState.gradient.top = { 0.123f, 0.125f, 0.131f, 0.98f };
			style.popup.defaultState.gradient.bottom = { 0.108f, 0.110f, 0.116f, 0.98f };
			style.popup.defaultState.border.enabled = true;
			style.popup.defaultState.border.top_width = 1.0f;
			style.popup.defaultState.border.right_width = 1.0f;
			style.popup.defaultState.border.bottom_width = 1.0f;
			style.popup.defaultState.border.left_width = 1.0f;
			style.popup.defaultState.border.color = { 0.115f, 0.117f, 0.123f, 0.01f };

			style.popup.hoveredState.color = { 0.135f, 0.137f, 0.143f, 0.99f };
			style.popup.hoveredState.gradient.enabled = true;
			style.popup.hoveredState.gradient.top = { 0.145f, 0.147f, 0.153f, 1.0f };
			style.popup.hoveredState.gradient.bottom = { 0.125f, 0.127f, 0.133f, 1.0f };
			style.popup.hoveredState.border.enabled = false;

			style.popup.pressedState.color = { 0.039f, 0.518f, 1.0f, 1.0f };
			style.popup.pressedState.gradient.enabled = true;
			style.popup.pressedState.gradient.top = { 0.075f, 0.560f, 1.0f, 1.0f };
			style.popup.pressedState.gradient.bottom = { 0.025f, 0.450f, 0.930f, 1.0f };
			style.popup.pressedState.border.enabled = false;

			style.popup.corner_radius.top_left = 10.0f;
			style.popup.corner_radius.top_right = 10.0f;
			style.popup.corner_radius.bottom_right = 10.0f;
			style.popup.corner_radius.bottom_left = 10.0f;
		}
	}
}
