#include "entt/entt.hpp"
#include "ecs"


class World
{
private:
    entt::registry registry;
public:
    World(/* args */);
    ~World();

    void render();
    void update();
    void fixedUpdate(int deltaTime);

    template<typename T, typename... Args>
    T& add(entt::entity e, Args&&... args) {
        return registry.emplace<T>(e, std::forward<Args>(args)...);
    }


    entt::registry& getRegistry() { return registry; }
};


