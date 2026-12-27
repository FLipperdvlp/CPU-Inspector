#include "bit_operations_view.h"
#include "imgui.h"

void bitPage() {
    ImGui::Text("Bit Operations"); ImGui::TextDisabled("Operations are executed by external NASM x86-64 routines.");
    ImGui::Spacing(); ImGui::BeginChild("Controls",{0,165},true);
    ImGui::Text("INPUT VALUE"); ImGui::SetNextItemWidth(300); ImGui::InputText("##value",input,sizeof(input));
    ImGui::SameLine(); ImGui::SetNextItemWidth(110); ImGui::InputInt("Bit index",&bit);
    ImGui::Spacing();
    if(ImGui::Button("SET",{105,36})) run(0); ImGui::SameLine();
    if(ImGui::Button("CLEAR",{105,36})) run(1); ImGui::SameLine();
    if(ImGui::Button("TOGGLE",{105,36})) run(2); ImGui::SameLine();
    if(ImGui::Button("TEST",{105,36})) run(3);
    ImGui::EndChild(); ImGui::Spacing();
    ImGui::BeginChild("Output",{0,0},true);
    ImGui::Text("RESULT"); ImGui::Separator();
    ImGui::TextDisabled("BINARY — 64 BITS"); ImGui::TextWrapped("%s",binary(result).c_str());
    ImGui::Spacing(); ImGui::TextDisabled("DECIMAL"); ImGui::Text("%llu",(unsigned long long)result);
    ImGui::TextDisabled("HEXADECIMAL"); ImGui::Text("%s",hex(result).c_str());
    ImGui::Separator(); ImGui::TextWrapped("%s",message.c_str());
    ImGui::EndChild();
}