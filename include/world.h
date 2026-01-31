#include "entt/entt.hpp"

class world
{
private:
    entt::registry registry;
public:
    world(/* args */);
    ~world();

    void render();
    void update();
    void fixedUpdate(int deltaTime);
};


