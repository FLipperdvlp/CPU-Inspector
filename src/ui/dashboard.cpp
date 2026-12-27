#include "dashboard.h"
#include "imgui.h"
#include "bit_operations_view.h"

bool dashboard() {
    ImGui::Text("Dashboard"); ImGui::TextDisabled("Explore bits, registers and low-level instructions.");
    ImGui::Spacing();
    ImGui::BeginChild("Overview",{0,105},true);
    ImGui::TextDisabled("ARCHITECTURE"); ImGui::SameLine(180); ImGui::TextDisabled("ASSEMBLER"); ImGui::SameLine(360); ImGui::TextDisabled("LANGUAGES");
    ImGui::Text("x86-64"); ImGui::SameLine(180); ImGui::Text("NASM"); ImGui::SameLine(360); ImGui::Text("C++20 + ASM");
    ImGui::EndChild();
    ImGui::Spacing(); ImGui::BeginChild("Welcome",{0,0},true);
    ImGui::Text("Welcome to CPU Inspector");
    ImGui::TextWrapped("A small desktop laboratory for understanding binary data and how C++ communicates with Assembly.");
    ImGui::Spacing();

    bool clicked = ImGui::Button("Open Bit Operations", {190, 38});

    ImGui::EndChild();
    return clicked;
}
