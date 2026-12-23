#include "imgui.h"
#include "backends/imgui_impl_glfw.h"
#include "backends/imgui_impl_opengl3.h"
#include <GLFW/glfw3.h>
#include <cstdint>
#include <string>
#include <sstream>
#include <iomanip>

extern "C" {
    std::uint64_t asm_set_bit(std::uint64_t, std::uint64_t);
    std::uint64_t asm_clear_bit(std::uint64_t, std::uint64_t);
    std::uint64_t asm_toggle_bit(std::uint64_t, std::uint64_t);
    bool asm_test_bit(std::uint64_t, std::uint64_t);
}

enum class Page { Dashboard, Registers, Bits, Memory, Benchmarks, About };
static Page page = Page::Dashboard;
static char input[64] = "0";
static int bit = 2;
static std::uint64_t result = 0;
static std::string message = "Ready.";

static std::string binary(std::uint64_t n) {
    std::string s;
    for (int i=63; i>=0; --i) {
        s += ((n >> i) & 1) ? '1' : '0';
        if (i % 8 == 0 && i) s += ' ';
    }
    return s;
}
static std::string hex(std::uint64_t n) {
    std::ostringstream s; s << "0x" << std::uppercase << std::hex
      << std::setw(16) << std::setfill('0') << n; return s.str();
}
static bool parse(std::uint64_t& n) {
    try {
        std::string s(input); if (s.empty()) return false;
        size_t used=0; int base=(s.size()>2 && s[0]=='0' && (s[1]=='x'||s[1]=='X'))?16:10;
        auto v=std::stoull(s,&used,base); if (used!=s.size()) return false;
        n=static_cast<std::uint64_t>(v); return true;
    } catch (...) { return false; }
}
static void run(int op) {
    std::uint64_t v;
    if (!parse(v)) { message="Invalid number. Use decimal or 0x hexadecimal."; return; }
    if (bit<0 || bit>63) { message="Bit index must be in range 0..63."; return; }
    if(op==0){result=asm_set_bit(v,bit); message="SET executed by NASM (BTS).";}
    if(op==1){result=asm_clear_bit(v,bit); message="CLEAR executed by NASM (BTR).";}
    if(op==2){result=asm_toggle_bit(v,bit); message="TOGGLE executed by NASM (BTC).";}
    if(op==3){bool b=asm_test_bit(v,bit); result=v; message=std::string("Bit ")+std::to_string(bit)+(b?" is 1.":" is 0.");}
}
static void style() {
    ImGui::StyleColorsDark();
    auto& s=ImGui::GetStyle();
    s.WindowRounding=10; s.ChildRounding=9; s.FrameRounding=6;
    s.WindowPadding={18,18}; s.FramePadding={10,7}; s.ItemSpacing={10,10};
    s.Colors[ImGuiCol_WindowBg]={0.045f,0.055f,0.075f,1};
    s.Colors[ImGuiCol_ChildBg]={0.075f,0.088f,0.115f,1};
    s.Colors[ImGuiCol_Border]={0.16f,0.19f,0.24f,1};
    s.Colors[ImGuiCol_FrameBg]={0.11f,0.13f,0.17f,1};
    s.Colors[ImGuiCol_Button]={0.17f,0.29f,0.46f,1};
    s.Colors[ImGuiCol_ButtonHovered]={0.24f,0.40f,0.62f,1};
    s.Colors[ImGuiCol_CheckMark]={0.35f,0.75f,1,1};
}
static bool nav(const char* label, Page target) {
    bool active=page==target;
    if(active) ImGui::PushStyleColor(ImGuiCol_Button,{0.16f,0.29f,0.46f,1});
    else ImGui::PushStyleColor(ImGuiCol_Button,{0,0,0,0});
    bool hit=ImGui::Button(label,{-1,40}); ImGui::PopStyleColor();
    if(hit) page=target; return hit;
}
static void sidebar() {
    ImGui::BeginChild("Sidebar",{218,0},true);
    ImGui::TextColored({0.35f,0.75f,1,1},"CPU INSPECTOR");
    ImGui::TextDisabled("LOW-LEVEL LABORATORY");
    ImGui::Spacing(); ImGui::Separator(); ImGui::Spacing();
    nav("Dashboard",Page::Dashboard); nav("Registers",Page::Registers);
    nav("Bit Operations",Page::Bits); nav("Memory Explorer",Page::Memory);
    nav("Benchmarks",Page::Benchmarks); nav("About",Page::About);
    ImGui::SetCursorPosY(ImGui::GetWindowHeight()-55);
    ImGui::Separator(); ImGui::TextColored({0.35f,0.85f,0.55f,1},"● Assembly bridge");
    ImGui::TextDisabled("NASM / x86-64");
    ImGui::EndChild();
}
static void dashboard() {
    ImGui::Text("Dashboard"); ImGui::TextDisabled("Explore bits, registers and low-level instructions.");
    ImGui::Spacing();
    ImGui::BeginChild("Overview",{0,105},true);
    ImGui::TextDisabled("ARCHITECTURE"); ImGui::SameLine(180); ImGui::TextDisabled("ASSEMBLER"); ImGui::SameLine(360); ImGui::TextDisabled("LANGUAGES");
    ImGui::Text("x86-64"); ImGui::SameLine(180); ImGui::Text("NASM"); ImGui::SameLine(360); ImGui::Text("C++20 + ASM");
    ImGui::EndChild();
    ImGui::Spacing(); ImGui::BeginChild("Welcome",{0,0},true);
    ImGui::Text("Welcome to CPU Inspector");
    ImGui::TextWrapped("A small desktop laboratory for understanding binary data and how C++ communicates with Assembly.");
    ImGui::Spacing(); if(ImGui::Button("Open Bit Operations",{190,38})) page=Page::Bits;
    ImGui::EndChild();
}
static void bitPage() {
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
static void placeholder(const char* title,const char* desc) {
    ImGui::Text("%s",title); ImGui::TextDisabled("%s",desc); ImGui::Spacing();
    ImGui::BeginChild("Placeholder",{0,0},true);
    ImGui::Text("Planned module");
    ImGui::TextWrapped("This page is part of the interface. We will implement its functionality in a later development step.");
    ImGui::EndChild();
}
int main() {
    if(!glfwInit()) return 1;
    const char* glsl="#version 130";
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR,3); glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR,0);
    GLFWwindow* w=glfwCreateWindow(1280,800,"CPU Inspector",nullptr,nullptr);
    if(!w){glfwTerminate();return 1;}
    glfwMakeContextCurrent(w); glfwSwapInterval(1);
    IMGUI_CHECKVERSION(); ImGui::CreateContext();
    ImGui::GetIO().ConfigFlags|=ImGuiConfigFlags_NavEnableKeyboard; style();
    ImGui_ImplGlfw_InitForOpenGL(w,true); ImGui_ImplOpenGL3_Init(glsl);
    while(!glfwWindowShouldClose(w)){
        glfwPollEvents(); ImGui_ImplOpenGL3_NewFrame(); ImGui_ImplGlfw_NewFrame(); ImGui::NewFrame();
        auto* vp=ImGui::GetMainViewport(); ImGui::SetNextWindowPos(vp->WorkPos); ImGui::SetNextWindowSize(vp->WorkSize);
        ImGui::Begin("Root",nullptr,ImGuiWindowFlags_NoDecoration|ImGuiWindowFlags_NoMove|ImGuiWindowFlags_NoResize|ImGuiWindowFlags_NoSavedSettings);
        sidebar(); ImGui::SameLine(); ImGui::BeginChild("Content",{0,0},false);
        switch(page){
            case Page::Dashboard: dashboard(); break;
            case Page::Bits: bitPage(); break;
            case Page::Registers: placeholder("Registers","Register inspection will be added with dedicated Assembly routines."); break;
            case Page::Memory: placeholder("Memory Explorer","A safe memory-layout viewer will be added here."); break;
            case Page::Benchmarks: placeholder("Benchmarks","C++ and Assembly timing comparisons will be added here."); break;
            case Page::About: placeholder("About","CPU Inspector — C++20, NASM and Dear ImGui."); break;
        }
        ImGui::EndChild(); ImGui::End();
        ImGui::Render(); int ww,hh; glfwGetFramebufferSize(w,&ww,&hh);
        glViewport(0,0,ww,hh); glClearColor(.035f,.043f,.058f,1); glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData()); glfwSwapBuffers(w);
    }
    ImGui_ImplOpenGL3_Shutdown(); ImGui_ImplGlfw_Shutdown(); ImGui::DestroyContext();
    glfwDestroyWindow(w); glfwTerminate(); return 0;
}
