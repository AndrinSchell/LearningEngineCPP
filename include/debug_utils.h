#include <iostream>
#include <vector>
#include <imgui.h>
#include "backends/imgui_impl_sdl2.h"
#include "backends/imgui_impl_sdlrenderer2.h"


class HelperGUI
{
private:

float dts[100];
bool dts_filled = false;
int currentDT = 0;

public:
    HelperGUI();
    ~HelperGUI();

    void Create();
    void Performance(int& dt);
};






