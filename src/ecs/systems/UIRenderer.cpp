#include <entt/entt.hpp>
#include "GUIComponents.h"
#include <imgui.h>

void renderUIs(entt::registry& registry)
{
    auto view = registry.view<UI_WindowComponent,UI_TextComponent>();
    for(auto v : view)
    {
        ImGui::Begin(view.get<UI_WindowComponent>(v).title.c_str());
        ImGui::End();
    }
}

