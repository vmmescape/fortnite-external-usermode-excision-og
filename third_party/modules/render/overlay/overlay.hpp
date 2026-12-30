#pragma once
#include <D3DX11tex.h>
#include <dwmapi.h>
#include "../../imgui/backend/imgui_impl_dx11.h"
#include <dxgi.h>
#include <d3d11.h>
#include "../../imgui/backend/imgui_impl_win32.h"
#include <functional>
#include <iostream>
#include <thread>
#include "../../../../base/world/world/world_core.hpp"
#include "fonts/creato.hpp"
#include "fonts/rank_icons.hpp"

namespace m_class
{

	class m_overlay : public m_class::m_world_queuery
	{
	private:
		static void toggle_clickability(bool enable);
		static BOOL m_create_swapchain();
		static BOOL m_hijack();
		static BOOL m_create_render_target();
		static BOOL m_initialize_imgui();
		static BOOL m_recover_lost_device();
		static void refresh();
		static void refresh1();
	public:
		static void refresh_window();
		static BOOL m_initialize_render();
		static WNDCLASSEX wcex;
		static MARGINS p_margin;
		static ID3D11DeviceContext* p_device_context;
		static IDXGISwapChain* p_swap_chain;
		static ID3D11RenderTargetView* p_render_target;
		static void m_draw_menu();
		static void m_load_styles();
		static BOOL m_initialize_overlay();
		static BOOL tick();
		static ID3D11Device* p_device;

		static HWND D11Overlay;

		struct tab
		{
			const char* tab_name;
			int tab_id;
		};


		static inline std::vector<tab> tabs{ {"aimbot", 1}, {"visuals", 2}, {"misc", 3}, {"settings", 4} };
		static inline int current_tab = 0;
		static inline int subtab_id = -1;
		static inline const char* hitboxes[] = { "head", "neck", "chest", "pelvis", "random" };
		static inline const char* target_mode[] = { "crosshair", "distance" };
		static inline const char* boxes_type[] = { "normal", "filled" };
		static inline const char* kills_type[] = { "kills", "k", "n" };
		static inline const char* level_type[] = { "level", "lvl", "l", "n" };
		static inline const char* rank_type[] =  { "text", "images" };
		static inline const char* snaplines_type[] =  { "above", "center", "below"};

	};


}

inline MARGINS m_class::m_overlay::p_margin = { -1 };
inline HWND m_class::m_overlay::D11Overlay;
inline ID3D11Device* m_class::m_overlay::p_device = nullptr;
inline ID3D11DeviceContext* m_class::m_overlay::p_device_context = nullptr;
inline IDXGISwapChain* m_class::m_overlay::p_swap_chain = nullptr;
inline ID3D11RenderTargetView* m_class::m_overlay::p_render_target = nullptr;
inline static m_class::m_overlay* D11Overlay = nullptr;
