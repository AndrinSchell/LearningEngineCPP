#include "debug_utils.h"


HelperGUI::HelperGUI(/* args */)
{
}


HelperGUI::~HelperGUI()
{
}

void HelperGUI::Create()
{
    ImGui::Begin("Debug window");
    ImGui::Text("Statistics");


    if (ImGui::Button("Click me!"))
        printf("Button clicked!\n");
    ImGui::End();
}

void HelperGUI::Performance(int & dt)
{
    ImGui::Begin("Performance View");
    ImGui::Text("Delta Time: %ims", dt);

    if (ImGui::Button("Click me!"))
        printf("Button clicked!\n");
    ImGui::End();
}