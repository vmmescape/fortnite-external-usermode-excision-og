#include "drawing.hpp"

void m_class::m_drawing::draw_rect(ImDrawList* bg_list, float x, float y, float width, float height, ImColor color, int thickness) 
{
	if (!bg_list || std::isnan(x) || std::isnan(y) || std::isnan(width) || std::isnan(height) ||
		width <= 0 || height <= 0 || x < -5000 || x > 5000 || y < -5000 || y > 5000) {
		return;
	}

	bg_list->AddRect(ImVec2(x - 1, y - 1), ImVec2(x + width + 1, y + height + 1), ImColor(0, 0, 0, 255), 0, 0, thickness);
	bg_list->AddRect(ImVec2(x, y), ImVec2(x + width, y + height), color, 0.0f, 0, thickness);
}

void m_class::m_drawing::draw_rect_filled(ImDrawList* bg_list, float x, float y, float width, float height, ImColor color, int thickness) {
	if (!bg_list || std::isnan(x) || std::isnan(y) || std::isnan(width) || std::isnan(height) ||
		width <= 0 || height <= 0 || x < -5000 || x > 5000 || y < -5000 || y > 5000) {
		return;
	}

	ImColor fill_color = color;
	fill_color.Value.w *= 0.3f;  
	bg_list->AddRectFilled(ImVec2(x, y), ImVec2(x + width, y + height), fill_color);

	bg_list->AddRect(ImVec2(x - 1, y - 1), ImVec2(x + width + 1, y + height + 1), ImColor(0, 0, 0, 255), 0, 0, thickness);

	bg_list->AddRect(ImVec2(x, y), ImVec2(x + width, y + height), color, 0.0f, 0, thickness);
}

void m_class::m_drawing::text(ImDrawList* bg_list,int x,int y,ImColor color,const char* text,bool outlined) {

	if (outlined) {
		ImVec2 offsets[] = { {-1, 0}, {1, 0}, {0, -1}, {0, 1} };

		for (const auto& offset : offsets) {
			bg_list->AddText(ImVec2(x + offset.x, y + offset.y), ImColor(0, 0, 0, 255), text);
		}
	}

	bg_list->AddText(ImVec2(x, y), color, text);
}


void m_class::m_drawing::draw_line(ImDrawList* draw_list, ImVec2 from, ImVec2 to, ImColor color, float thickness)
{
	if (!draw_list) {
		draw_list = ImGui::GetBackgroundDrawList();
	}
	draw_list->AddLine(from, to, color, thickness);
}

void m_class::m_drawing::draw_text(ImDrawList* drawlist, ImFont* font, float fontSize, ImVec2 position, ImColor color, const char* text)
{
	drawlist->AddText(font, fontSize, ImVec2(position.x - 1, position.y - 1), ImColor(0, 0, 0), text);
	drawlist->AddText(font, fontSize, ImVec2(position.x + 1, position.y - 1), ImColor(0, 0, 0), text);
	drawlist->AddText(font, fontSize, ImVec2(position.x - 1, position.y + 1), ImColor(0, 0, 0), text);
	drawlist->AddText(font, fontSize, ImVec2(position.x + 1, position.y + 1), ImColor(0, 0, 0), text);
	drawlist->AddText(font, fontSize, position, color, text);
}