#pragma once

#include "pch.h"
#include "../../src/Globals.h"

#include <vector>

class Plugin {
protected:
public:
	virtual void OnLoad() {}
	virtual void OnUnload() {}
	virtual void OnDraw() {}
};

class Sample : public Plugin {
private:
public:
	void OnLoad() {

	}

	void OnUnload() {

	}

	void OnDraw() {
		//auto drawList = ImGui::GetBackgroundDrawList();

		//simple shape
		//drawList->AddCircleFilled({ 100.f, 100.f }, 30.f, IM_COL32(255, 0, 0, 128));
	}
};

class PluginManager
{
private:
	//std::vector<Plugin*> m_Plugins;

	//show settings by default
	bool m_ShowSettings = true;
	bool m_Initialized = false;

	static DWORD WINAPI DelayedStart(LPVOID lParam) {
		static_cast<PluginManager*>(lParam)->OnLoad();
		return 0;
	}
public:
	PluginManager() {
		CreateThread(nullptr, 0, &DelayedStart, static_cast<LPVOID>(this), 0, nullptr);
	}

	~PluginManager() {
		/*for (auto& plugin : m_Plugins) {
			if (plugin) {
				plugin->OnUnload();
			}
		}*/

		//m_Plugins.clear();
		//RemovePatches();
		//spdlog::shutdown();
	}

	void OnLoad()
	{
		//InitializeAPI();
		//ApplyPatches();
		/*m_Plugins.push_back(new Sample());
		for (auto& plugin : m_Plugins) {
			if (plugin)
				plugin->OnLoad();
		}*/
		m_Initialized = true;
	}

	void align_text(const char* text, float width_avail, float padding = 0)
	{
		ImVec2 size = ImGui::CalcTextSize(text);
		ImGui::SameLine(((width_avail / 1.1f) - (size.x / 1.1f)) + padding);
		ImGui::Text(text);
	}

	static void MetricsHelpMarker(const char* desc)
	{
		ImGui::TextDisabled("(?)");
		if (ImGui::IsItemHovered())
		{
			ImGui::BeginTooltip();
			ImGui::PushTextWrapPos(ImGui::GetFontSize() * 35.0f);
			ImGui::TextUnformatted(desc);
			ImGui::PopTextWrapPos();
			ImGui::EndTooltip();
		}
	}

