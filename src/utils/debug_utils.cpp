#include "debug_utils.h"


HelperGUI::HelperGUI(/* args */)
{
}


HelperGUI::~HelperGUI()
{
}

void HelperGUI::GUI()
{

    ImGui::Begin("Debug window");
    ImGui::Text("Example text");
    if (ImGui::Button("Click me!"))
        printf("Button clicked!\n");
    ImGui::End();

}