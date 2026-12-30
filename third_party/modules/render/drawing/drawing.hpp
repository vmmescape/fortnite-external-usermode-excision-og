#include <mutex>
#include <unordered_map>
#include <string>
#include <sstream>
#include <iosfwd>
#include <xstring>
#include "../../imgui/imgui.h"
#include <algorithm>

namespace m_class
{
	class m_drawing
	{
	public:
		static void draw_rect(ImDrawList* bg_list, float x, float y, float width, float height, ImColor color, int thickness);

		static void text(
			ImDrawList* bg_list,
			int x,
			int y,
			ImColor color,
			const char* text,
			bool outlined);

		static void draw_rect_filled(ImDrawList* bg_list, float x, float y, float width, float height, ImColor color, int thickness);

		static void draw_line(ImDrawList* draw_list, ImVec2 from, ImVec2 to, ImColor color, float thickness);

		static void draw_text(ImDrawList* drawlist, ImFont* font, float fontSize, ImVec2 position, ImColor color, const char* text);

        static  float get_dynamic_font_scale(float distance)
        {
            const float min_distance = 1.0f;   
            const float max_distance = 275.0f;  
            const float min_scale = 0.5f;       
            const float max_scale = 1.0f;       

            float clamped_distance = std::clamp(distance, min_distance, max_distance);

            float normalized_distance = (clamped_distance - min_distance) / (max_distance - min_distance);

            float font_scale = max_scale - (normalized_distance * (max_scale - min_scale));

            return font_scale;
        }

        static float get_dynamic_font_scale_aggressive(float distance)
        {
            if (distance <= 75.0f) {
                return 1.2f; 
            }
            else if (distance <= 150.0f) {
                return 1.0f; 
            }
            else if (distance <= 225.0f) {
                return 0.8f; 
            }
            else {
                return 0.6f; 
            }
        }

        static void draw_scaled_text(ImDrawList* draw_list, float x, float y, ImU32 color, const char* text, float distance)
        {
            float font_scale = get_dynamic_font_scale(distance);
            ImFont* font = ImGui::GetFont();
            float scaled_font_size = font->FontId * font_scale;

            draw_list->AddText(font, scaled_font_size, ImVec2(x - 1, y), IM_COL32(0, 0, 0, 255), text);
            draw_list->AddText(font, scaled_font_size, ImVec2(x + 1, y), IM_COL32(0, 0, 0, 255), text);
            draw_list->AddText(font, scaled_font_size, ImVec2(x, y - 1), IM_COL32(0, 0, 0, 255), text);
            draw_list->AddText(font, scaled_font_size, ImVec2(x, y + 1), IM_COL32(0, 0, 0, 255), text);

            draw_list->AddText(font, scaled_font_size, ImVec2(x, y), color, text);
        }

        static ImVec2 calc_scaled_text_size(const char* text, float distance)
        {
            float font_scale = get_dynamic_font_scale(distance);
            ImVec2 base_size = ImGui::CalcTextSize(text);
            return ImVec2(base_size.x * font_scale, base_size.y * font_scale);
        }

        static void draw_centered_scaled_text(ImDrawList* draw_list, float center_x, float y, ImU32 color, const char* text, float distance)
        {
            ImVec2 text_size = calc_scaled_text_size(text, distance);
            float text_x = center_x - text_size.x * 0.5f;
            draw_scaled_text(draw_list, text_x, y, color, text, distance);
        }
	};
}


