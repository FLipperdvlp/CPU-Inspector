#include "register_view.h"
#include "imgui.h"


void regPage(const char* title, const char* desc){
    ImGui::Text("Registration");
    ImGui::Text("%s", title);
    ImGui::TextDisabled("%s", desc);
    ImGui::Separator();
    ImGui::Text("Register Explorer");
}