	void Present() {
		/*for (auto& plugin : m_Plugins) {
			plugin->OnDraw();
		}*/

		if (m_ShowSettings) {
			ImGui::SetNextWindowSize(ImVec2(900, 850), ImGuiCond_FirstUseEver);  // sets default window size (width, height)

			ImGui::PushStyleColor(ImGuiCol_Text, ImColor(222, 0, 0).Value);  // push red
			ImGui::PushStyleColor(ImGuiCol_TitleBgActive, ImColor(255, 255, 255, 180).Value);  // push transparent grey
			ImGui::PushStyleColor(ImGuiCol_WindowBg, ImColor(0, 0, 0, 210).Value);  // push transparent black
			ImGui::PushStyleColor(ImGuiCol_ResizeGrip, ImColor(133, 0, 0, 180).Value);  // push red
			ImGui::PushStyleColor(ImGuiCol_ResizeGripActive, ImColor(60, 60, 60, 180).Value);  // push darker grey)
			ImGui::PushStyleColor(ImGuiCol_ResizeGripHovered, ImColor(90, 90, 90, 180).Value);  // push lighter grey)
			ImGuiStyle* style = &ImGui::GetStyle();
			style->WindowTitleAlign = ImVec2(0.5, 0.5);

			if (ImGui::Begin("Uncharted 4: A Thief's End (ImGui Trainer)", NULL, ImGuiWindowFlags_NoCollapse))
			{
				ImGui::PopStyleColor(6);
				ImGui::PushStyleColor(ImGuiCol_Text, ImColor(255, 255, 255).Value);  // push white
				ImGui::PushStyleColor(ImGuiCol_CheckMark, ImColor(222, 0, 0).Value);  // push red
				ImGui::PushStyleColor(ImGuiCol_FrameBg, ImColor(80, 80, 80, 170).Value);  // push darker grey
				ImGui::PushStyleColor(ImGuiCol_FrameBgActive, ImColor(40, 40, 40).Value);  // push darker grey
				ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, ImColor(100, 100, 100).Value);  // push light grey
				ImGui::PushStyleColor(ImGuiCol_SliderGrab, ImColor(133, 0, 0, 220).Value);  // push darker red
				ImGui::PushStyleColor(ImGuiCol_SliderGrabActive, ImColor(133, 0, 0, 255).Value);  // push red
				ImGui::PushStyleColor(ImGuiCol_TextSelectedBg, ImColor(133, 0, 0).Value);  // push red
				ImGui::PushStyleColor(ImGuiCol_Tab, ImColor(70, 70, 70, 200).Value);  // push grey
				ImGui::PushStyleColor(ImGuiCol_TabActive, ImColor(200, 0, 0, 180).Value);  // push red
				ImGui::PushStyleColor(ImGuiCol_TabHovered, ImColor(133, 0, 0, 130).Value);  // push dark red
				ImGui::PushStyleColor(ImGuiCol_Button, ImColor(60, 60, 60, 200).Value);  // push dark grey
				ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImColor(200, 0, 0, 180).Value);  // push brighter red
				ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImColor(90, 90, 90).Value);  // push lighter grey
				ImGui::PushStyleColor(ImGuiCol_Header, ImColor(46, 46, 46, 200).Value);  // push grey
				ImGui::PushStyleColor(ImGuiCol_HeaderActive, ImColor(200, 0, 0, 180).Value);  // push red
				ImGui::PushStyleColor(ImGuiCol_HeaderHovered, ImColor(133, 0, 0, 130).Value);  // push dark red

				if (ImGui::BeginTabBar("MyTabBar"))
				{
					if (ImGui::BeginTabItem("Main"))
					{
						/*ImGui::Checkbox("Godmode", &godmode_Flag);
						align_text("Numpad 0", ImGui::GetContentRegionAvail().x);*/

						ImGui::Checkbox("Infinite Health", &InfHealth_Flag);
						align_text("Numpad 1", ImGui::GetContentRegionAvail().x);

						/*ImGui::Checkbox("One Hit Kill", &ohk_Flag);
						align_text("Numpad 2", ImGui::GetContentRegionAvail().x);*/

						ImGui::Checkbox("Infinite Ammo", &ammo_Flag);
						align_text("Numpad 3", ImGui::GetContentRegionAvail().x);

						ImGui::Checkbox("Player Fly/Super Run", &player_speed);
						ImGui::SameLine();
						MetricsHelpMarker("Controls:\n\nForward: Left Control\nUpward: Left Alt\nDownward: Caps Lock\nSpeed up: T\nSlow down: X");
						align_text("Numpad 4", ImGui::GetContentRegionAvail().x);

						/*ImGui::NewLine();

						if (ImGui::Button("Test"))
						{

						}*/

						ImGui::EndTabItem();
					}
					/*if (ImGui::BeginTabItem("Notes"))
					{
						ImGui::Text("");
						ImGui::EndTabItem();
					}*/

					/*if (ImGui::BeginTabItem("Credits"))
					{
						ImGui::Text("");
						ImGui::EndTabItem();
					}*/
					ImGui::EndTabBar();
				}

				ImGui::PopStyleColor(17);
				ImGui::End();
			}
		}
	}

	void WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
		switch (msg) {
		case WM_KEYUP:
			if (wParam == VK_INSERT) {
				m_ShowSettings = !m_ShowSettings;
			}
			break;
		default:
			break;
		}
	}

	bool IsInitialized() const {
		return m_Initialized;
	}
};